#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

CSTATEMGR_Main::CSTATEMGR_Main()
{

}

CSTATEMGR_Main::~CSTATEMGR_Main()
{

}

void CSTATEMGR_Main::EnterWorld(eSndGameMode esgm)
{
    CSTATE_Base* state=CreateState(0,255);
    state->Setup(255);
    state->ForceCreateSFXCtrls(3);
    CSTATEMGR_Base::EnterWorld(esgm);
    state->Attach(0);
}
