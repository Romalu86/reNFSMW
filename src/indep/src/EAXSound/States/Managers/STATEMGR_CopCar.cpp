#include "../../../Identifiers/Sound.hpp"
#include "STATEMGR_CopCar.hpp"

CSTATEMGR_CopCar::CSTATEMGR_CopCar()
{
    mNumCopsInProximity = 0;
    m_CarContext = static_cast<Sound::Context>(2);
    m_fConnectDistance = 135.0f;
}

CSTATEMGR_CopCar::~CSTATEMGR_CopCar()
{

}

void CSTATEMGR_CopCar::EnterWorld(eSndGameMode esgm)
{
    for (int n = 0; n < 4; ++n) {
        CSTATE_Base* state = CreateState(0, VEHICLE_SOUND_SET_POLICE_CAR);
        state->Setup(VEHICLE_SOUND_SET_POLICE_CAR);
        state->ForceCreateSFXCtrls(VEHICLE_SOUND_CONTROLLER_MASK_POLICE_CAR);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}

void CSTATEMGR_CopCar::UpdateParams(float t)
{
    CSTATEMGR_CarState::UpdateParams(t);
    mNumCopsInProximity = GetAttachedStateCount();
}
