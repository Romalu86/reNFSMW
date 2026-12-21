#include "../interfaces/simables/IRigidBody.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IINput.h"
#include "../Sim/SimTypes.h"
#include "../interfaces/simentities/IPlayer.h"
#include <algorithm>
#include "../../bware/inc/bMath.hpp"
#include "../../libs/support/utility/UVector.h"
#include "../generated/messages/MGamePlayMoment.h"
#include "../generated/messages/MMiscSound.h"
#include "SoundAI.h"
#include "PursuitFlow.h"
#include "RoadblockFlow.h"
#include "Observer.h"
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GRaceDatabase.h"
#include "../eaxsound/SFX_base.hpp"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../eaxsound/Stream/GameSpeech.hpp"
#include "../Generated/Messages/MReqBackup.h"
#include "../Generated/Messages/MReqRoadBlock.h"
#include "../Generated/Messages/MNotifySpeechStatus.h"
#include "../interfaces/simables/IAI.h"
#include "../world/WRoadNetwork.h"
#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/ICause.h"
IVehicle** PcFindVehicleByCOMIterator(IVehicle** first, IVehicle** last,
    const UTL::COM::IUnknown* object)
{
    while (first!=last && !UTL::COM::Comparator(object)(*first)) ++first;
    return first;
}
namespace Speech {
IVehicle* PcFindVehicleForCOM(eVehicleList list, const UTL::COM::IUnknown* object);
}



void Speech::Observer::Update()
{
    if (mState != kCullCheck) ChangeStateTo(kCullCheck);
    else CullCheck();
}


bool Speech::Observer::IsTransitionable()
{
    return true;
}


void Speech::Observer::CullCheck()
{
    SoundAI *ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kActive) {
        this->Process();
    }
}


void Speech::Observer::Observe(int current, int speaker, float strength)
{
    SoundAI* ai = SoundAI::Get();
    if (!ai->GetPursuit() || ai->GetFocus() == SoundAI::kPursuitFlow || ai->GetFocus() == SoundAI::kTerminal) return;
    bool found = false;
    for (observations::iterator item=mObservations.begin(); item!=mObservations.end(); ++item) {
        if (item->observation == current) {
            item->time = WorldTimer;
            item->speakerID = speaker;
            item->force = strength > item->force ? strength : item->force;
            found = true;
        }
    }
    if (!found) {
        SpeechObservation observation(static_cast<SpeechObservations>(current), speaker, strength);
        mObservations.push_back(observation);
    }
    mLastEvent = static_cast<SpeechObservations>(current);
}


Speech::Observer::~Observer()
{
    mObservations.clear();
    if (mMsgBlewPastCop) Hermes::Handler::Destroy(mMsgBlewPastCop);
    if (mMsgNotifyEventCompletion) Hermes::Handler::Destroy(mMsgNotifyEventCompletion);
    if (mMsgGamePlayMoment) Hermes::Handler::Destroy(mMsgGamePlayMoment);
    if (mMsgTunnelUpdate) Hermes::Handler::Destroy(mMsgTunnelUpdate);
}


void Speech::Observer::Reset()
{
    SpeechFlow::Reset();
    mNumCopsWithLOS = 0;
    mT_bullhorn = Timer(0);
    mT_unstable = Timer(0);
    mT_airborne = Timer(0);
    mT_flipped = Timer(0);
    mT_trackingOutcome = Timer(0);
    mT_gasstationexpl = Timer(0);
    mDotTrack = 0.0f;
    mOffroadHistory = 0;
    mTracking = 0;
    mWeather = false;
    mTunnel = false;
    mRamCop = 0;
    mPcResetState0 = 0u;
    mPcResetState1 = 0u;
    mPrevPursuitState = 2;
    mGasStationPos = UMath::Vector3::kZero;
    mFwPlayer = UMath::Vector3::kZero;
    mFwRoad = UMath::Vector3::kZero;
}


