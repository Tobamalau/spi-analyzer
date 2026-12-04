#ifndef SPI_ANALYZER_SETTINGS
#define SPI_ANALYZER_SETTINGS

#include <AnalyzerSettings.h>
#include <AnalyzerTypes.h>

class SpiAnalyzerSettings : public AnalyzerSettings
{
  public:
    SpiAnalyzerSettings();
    virtual ~SpiAnalyzerSettings();

    virtual bool SetSettingsFromInterfaces();
    virtual void LoadSettings( const char* settings );
    virtual const char* SaveSettings();

    void UpdateInterfacesFromSettings();

    Channel mDataChannel;
    Channel mClockChannel;
    Channel mEnableChannel;
    AnalyzerEnums::ShiftOrder mShiftOrder;
    U32 mBitsPerTransfer;
    BitState mClockInactiveState;
    BitState mEnableActiveState;
    BitState mFirstSamplingEdge; // BIT_HIGH = rising, BIT_LOW = falling


  protected:
    std::auto_ptr<AnalyzerSettingInterfaceChannel> mDataChannelInterface;
    std::auto_ptr<AnalyzerSettingInterfaceChannel> mClockChannelInterface;
    std::auto_ptr<AnalyzerSettingInterfaceChannel> mEnableChannelInterface;
    std::auto_ptr<AnalyzerSettingInterfaceNumberList> mShiftOrderInterface;
    std::auto_ptr<AnalyzerSettingInterfaceNumberList> mBitsPerTransferInterface;
    std::auto_ptr<AnalyzerSettingInterfaceNumberList> mClockInactiveStateInterface;
    std::auto_ptr<AnalyzerSettingInterfaceNumberList> mEnableActiveStateInterface;
    std::auto_ptr<AnalyzerSettingInterfaceNumberList> mFirstSamplingEdgeInterface;
};

#endif // SPI_ANALYZER_SETTINGS
