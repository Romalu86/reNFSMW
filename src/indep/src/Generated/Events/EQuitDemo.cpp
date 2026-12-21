#include "../../Main/Event.h"
#include "../../misc/DemoDisc.hpp"
#include "../../misc/GameFlow.hpp"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"

// Complete original dependency declaration; existing canonical constructor
// and Event cleanup are reused, with no additional source credit.


// Original type records0121F9C4/0121F9D0, complete PC object12/span16.


// PC 0063AD30; snapshot state once, as in the native switch.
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

// PC 00623F60; original explicit destructor, ordinary Event base cleanup.
EQuitDemo::~EQuitDemo()
{
}

// PC 00623F70; unique literal and installed event table8A7C88.
const char* EQuitDemo::GetEventName() const
{
    return "EQuitDemo";
}

// PC 0063AE30; complete object and original allocator/cleanup chain.
void EQuitDemo_MakeEvent_Callback(const void* staticData)
{
    new (static_cast<int>(sizeof(EQuitDemo))) EQuitDemo(static_cast<const EQuitDemo::StaticData*>(staticData)->fEndDemoReason);
}
