#include <new>
#include "../camera/CameraMover.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include <cstring>
#include "EAXTunerCar.hpp"

// PC StateInfo 0x8ee638; all four original fields traced.
CSTATE_Base::StateInfo EAXTunerCar::s_StateInfo = {static_cast<int>(0x20000u), "EAXTunerCar", &EAXCar::s_StateInfo, &EAXTunerCar::CreateState};


CSTATE_Base::StateInfo* EAXTunerCar::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXTunerCar::GetStateName() const
{
    return s_StateInfo.stateName;
}


void EAXTunerCar::PreLoadAssets()
{

}


void EAXTunerCar::ProcessSoundSphere(unsigned int id , int mode , bVector3* position , float radius )
{

}


void EAXTunerCar::UpdateParams(float t)
{
    EAXCar::UpdateParams(t);
    if (m_pCar) {
        if (bFirstUpdate) FirstUpdate(t);
        UpdatePov();
        UpdateRotation();
    }
}


#pragma optimize("y", off)
int EAXTunerCar::SFXMessage(eSFXMessageType message, unsigned int param1, unsigned int param2)
{
    if (static_cast<int>(message) == 1) return 0;
    if (static_cast<int>(message) == 5) {
        BottomOutPlay = true;
        BottomOutIntensity = static_cast<int>(param1 >> 8);
    } else if (static_cast<int>(message) == 6) {
        std::memcpy(&TrunkBounceInstensity, &param1, sizeof(param1));
        TrunkBouncePlay = true;
    }
    return EAXCar::SFXMessage(message, param1, param2);
}
#pragma optimize("", on)


int EAXTunerCar::UpdateRotation()
{
    m_Rotation = 0;
    return 0;
}


void EAXTunerCar::FirstUpdate(float t )
{
    bFirstUpdate = false;
}


EAXTunerCar::EAXTunerCar()
{
    BottomOutPlay = false;
    TrunkBouncePlay = false;
    TrunkBounceInstensity = 0.0f;
    PlayBackFire = false;
    bFirstUpdate = true;
}


EAXTunerCar::~EAXTunerCar()
{

}

// PC 004B9FE0; R24 independent native audit in evidence.
void EAXTunerCar::UpdatePov()
{
    CameraMover* cm=eGetView(1,false)->GetCameraMover();
    if (cm) {
        CameraAnchor* anchor=cm->GetAnchor();
        m_IsDriveCamera=static_cast<int>(cm->IsDriveCamera());
        m_PovType=anchor ? static_cast<int>(anchor->GetPOVType()) : 7;
    } else {
        m_IsDriveCamera=0;
    }
}

// PC 004B9E60; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXTunerCar::CreateState(unsigned int allocator)
{
    const char* debug_name = s_StateInfo.stateName;
    void* memory = AudioMemBase::operator new(sizeof(EAXTunerCar), debug_name, allocator != 0);
    if (!memory) return 0;
    try {
        return ::new (memory) EAXTunerCar;
    } catch (...) {
        AudioMemBase::operator delete(memory, debug_name, allocator != 0);
        throw;
    }
}
