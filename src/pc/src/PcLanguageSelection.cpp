extern int pcRegionConfigurationStatus;
int PcGetConfiguredLanguage()
{ return pcRegionConfigurationStatus == -1 ? 0 : pcRegionConfigurationStatus; }