void Speech::Observer::MessageTunnelUpdate(const MMiscSound& message)
{
    mTunnel = message.GetSoundID() > 0;
    SoundAI* ai = SoundAI::Get();
    if (ai && mTunnel && ai->GetHeli() && ai->GetHeli()->IsActive() && ai->GetHeli()->HasLOS())
        ai->GetHeli()->HazardAlert(Csis::Type_heli_hazard_alert_type_approaching_tunnel);
}


void Speech::Observer::GasStationAftermath()
{
    SoundAI* ai = SoundAI::Get();
    if ((WorldTimer - mT_gasstationexpl).GetSeconds() < 15.0f) {
        for (Speech::copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
            EAXCop* cop = iter->cop;
            UMath::Vector3 cop_pos = cop->GetPosition();
            const float dx = (mGasStationPos.x) - cop_pos.x;
            const float dy = (mGasStationPos.y) - cop_pos.y;
            const float dz = (mGasStationPos.z) - cop_pos.z;
            if (rsqrt((dz * dz + dx * dx) + dy * dy) < 50.0f) cop->CallforEV(2);
        }
    }
}


void Speech::Observer::AssessOffroad()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() < 1 || ai->GetTimeInView() < 2.0f) return;
    unsigned int offroad = ai->GetPlayerOffroadID();
    if (static_cast<unsigned int>(mCurrOffroadID) == offroad) return;
    EAXCop* cop = ai->FindClosestCop(true, true);
    if (cop) {
        Csis::Type_offroad_moment_id id;
        mCurrOffroadID = static_cast<int>(offroad);
        if (MiscSpeech::GetSPAMLocation(static_cast<int>(offroad), id))
            cop->Offroad(static_cast<unsigned int>(id), (mOffroadHistory & static_cast<unsigned int>(id)) != 0);
    }
}


#pragma optimize("s", on)
#pragma inline_depth(0)
void Speech::Observer::AssessLOS()
{
    SoundAI* ai = SoundAI::Get();
    if ((ai->GetFocus() == SoundAI::kPursuitFlow || ai->GetFocus() == SoundAI::kLost) && (mTracking & Lost))
        mTracking &= ~Lost;
    if (ai->GetTimeInView() > 0.0f && (mTracking & Lost)) {
        Speech::copList losList;
        losList.reserve(ai->GetActors().size());
        for (Speech::copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
            EAXCop* cop = iter->cop;
            if (cop->IsActive() && cop->HasLOS()) losList.push_back(cop);
        }
        if (losList.size() > 1) std::sort(losList.begin(), losList.end());
        if (!losList.empty()) {
            losList.front()->RegainVisual();
            mTracking &= ~Lost;
        }
    }
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("y", off)
void Speech::Observer::AssessOutcome()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetFocus() != SoundAI::kStrategyFlow || ai->GetPursuitState() != SoundAI::kActive) return;
    float t_busted = ai->GetPursuit()->TimeUntilBusted();
    if ((t_busted > 0.0f && t_busted < 1.0f) || ai->GetPursuit()->IsCollapseActive()) {
        EAXCop* cop = ai->GetRandomActiveCop(1, false);
        if (cop && !cop->IsHeli() && !Speech::Manager::IsQueued(kSPCH1_EventID_AnticipateSuccess, 4))
            cop->AnticipateSuccess();
    }
    if (!(mTracking & Outcome) || !(t_busted < 1.0f)) return;
    unsigned int now = static_cast<unsigned int>(WorldTimer.GetPackedTime());
    float elapsed = static_cast<int>(now - static_cast<unsigned int>(mT_trackingOutcome.GetPackedTime())) * static_cast<float>(0.00025f);
    float t_tracking = static_cast<float>(elapsed);
    if (!(elapsed >= ai->GetTune().OutcomeTrackTime())) return;
    Speech::copList primvisual;
    primvisual.reserve(ai->GetActors().size());
    for (Speech::copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive() && cop->HasLOS() && cop->IsPrimary()) primvisual.push_back(cop);
    }
    if (primvisual.empty()) return;
    bool say_outcome = true;
    if (primvisual.size() > 1) std::sort(primvisual.begin(), primvisual.end());
    EAXCop* cop = primvisual.front();
    if (mTracking & CarRam) {
        if (mRamCop) {
            say_outcome = false;
            if (mRamCop->GetTimeLastRammed() <= t_tracking) mRamCop->AnticipateSuccess();
            else mRamCop->AnticipateFail();
        }
        mTracking &= ~CarRam;
        ai->ClearImmunity();
    }
    if (say_outcome) {
        if (ai->GetPlayerSpeed() >= ai->GetTune().OutcomeFailSpeed()) cop->OutcomeFail(-1);
        else if (!cop->IsHeli()) cop->AnticipateSuccess();
    }
    mTracking &= ~Outcome;
}
#pragma optimize("", on)


