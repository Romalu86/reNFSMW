#include "../../../Identifiers/Sound.hpp"
#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_CarState.hpp"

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
        CSTATE_Base* state = CreateState(0, VEHICLE_SOUND_SET_TRUCK);
        state->Setup(VEHICLE_SOUND_SET_TRUCK);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}
