#include "../../bware/inc/bMath.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "SoundAI.h"
#include "PursuitFlow.h"
#include "RoadblockFlow.h"
#include "Observer.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../eaxsound/Stream/GameSpeech.hpp"
#include "../Generated/Messages/MReqBackup.h"
#include "../Generated/Messages/MReqRoadBlock.h"
#include "../Generated/Messages/MNotifySpeechStatus.h"
#include "../interfaces/simables/IAI.h"


void Speech::PursuitFlow::OnCopRemoved(EAXCop *cop)
{
    if (this->mFirstOnScene != 0 && (this->mFirstOnScene->GetHandle() == cop->GetHandle())) {
        this->mFirstOnScene = 0;
    }
}


void Speech::PursuitFlow::Reset()
{
    this->mFirstOnScene = 0;
    this->SpeechFlow::Reset();
    this->mState = kCullCheck;
    this->mBusy = 0;
    this->mCauseofPursuit = kUnknown;
}


bool Speech::PursuitFlow::IsTransitionable()
{
    return static_cast<bool>(this->mState == kTransition);
}


void Speech::PursuitFlow::CullCheck()
{
    SoundAI *ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kActive) {
        this->ChangeStateTo(kCloseInCheck);
    }
}


bool Speech::PursuitFlow::RequiresRestart()
{
    GameSpeech* active = static_cast<GameSpeech*>(Manager::GetCopSpeechModule());
    ScheduledSpeechEvent* event = active ? active->GetCurrentEvent() : 0;
    if (event && event->ID == kSPCH1_EventID_AttmptVehStp) {
        Module *cop_speech = Manager::GetCopSpeechModule();
        if (cop_speech != 0) {
            GameSpeech *gamespeech = static_cast<GameSpeech *>(cop_speech);
            ScheduledSpeechEvent *avs = gamespeech->GetCurrentEvent();
            if (avs != 0) {
                Csis::Setup_AttmptVehStpStruct *data = static_cast<Csis::Setup_AttmptVehStpStruct *>(avs->GetData(0));
                if (data != 0 && data->pursuit_type == Csis::Type_pursuit_type_Unit_Rammed) {
                    this->mCauseofPursuit = kCopAssaulted;
                    this->mAVSUnitRammedSaid = true;
                }
            }
        }
    }

    if (this->mAVSUnitRammedSaid) {
        return false;
    }

    this->mReqRestart = true;
    this->mBusy = 0;
    return true;
}


void Speech::PursuitFlow::Update()
{
    switch (this->mState) {
        case kTransition:
            return;
        case kCullCheck:
            this->CullCheck();
            return;
        case kCloseInCheck:
            this->CloseInCheck();
            return;
        case kPrimaryBranch:
            this->PrimaryBranch();
            return;
        case kSpotterBranch:
            this->SpotterBranch();
            return;
        case kScriptedBranch:
            this->ScriptedBranch();
            return;
        case kWaitForSpotter:
            this->SpotterWait();
            return;
        case kLostWhileSpotWait:
            this->LostWhileSpotterWait();
            return;
        case kPlayerStopped:
            this->PlayerStopped();
            return;
        case kBailout:
            this->Bailout();
            return;
        case kChangeTarget:
            this->ChangeTarget();
            return;
        case kTerminal:
            this->Terminal();
            return;
        default:
            this->ChangeStateTo(kCullCheck);
            return;
    }
}


Speech::PursuitFlow::~PursuitFlow()
{
    if (this->mMsgNotifyEventCompletion != 0) {
        Hermes::Handler::Destroy(this->mMsgNotifyEventCompletion);
    }
}


void Speech::PursuitFlow::CloseInCheck()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kInactive || ai->GetActors().size() < 1) {
        Reset();
        return;
    }
    if (!ai->GetPursuit()) return;
    if (ai->GetPursuitDuration() < ai->GetTune().PursuitInitDelay()) return;
    if (ai->GetRecentBlowby().distance < ai->GetTune().RangeForSpotterBranch()
        && ai->GetRecentBlowby().speed >= ai->GetTune().SpeedDiffForBlowby()
        && (WorldTimer - ai->GetRecentBlowby().timestamp).GetSeconds() < ai->GetTune().BlowbyInterval()
        && ai->GetPlayerSpeed() >= 35.0f && !ai->AreCopsAhead()) {
        mCauseofPursuit = kSpotted;
    }
    if (ai->Is911Active()) mCauseofPursuit = k911Reported;
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    if (race && race->GetIsPursuitRace()) mCauseofPursuit = kScripted;
    if (ai->GetTimeLastNailedCop() < 10.0f && mCauseofPursuit != kScripted)
        mCauseofPursuit = kCopAssaulted;
    switch (mCauseofPursuit) {
        case kSpotted: ChangeStateTo(kSpotterBranch); return;
        case kCopAssaulted:
        case kCopAssaultedScripted:
        case kUnknown: ChangeStateTo(kPrimaryBranch); return;
        case k911Reported: ChangeStateTo(kWaitForSpotter); return;
        default: ChangeStateTo(kScriptedBranch); return;
    }
}