void Speech::Observer::AssessOutrun()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() < 1 || ai->GetTimeInView() < 2.0f) return;
    Speech::copList visual;
    visual.reserve(ai->GetActors().size());
    for (Speech::copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive() && cop->HasLOS()) visual.push_back(cop);
    }
    if (visual.empty()) return;
    unsigned char num_being_outrun = 0;
    for (Speech::copList::iterator item = visual.begin(); item != visual.end(); ++item)
        if ((*item)->GetTimeLastClosing() > 8.0f) ++num_being_outrun;
    if (num_being_outrun == visual.size() && !ai->AreCopsAhead()) {
        EAXCop* cop = ai->GetRandomActiveCop(0, false);
        if (cop) cop->SuspectOutrun();
    }
}


#pragma optimize("s", on)
#pragma inline_depth(1)
void Speech::Observer::MessageEventComplete(const MNotifySpeechStatus& message)
{
    Speech::ScheduledSpeechEvent* speech = message.GetEvent();
    if (!speech) return;
    static int spkrID911 = 0;
    bool outcome_req = false;
    mOutcomeIntensity = Csis::Type_intensity_High;
    switch (speech->ID) {
        case kSPCH1_EventID_OffroadMoment: {
            Csis::AnytimeEvents_OffroadMomentStruct* data = static_cast<Csis::AnytimeEvents_OffroadMomentStruct*>(speech->GetData(0));
            if (data && !(mOffroadHistory & data->offroad_moment_id)) mOffroadHistory |= data->offroad_moment_id;
            break;
        }
        case kSPCH1_EventID_CollisionWorld: {
            Csis::AnytimeEvents_CollisionWorldStruct* data = static_cast<Csis::AnytimeEvents_CollisionWorldStruct*>(speech->GetData(0));
            outcome_req = true;
            if (data && static_cast<unsigned int>(data->world_object_type) == 0x40) mOutcomeIntensity = Csis::Type_intensity_Normal;
            break;
        }
        case kSPCH1_EventID_CollWorld_Flip: {
            Csis::AnytimeEvents_CollWorld_FlipStruct* data = static_cast<Csis::AnytimeEvents_CollWorld_FlipStruct*>(speech->GetData(0));
            outcome_req = true;
            if (data) mOutcomeIntensity = data->intensity;
            break;
        }
        case kSPCH1_EventID_Arrest: {
            Csis::Arrest_ArrestStruct* data = static_cast<Csis::Arrest_ArrestStruct*>(speech->GetData(0));
            outcome_req = true;
            if (data) mOutcomeIntensity = data->intensity;
            break;
        }
        case kSPCH1_EventID_BullhornArrest: {
            Csis::Arrest_BullhornArrestStruct* data = static_cast<Csis::Arrest_BullhornArrestStruct*>(speech->GetData(0));
            outcome_req = true;
            if (data) mOutcomeIntensity = data->intensity;
            break;
        }
        case kSPCH1_EventID_StrategyExecute: {
            Csis::RollingStrategy_StrategyExecuteStruct* data = static_cast<Csis::RollingStrategy_StrategyExecuteStruct*>(speech->GetData(0));
            outcome_req = true;
            if (data) mOutcomeIntensity = data->intensity;
            break;
        }
        case kSPCH1_EventID_RBEngage:
        case kSPCH1_EventID_ExtraRBEngage:
        case kSPCH1_EventID_HeliBullhornArrest: {
            outcome_req = true;
            SoundAI* ai = SoundAI::Get();
            if (ai && ai->GetRBFlow()) outcome_req = !ai->GetRBFlow()->HasNailedSpikes();
            break;
        }
        case kSPCH1_EventID_IntentToRam: {
            Csis::AnytimeEvents_IntentToRamStruct* data = static_cast<Csis::AnytimeEvents_IntentToRamStruct*>(speech->GetData(0));
            if (data) {
                if (data->speaker_id == 2) mTracking &= ~CarRam;
                else {
                    mTracking |= CarRam;
                    SoundAI* ai = SoundAI::Get();
                    if (ai) {
                        mRamCop = ai->GetCop(data->speaker_id);
                        if (mRamCop) ai->MakeCopsImmune();
                    }
                }
                mOutcomeIntensity = data->intensity;
                outcome_req = true;
            }
            break;
        }
        case kSPCH1_EventID_LostVisual:
        case kSPCH1_EventID_LostSuspect:
        case kSPCH1_EventID_HeliLostVisual:
            if (!(mTracking & Lost)) mTracking |= Lost;
            break;
        case kSPCH1_EventID_ReInitPursuit:
            if (mTracking & Lost) mTracking &= ~Lost;
            if (Speech::Manager::IsQueued(kSPCH1_EventID_RegainVisual, 4)) Speech::Manager::RecallSpeechEvent(kSPCH1_EventID_RegainVisual);
            break;
        case kSPCH1_EventID_Disp911Report: {
            spkrID911 = MiscSpeech::MoreDetails(0);
            SoundAI* ai = SoundAI::Get();
            if (ai) ai->Force911State();
            break;
        }
        case kSPCH1_EventID_MoreDetails: {
            SoundAI* ai = SoundAI::Get();
            if (ai && ai->GetPursuitState() != SoundAI::kActive) {
                if (ai->GetPlayerCarColor() != 0 && MiscSpeech::IsVehicleTypeOK() && bRandom(1.0f) > 0.5f)
                    ai->GetDispatch()->VehicleDescription();
                else ai->GetDispatch()->NoVehicleDescription();
                if (spkrID911 > 0) MiscSpeech::Unit911Reply(spkrID911);
            }
            break;
        }
        default: break;
    }
    if (outcome_req) {
        mTracking |= Outcome;
        mT_trackingOutcome = WorldTimer;
    }
}
#pragma inline_depth()
#pragma optimize("", on)


