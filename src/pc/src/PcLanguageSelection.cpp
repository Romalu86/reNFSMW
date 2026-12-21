// The native008FB574 operand is shared with the existing BuildRegion implementation.
extern int pcRegionConfigurationStatus;
int PcGetConfiguredLanguage()
{ return pcRegionConfigurationStatus == -1 ? 0 : pcRegionConfigurationStatus; }
