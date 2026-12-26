#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"

CSTATEMGR_Helicopter::CSTATEMGR_Helicopter()
{

}

CSTATEMGR_Helicopter::~CSTATEMGR_Helicopter()
{

}

void CSTATEMGR_Helicopter::EnterWorld(eSndGameMode esgm)
{
    CSTATE_Base* state=CreateState(0,1);
    state->Setup(1);
    CSTATEMGR_Base::EnterWorld(esgm);
}