void Speech::Observer::Process()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai->GetPursuit()) return;
    if (ai->GetFocus() == SoundAI::kPursuitFlow && ai->GetPursuit()->TimeUntilBusted() < 0.5f) return;
    if (ai->GetFocus() == SoundAI::kTerminal) return;
    observations::iterator item = mObservations.begin();
    while (item != mObservations.end()) {
        SpeechObservation& observation = *item;
        EAXCop* speaker = ai->GetCop(observation.speakerID);
        if (speaker) speaker->Collision(observation.observation, observation.force, ai->GetRandomCop(0));
        mObservations.erase(item);
        if (mObservations.empty()) break;
        item = mObservations.begin();
    }
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (player) player->GetSimable()->GetRigidBody()->GetForwardVector(mFwPlayer);
    AssessArrest();
    if (!(mTracking & Arrest)) {
        AssessLOS();
        AssessVehicleRollover();
        Assess180();
        AssessOutcome();
        AssessBraking();
        AssessOutrun();
        AssessOffroad();
        GasStationAftermath();
    }
    mNumCopsWithLOS = ai->NumCopsWithLOS();
}

// R25 complete PC reconstruction; see lane/evidence audit.
float Speech::Observer::CalcFWVec_Road_Car()
{
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player) return -666.6f;
    IVehicleAI* nativeAI;
    player->GetSimable()->PcQueryInterface(&nativeAI);
    if (!nativeAI) return -666.6f;
    const UMath::Vector3 fwRoad = nativeAI->GetDriveToNav()->GetForwardVector();
    UMath::Vector3 fwCar;
    player->GetSimable()->GetRigidBody()->GetForwardVector(fwCar);
    mFwRoad = fwRoad;
    mFwPlayer = fwCar;
    return static_cast<float>(((fwRoad.z) * fwCar.z +
            (fwRoad.y) * fwCar.y) +
            (fwRoad.x) * fwCar.x);
}

