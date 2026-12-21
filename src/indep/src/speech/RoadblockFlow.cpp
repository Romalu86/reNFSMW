#include "../../bware/inc/bMath.hpp"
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
#include "../interfaces/simables/IRenderable.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../generated/messages/MMiscSound.h"


void Speech::RoadblockFlow::NailedSomethingInRB(unsigned int what)
{
    if (!(this->mFlags & OUTCOMETIMERSET) && !(this->mFlags & (AVERTED | ENGAGED))) {
        this->mT_engaged = WorldTimer;
        this->mFlags |= OUTCOMETIMERSET;
    }

    this->mFlags |= ENGAGED | what;
}


void Speech::RoadblockFlow::Reset()
{
    this->Terminal();
    this->SpeechFlow::Reset();
}


bool Speech::RoadblockFlow::IsTransitionable()
{
    return true;
}


void Speech::RoadblockFlow::Terminal()
{
    this->mBusy = 0;
    this->mFlags = 0;
    this->mLoDist2RB = 32767.0f;
    this->mSpikeOffset = 0;
    this->mPertinentRB = 0;
}


void Speech::RoadblockFlow::Update()
{
    SyncRoadblock();
    Service();
}


Speech::RoadblockFlow::~RoadblockFlow()
{
    if (this->mMsgReqHeliJoinRB != 0) {
        Hermes::Handler::Destroy(this->mMsgReqHeliJoinRB);
    }
    if (this->mMsgRoadBlockDodged != 0) {
        Hermes::Handler::Destroy(this->mMsgRoadBlockDodged);
    }
    if (this->mMsgPosition != 0) {
        Hermes::Handler::Destroy(this->mMsgPosition);
    }
}


void Speech::RoadblockFlow::MessageRoadBlockDodged(const MReqRoadBlock &message )
{
    if (!(this->mFlags & OUTCOMETIMERSET) && !(this->mFlags & (AVERTED | ENGAGED))) {
        this->mT_averted = WorldTimer;
        this->mFlags |= OUTCOMETIMERSET;
    }
    this->mFlags |= AVERTED;
}


void Speech::RoadblockFlow::MessagePositionUpdate(const MReqRoadBlock &message)
{
    this->mFlags |= POSITIONED;
    this->mFlags |= REQ_SERVICE;
    this->mSpikeOffset = message.GetData();
}


void Speech::RoadblockFlow::MessageReqHeliJoinRB(const MReqRoadBlock &message )
{
    this->mFlags |= HELIJOINED;
    SoundAI *ai = SoundAI::Get();
    if (ai->GetHeli() != 0 && ai->GetPursuitState() == SoundAI::kActive) {
        ai->GetHeli()->JoinRB();
    }
}


void Speech::RoadblockFlow::Service()
{
    SoundAI* ai = SoundAI::Get();
    if (ai->GetFocus() != SoundAI::kStrategyFlow && ai->GetFocus() != SoundAI::kLost) {
        ChangeStateTo(kTerminal);
        return;
    }
    if (!(mFlags & REQUESTED)
        && (Manager::GetHistory().GetCount(kSPCH1_EventID_InitStrategy) > 0
            || Manager::GetHistory().GetCount(kSPCH1_EventID_SelfStrategy) > 0))
        Request();
    if ((mFlags & REQ_SERVICE) && !(mFlags & (AVERTED | ENGAGED))) {
        if (mFlags & LOS) Approach();
        else if (mFlags & SETUP) Setup();
    }
    if (mFlags & OUTCOMETIMERSET) Effect();
}


void Speech::RoadblockFlow::Request()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    if (!ai->RoadblocksEnabled() && !(mFlags & (REQUESTED | RB_ENABLED))) {
        if (Speech::Manager::GetHistory().GetCount(kSPCH1_EventID_CallForRB) == 0 &&
            !Speech::Manager::IsQueued(kSPCH1_EventID_CallForRB, 4) &&
            !Speech::Manager::IsCopSpeechPlaying(kSPCH1_EventID_CallForRB) && ai->GetLeader()) {
            ai->GetLeader()->CallForRB();
            ai->GetDispatch()->RBReply(ai->GetLeader(), 0, 0);
            ai->GetLeader()->NegRBReply();
        }
    } else {
        if (((ai->RoadblocksEnabled() && !(mFlags & RB_ENABLED)) ||
             (ai->SpikesEnabled() && !(mFlags & (SPIKES_ENABLED | CALLED_4_SPIKES)) && (mFlags & RB_ENABLED))) &&
            ai->GetLeader()) {
            if (Speech::Manager::GetHistory().GetCount(kSPCH1_EventID_CallForRB) == 0)
                ai->GetLeader()->CallForRB();
            else
                ai->GetLeader()->RBReminder();
            ai->GetDispatch()->RBReply(ai->GetLeader(), 1, 0);
            mFlags |= RB_ENABLED;
            if (ai->SpikesEnabled()) mFlags |= SPIKES_ENABLED;
        }
        if (ai->RoadblocksEnabled() && (mFlags & RB_ENABLED) && ai->HeliRoadblocksEnabled() &&
            !(mFlags & HELIRB_ENABLED) && (mFlags & (CALLED_4_SPIKES | CALLED_4_NORMAL)) &&
            (mFlags & REQUESTED) && ai->GetLeader()) {
            ai->GetLeader()->CallForBackup(8);
            ai->GetDispatch()->RBReply(ai->GetLeader(), 0, 4);
            mFlags |= HELIRB_ENABLED;
        }
    }
}


