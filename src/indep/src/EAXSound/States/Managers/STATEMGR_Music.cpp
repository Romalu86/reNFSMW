#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

CSTATEMGR_Music::CSTATEMGR_Music()
{

}

CSTATEMGR_Music::~CSTATEMGR_Music()
{

}

void CSTATEMGR_Music::EnterWorld(eSndGameMode esgm)
{
    CSTATE_Base* state=CreateState(0,3);
    state->Setup(3);
    state->Attach(0);
    CSTATEMGR_Base::EnterWorld(esgm);
}