// R25 complete PC reconstruction; see lane/evidence audit.
IVehicle* Speech::PcFindVehicleForCOM(eVehicleList list, const UTL::COM::IUnknown* object)
{
    IVehicle::List& nativeList = IVehicle::GetList(list);
    IVehicle** const nativeFirst = nativeList.begin();
    IVehicle** const nativeEnd = nativeList.end();
    IVehicle** const nativeFound = PcFindVehicleByCOMIterator(nativeFirst, nativeEnd, object);
    if (nativeFound != nativeEnd) return *nativeFound;
    return 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::Observer::MessageGamePlayMoment(const MGamePlayMoment& message)
{
    if (message.GetAttribKey() != 0xA1794C23u) return;
    SoundAI* ai = SoundAI::Get();
    if (ai->GetFocus() != SoundAI::kStrategyFlow) return;
    ISimable* simable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(message.GethSimable()));
    if (simable) {
        ICause* causer = ICause::FindInstance(simable->GetCausality());
        if (PcFindVehicleForCOM(VEHICLE_PLAYERS, causer)) {
            EAXCop* closest = ai->FindClosestCop(false, true);
            if (closest && closest->HasLOS()) closest->Collision(13, 1.0f, closest);
        }
    }
    mT_gasstationexpl = WorldTimer;
    const UMath::Vector4 nativePosition = message.GetPosition();
    mGasStationPos.x = nativePosition.x;
    mGasStationPos.y = nativePosition.y;
    mGasStationPos.z = nativePosition.z;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::Observer::MessageBlewPastCop(const MGamePlayMoment& message)
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetFocus() != SoundAI::kStrategyFlow) return;
    const SoundAI::PursuitState nativeState = ai->GetPursuitState();
    if (nativeState != SoundAI::kActive && nativeState != SoundAI::kSearching) return;
    if (ai->NumCopsWithLOS() > 1) return;
    const unsigned int copID = message.GethSimable();
    for (Speech::copMap::const_iterator i=ai->GetActors().begin(); i!=ai->GetActors().end(); ++i) {
        EAXCop* cop = i->cop;
        ISimable* simable = ISimable::FindInstance(cop->GetHandle());
        if (!simable || simable->GetWorldID() != copID) continue;
        IVehicle* nativeVehicle = simable->PcQueryInterface<IVehicle>();
        if (!nativeVehicle) continue;
        const long double nativeThreshold = (nativeVehicle->GetSpeed()) * 2.23699f + 50.0f;
        if (!(ai->GetPlayerSpeed() > nativeThreshold)) continue;
        IRoadBlock* nativeBlock = ai->GetRoadblock();
        if (!nativeBlock || !nativeBlock->IsComprisedOf(simable->GetOwnerHandle()))
            cop->Spotted();
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::Observer::AssessArrest()
{
    SoundAI* ai = SoundAI::Get();
    float t_busted = 0.0f;
    GameSpeech* cop_speech = 0;
    IPursuit* nativePursuit = ai->GetPursuit();
    if (nativePursuit) {
        const float nativeBusted = nativePursuit->TimeUntilBusted();
        t_busted = static_cast<float>(nativeBusted);
        if (!(nativeBusted > 0.8f) ||
            Manager::IsQueued(kSPCH1_EventID_HeliBullhornArrest, 4) ||
            Manager::IsCopSpeechPlaying(kSPCH1_EventID_HeliBullhornArrest) ||
            Manager::IsQueued(kSPCH1_EventID_BullhornArrest, 4) ||
            Manager::IsCopSpeechPlaying(kSPCH1_EventID_BullhornArrest)) {
            mTracking &= ~Arrest;
            goto UpdateArrestVolume;
        }
        const GRaceParameters* nativeRace = GRaceStatus::Exists() ? GRaceStatus::Get().GetRaceParameters() : 0;
        if (nativeRace && nativeRace->PcUsesArrestSpeechCellCallRule() &&
            (Manager::IsQueued(kSPCH1_EventID_CellCall, 4) ||
             Manager::IsCopSpeechPlaying(kSPCH1_EventID_CellCall)))
            goto UpdateArrestVolume;
        mTracking |= Arrest;
        EAXCop* cop = ai->GetRandomActiveCop(0, true);
        if (cop) {
            cop_speech = static_cast<GameSpeech*>(Manager::GetSpeechModule(COPSPEECH_MODULE));
            if (cop_speech) cop_speech->ReleaseResource();
            Manager::ClearPlayback();
            if (ai->GetLeader() && ai->GetLeader()->GetDistance() < 100.0f &&
                ai->GetLeader()->IsActive())
                ai->GetLeader()->BullhornArrest();
            else
                cop->BullhornArrest();
        }
    }
UpdateArrestVolume:
    if (!cop_speech) cop_speech = static_cast<GameSpeech*>(Manager::GetSpeechModule(COPSPEECH_MODULE));
    if (cop_speech) {
        SFX_Base* nativeSound = cop_speech->GetSFXOBJ_Speech();
        if (nativeSound) {
            float ftmp = (t_busted) * 32767.0f;
            if (ftmp > 32767.0f) ftmp = 32767.0f;
            else if (ftmp < 0.0f) ftmp = 0.0f;
            nativeSound->GetOutputBlockPtr()[5] = static_cast<int>(static_cast<long long>(ftmp));
        }
    }
}

// Native zero-filled lazy-static storage. Original names remain unconfirmed.
unsigned int gPcObserverBrakeStaticInit = 0;
float gPcObserverBrakeInitialSpeed = 0.0f;
long gPcObserverBrakeStartTick = 0;

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::Observer::AssessBraking()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() <= 0) return;
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player) return;
    IInput* nativeInput;
    player->GetSimable()->PcQueryInterface(&nativeInput);
    if (!nativeInput) return;
    const float steer = CalcFWVec_Road_Car();
    float nativeBrake = nativeInput->GetControls().fBrake;
    if (!(nativeBrake < 1.0f)) nativeBrake = 1.0f;
    else if (nativeBrake < 0.0f) nativeBrake = 0.0f;
    float nativeHandBrake = nativeInput->GetControls().fHandBrake;
    if (!(nativeHandBrake < 1.0f)) nativeHandBrake = 1.0f;
    else if (nativeHandBrake < 0.0f) nativeHandBrake = 0.0f;
    unsigned int nativeInit = gPcObserverBrakeStaticInit;
    if (!(nativeInit & 1u)) {
        const float nativeSpeed = ai->GetPlayerSpeed();
        nativeInit |= 1u;
        gPcObserverBrakeStaticInit = nativeInit;
        gPcObserverBrakeInitialSpeed = nativeSpeed;
    }
    const long nativeTick = WorldTimer.GetPackedTime();
    if (!(nativeInit & 2u)) {
        nativeInit |= 2u;
        gPcObserverBrakeStaticInit = nativeInit;
        gPcObserverBrakeStartTick = nativeTick;
    }
    const float nativeLastCrash = ai->GetTimeLastCrashed();
    const float nativeLastNailed = ai->GetTimeLastNailedCop();
    const float t_last_crashed = nativeLastCrash < nativeLastNailed ? nativeLastCrash : nativeLastNailed;
    if (!(mTracking & Braking) && steer >= 0.7f &&
        (nativeBrake >= 1.0f || nativeHandBrake >= 1.0f) &&
        ai->GetPlayerSpeed() > 60.0f && t_last_crashed > 5.0f) {
        mTracking |= Braking;
        gPcObserverBrakeInitialSpeed = ai->GetPlayerSpeed();
        gPcObserverBrakeStartTick = WorldTimer.GetPackedTime();
    }
    if (!(mTracking & Braking)) return;
    if (steer < 0.7f ||
        (nativeBrake < 0.5f && nativeHandBrake < 0.5f) ||
        t_last_crashed < 5.0f) {
        mTracking &= ~Braking;
        return;
    }
    const float nativeSpeedRatio = (ai->GetPlayerSpeed()) /
                                        gPcObserverBrakeInitialSpeed;
    const float nativeThreshold = 1.0f - ai->GetTune().CrashSlowdownPct();
    if (!(nativeThreshold > nativeSpeedRatio)) return;
    EAXCop* cop = ai->FindClosestCop(true, true);
    if (cop) {
        cop->SuspectBrake();
        mTracking &= ~Braking;
    }
}

