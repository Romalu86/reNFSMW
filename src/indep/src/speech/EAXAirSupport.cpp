#include "EAXCharacter.h"
#include "SoundAI.h"
#include "Observer.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IHelicopter.h"


void EAXAirSupport::SelfStrategy(int type)
{
    Csis::HeliSpecific_HeliSelfStrategyStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_self_strategy_type = static_cast<Csis::Type_heli_self_strategy_type>(type);
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliSelfStrategyId, Csis::gHeliSpecific_HeliSelfStrategyHandle, this);
}


void EAXAirSupport::JoinRB()
{
    Csis::HeliSpecific_HeliSelfStrategyStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_self_strategy_type = Csis::Type_heli_self_strategy_type_heli_roadblock;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliSelfStrategyId, Csis::gHeliSpecific_HeliSelfStrategyHandle, this);
}


void EAXAirSupport::LostVisual()
{
    SoundAI *ai = SoundAI::Get();
    Csis::HeliSpecific_HeliLostVisualStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_lost_visual =
        ai != 0 && ai->GetObserver()->PlayerInTunnel() ? Csis::Type_heli_lost_visual_In_tunnel : Csis::Type_heli_lost_visual_Generic;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliLostVisualId, Csis::gHeliSpecific_HeliLostVisualHandle, this);
}


void EAXAirSupport::IntentToBail()
{
    Csis::HeliSpecific_HeliIntentToBailStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_bailout_type = this->GetCauseOfBailout();
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliIntentToBailId, Csis::gHeliSpecific_HeliIntentToBailHandle, this);
}


void EAXAirSupport::Bailout()
{
    Csis::HeliSpecific_HeliBailoutStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_bailout_type = this->GetCauseOfBailout();
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliBailoutId, Csis::gHeliSpecific_HeliBailoutHandle, this);
}


void EAXAirSupport::Swarming()
{
    Csis::HeliSpecific_HeliSwarmingStruct data;
    data.speaker_id = this->mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliSwarmingId, Csis::gHeliSpecific_HeliSwarmingHandle, this);
}


void EAXAirSupport::Spotter()
{
    Csis::HeliSpecific_HeliSpotterStruct data;
    data.speaker_id = this->mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliSpotterId, Csis::gHeliSpecific_HeliSpotterHandle, this);
}


void EAXAirSupport::HazardAlert(Csis::Type_heli_hazard_alert_type type)
{
    Csis::HeliSpecific_HeliHazardAlertStruct data;
    data.speaker_id = this->mSpeakerID;
    data.heli_hazard_alert_type = type;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliHazardAlertId, Csis::gHeliSpecific_HeliHazardAlertHandle, this);
}


void EAXAirSupport::BullhornArrest()
{
    if (MiscSpeech::IsVehicleTypeOK()) {
        Csis::HeliSpecific_HeliBullhornArrestStruct data;
        data.speaker_id = this->mSpeakerID;
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliBullhornArrestId, Csis::gHeliSpecific_HeliBullhornArrestHandle, this);
    }
}


void EAXAirSupport::Quadrant()
{
    Csis::HeliSpecific_HeliQuadrentStruct data;
    data.speaker_id = this->mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliQuadrentId, Csis::gHeliSpecific_HeliQuadrentHandle, this);
}


void EAXAirSupport::QuadrantMoving()
{
    Csis::HeliSpecific_HeliQuadrentMovingStruct data;
    data.speaker_id = this->mSpeakerID;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::HeliSpecific_HeliQuadrentMovingId, Csis::gHeliSpecific_HeliQuadrentMovingHandle, this);
}


EAXAirSupport::EAXAirSupport(int speakerID, HSIMABLE__* handle) : EAXCop(speakerID, handle, 64, 1)
{

}


EAXAirSupport::~EAXAirSupport()
{

}


// R25 complete PC reconstruction; see lane/evidence audit.
void EAXAirSupport::Update()
{
    EAXCop::Update();
    SoundAI* ai = SoundAI::Get();
    if (ai && ai->GetFocus() != SoundAI::kPursuitFlow && IsActive()) {
        ISimable* simable = ISimable::FindInstance(GetHandle());
        IAIHelicopter* heli;
        simable->PcQueryInterface<IAIHelicopter>(&heli);
        if (heli && heli->GetFuelTimeRemaining() < 8.0f) IntentToBail();
    }
    GetHandle();
}

// R25 complete PC reconstruction; see lane/evidence audit.
Csis::Type_heli_bailout_type EAXAirSupport::GetCauseOfBailout()
{
    Csis::Type_heli_bailout_type rval = Csis::Type_heli_bailout_type_fuel_low;
    ISimable* simable = ISimable::FindInstance(GetHandle());
    if (simable) {
        IAIHelicopter* heli;
        simable->PcQueryInterface(&heli);
        if (heli && heli->GetFuelTimeRemaining() < 8.0f)
            rval = Csis::Type_heli_bailout_type_fuel_low;
    }
    SoundAI* ai = SoundAI::Get();
    if (ai && ai->GetObserver() && ai->GetObserver()->WeatherExists())
        rval = Csis::Type_heli_bailout_type_flight_conditions;
    if (GetHealth() < 1.0f) return Csis::Type_heli_bailout_type_damage_sustained;
    return rval;
}
