#include "../../indep/src/misc/DemoDisc.hpp"

DemoDiscManager::DemoDiscManager() {}
DemoDiscManager TheDemoDiscManager;

// Original own source path retained from debug; these bodies implement only
// the supplied PC binary. No PS2 platform initialization is transferred.

// PC 006BCC80; original independently named Init boundary in InitializeEverything.
void DemoDiscManager::Init(int argc ,char** argv )
{
    nDemoDiscEndReason=DEMO_DISC_ENDREASON_NONE;
    LastActivityTime=RealTimer;
    InactiveTimeout=0;
    TotalTimeout=0;
    MasterVolumeScale=10;
}

// PC 006BCCC0; original named EQuitDemo caller, member offset0C.
void DemoDiscManager::SetEndReason(DemoDiscEndReason end_reason)
{
    nDemoDiscEndReason=end_reason;
}
