#include "../generated/messages/MNotifyMusicFlow.h"
#include "../Generated/Messages/MControlPathfinder.h"
#include "SoundAI.h"
#include "../eaxsound/EAXSound.hpp"
#include "../frontend/database/FEDatabase.hpp"

// R25 provisional global spelling; native dword 0x009922AC.
int gPcMusicFlowSuppressed;
#include "PursuitFlow.h"
#include "RoadblockFlow.h"
#include "Observer.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../eaxsound/Stream/GameSpeech.hpp"
#include "../Generated/Messages/MReqBackup.h"
#include "../Generated/Messages/MReqRoadBlock.h"
#include "../Generated/Messages/MNotifySpeechStatus.h"
#include "../interfaces/simables/IAI.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simentities/IPlayer.h"


bool Speech::MusicFlow::IsTransitionable()
{
    return false;
}


void Speech::MusicFlow::MessageTerminate(const MNotifyMusicFlow& message )
{
    ChangeStateTo(kTerminal);
}


void Speech::MusicFlow::MessageDone(const MNotifyMusicFlow& message )
{
    Reset();
}


void Speech::MusicFlow::Terminal()
{
    if (mCurrentPart < 5 || mCurrentPart > 7) Reset();
}


float Speech::MusicFlow::UpdateIntensity(float adjustment)
{
    const float weighted = (adjustment) * 0.01f;
    const float next = static_cast<float>(mIntensity) * 0.99f + weighted;
    mIntensity = static_cast<float>(next);
    mIntensity = bMath::Clamp(mIntensity,0.0f,1.0f);
    return mIntensity;
}


void Speech::MusicFlow::MessageNewPart(const MNotifyMusicFlow& message)
{
    mCurrentPart = message.GetPart();
    switch (mCurrentPart) {
        case 4: SpeechFlow::ChangeStateTo(kNeutral); break;
        case 1: SpeechFlow::ChangeStateTo(kLose); break;
        case 3: SpeechFlow::ChangeStateTo(kWin); break;
        case 2: SpeechFlow::ChangeStateTo(kElude); break;
        case -1: case 0: case 5: case 6: case 7: case 8:
            SpeechFlow::ChangeStateTo(kTerminal); break;
        default: break;
    }
}


void Speech::MusicFlow::ChangeStateTo(int new_state)
{
    if (new_state == mState) return;
    SoundAI* ai = SoundAI::Get();
    if (mState != kWaiting) mLastState = mState;
    mState = kWaiting;
    mTimer = WorldTimer;
    mBusy = 1;
    unsigned int event;
    switch (new_state) {
        case kNeutral:
            if (mCurrentPart == 4) return;
            event = 10;
            break;
        case kLose:
            if (mCurrentPart == 1) return;
            event = 11;
            break;
        case kWin:
            if (mCurrentPart == 3) return;
            event = 12;
            break;
        case kElude:
            mAvgPlayerSpeed = 0.0f;
            if (mCurrentPart == 2) return;
            event = 13;
            break;
        case kTerminal:
            if (mCurrentPart == 5 || mCurrentPart == 6 || mCurrentPart == 7 ||
                ai->GetFocus() == SoundAI::kTerminal || ai->GetFocus() == SoundAI::kTransition) return;
            event = 14;
            break;
        default: return;
    }
    const UCrc32 port("Event");
    MControlPathfinder(false, event, 0, 0).Send(port);
}


void Speech::MusicFlow::Elude()
{
    SoundAI* ai = SoundAI::Get();
    if (mElapsed < 5.0f) {
        const int previous = mBusy;
        mBusy = static_cast<int>(static_cast<unsigned int>(previous) + 1u);
        mBusy = previous;
    } else mBusy = 0;
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kTerminal);
        return;
    }
    UpdateIntensity(mAvgPlayerSpeed > 10.0f ? 1.0f : 0.0f);
    if (ai->GetPursuitState() == SoundAI::kActive) {
        if (ai->GetPursuitDistance() <= 50.0f) ChangeStateTo(kLose);
        else {
            ChangeStateTo(kNeutral);
            mIntensity = 0.8f;
        }
    } else if (static_cast<float>(mTopSpeed) * 0.45f < mAvgPlayerSpeed) {
        ChangeStateTo(kWin);
    }
}


void Speech::MusicFlow::Reacquire()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    if (mState == kWin || mState == kElude) {
        if (ai->GetPursuitDistance() <= 50.0f) {
            ChangeStateTo(kLose);
            mIntensity = 0.5f;
        } else {
            ChangeStateTo(kNeutral);
            mIntensity = 0.8f;
        }
    } else if (mState == kNeutral) mIntensity = 1.0f;
}