void Speech::PursuitFlow::PrimaryBranch()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kBailout);
        return;
    }
    if (ai->GetPursuitState() == SoundAI::kOtherTarget) {
        ChangeStateTo(kChangeTarget);
        return;
    }
    if (!mBusy) {
        EAXCop* closest = ai->FindClosestCop(false, false);
        if (!closest || (!closest->IsPrimary() && !ai->MakeLeader(closest)) || closest->IsHeli()) {
            ChangeStateTo(kCullCheck);
            return;
        }
        if (mCauseofPursuit == kReacquired) {
            closest->ReinitiatePursuit();
            ++mBusy;
            return;
        }
        if (mReqRestart) {
            if (mSpeaker > 0) {
                int speaker = mSpeaker;
                if (closest->GetSpeakerID() != speaker) {
                    EAXCop* previous = ai->GetCop(speaker);
                    if (previous) closest->SwapVoices(previous);
                }
            }
            mReqRestart = false;
        }
        closest->AttemptVehicleStop();
        mSpeaker = static_cast<short>(closest->GetSpeakerID());
        if (!ai->GetLeader()) ai->MakeLeader(closest);
        EAXDispatch* dispatch = ai->GetDispatch();
        if (dispatch) dispatch->GoAhead();
        if (mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted)
            closest->VehicleReport();
        if (mCauseofPursuit == kCopAssaultedScripted) {
            ChangeStateTo(kTerminal);
            return;
        }
        int pursuits = ai->NumPursuits();
        if (pursuits > 1) {
            if (pursuits > 2) {
                EAXCop* other = ai->GetRandomActiveCop(1, false);
                if (other) {
                    HSIMABLE__* otherHandle = other->GetHandle();
                    if (otherHandle != closest->GetHandle()) other->DriverHistory();
                    else ai->GetDispatch()->DriverHistory();
                }
            } else {
                closest->SuspectConfirmed();
            }
            mCauseofPursuit = kReacquired;
        }
        ++mBusy;
        return;
    }
    if (ai->GetPlayerStopTime() >= ai->GetTune().MinTimeConsideredStopped()
        && mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted) {
        mBusy = 0;
        ChangeStateTo(kPlayerStopped);
        return;
    }
    if (!Manager::IsCopSpeechBusy() && mBusy && !mReqRestart) {
        ChangeStateTo(kTerminal);
        mBusy = 0;
    }
}


void Speech::PursuitFlow::PlayerStopped()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kBailout);
        return;
    }
    if (ai->GetPursuitState() == SoundAI::kOtherTarget) {
        ChangeStateTo(kChangeTarget);
        return;
    }
    if (!mBusy) {
        if ((Manager::HasBeenSaid(kSPCH1_EventID_AttmptVehStp)
             || Manager::IsCopSpeechPlaying(kSPCH1_EventID_AttmptVehStp)
             || Manager::HasBeenSaid(kSPCH1_EventID_Spotter)
             || Manager::IsCopSpeechPlaying(kSPCH1_EventID_Spotter)
             || Manager::HasBeenSaid(kSPCH1_EventID_SpotterReply)
             || Manager::IsCopSpeechPlaying(kSPCH1_EventID_SpotterReply)
             || Manager::HasBeenSaid(kSPCH1_EventID_DispGoAhead)
             || Manager::IsCopSpeechPlaying(kSPCH1_EventID_DispGoAhead))
            && (ai->GetPlayerStopTime() > 1.0f || ai->GetPlayerSpeed() < 10.0f)) {
            EAXCop* leader = ai->GetLeader();
            if (leader) {
                leader->InterruptComposedLow();
                ++mBusy;
            }
        }
    } else if (ai->GetPlayerStopTime() >= ai->GetTune().MinTimeConsideredStopped()) {
        EAXCop* leader = ai->GetLeader();
        if (leader) {
            leader->InterruptComposedLow();
            ChangeStateTo(kTerminal);
            mBusy = 0;
            return;
        }
    }
    if (!mBusy) {
        ChangeStateTo(kTransition);
        mBusy = 0;
    }
}


