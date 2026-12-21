#include "SoundAI.h"
#include <algorithm>
#include "PursuitFlow.h"
#include "RoadblockFlow.h"
#include "Observer.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../eaxsound/Stream/GameSpeech.hpp"
#include "../Generated/Messages/MReqBackup.h"
#include "../Generated/Messages/MReqRoadBlock.h"
#include "../Generated/Messages/MNotifySpeechStatus.h"
#include "../interfaces/simables/IAI.h"


void Speech::StrategyFlow::Reset()
{
    this->Terminal();
    this->SpeechFlow::Reset();
}


void Speech::StrategyFlow::Terminal()
{
    this->mBusy = 0;
    this->ChangeStateTo(kTransition);
    this->mDistance[0] = this->mDistance[1] = 0.0f;
    this->mSpeed[0] = this->mSpeed[1] = 0.0f;
    this->mLOSCount = 0;
    this->mFormationCount = 0;
    this->mBackupType = 0;
    this->mFormationType = 0;
    this->mFlags = 0;
    this->mT_requested = Timer(0);
}


bool Speech::StrategyFlow::IsTransitionable()
{
    if (this->mState == kTransition || this->mState == kWaiting) {
        return true;
    }
    return false;
}


void Speech::StrategyFlow::CullCheck()
{
    SoundAI *ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kActive || ai->GetPursuitState() == SoundAI::kSearching) {
        this->ChangeStateTo(kSoloCheck);
    }
}


#pragma optimize("s", on)
void Speech::StrategyFlow::Lost()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() != SoundAI::kInactive) ChangeStateTo(kTerminal);
}
#pragma optimize("", on)


void Speech::StrategyFlow::Outcome()
{
    SoundAI *ai = SoundAI::Get();
    IPursuit *pursuit = ai->GetPursuit();
    if (pursuit == 0) {
        return;
    }
    if (ai->GetLeader() == 0) {
        return;
    }
    if (Manager::HasPendingCopSpeech()) {
        return;
    } else {
        this->mDistance[1] = ai->GetPursuitDistance();
        float delta = this->mDistance[1] - this->mDistance[0];
        this->mSpeed[1] = ai->GetPlayerSpeed();
        float deltav = this->mSpeed[1] - this->mSpeed[0];
        if ((delta > 0.0f) || (deltav > 0.0f)) {
            if ((ai->GetPursuitDistance() > 50.0f) || (ai->NumCopsWithLOS() == 0) || !ai->AreCopsAhead()) {
                EAXCop *spokesperson;
                if (ai->GetLeader()->IsHeli()) {
                    spokesperson = ai->FindClosestCop(false, false);
                } else {
                    spokesperson = ai->GetLeader();
                }
                spokesperson->AnticipateFail();

            } else {
                ai->GetLeader()->StrategyReset(this->mFormationType != ai->GetPursuit()->GetFormationType());
            }
        } else if (!(this->mFlags & SOLO)) {
            ai->GetLeader()->AnticipateSuccess();
        }
    }
    this->ChangeStateTo(kWaiting);
}


void Speech::StrategyFlow::Update()
{
    switch (this->mState) {
        case kTransition:
            return;
        case kCullCheck:
            this->CullCheck();
            return;
        case kSoloCheck:
            this->SoloCheck();
            return;
        case kWaiting:
            this->Waiting();
            return;
        case kTerminal:
            this->Terminal();
            return;
        case kOutcome:
            this->Outcome();
            return;
        case kOutrun:
            this->Outrun();
            return;
        case kLost:
            this->Lost();
            return;
        case kReqBackup:
            this->ReqBackup();
            return;
        case kCallToPos:
            this->CallToPos();
            return;
        default:
            this->ChangeStateTo(kCullCheck);
            return;
    }
}


Speech::StrategyFlow::~StrategyFlow()
{
    if (this->mMsgReqBackup != 0) {
        Hermes::Handler::Destroy(this->mMsgReqBackup);
    }
    if (this->mMsgBackupDenied != 0) {
        Hermes::Handler::Destroy(this->mMsgBackupDenied);
    }
    if (this->mMsgNotifyEventCompletion != 0) {
        Hermes::Handler::Destroy(this->mMsgNotifyEventCompletion);
    }
}


void Speech::StrategyFlow::MessageReqBackup(const MReqBackup &message)
{
    this->mBackupType = message.GetBackupType();
    this->mFlags &= ~BUDENIED;
    SoundAI *ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kActive && ai->GetFocus() == 2) {
        this->ChangeStateTo(kReqBackup);
    }
}


void Speech::StrategyFlow::MessageBackupDenied(const MReqBackup &message)
{
    this->mBackupType = message.GetBackupType();
    this->mFlags |= BUDENIED;
    SoundAI *ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kActive && ai->GetFocus() == 2) {
        this->ChangeStateTo(kReqBackup);
    }
}