void Speech::MusicFlow::Lose()
{
    SoundAI* ai = SoundAI::Get();
    if (mElapsed < 45.0f) {
        const int previous = mBusy;
        mBusy = static_cast<int>(static_cast<unsigned int>(previous) + 1u);
        mBusy = previous;
    } else mBusy = 0;
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (static_cast<float>(mTopSpeed) * 0.125f > ai->GetPlayerSpeed() &&
        ai->GetPursuit()->TimeUntilBusted() > 0.5f && ai->IsHighIntensity()) {
        mIntensity = 1.0f;
    } else {
        if (mIntensity >= 0.93f) mIntensity = 0.8f;
        UpdateIntensity(static_cast<float>(mTopSpeed) * 0.375f > ai->GetPlayerSpeed() ? 0.86f : 0.0f);
        UpdateIntensity(ai->GetTimeLastCrashed() < 2.5f ? 0.86f : mIntensity);
        UpdateIntensity(ai->GetTimeLastNailedCop() < 2.5f ? 0.86f : mIntensity);
    }
    const bool cooldown = ai->GetPursuit() && ai->GetPursuit()->GetPursuitStatus() == PS_COOL_DOWN;
    const bool searching = ai->GetPursuitState() == SoundAI::kSearching;
    const long double lostTime = ai->GetPerpLostTime();
    if ((searching || cooldown) && lostTime > 4.0f) {
        if (static_cast<float>(mTopSpeed) * 0.35f > ai->GetPlayerSpeed()) ChangeStateTo(kElude);
        else ChangeStateTo(kWin);
        mIntensity = 1.0f;
        return;
    }
    if (mBusy != 0) return;
    if (static_cast<float>(mTopSpeed) * 0.5f < mAvgPlayerSpeed || lostTime > 5.0f || mElapsed > 90.0f) {
        ChangeStateTo(kNeutral);
        mIntensity = 0.65f;
    }
}


void Speech::MusicFlow::Reset()
{
    mTimer = Timer(0);
    mElapsed = 0.0f;
    mIntensity = 0.0f;
    mAvgNumCopsInForm = 0.0f;
    mAvgNumCopsLOS = 0.0f;
    mAvgPlayerSpeed = 0.0f;
    mAvgPursuitDist = 0.0f;
    mPcSwapRequested = false;
    mRestrained = true;
    mState = kTransition;
}


