#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

// Original class declaration in its proven consuming translation unit.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_Music::CSTATEMGR_Music()
{

}


CSTATEMGR_Music::~CSTATEMGR_Music()
{

}


void CSTATEMGR_Music::EnterWorld(eSndGameMode mode)
{
    CSTATE_Base* state=CreateState(0,3);
    state->Setup(3);
    state->Attach(0);
    CSTATEMGR_Base::EnterWorld(mode);
}
