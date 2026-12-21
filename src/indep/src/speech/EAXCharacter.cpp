extern void* NullPointer;
#include "../../bware/inc/bSlotPool.hpp"
#include "SoundAI.h"
#include "EAXCharacter.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IVehicle.h"
#include "../eaxsound/Stream/SpeechManager.hpp"



EAXCharacter::~EAXCharacter()
{

}


void EAXCharacter::Reset()
{
    mActive = false;
    mDestroyed = false;
    mHealth = 0.0f;
    mDistance = 0.0f;
    mPos = UMath::Vector3::kZero;
    mSpeed = 0.0f;
    mSuspectLOS = false;
}


void EAXCharacter::Ack()
{
    Csis::AcknowledgeStruct data;
    data.speaker_id = mSpeakerID;
    data.intensity = Csis::Type_intensity_Normal;
    data.yes_no = mDestroyed ? Csis::Type_yes_no_No_False : Csis::Type_yes_no_Yes_True;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AcknowledgeId, Csis::gAcknowledgeHandle, this);
}


void EAXCharacter::InterruptStatic()
{
    Csis::Interrupts_StaticInterruptStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Interrupts_StaticInterruptId, Csis::gInterrupts_StaticInterruptHandle, this);
}


void EAXCharacter::InterruptExpletive()
{
    Csis::Interrupts_InterruptRamStruct data;
    data.speaker_id = mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Interrupts_InterruptRamId, Csis::gInterrupts_InterruptRamHandle, this);
}


void EAXCharacter::InterruptViolent()
{
    Csis::Interrupts_InterruptRamHighStruct data;
    data.speaker_id = mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Interrupts_InterruptRamHighId, Csis::gInterrupts_InterruptRamHighHandle, this);
}


void EAXCharacter::InterruptComposedLow()
{
    Csis::Interrupts_InterruptStruct data;
    data.speaker_id = mSpeakerID;
    data.intensity = Csis::Type_intensity_Normal;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Interrupts_InterruptId, Csis::gInterrupts_InterruptHandle, this);
}


void EAXCharacter::InterruptComposedHigh()
{
    Csis::Interrupts_InterruptStruct data;
    data.speaker_id = mSpeakerID;
    data.intensity = Csis::Type_intensity_High;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Interrupts_InterruptId, Csis::gInterrupts_InterruptHandle, this);
}


void EAXCharacter::DriverHistory()
{
    Csis::AnytimeEvents_DriverHistoryStruct data;
    data.speaker_id = mSpeakerID;
    data.region = Csis::Type_region_Coastal;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AnytimeEvents_DriverHistoryId, Csis::gAnytimeEvents_DriverHistoryHandle, this);
}


#pragma optimize("y", off)
void EAXCharacter::Deny()
{
    Csis::AcknowledgeStruct data;
    data.speaker_id = mSpeakerID;
    data.yes_no = mDestroyed ? Csis::Type_yes_no_No_False : Csis::Type_yes_no_Yes_True;
    data.intensity = SoundAI::Get()->IsHighIntensity() ? Csis::Type_intensity_Normal : Csis::Type_intensity_High;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AcknowledgeId, Csis::gAcknowledgeHandle, this);
}
#pragma optimize("", on)


void EAXCharacter::HeatJump(Csis::Type_heat_level heat)
{
    if (SoundAI::Get()) {
        Csis::AnytimeEvents_HeatJumpStruct data;
        data.speaker_id = mSpeakerID;
        data.heat_level = heat;
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AnytimeEvents_HeatJumpId, Csis::gAnytimeEvents_HeatJumpHandle, this);
    }
}


void* EAXCharacter::operator new(std::size_t obj_size )
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return NullPointer;
    SlotPool* pool = ai->GetActorPool();
    if (pool->NumAllocatedSlots == pool->TotalNumSlots) return NullPointer;
    return pool->Malloc(1, 0);
}


void EAXCharacter::operator delete(void* ptr)
{
    SoundAI* ai = SoundAI::Get();
    if (ai) ai->GetActorPool()->Free(ptr);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void EAXCharacter::Update()
{
    ISimable* simable = ISimable::FindInstance(GetHandle());
    IVehicle* vehicle = 0;
    if (simable) vehicle = simable->PcQueryInterface<IVehicle>();
    else {
        mActive = false;
        mHandle = 0;
    }
    SoundAI* nativeAI = SoundAI::Get();
    if (nativeAI && vehicle && mActive) {
        const UMath::Vector3& nativePosition = vehicle->GetPosition();
        mPos = nativePosition;
        const UMath::Vector3 pPos = nativeAI->GetPlayerPos();
        const UMath::Vector3 cPos = nativePosition;
        mSpeed = static_cast<float>((vehicle->GetAbsoluteSpeed()) * 2.23699f);
        mDistance = PcDistanceUMathVector3(cPos, pPos);
    }
}