Speech::MusicFlow::~MusicFlow()
{
    if (mMsgNewPart) Hermes::Handler::Destroy(mMsgNewPart);
    if (mMsgInitFlow) Hermes::Handler::Destroy(mMsgInitFlow);
    if (mMsgTerminate) Hermes::Handler::Destroy(mMsgTerminate);
    if (mMsgDone) Hermes::Handler::Destroy(mMsgDone);
    if (mPcUserMusicHandler) Hermes::Handler::Destroy(mPcUserMusicHandler);
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma optimize("s", on)
#pragma inline_depth(1)
void Speech::MusicFlow::UpdateWaitingTimer()
{
    if (mblockevent && mElapsed > 0.5f) {
        mblockevent = false;
        const UCrc32 port("Event");
        MControlPathfinder(false, 17u, 0u, 0u).Send(port);
        mPcSwapTimer = WorldTimer;
    }
    if (mPcSwapRequested) mPcSwapTimer = WorldTimer;
}
#pragma inline_depth()
#pragma optimize("", on)

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma optimize("s", on)
#pragma inline_depth(1)
void Speech::MusicFlow::RequestMusicSwap()
{
    const UCrc32 port("Swap");
    MControlPathfinder(false, 0u, 0u, 0u).Send(port);
    mPcSwapTimer = WorldTimer;
    mPcSwapRequested = true;
    ChangeStateTo(kWaiting);
}
#pragma inline_depth()
#pragma optimize("", on)

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::MusicFlow::UpdateMusicStateTwo()
{
    SoundAI* ai = SoundAI::Get();
    if (mElapsed < 45.0f) {
        const int previousBusy = mBusy;
        mBusy = static_cast<int>(static_cast<unsigned int>(previousBusy) + 1u);
        mBusy = previousBusy;
    } else {
        mBusy = 0;
    }
    if (mPcSwapElapsed > 600.0f) {
        RequestMusicSwap();
        return;
    }
    UpdateIntensity(static_cast<float>(mTopSpeed) * 0.5f < mAvgPlayerSpeed ? 1.0f : 0.0f);
    if (ai->GetTimeLastCrashed() < 2.0f || ai->GetTimeLastNailedCop() < 2.0f) {
        mIntensity = 0.25f;
    }
    if (ai->GetTimeLastCrashed() > 10.0f &&
        ai->GetTimeLastNailedCop() > 10.0f &&
        static_cast<float>(mTopSpeed) * 0.8f < ai->GetPlayerSpeed() &&
        (WorldTimer - mBoostTimer).GetSeconds() > 10.0f) {
        mIntensity = static_cast<float>(static_cast<float>(mIntensity) * 1.15f);
        mBoostTimer = WorldTimer;
    }
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (static_cast<float>(mTopSpeed) * 0.125f > ai->GetPlayerSpeed() &&
        ai->GetPursuit()->IsCollapseActive()) {
        ChangeStateTo(kLose);
        return;
    }
    const bool in_cooldown = ai->GetPursuit() &&
        ai->GetPursuit()->GetPursuitStatus() == PS_COOL_DOWN;
    if (static_cast<float>(mTopSpeed) * 0.125f > mAvgPlayerSpeed &&
        (ai->GetPursuitState() == SoundAI::kSearching || in_cooldown)) {
        ChangeStateTo(kElude);
        return;
    }
    if (mBusy == 0 && mElapsed > 90.0f) ChangeStateTo(kNeutral);
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma inline_depth(0)
void Speech::MusicFlow::UpdateMusicStateZero()
{
    SoundAI* ai = SoundAI::Get();
    const bool in_cooldown = ai->GetPursuit() &&
        ai->GetPursuit()->GetPursuitStatus() == PS_COOL_DOWN;
    if (in_cooldown) {
        mBusy = 0;
    } else if (mElapsed < 30.0f || mRestrained) {
        const int previousBusy = mBusy;
        mBusy = static_cast<int>(static_cast<unsigned int>(previousBusy) + 1u);
        mBusy = previousBusy;
    } else {
        mBusy = 0;
    }
    if (mPcSwapElapsed > 600.0f) {
        RequestMusicSwap();
        return;
    }
    UpdateIntensity(mAvgPursuitDist < 32.0f ? 1.0f : 0.0f);
    UpdateIntensity(ai->GetTimeLastCrashed() < 2.5f ? 1.0f : mIntensity);
    UpdateIntensity(ai->GetTimeLastNailedCop() < 2.5f ? 1.0f : mIntensity);
    const bool wasRestrained = mRestrained;
    if (wasRestrained) {
        mIntensity = mIntensity > 0.0f ? (0.5f < mIntensity ? 0.5f : mIntensity) : 0.0f;
    }
    if (ai->GetPursuitState() == SoundAI::kInactive) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (wasRestrained && !in_cooldown) {
        if (!(mElapsed > 30.0f) && ai->GetFocus() != SoundAI::kStrategyFlow) return;
        mRestrained = false;
        mIntensity = 1.0f;
        mTimer = WorldTimer;
    }
    if (static_cast<float>(mTopSpeed) * 0.125f > ai->GetPlayerSpeed() &&
        ai->GetPursuit()->IsCollapseActive()) {
        mIntensity = 0.86f;
        ChangeStateTo(kLose);
        return;
    }
    const float slowSpeed = static_cast<float>(static_cast<float>(mTopSpeed) * 0.125f);
    if (ai->GetPlayerSpeed() < slowSpeed &&
        ai->GetPursuitState() == SoundAI::kSearching &&
        ai->GetPerpLostTime() > 4.0f && ai->GetTimeLastCrashed() > 4.0f) {
        ChangeStateTo(kElude);
        return;
    }
    if (mBusy != 0 || ai->GetPursuitState() == SoundAI::kInactive) return;
    if (in_cooldown) {
        if (static_cast<float>(mTopSpeed) * 0.35f > ai->GetPlayerSpeed()) ChangeStateTo(kElude);
        else ChangeStateTo(kWin);
        return;
    }
    if (mAvgPlayerSpeed < slowSpeed && ai->GetPursuitState() == SoundAI::kSearching) {
        ChangeStateTo(kElude);
        return;
    }
    if (static_cast<float>(mTopSpeed) * 0.5f < mAvgPlayerSpeed) {
        ChangeStateTo(kWin);
        return;
    }
    if (mAvgPursuitDist < 32.0f) {
        ChangeStateTo(kLose);
        mIntensity = 0.35f;
    }
}
#pragma inline_depth()

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::MusicFlow::Update()
{
    if (g_pEAXSound->GetCurMusicVolume() == 0.0f ||
        g_pEAXSound->GetCurAudioSettings()->InteractiveMusicMode == 0 ||
        gPcMusicFlowSuppressed != 0) {
        if (mState != kTransition) Reset();
        return;
    }
    const int nativeState = mState;
    if (nativeState != kTransition) {
        SoundAI* ai = SoundAI::Get();
        mElapsed = (WorldTimer - mTimer).GetSeconds();
        mPcSwapElapsed = (WorldTimer - mPcSwapTimer).GetSeconds();
        mAvgNumCopsInForm = static_cast<float>(
            static_cast<float>(static_cast<unsigned int>(ai->GetCopsInFormation().size())) * 0.03f +
            static_cast<float>(mAvgNumCopsInForm) * 0.97f);
        mAvgNumCopsLOS = static_cast<float>(
            static_cast<float>(ai->NumCopsWithLOS()) * 0.03f +
            static_cast<float>(mAvgNumCopsLOS) * 0.97f);
        mAvgPlayerSpeed = static_cast<float>(
            (ai->GetPlayerSpeed()) * 0.05f +
            static_cast<float>(mAvgPlayerSpeed) * 0.95f);
        mAvgPursuitDist = static_cast<float>(
            static_cast<float>(ai->GetPursuitDistance() > 0.0f ?
                ai->GetPursuitDistance() : mAvgPursuitDist) * 0.03f +
            static_cast<float>(mAvgPursuitDist) * 0.97f);
    }
    switch (nativeState) {
    case 0: UpdateMusicStateZero(); break;
    case 1: Lose(); break;
    case 2: UpdateMusicStateTwo(); break;
    case 3: Elude(); break;
    case kWaiting: UpdateWaitingTimer(); break;
    case kTerminal: Terminal(); break;
    default: break;
    }
    if (mPcSwapRequested && mState != kWaiting &&
        mState != kTerminal && mState != kTransition) mPcSwapRequested = false;
    if (mState != kTransition) {
        const unsigned int nativeControl = static_cast<unsigned int>(
            static_cast<long long>(static_cast<float>(mIntensity) * 127.0f));
        const UCrc32 port("Control");
        MControlPathfinder(false, 0u, nativeControl, 0u).Send(port);
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::MusicFlow::MessageUserMusicEnabled(const MNotifyMusicFlow& message)
{
    mPcUserMusicEnabled = message.GetPart() > 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::MusicFlow::MessageInitFlow(const MNotifyMusicFlow& message)
{
    ChangeStateTo(kWaiting);
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    IVehicleAI* nativeAI;
    player->GetSimable()->PcQueryInterface(&nativeAI);
    if (nativeAI) mTopSpeed = static_cast<float>((nativeAI->GetTopSpeed()) * 2.23699f);
    else mTopSpeed = 160.0f;
    mTimer = WorldTimer;
    mblockevent = true;
    mPcInitialPart = message.GetPart();
}

// R25 complete PC reconstruction; see lane/evidence audit.
Speech::MusicFlow::MusicFlow() : SpeechFlow(), mblockevent(false), mPcInitialPart(0), mTimer(0), mBoostTimer(0), mPcSwapTimer(0), mElapsed(0.0f), mIntensity(0.0f), mAvgNumCopsInForm(0.0f), mAvgNumCopsLOS(0.0f), mAvgPlayerSpeed(0.0f), mAvgPursuitDist(0.0f), mCurrentPart(-1), mRestrained(true), mTopSpeed(0.0f), mPcUserMusicEnabled(false)
{
    mMsgNewPart = Hermes::Handler::PcCreateMember<MNotifyMusicFlow>(
        this, &MusicFlow::MessageNewPart, UCrc32("PartUpdate"), 0);
    mMsgInitFlow = Hermes::Handler::PcCreateMember<MNotifyMusicFlow>(
        this, &MusicFlow::MessageInitFlow, UCrc32("Init"), 0);
    mMsgTerminate = Hermes::Handler::PcCreateMember<MNotifyMusicFlow>(
        this, &MusicFlow::MessageTerminate, UCrc32("Terminate"), 0);
    mMsgDone = Hermes::Handler::PcCreateMember<MNotifyMusicFlow>(
        this, &MusicFlow::MessageDone, UCrc32("InteractiveDone"), 0);
    mPcUserMusicHandler = Hermes::Handler::PcCreateMember<MNotifyMusicFlow>(
        this, &MusicFlow::MessageUserMusicEnabled, UCrc32("X360UserTunes"), 0);
    mBusy = 0;
    mState = kTransition;
}