void Speech::StrategyFlow::MessageEventComplete(const MNotifySpeechStatus &message)
{
    ScheduledSpeechEvent *speech = message.GetEvent();
    if (speech != 0) {
        switch (speech->ID) {
            case kSPCH1_EventID_CallForBU: {
                Csis::Backup_CallForBUStruct *data = static_cast<Csis::Backup_CallForBUStruct *>(speech->GetData(0));
                if (data != 0) {
                    this->mLastBackupType = data->backup_type;
                    this->mT_requested = WorldTimer;
                }
                break;
            }
            case kSPCH1_EventID_BUReminder: {
                Csis::Backup_BUReminderStruct *data = static_cast<Csis::Backup_BUReminderStruct *>(speech->GetData(0));
                if (data != 0) {
                    this->mLastBackupType = data->backup_type;
                    this->mT_requested = WorldTimer;
                }
                break;
            }
            default:
                break;
        }
    }
}

// PC 0070D750; R24 independent native audit in evidence.
void Speech::StrategyFlow::CallToPos()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kInactive || ai->GetFocus() != SoundAI::kStrategyFlow) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (!ai->GetLeader() && !ai->GetPursuit()) return;
    if (ai->GetLeader()->IsHeli()) {
        ChangeStateTo(kWaiting);
        return;
    }
    if (!ai->GetLeader()->IsActive()) return;
    for (Speech::copMap::const_iterator ci = ai->GetActors().begin(); ci != ai->GetActors().end(); ++ci) {
        if (!ci->cop->GetInFormation() || !ci->cop->IsActive() || ci->cop->GetInPosition()) continue;
        if (Manager::HasBeenSaid(kSPCH1_EventID_CallToPosition)) {
            ai->GetLeader()->CallToPositionReminder();
        } else {
            ai->GetLeader()->CallToPosition(ci->cop);
        }
        if ((Manager::GetLastEventID() == kSPCH1_EventID_CallToPosition ||
             Manager::GetLastEventID() == kSPCH1_EventID_CallToPositionRem) &&
            !Manager::IsQueued(kSPCH1_EventID_Acknowledge, 4)) {
            ci->cop->Ack();
        }
    }
    ChangeStateTo(kWaiting);
}

// PC 0071A4B0; R24 independent native audit in evidence.
#pragma optimize("y", off)
void Speech::StrategyFlow::SoloCheck()
{
    SoundAI* ai = SoundAI::Get();
    mDistance[0] = ai->GetPursuitDistance();
    mSpeed[0] = ai->GetPlayerSpeed();
    if (ai->GetPursuitState() == SoundAI::kInactive || ai->GetFocus() != SoundAI::kStrategyFlow) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (!ai->GetLeader() || Manager::IsCopSpeechBusy()) return;
    copList active;
    active.reserve(ai->GetActors().size());
    for (copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive()) active.push_back(cop);
    }
    if (active.size() == 1 || ai->NumCopsWithLOS() == 0) {
        mBackupType = 32;
        ChangeStateTo(kReqBackup);
        return;
    }
    mFormationType = ai->GetPursuit()->GetFormationType();
    if (ai->NumCopsWithLOS() > 1 && ai->GetCopsInFormation().size() > 1) {
        if (ai->GetLeader()->IsActive()) {
            ai->GetLeader()->InitiateStrategy(mFormationType);
            mFlags &= ~SOLO;
        }
    } else {
        if (ai->GetLeader()->IsHeli() && ai->GetHeli()->IsActive()) {
            ai->GetHeli()->SelfStrategy(1);
        } else if (ai->GetLeader()->IsActive()) {
            ai->GetLeader()->SelfStrategy(mFormationType);
        }
        mFlags |= SOLO;
    }
    mDistance[0] = ai->GetPursuitDistance();
    ChangeStateTo(kWaiting);
}
#pragma optimize("", on)