void Speech::PursuitFlow::SpotterBranch()
{
    SoundAI* ai = SoundAI::Get();
    switch (ai->GetPursuitState()) {
        case SoundAI::kActive:
        case SoundAI::kSearching: break;
        case SoundAI::kInactive: ChangeStateTo(kBailout); return;
        case SoundAI::kOtherTarget: ChangeStateTo(kChangeTarget); return;
        default: return;
    }
    if (!mBusy) {
        if (ai->IsHighIntensity() || ai->GetLastInfraction() == 0x40) {
            EAXCop* closest = ai->FindClosestCop(false, true);
            if (!closest) return;
            mFirstOnScene = closest;
            closest->SpotterWanted();
        } else {
            EAXCop* closest = ai->FindClosestCop(false, false);
            if (!closest) return;
            mFirstOnScene = closest;
            closest->Spotter();
        }
        if (bRandom(1.0f) > 0.5f) mFirstOnScene->VehicleReport();
        if (bRandom(1.0f) > 0.5f) ai->GetDispatch()->GoAhead();
        else ai->GetDispatch()->Ack();
        EAXCop* another = ai->FindClosestCop(false, true);
        EAXCop* first = mFirstOnScene;
        if (first) {
            if (another) {
                int speaker = another->GetSpeakerID();
                if (speaker != first->GetSpeakerID()) another->Reply911();
            }
        } else if (another) {
            another->Reply911();
        }
        ++mBusy;
        return;
    }
    if (ai->GetPlayerStopTime() >= ai->GetTune().MinTimeConsideredStopped()
        && mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted) {
        mBusy = 0;
        ChangeStateTo(kPlayerStopped);
        return;
    }
    if (!Manager::HasPendingCopSpeech() && mBusy) {
        if (ai->NumCopsWithLOS() > 0) ChangeStateTo(kWaitForSpotter);
        else {
            if (mFirstOnScene) mFirstOnScene->LostVisual();
            ChangeStateTo(kLostWhileSpotWait);
        }
        mBusy = 0;
    }
}


void Speech::PursuitFlow::ScriptedBranch()
{
    SoundAI* ai = SoundAI::Get();
    if (!mBusy) {
        if (ai->IsHeadingValid()) ai->GetDispatch()->PursuitEscalation();
        else ai->GetDispatch()->PursuitEscalationGeneric();
        if (ai->GetPlayerCarColor() > 0 && MiscSpeech::IsVehicleTypeOK())
            ai->GetDispatch()->VehicleDescription();
        ++mBusy;
    } else if (!Manager::HasPendingCopSpeech() && mBusy) {
        ChangeStateTo(kTerminal);
        mBusy = 0;
    }
}


void Speech::PursuitFlow::LostWhileSpotterWait()
{
    SoundAI* ai = SoundAI::Get();
    if (!mBusy) {
        if (ai->GetPursuitState() == SoundAI::kInactive) {
            ChangeStateTo(kBailout);
            return;
        }
        if (ai->GetPursuitState() == SoundAI::kOtherTarget) {
            ChangeStateTo(kChangeTarget);
            return;
        }
        if (ai->NumCopsWithLOS() > 0) {
            ChangeStateTo(kWaitForSpotter);
            mBusy = 0;
            return;
        }
    }
    if (!Manager::HasPendingCopSpeech() && mBusy) {
        Reset();
        ChangeStateTo(kCullCheck);
        mBusy = 0;
    }
}


