#include "AudioStateManagerTypes.hpp"
#include "../../EAXCarState.hpp"
#include "STATEMGR_CarState.hpp"
// Original type confirmed; separate header absent from supplied original owner tree.
// The shared declaration is in AudioStateManagerTypes.hpp.


CSTATEMGR_TrafficCar::CSTATEMGR_TrafficCar()
{
    m_CarContext = static_cast<Sound::Context>(3);
    m_fConnectDistance = 65.0f;
}


CSTATEMGR_TrafficCar::~CSTATEMGR_TrafficCar()
{

}


void CSTATEMGR_TrafficCar::EnterWorld(eSndGameMode esgm)
{
    for (int n = 0; n < 6; ++n) {
        CSTATE_Base* state = CreateState(0, 0xf);
        state->Setup(0xf);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}

#pragma bss_seg(".bss$060")
bool DEBUG_TRAFFIC_CAR_CONNECTIONS;
#pragma bss_seg(MW_ZERO_SECTION)


void CSTATEMGR_TrafficCar::UpdateParams(float t)
{
    CSTATEMGR_CarState::UpdateParams(t);
    if (DEBUG_TRAFFIC_CAR_CONNECTIONS) DebugDisplayTrafficConnections();
}


#pragma optimize("s", on)
void CSTATEMGR_TrafficCar::DebugDisplayTrafficConnections()
{
    for (CSTATE_Base* car = m_pHeadStateObj; car; car = car->m_pNextState) {
        if (car->GetPhysCar() && car->GetPhysCar()->GetAttributes()->mCollection) {
            Attrib::Gen::pvehicle vehicle(*car->GetPhysCar()->GetAttributes());
        }
    }
}
#pragma optimize("", on)