void Speech::RoadblockFlow::Approach()
{
    EAXCop* cop = SoundAI::Get()->GetRandomCop(2);
    if (cop) {
        cop->RBApproach();
        mFlags &= ~REQ_SERVICE;
    }
}


#pragma optimize("y", off)
void Speech::RoadblockFlow::Setup()
{
    SoundAI* ai = SoundAI::Get();
    if (!(mFlags & SETUP)) {
        EAXCop* primary = ai->GetRandomCop(1);
        EAXCop* secondary = ai->GetRandomCop(2);
        if (mNumBlocks > 1 && secondary) {
            if (bRandom(1.0f) > 0.5f) secondary->CallForSubRB();
            else ai->GetDispatch()->SubRBReply();
        } else {
            ai->GetDispatch()->RBUpdate(primary, 0);
            if (!primary->IsHeli()) primary->NegRBReply();
        }
        mFlags &= ~REQ_SERVICE;
    } else if (mFlags & POSITIONED) {
        if (!ai->GetRoadblock() || ai->GetRoadblock()->GetNumSpikeStrips() <= 1) {
            MiscSpeech::RBPosition(mSpikeOffset);
        } else {
            EAXCop* cop = ai->GetCopInRB();
            if (!cop) cop = ai->GetRandomCop(2);
            if (cop) cop->RBApproach();
            else MiscSpeech::RBWarning();
        }
        mFlags &= ~REQ_SERVICE;
    } else {
        bool interrupt = Speech::Manager::IsCopSpeechPlaying(kSPCH1_EventID_DispRBReply) ||
                         Speech::Manager::IsCopSpeechPlaying(kSPCH1_EventID_DispRBUpdate);
        if (bRandom(1.0f) > 0.5f && !interrupt) {
            EAXCop* primary = ai->GetRandomActiveCop(1, false);
            if (!primary) return;
            ai->GetDispatch()->RBUpdate(primary, 1);
            primary->PursuitApproaching();
        } else {
            MiscSpeech::RBWarning();
        }
        mFlags &= ~REQ_SERVICE;
    }
}
#pragma optimize("", on)


#pragma optimize("y", off)
void Speech::RoadblockFlow::Effect()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai || !(mFlags & OUTCOMETIMERSET)) return;
    unsigned int now = static_cast<unsigned int>(WorldTimer.GetPackedTime());
    float t_engaged = static_cast<int>(now - static_cast<unsigned int>(mT_engaged.GetPackedTime())) * static_cast<float>(0.00025f);
    float t_averted = static_cast<int>(now - static_cast<unsigned int>(mT_averted.GetPackedTime())) * static_cast<float>(0.00025f);
    if ((mFlags & (AVERTED | ENGAGED)) == (AVERTED | ENGAGED) &&
        t_averted >= ai->GetTune().RBOutcomeTimer() && t_engaged >= ai->GetTune().RBOutcomeTimer())
        mFlags &= ~OUTCOMETIMERSET;
    if ((mFlags & (AVERTED | ENGAGED)) == AVERTED && t_averted >= ai->GetTune().RBOutcomeTimer())
        mFlags &= ~OUTCOMETIMERSET;
    if ((mFlags & (AVERTED | ENGAGED)) == ENGAGED && t_engaged >= ai->GetTune().RBOutcomeTimer() && (mFlags & LOS)) {
        EAXCop* cop = ai->GetRandomActiveCop(0, true);
        if (cop) cop->Arrest();
    }
    if (mFlags & OUTCOMETIMERSET) return;
    IRoadBlock* block = ai->GetRoadblock();
    if (block) {
        EAXCop* secondary = ai->GetRandomCop(2);
        EAXCop* randcop = ai->GetRandomCop(0);
        if (block->GetNumCopsDamaged() > 0 || block->GetNumCopsDestroyed() > 0 || (mFlags & ENGAGED)) {
            if (secondary && bRandom(1.0f) > 0.5f) secondary->RBEngage((mFlags & NAILED_SPIKES) != 0);
            else MiscSpeech::RBEngaged((mFlags & NAILED_SPIKES) != 0);
        } else {
            bool disp_response = false;
            if (block->GetNumSpikeStrips() > 0) {
                MiscSpeech::RBAverted();
            } else if (bRandom(1.0f) > 0.5f) {
                disp_response = true;
                ai->GetDispatch()->SubRBReply();
            } else if (secondary && bRandom(1.0f) > 0.5f) {
                secondary->RBAverted();
            } else {
                MiscSpeech::RBAverted();
            }
            if (!disp_response && randcop && randcop->IsPrimary()) randcop->CallForSubRB();
            else ai->GetDispatch()->SubRBReply();
        }
        mFlags &= ~REQ_SERVICE;
    }
    if ((mFlags & (AVERTED | ENGAGED)) && !(mFlags & REQ_SERVICE)) {
        mFlags |= RESET_PENDING;
        mT_reset = WorldTimer;
    }
}
#pragma optimize("", on)