void Speech::PursuitFlow::SpotterWait()
{
    SoundAI* ai = SoundAI::Get();
    if (!mBusy) {
        if (ai->GetPursuitState() != SoundAI::kActive) {
            ChangeStateTo(kLostWhileSpotWait);
            return;
        }
        EAXCop* canSee = ai->FindClosestCop(true, true);
        if (canSee && ai->MakeLeader(canSee) && mCauseofPursuit != kScripted) {
            bool report = mCauseofPursuit == k911Reported;
            if (!report) {
                EAXCop* first = mFirstOnScene;
                if (first) {
                    int speaker = canSee->GetSpeakerID();
                    report = speaker != first->GetSpeakerID();
                }
            }
            if (report) {
                if (ai->AreCopsAhead() || !canSee->IsPrimary()) canSee->Spotted();
                else canSee->SpotterReply();
            }
            if (mCauseofPursuit != k911Reported) {
                if (bRandom(1.0f) > 0.5f && ai->IsHeadingValid())
                    ai->GetDispatch()->PursuitEscalation();
                else ai->GetDispatch()->PursuitEscalationGeneric();
            }
        }
        ++mBusy;
        return;
    }
    if (ai->GetPlayerStopTime() >= ai->GetTune().MinTimeConsideredStopped()
        && mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted) {
        mBusy = 0;
        ChangeStateTo(kPlayerStopped);
        return;
    }
    if (!Manager::HasPendingCopSpeech() && mBusy) {
        ChangeStateTo(kTerminal);
        mBusy = 0;
    }
}


void Speech::PursuitFlow::Bailout()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    EAXCop* cop = ai->GetRandomActiveCop(0, false);
    if (cop) cop->LoBailout();
    ChangeStateTo(kTransition);
    Reset();
}


void Speech::PursuitFlow::ChangeTarget()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    EAXCop* closest = ai->FindClosestCop(false, true);
    if (closest) closest->FocusChange();
    ai->GetDispatch()->PursuitEscalation();
    ChangeStateTo(kTransition);
    Reset();
}


void Speech::PursuitFlow::Terminal()
{
    SoundAI* ai = SoundAI::Get();
    if (!mBusy) {
        EAXCop* leader = ai->GetLeader();
        if (ai->GetPlayerSpeed() >= 60.0f && leader
            && mCauseofPursuit != kSpotted && mCauseofPursuit != k911Reported
            && mCauseofPursuit != kScripted && mCauseofPursuit != kReacquired
            && mCauseofPursuit != kCopAssaultedScripted && mCauseofPursuit != kCopAssaulted)
            leader->InitiatePursuit();
        if (!ai->IsHighIntensity() && leader
            && mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted)
            leader->LocationReport();
        if (ai->GetHavoc() >= ai->GetTune().MinHavocForSuspectBehavior()
            && mCauseofPursuit != kCopAssaulted && mCauseofPursuit != kCopAssaultedScripted) {
            EAXCop* canSee = ai->FindClosestCop(true, true);
            if (canSee) canSee->SuspectBehavior();
        }
        ++mBusy;
        return;
    }
    if (!Manager::HasPendingCopSpeech() && mBusy) {
        ChangeStateTo(kTransition);
        mBusy = 0;
        mFirstOnScene = 0;
    }
}


void Speech::PursuitFlow::MessageEventComplete(const MNotifySpeechStatus& message)
{
    ScheduledSpeechEvent* event = message.GetEvent();
    if (!event) return;
    if (event->ID == kSPCH1_EventID_AttmptVehStp) {
        Csis::Setup_AttmptVehStpStruct* data = static_cast<Csis::Setup_AttmptVehStpStruct*>(event->GetData(0));
        if (data && data->pursuit_type == Csis::Type_pursuit_type_Unit_Rammed)
            mAVSUnitRammedSaid = true;
    } else if (event->ID == kSPCH1_EventID_ReInitPursuit) {
        SoundAI* ai = SoundAI::Get();
        if (ai && ai->NumPursuits() > 2) {
            if (bRandom(1.0f) > 0.5f && ai->IsHeadingValid())
                ai->GetDispatch()->PursuitEscalation();
            else ai->GetDispatch()->PursuitEscalationGeneric();
        }
    }
}

// PC 00704710; R24 independent native audit in evidence.
void Speech::PursuitFlow::Reacquire()
{
    SoundAI* ai=SoundAI::Get();
    if (ai && !ai->Is911Active()) {
        mCauseofPursuit=kReacquired;
        ChangeStateTo(kPrimaryBranch);
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
Speech::PursuitFlow::PursuitFlow()
    : mCauseofPursuit(kUnknown), mFirstOnScene(0), mReqRestart(false),
      mAVSUnitRammedSaid(false), mSpeaker(0),
      mMsgNotifyEventCompletion(Hermes::Handler::PcCreateMember<MNotifySpeechStatus>(this, &PursuitFlow::MessageEventComplete, UCrc32(0x20D60DBFu), 0))
{
    // Complete native field initialization and original registration are in the initializer list.
}
