#include <new>
#include "EAXAITunerCar.hpp"
#include "EAXCarState.hpp"
#include "EAXSound.hpp"
#include "EAXSndUtil.h"
#include "States/STATE_DriveBy.hpp"
#include "States/Managers/STATEMGR_Base.hpp"
#include "../generated/messages/MGamePlayMoment.h"
#include <cmath>
#include "States/Managers/STATEMGR_CarState.hpp"

// PC StateInfo 0x8ee5f8; all four original fields traced.
CSTATE_Base::StateInfo EAXAITunerCar::s_StateInfo = {static_cast<int>(0x30000u), "EAXAITunerCar", &EAXCar::s_StateInfo, &EAXAITunerCar::CreateState};


CSTATE_Base::StateInfo* EAXAITunerCar::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXAITunerCar::GetStateName() const
{
    return s_StateInfo.stateName;
}
// PC StateInfo 0x8ee608; all four original fields traced.
CSTATE_Base::StateInfo EAXCopCar::s_StateInfo = {static_cast<int>(0x40000u), "EAXCopCar", &EAXAITunerCar::s_StateInfo, &EAXCopCar::CreateState};


CSTATE_Base::StateInfo* EAXCopCar::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXCopCar::GetStateName() const
{
    return s_StateInfo.stateName;
}
// PC StateInfo 0x8ee618; all four original fields traced.
CSTATE_Base::StateInfo EAXTruck::s_StateInfo = {static_cast<int>(0xc0000u), "EAXTruck", &EAXAITunerCar::s_StateInfo, &EAXTruck::CreateState};


CSTATE_Base::StateInfo* EAXTruck::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXTruck::GetStateName() const
{
    return s_StateInfo.stateName;
}


void EAXAITunerCar::ProcessEvent(emEvent* event )
{

}

int emAddHandler(void (*handler)(emEvent*), unsigned int mask);
void emRemoveHandler(void (*handler)(emEvent*));


EAXAITunerCar::EAXAITunerCar()
{
    emAddHandler(ProcessEvent,0x40000u);
    mPhysicsChangedGear=false;
}


EAXAITunerCar::~EAXAITunerCar()
{
    emRemoveHandler(ProcessEvent);
}


void EAXAITunerCar::UpdateParams(float t)
{
    if (m_pCar) {
        EAXCar::UpdateParams(t);
        mPhysicsChangedGear = false;
    }
}


int EAXAITunerCar::SFXMessage(eSFXMessageType message, unsigned int param1, unsigned int param2)
{
    switch (static_cast<int>(message)) {
    case 1:
        mPhysicsChangedGear = true;
        return 0;
    default:
        return EAXCar::SFXMessage(message, param1, param2);
    }
}


void EAXAITunerCar::UpdateCarPhysics()
{

}


void EAXTruck::UpdateParams(float t)
{
    UpdatAIDriveBy(t);
    EAXAITunerCar::UpdateParams(t);
}


void EAXCopCar::UpdateParams(float t)
{
    UpdatAIDriveBy(t);
    EAXAITunerCar::UpdateParams(t);
}

