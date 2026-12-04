#ifndef SPI_SIMULATION_DATA_GENERATOR
#define SPI_SIMULATION_DATA_GENERATOR

#include <AnalyzerHelpers.h>

class SpiAnalyzerSettings;

class SpiSimulationDataGenerator
{
  public:
    SpiSimulationDataGenerator();
    ~SpiSimulationDataGenerator();

    void Initialize( U32 simulation_sample_rate, SpiAnalyzerSettings* settings );
    U32 GenerateSimulationData( U64 newest_sample_requested, U32 sample_rate, SimulationChannelDescriptor** simulation_channels );

  protected:
    SpiAnalyzerSettings* mSettings;
    U32 mSimulationSampleRateHz;
    U64 mValue;
    bool mFirstTransaction;

  protected: // SPI specific
    ClockGenerator mClockGenerator;

    void CreateSpiTransaction();
    void OutputWord( U64 data );


    SimulationChannelDescriptorGroup mSpiSimulationChannels;
    SimulationChannelDescriptor* mData;
    SimulationChannelDescriptor* mClock;
    SimulationChannelDescriptor* mEnable;
};
#endif // SPI_SIMULATION_DATA_GENERATOR