// PC 00714AA0; R24 independent native audit in evidence.
#pragma optimize("y", off)
void Speech::StrategyFlow::Waiting()
{
    SoundAI* ai = SoundAI::Get();
    IPursuit* pursuit = ai->GetPursuit();
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (!ai->GetLeader() || Manager::HasPendingCopSpeech()) return;
    if (ai->GetPursuitState() == SoundAI::kSearching) {
        ChangeStateTo(kOutrun);
        return;
    }
    copList active;
    active.reserve(ai->GetActors().size());
    for (copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive()) active.push_back(cop);
    }
    const unsigned int nativeActiveCount = static_cast<unsigned int>(active.size());
    if (nativeActiveCount == 1) mFlags |= SOLO;
    else if (nativeActiveCount == 0) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (mFormationType != ai->GetPursuit()->GetFormationType() &&
        ai->GetPursuit()->GetFormationType() != FOLLOW &&
        ai->GetPursuit()->GetFormationType() != STAGGER_FOLLOW && nativeActiveCount > 1) {
        ai->GetLeader()->StrategyReset(true);
        ChangeStateTo(kSoloCheck);
        return;
    }
    if (pursuit->IsCollapseActive() || pursuit->IsFinisherActive()) {
        switch (pursuit->GetFormationType()) {
        case PIT:
            if (nativeActiveCount <= 1) break;
            if (bRandom(1.0f) > 0.5f) {
                EAXCop* closest = ai->FindClosestCop(false, false);
                if (closest) closest->IntentToRam();
            } else ai->GetLeader()->StrategyExecute();
            ChangeStateTo(kOutcome);
            break;
        case HELI_PURSUIT:
            if (ai->GetHeli()) ai->GetHeli()->SelfStrategy(1);
            break;
        case BOX_IN:
        case ROLLING_BLOCK:
            if (nativeActiveCount <= 1) break;
            if (bRandom(1.0f) > 0.5f) ai->GetLeader()->StrategyExecute();
            else CallToPos();
            ChangeStateTo(kOutcome);
            break;
        default: {
            EAXCop* closest = ai->FindClosestCop(false, false);
            if (closest) closest->Bullhorn();
            break;
        }
        }
        return;
    }
    if (ai->GetPursuitState() == SoundAI::kActive) {
        const bool contact_strategy = pursuit->GetFormationType() == PIT ||
            pursuit->GetFormationType() == BOX_IN || pursuit->GetFormationType() == ROLLING_BLOCK ||
            pursuit->GetFormationType() == HERD;
        if (contact_strategy && ai->GetCopsInFormation().size() < 1 && nativeActiveCount > 1) {
            ChangeStateTo(kCallToPos);
            return;
        }
        for (copMap::const_iterator ci = ai->GetActors().begin(); ci != ai->GetActors().end(); ++ci) {
            if (ci->cop->GetInFormation()) ci->cop->Bullhorn();
        }
        if (ai->GetPursuitDistance() > ai->GetTune().SuspectOutrunRange()) {
            ChangeStateTo(kOutrun);
            return;
        }
    }
    if (ai->GetCopsInFormation().size() < static_cast<unsigned int>(mFormationCount) ||
        pursuit->GetEvadeLevel() > 0.25f || nativeActiveCount == 1) {
        mFormationCount = static_cast<int>(ai->GetCopsInFormation().size());
        mBackupType = 32;
        ChangeStateTo(kReqBackup);
        return;
    }
    mFormationCount = static_cast<int>(ai->GetCopsInFormation().size());
}
#pragma optimize("", on)

// PC 0071E480; R24 independent native audit in evidence.
void Speech::StrategyFlow::ReqBackup()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() == SoundAI::kInactive || ai->GetFocus() != SoundAI::kStrategyFlow) {
        ChangeStateTo(kTerminal);
        return;
    }
    IPursuit* pursuit = ai->GetPursuit();
    if (!pursuit) return;
    if (!Manager::IsCopSpeechBusy() && mBusy == 0) {
        copList active;
        active.reserve(ai->GetActors().size());
        for (copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
            EAXCop* cop = iter->cop;
            if (cop->IsActive()) active.push_back(cop);
        }
        if (active.empty()) return;
        if (active.size() > 1) std::sort(active.begin(), active.end());
        EAXCop* caller = active.front();
        if (caller) {
            const bool eta_valid = pursuit->GetBackupETA() > 10.0f && pursuit->GetBackupETA() < 200.0f;
            if (Manager::GetHistory().GetCount(kSPCH1_EventID_InitialCallForBU) == 0 && !ai->IsHighIntensity()) {
                caller->InitialCallForBackup();
                if (eta_valid && bRandom(1.0f) > 0.5f && !(mFlags & BUDENIED)) ai->GetDispatch()->BackupETA();
                else {
                    ai->GetDispatch()->BackupReply(caller, !(mFlags & BUDENIED), mBackupType);
                    if (mFlags & BUDENIED) caller->NegativeBackupReply();
                }
            } else if (Manager::GetHistory().GetCount(kSPCH1_EventID_CallForBU) == 0 || ai->GetNumActiveCopCars() > 1) {
                caller->CallForBackup(mBackupType);
                if (eta_valid && bRandom(1.0f) > 0.5f && !(mFlags & BUDENIED)) ai->GetDispatch()->BackupETA();
                else {
                    ai->GetDispatch()->BackupReply(caller, !(mFlags & BUDENIED), mBackupType);
                    if (mFlags & BUDENIED) caller->NegativeBackupReply();
                }
            } else if (Manager::GetHistory().GetCount(kSPCH1_EventID_BUReminder) == 0 && !ai->IsHighIntensity()) {
                const long nativeRequestStart = mT_requested.GetPackedTime();
                const int nativeRequestDelta = static_cast<int>(static_cast<unsigned int>(WorldTimer.GetPackedTime()) -
                    static_cast<unsigned int>(nativeRequestStart));
                const long double nativeRequestElapsed = static_cast<float>(nativeRequestDelta) * 0.00025f;
                if (nativeRequestElapsed >= ai->GetTune().BURemindTime() && mLastBackupType == mBackupType)
                    caller->BackupReminder(mLastBackupType);
                else caller->CallForBackup(mBackupType);
                if (eta_valid && bRandom(1.0f) > 0.5f && !(mFlags & BUDENIED)) ai->GetDispatch()->BackupETA();
                else ai->GetDispatch()->BackupUpdate(caller, !(mFlags & BUDENIED));
            } else {
                caller->CallForSwarming();
                if (!(mFlags & BUDENIED)) {
                    ai->GetDispatch()->BackupETA();
                    if (ai->GetHeli() && bRandom(1.0f) > 0.5f) ai->GetHeli()->Swarming();
                    else MiscSpeech::SwarmingReply();
                    MiscSpeech::SwarmingReplyFollow();
                } else ai->GetDispatch()->BackupUpdate(caller, !(mFlags & BUDENIED));
            }
            mBusy = static_cast<int>(static_cast<unsigned int>(mBusy) + 1u);
            return;
        }
    }
    if (mBusy && !Manager::IsCopSpeechBusy()) {
        mBusy = 0;
        ChangeStateTo(mLastState);
    }
}

