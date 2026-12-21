#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_CarState.hpp"
// Original type confirmed; separate header absent from supplied original owner tree.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_Truck::CSTATEMGR_Truck()
{
    m_CarContext = static_cast<Sound::Context>(5);
}


CSTATEMGR_Truck::~CSTATEMGR_Truck()
{

}


void CSTATEMGR_Truck::EnterWorld(eSndGameMode esgm)
{
    for (int n = 0; n < 2; ++n) {
        CSTATE_Base* state = CreateState(0, 0x184001);
        state->Setup(0x184001);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}
