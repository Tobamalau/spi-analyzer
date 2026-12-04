#include "SpiSimulationDataGenerator.h"
#include "SpiAnalyzerSettings.h"

SpiSimulationDataGenerator::SpiSimulationDataGenerator()
{
}

SpiSimulationDataGenerator::~SpiSimulationDataGenerator()
{
}

void SpiSimulationDataGenerator::Initialize( U32 simulation_sample_rate, SpiAnalyzerSettings* settings )
{
    mSimulationSampleRateHz = simulation_sample_rate;
    mSettings = settings;

    mClockGenerator.Init( simulation_sample_rate / 10, simulation_sample_rate );

    mData = mSpiSimulationChannels.Add( settings->mDataChannel, mSimulationSampleRateHz, BIT_LOW );

    mClock = mSpiSimulationChannels.Add( settings->mClockChannel, mSimulationSampleRateHz, mSettings->mClockInactiveState );

    if( settings->mEnableChannel != UNDEFINED_CHANNEL )
        mEnable = mSpiSimulationChannels.Add( settings->mEnableChannel, mSimulationSampleRateHz, Invert( mSettings->mEnableActiveState ) );
    else
        mEnable = NULL;

    mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( 10.0 ) ); // insert 10 bit-periods of idle

    mValue = 0;
    mFirstTransaction = true;
}

U32 SpiSimulationDataGenerator::GenerateSimulationData( U64 largest_sample_requested, U32 sample_rate,
                                                        SimulationChannelDescriptor** simulation_channels )
{
    U64 adjusted_largest_sample_requested =
        AnalyzerHelpers::AdjustSimulationTargetSample( largest_sample_requested, sample_rate, mSimulationSampleRateHz );

    while( mClock->GetCurrentSampleNumber() < adjusted_largest_sample_requested )
    {
        CreateSpiTransaction();

        mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( 10.0 ) ); // insert 10 bit-periods of idle
    }

    *simulation_channels = mSpiSimulationChannels.GetArray();
    return mSpiSimulationChannels.GetCount();
}

void SpiSimulationDataGenerator::CreateSpiTransaction()
{
    if( mEnable != NULL )
        mEnable->Transition();

    mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( 2.0 ) );

    // Generate the non-data edge when the selected first sampling edge is
    // the second transition after CS. Without CS, only skip once at startup.
    if( ( mEnable != NULL || mFirstTransaction ) && mSettings->mFirstSamplingEdge == mSettings->mClockInactiveState )
    {
        mClock->Transition();
        mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( .5 ) );
    }
    mFirstTransaction = false;

    for( U32 i = 0; i < 3; i++ )
        OutputWord( mValue++ );

    if( mEnable != NULL )
    {
        mEnable->Transition();

        // With an odd number of DTR bits the last edge leaves the clock non-idle.
        // Return it to idle only while the device is disabled.
        mClock->TransitionIfNeeded( mSettings->mClockInactiveState );
    }
    mData->TransitionIfNeeded( BIT_LOW );
}

void SpiSimulationDataGenerator::OutputWord( U64 data )
{
    BitExtractor bits( data, mSettings->mShiftOrder, mSettings->mBitsPerTransfer );

    for( U32 i = 0; i < mSettings->mBitsPerTransfer; i++ )
    {
        mData->TransitionIfNeeded( bits.GetNextBit() );
        mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( .5 ) );
        mClock->Transition(); // every edge carries a bit
        mSpiSimulationChannels.AdvanceAll( mClockGenerator.AdvanceByHalfPeriod( .5 ) );
    }
}
