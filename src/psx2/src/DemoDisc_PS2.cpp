#include "../../indep/src/misc/DemoDisc.hpp"

DemoDiscManager::DemoDiscManager() {}
DemoDiscManager TheDemoDiscManager;

void DemoDiscManager::Init(int argc ,char** argv )
{
    nDemoDiscEndReason=DEMO_DISC_ENDREASON_NONE;
    LastActivityTime=RealTimer;
    InactiveTimeout=0;
    TotalTimeout=0;
    MasterVolumeScale=10;
}

void DemoDiscManager::SetEndReason(DemoDiscEndReason end_reason)
{
    nDemoDiscEndReason=end_reason;
}
