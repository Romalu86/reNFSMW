#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

// Original class declaration in its proven consuming translation unit.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_Main::CSTATEMGR_Main()
{

}


CSTATEMGR_Main::~CSTATEMGR_Main()
{

}


void CSTATEMGR_Main::EnterWorld(eSndGameMode mode)
{
    CSTATE_Base* state=CreateState(0,255);
    state->Setup(255);
    state->ForceCreateSFXCtrls(3);
    CSTATEMGR_Base::EnterWorld(mode);
    state->Attach(0);
}