// R25 complete PC reconstruction; see lane/evidence audit.
Speech::RoadblockFlow::RoadblockFlow()
    : mLoDist2RB(32767.0f), mFlags(0), mSpikeOffset(0), mPertinentRB(0), mNumBlocks(0),
      mMsgReqHeliJoinRB(Hermes::Handler::PcCreateMember<MReqRoadBlock>(this, &RoadblockFlow::MessageReqHeliJoinRB, UCrc32("ReqHeliJoin"), 0)),
      mMsgRoadBlockDodged(Hermes::Handler::PcCreateMember<MReqRoadBlock>(this, &RoadblockFlow::MessageRoadBlockDodged, UCrc32("Dodged"), 0)),
      mMsgPosition(Hermes::Handler::PcCreateMember<MReqRoadBlock>(this, &RoadblockFlow::MessagePositionUpdate, UCrc32("Position"), 0))
{
    mState = 0;
    // Native has three registrations only; no write to the PS2-only completion-handler declaration.
}

// R25 complete PC reconstruction; see lane/evidence audit.
void Speech::RoadblockFlow::SyncRoadblock()
{
    SoundAI* ai = SoundAI::Get();
    if (!ai) return;
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    IRoadBlock* rb = ai->GetRoadblock();
    if ((mFlags & RESET_PENDING) && mPertinentRB != rb) {
        const unsigned int nativeNow = static_cast<unsigned int>(WorldTimer.GetPackedTime());
        const long double nativeElapsed = static_cast<int>(nativeNow -
            static_cast<unsigned int>(mT_reset.GetPackedTime())) * static_cast<long double>(0.00025f);
        if (nativeElapsed >= ai->GetTune().RBPostOutcomeResetTime()) {
            mPertinentRB = rb;
            mFlags &= ~RESET_PENDING;
            if (mFlags & SETUP) mFlags |= REQ_SERVICE;
            mFlags &= 0xFFFFFE00u;
            mNumBlocks = static_cast<int>(static_cast<unsigned int>(mNumBlocks) + 1u);
        }
    }
    if (rb && player && !(mFlags & RESET_PENDING)) {
        (void)rb->GetPursuit();
        const UMath::Vector3 pPos = player->GetPosition();
        mLoDist2RB = PcDistanceUMathVector3(ai->GetRoadblock()->GetRoadBlockCentre(), pPos);
        if (!(mFlags & SETUP)) {
            mFlags |= SETUP | REQ_SERVICE;
            mT_setup = WorldTimer;
        }
        const IRoadBlock::Vehicles& rb_cars = rb->GetVehicles();
        if (!rb_cars.empty()) {
            for (IRoadBlock::Vehicles::const_iterator i = rb_cars.begin(); i != rb_cars.end(); ++i) {
                IVehicle* car = *i;
                IPursuitAI* nativePursuit = car->PcQueryInterface<IPursuitAI>();
                if (!nativePursuit) continue;
                IRenderable* nativeRenderable = car->PcQueryInterface<IRenderable>();
                if (nativePursuit->GetTimeSinceTargetSeen() <= 0.0f ||
                    (nativeRenderable && nativeRenderable->InView())) {
                    if (!(mFlags & LOS)) {
                        mFlags |= LOS | REQ_SERVICE;
                        const UCrc32 nativePort("RBLOS");
                        MMiscSound(1).Send(nativePort);
                        goto UpdateRequestFlags;
                    }
                    break;
                }
            }
        }
        mFlags &= ~LOS;
    }
UpdateRequestFlags:
    const unsigned int nativeFlags = mFlags;
    if ((!(nativeFlags & RB_ENABLED) && ai->RoadblocksEnabled()) ||
        (!(nativeFlags & HELIRB_ENABLED) && ai->HeliRoadblocksEnabled()) ||
        (!(nativeFlags & SPIKES_ENABLED) && ai->SpikesEnabled()) ||
        ((nativeFlags & RB_ENABLED) && !ai->RoadblocksEnabled()) ||
        ((nativeFlags & HELIRB_ENABLED) && !ai->HeliRoadblocksEnabled()) ||
        ((nativeFlags & SPIKES_ENABLED) && !ai->SpikesEnabled()))
        Request();
}
