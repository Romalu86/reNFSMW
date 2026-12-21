#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

// Original class declaration in its proven consuming translation unit.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_Helicopter::CSTATEMGR_Helicopter()
{

}


CSTATEMGR_Helicopter::~CSTATEMGR_Helicopter()
{

}


void CSTATEMGR_Helicopter::EnterWorld(eSndGameMode mode)
{
    CSTATE_Base* state=CreateState(0,1);
    state->Setup(1);
    CSTATEMGR_Base::EnterWorld(mode);
}
