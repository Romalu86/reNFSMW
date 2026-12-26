#include "../../Main/Event.h"
#include "../../misc/DemoDisc.hpp"
#include "../../misc/GameFlow.hpp"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"

#pragma optimize("w", on)
EQuitDemo::EQuitDemo(DemoDiscEndReason pEndDemoReason)
    : Event(16),fEndDemoReason(pEndDemoReason)
{
    bool (cFEng::*const isError)() = &cFEng::IsErrorState;
    if ((cFEng::Get()->*isError)())
        cFEng::Get()->PopErrorPackage();
    TheDemoDiscManager.SetEndReason(fEndDemoReason);
    const int state = TheGameFlowManager.GetState();
    if (state == GAMEFLOW_STATE_IN_FRONTEND) {
        TheGameFlowManager.UnloadFrontend();
        return;
    }
    if (state == GAMEFLOW_STATE_RACING)
        new (gCreationPoint) EQuitToFE(GARAGETYPE_MAIN_FE,0);
}
#pragma optimize("", on)

EQuitDemo::~EQuitDemo()
{
}

const char* EQuitDemo::GetEventName() const
{
    return "EQuitDemo";
}

void EQuitDemo_MakeEvent_Callback(const void* staticData)
{
    new (static_cast<int>(sizeof(EQuitDemo))) EQuitDemo(static_cast<const EQuitDemo::StaticData*>(staticData)->fEndDemoReason);
}