// Full native0071FEC0..0072008D. Preserve repeated WorldTimer snapshots and
// the native uninitialized outcome/reset-state fields.
Speech::Observer::Observer()
    : SpeechFlow(), mObserveMask(12), mLastEvent(None),
      mNumCopsWithLOS(0), mT_bullhorn(WorldTimer), mT_unstable(WorldTimer),
      mT_airborne(WorldTimer), mT_flipped(WorldTimer), mT_trackingOutcome(WorldTimer),
      mDotTrack(0.0f), mOffroadHistory(0), mCurrOffroadID(-1), mTracking(0),
      mT_gasstationexpl(WorldTimer), mPrevPursuitState(2), mWeather(false),
      mTunnel(false), mRamCop(0), mGasStationPos(UMath::Vector3::kZero),
      mFwPlayer(UMath::Vector3::kZero), mFwRoad(UMath::Vector3::kZero),
      mMsgBlewPastCop(Hermes::Handler::PcCreateMember<MGamePlayMoment>(this,
          &Observer::MessageBlewPastCop, UCrc32("BlewByCop"), 0)),
      mMsgGamePlayMoment(Hermes::Handler::PcCreateMember<MGamePlayMoment>(this,
          &Observer::MessageGamePlayMoment, UCrc32("MomentStrm"), 0)),
      mMsgNotifyEventCompletion(Hermes::Handler::PcCreateMember<MNotifySpeechStatus>(this,
          &Observer::MessageEventComplete, UCrc32(0x20D60DBFu), 0)),
      mMsgTunnelUpdate(Hermes::Handler::PcCreateMember<MMiscSound>(this,
          &Observer::MessageTunnelUpdate, UCrc32("TunnelUpdate"), 0))
{
    mObservations.clear();
}

