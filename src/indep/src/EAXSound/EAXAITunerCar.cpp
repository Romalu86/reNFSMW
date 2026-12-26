#include "../Identifiers/Sound.hpp"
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

CSTATE_Base::StateInfo EAXAITunerCar::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_EAXAI_TUNER_CAR), "EAXAITunerCar", &EAXCar::s_StateInfo, &EAXAITunerCar::CreateState};

CSTATE_Base::StateInfo* EAXAITunerCar::GetStateInfo() const
{
    return &s_StateInfo;
}

const char* EAXAITunerCar::GetStateName() const
{
    return s_StateInfo.stateName;
}

CSTATE_Base::StateInfo EAXCopCar::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_EAX_COP_CAR), "EAXCopCar", &EAXAITunerCar::s_StateInfo, &EAXCopCar::CreateState};

CSTATE_Base::StateInfo* EAXCopCar::GetStateInfo() const
{
    return &s_StateInfo;
}

const char* EAXCopCar::GetStateName() const
{
    return s_StateInfo.stateName;
}

CSTATE_Base::StateInfo EAXTruck::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_EAX_TRUCK), "EAXTruck", &EAXAITunerCar::s_StateInfo, &EAXTruck::CreateState};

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
    emAddHandler(ProcessEvent,AUDIO_STATE_KEY_AI_COP_CAR_HANDLER);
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

int EAXAITunerCar::SFXMessage(eSFXMessageType SFXMessageType, unsigned int param1, unsigned int param2)
{
    switch (static_cast<int>(SFXMessageType)) {
    case 1:
        mPhysicsChangedGear = true;
        return 0;
    default:
        return EAXCar::SFXMessage(SFXMessageType, param1, param2);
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

void EAXCopCar::Attach(void* pAttachment)
{
    if (CSTATEMGR_CarState::FinalCopV8Engines.size() != 0) {
        static_cast<EAX_CarState*>(pAttachment)->GetEngineInfo()->ChangeWithDefault(
            CSTATEMGR_CarState::FinalCopV8Engines[0]);
    }
    EAXCar::Attach(pAttachment);
}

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

EAXCopCar::EAXCopCar() {}
EAXTruck::EAXTruck() {}

EAXCopCar::~EAXCopCar() {}
EAXTruck::~EAXTruck() {}