// PC 004B9CD0; R24 independent native audit in evidence.
void EAXCopCar::Attach(void* pAttachment)
{
    if (CSTATEMGR_CarState::FinalCopV8Engines.size() != 0) {
        static_cast<EAX_CarState*>(pAttachment)->GetEngineInfo()->ChangeWithDefault(
            CSTATEMGR_CarState::FinalCopV8Engines[0]);
    }
    EAXCar::Attach(pAttachment);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void EAXAITunerCar::UpdatAIDriveBy(float t )
{
    if (!m_pCar) return;
    int nativePlayerID;
    EAX_CarState* ClosestPlayer = GetClosestPlayerCar(m_pCar->GetPosition(), false, nativePlayerID);
    if (!ClosestPlayer) return;
    if (!(PcDistanceVector3(m_pCar->GetPosition(), ClosestPlayer->GetPosition()) < 12.0f)) return;
    EAX_CarState* nativeCar = m_pCar;
    const bVector3& nativeVelocity = *nativeCar->GetVelocity();
    const bVector3& nativePlayerVelocity = *ClosestPlayer->GetVelocity();
    const float nativeDX = static_cast<float>(nativeVelocity.x) - nativePlayerVelocity.x;
    const float nativeDY = static_cast<float>(nativeVelocity.y) - nativePlayerVelocity.y;
    const float nativeDZ = static_cast<float>(nativeVelocity.z) - nativePlayerVelocity.z;
    const float nativeClosing = std::sqrt((nativeDZ * nativeDZ + nativeDY * nativeDY) + nativeDX * nativeDX);
    if (nativeClosing < 15.0f) return;
    stDriveByInfo TmpDriveByPackage;
    TmpDriveByPackage.ClosingVelocity = static_cast<float>(nativeClosing);
    TmpDriveByPackage.vLocation.x = 0.0f;
    TmpDriveByPackage.vLocation.y = 0.0f;
    TmpDriveByPackage.vLocation.z = 0.0f;
    TmpDriveByPackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(8);
    TmpDriveByPackage.pEAXCar = this;
    TmpDriveByPackage.UniqueID = reinterpret_cast<unsigned int>(this);
    TmpDriveByPackage.vLocation.x = nativeCar->GetPosition()->x;
    TmpDriveByPackage.vLocation.y = nativeCar->GetPosition()->y;
    TmpDriveByPackage.vLocation.z = nativeCar->GetPosition()->z;
    if (nativeCar->GetContext() == Sound::CONTEXT_COP) {
        const UCrc32 kind("BlewByCop");
        MGamePlayMoment(UMath::Vector4::kZero, UMath::Vector4::kZero,
            UMath::Vector4::kZero, m_pCar->mWorldID, 0).Send(kind);
    }
    CSTATE_Base* ReturnedObj = EAXSound::m_pStateMgr[8]->GetFreeState(&TmpDriveByPackage);
    if (ReturnedObj) ReturnedObj->Attach(&TmpDriveByPackage);
}

// PC 004C3830; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXAITunerCar::CreateState(unsigned int allocator)
{
    const char* debug_name = s_StateInfo.stateName;
    void* memory = AudioMemBase::operator new(sizeof(EAXAITunerCar), debug_name, allocator != 0);
    if (!memory) return 0;
    try {
        return ::new (memory) EAXAITunerCar;
    } catch (...) {
        AudioMemBase::operator delete(memory, debug_name, allocator != 0);
        throw;
    }
}

// PC 004C3B20; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXCopCar::CreateState(unsigned int allocator)
{
    const char* debug_name = s_StateInfo.stateName;
    void* memory = AudioMemBase::operator new(sizeof(EAXCopCar), debug_name, allocator != 0);
    if (!memory) return 0;
    try {
        return ::new (memory) EAXCopCar;
    } catch (...) {
        AudioMemBase::operator delete(memory, debug_name, allocator != 0);
        throw;
    }
}

// PC 004C3C90; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXTruck::CreateState(unsigned int allocator)
{
    const char* debug_name = s_StateInfo.stateName;
    void* memory = AudioMemBase::operator new(sizeof(EAXTruck), debug_name, allocator != 0);
    if (!memory) return 0;
    try {
        return ::new (memory) EAXTruck;
    } catch (...) {
        AudioMemBase::operator delete(memory, debug_name, allocator != 0);
        throw;
    }
}

// The native complete constructors perform only EAXAITunerCar construction
// and their own vtable installation. These generated lifetimes add no credit.
// PC 004B9C90..004B9CA2 / 004B9CB0..004B9CC2.
EAXCopCar::EAXCopCar() {}
EAXTruck::EAXTruck() {}
// Bound through their actual deleting-destructor vtable entries. Both complete
// destructors tail-call EAXAITunerCar::~EAXAITunerCar without extra operations.
// PC 004C3C80..004C3C85 / 004C3DF0..004C3DF5.
EAXCopCar::~EAXCopCar() {}
EAXTruck::~EAXTruck() {}