// PC0070A6E0..0070A754, actual Observer receiver from0047A1DE..0047A1F7.
// Original PC-only method spelling is not present in the PS2 declaration.
void Speech::Observer::ReportAirborneMotion(float altitude, float duration)
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() <= 0) return;
    const Attrib::Gen::speechtune& tune = ai->GetTune();
    if (!(altitude >= tune.MinAirborneHeightForComment())) return;
    if (!(duration >= tune.HangTimeForCommentary())) return;
    EAXCop* cop = ai->FindClosestCop(true, true);
    if (cop) {
        const Csis::Type_intensity intensity =
            ai->GetPlayerSpeed() >= ai->GetTune().HighSpeedCommentThreshold()
            ? Csis::Type_intensity_High : Csis::Type_intensity_Normal;
        cop->SuspectAirborne(intensity);
    }
}

// PC0070A760..0070A837, direct callee of Observer::Process.
void Speech::Observer::AssessVehicleRollover()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() <= 0) return;
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player) return;
    UMath::Vector3 up;
    player->GetSimable()->GetRigidBody()->GetUpVector(up);
    if (!(up.y < 0.0f)) {
        mT_flipped = WorldTimer;
        return;
    }
    const float elapsed = static_cast<int>(
        static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
        static_cast<unsigned int>(mT_flipped.GetPackedTime())) * static_cast<float>(0.00025f);
    if (!(elapsed >= ai->GetTune().RolloverCommentDelay())) return;
    EAXCop* cop = ai->FindClosestCop(true, true);
    if (cop) {
        const Csis::Type_intensity intensity =
            ai->GetPlayerSpeed() > ai->GetTune().HighSpeedCommentThreshold()
            ? Csis::Type_intensity_High : Csis::Type_intensity_Normal;
        cop->SuspectRollover(intensity);
    }
}