// PC 00714EE0; R24 independent native audit in evidence.
#pragma inline_depth(0)
void Speech::StrategyFlow::Outrun()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetPursuitState() != SoundAI::kSearching && ai->GetPursuitState() != SoundAI::kActive) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (!ai->GetLeader() || Manager::HasPendingCopSpeech()) return;
    copList losList;
    losList.reserve(ai->GetActors().size());
    for (copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
        EAXCop* cop = iter->cop;
        if (cop->IsActive() && cop->HasLOS()) losList.push_back(cop);
    }
    if (losList.size() > 1) {
        ChangeStateTo(kWaiting);
        return;
    }
    ai->GetTune().PursuitInactivityTimer(0);
    const float t_comment = ai->GetTune().NoLOSCommentaryTime();
    if (losList.size() == 1 && !ai->AreCopsAhead() &&
        ai->GetPursuitDistance() >= ai->GetTune().SuspectOutrunRange()) {
        EAXCop* outrunee = losList.front();
        outrunee->SuspectOutrun();
        ChangeStateTo(kWaiting);
    } else if (losList.empty() && ai->GetPerpLostTime() >= t_comment) {
        copList closeList;
        closeList.reserve(ai->GetActors().size());
        for (copMap::const_iterator iter = ai->GetActors().begin(); iter != ai->GetActors().end(); ++iter) {
            EAXCop* cop = iter->cop;
            if (cop->IsActive()) closeList.push_back(cop);
        }
        if (!closeList.empty()) {
            if (closeList.size() > 1) std::sort(closeList.begin(), closeList.end());
            EAXCop* closest = closeList.front();
            if (closest->IsHeli()) ai->GetHeli()->LostVisual();
            else {
                closest->LostVisual();
                if (ai->GetHeli() && ai->GetHeli()->HasLOS() && ai->GetHeli()->IsActive()) {
                    ai->GetHeli()->Spotter();
                    ai->GetHeli()->LocationReport();
                }
            }
        }
        ChangeStateTo(kLost);
    } else ChangeStateTo(kWaiting);
}
#pragma inline_depth()

// R25 complete PC reconstruction; see lane/evidence audit.
Speech::StrategyFlow::StrategyFlow()
    : mFlags(0), mLOSCount(0), mFormationCount(0), mFormationType(0),
      mBackupType(0), mT_requested(0), mLastBackupType(0),
      mMsgReqBackup(Hermes::Handler::PcCreateMember<MReqBackup>(this, &StrategyFlow::MessageReqBackup, UCrc32("Request"), 0)),
      mMsgBackupDenied(Hermes::Handler::PcCreateMember<MReqBackup>(this, &StrategyFlow::MessageBackupDenied, UCrc32("ReqDenied"), 0)),
      mMsgNotifyEventCompletion(Hermes::Handler::PcCreateMember<MNotifySpeechStatus>(this, &StrategyFlow::MessageEventComplete, UCrc32(0x20D60DBFu), 0))
{
    // Native leaves mDistance and mSpeed uninitialized. SpeechFlow initializes its three scalars.
}