// Native zero-filled static storage, with the two original lazy-init bits
// preserved explicitly. Original PC-only variable spellings are unavailable.
unsigned int speechTurnStaticInit = 0;
UMath::Vector3 speechTurnRoadDirection = {0.0f, 0.0f, 0.0f};
UMath::Vector3 speechTurnStartPosition = {0.0f, 0.0f, 0.0f};
unsigned char speechTurnContiguousFrames = 0;

// Full native0070A840..0070AB29, including all comparison/NaN branches.
void Speech::Observer::Assess180()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->NumCopsWithLOS() <= 0) {
        mTracking &= ~(UTurn | UTurnResult);
        mT_unstable = WorldTimer;
        speechTurnContiguousFrames = 0;
        return;
    }
    const float direction = CalcFWVec_Road_Car();
    if (direction >= 0.7f && !(mTracking & UTurnResult)) mT_unstable = WorldTimer;
    unsigned int initialized = speechTurnStaticInit;
    if (!(initialized & 1u)) {
        initialized |= 1u;
        speechTurnStaticInit = initialized;
        speechTurnRoadDirection = UMath::Vector3::kZero;
    }
    if (!(initialized & 2u)) {
        initialized |= 2u;
        speechTurnStaticInit = initialized;
        speechTurnStartPosition = UMath::Vector3::kZero;
    }
    if (direction < 0.7f && !(mTracking & (UTurn | UTurnResult))) {
        mDotTrack = static_cast<float>(direction);
        speechTurnRoadDirection = mFwRoad;
        mTracking |= UTurn;
        speechTurnStartPosition = ai->GetPlayerPos();
        speechTurnContiguousFrames = 0;
    }
    if (!(mTracking & UTurn)) return;
    if (direction > -0.7f && !(mTracking & UTurnResult)) {
        if (direction > mDotTrack) {
            mTracking &= ~UTurn;
            mT_unstable = WorldTimer;
            speechTurnContiguousFrames = 0;
            speechTurnStartPosition = UMath::Vector3::kZero;
        } else {
            mDotTrack = static_cast<float>(direction);
            ++speechTurnContiguousFrames;
        }
    }
    if (direction <= -0.7f &&
        static_cast<signed char>(speechTurnContiguousFrames) >= ai->GetTune().MinContigFramesFor180() &&
        !(mTracking & UTurnResult)) {
        const UMath::Vector3 position = ai->GetPlayerPos();
        if (PcDistanceUMathVector3(speechTurnStartPosition, position) >
            ai->GetTune().MaxTurnRecognitionDistance()) {
            mTracking &= ~UTurn;
            mT_unstable = WorldTimer;
            speechTurnContiguousFrames = 0;
            speechTurnStartPosition = UMath::Vector3::kZero;
        } else {
            mTracking |= UTurnResult;
            mT_unstable = WorldTimer;
        }
    }
    if (!(mTracking & UTurnResult)) return;
    const unsigned int elapsedTicks = static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
                                      static_cast<unsigned int>(mT_unstable.GetPackedTime());
    const float heading =
        ((speechTurnRoadDirection.z) * mFwPlayer.z +
         (speechTurnRoadDirection.y) * mFwPlayer.y) +
         (speechTurnRoadDirection.x) * mFwPlayer.x;
    if (heading > -0.7f) {
        mTracking &= ~(UTurn | UTurnResult);
        mT_unstable = WorldTimer;
        speechTurnContiguousFrames = 0;
        return;
    }
    const float elapsed = static_cast<int>(elapsedTicks) * static_cast<float>(0.00025f);
    if (elapsed > ai->GetTune().MaxTimeFor180()) {
        EAXCop* cop = ai->FindClosestCop(true, true);
        if (cop) {
            cop->SuspectUTurn();
            mTracking &= ~(UTurn | UTurnResult);
            mT_unstable = WorldTimer;
            speechTurnContiguousFrames = 0;
        }
    }
}
