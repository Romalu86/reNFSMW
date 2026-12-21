#include "../AIVehiclePursuit.h"
#include "../../Physics/PhysicsObject.h"
#include "../AITarget.h"
#include "../../interfaces/simables/IVehicle.h"


void AIVehiclePursuit::EndPursuit()
{
    SetInPursuit(false);
    GetVehicle()->GlareOff(static_cast<VehicleFX::ID>(0x7000));
}


void AIVehiclePursuit::SetSupportGoal(UCrc32 sg)
{
    mSupportGoal = sg;
}


AITarget* AIVehiclePursuit::GetPursuitTarget()
{
    if (GetTarget()->IsValid())
        return GetTarget();
    return 0;
}


AITarget* AIVehiclePursuit::PursuitRequest()
{
    if (!GetInPursuit() && GetTarget()->IsValid())
        return GetTarget();
    return 0;
}


void AIVehiclePursuit::StartPatrol()
{
    SetInPursuit(false);
    GetTarget()->Clear();
    SetGoal(UCrc32("AIGoalPatrol"));
}


void AIVehiclePursuit::DoInPositionGoal()
{
    SetGoal(mInPositionGoal);
}


void AIVehiclePursuit::ResetInternals()
{
    AIVehicle::ResetInternals();
    mInPursuit = false;
    mBreaker = false;
    mChicken = false;
    mDamagedByPerp = false;
    mInFormation = false;
    mInPosition = false;
    mPursuitOffset = UMath::Vector3::kZero;
    mWithinEngagementRadius = false;
    mTimeSinceTargetSeen = 99.0f;
    mVisibiltyTestTimer = 0.25f;
    mT_siren[0] = mT_siren[1] = mT_siren[2] = WorldTimer;
    mSirenState = static_cast<Sound::SirenState>(-1);
    mSirenInit = false;
}

void AIVehiclePursuit::Update(float dT)
{
    AIVehicle::Update(dT);
    UpdateSiren(dT);
    if (!mInPursuit || !GetTarget()->IsValid()) {
        mTimeSinceTargetSeen = 0.25f;
        mVisibiltyTestTimer = 0.25f;
        return;
    }
    const float visibilityTime = static_cast<float>(dT) + mVisibiltyTestTimer;
    mVisibiltyTestTimer = static_cast<float>(visibilityTime);
    mTimeSinceTargetSeen = static_cast<float>(static_cast<float>(dT) + mTimeSinceTargetSeen);
    if (visibilityTime >= 0.25f) {
        mVisibiltyTestTimer = static_cast<float>(visibilityTime - 0.25f);
        if (CanSeeTarget(GetTarget())) mTimeSinceTargetSeen = -0.25f;
    }
}

AIVehiclePursuit::~AIVehiclePursuit() {}

float AIVehiclePursuit::mStagger=0.0f;

AIVehiclePursuit::AIVehiclePursuit(const BehaviorParams& bp)
    : AIVehiclePid(bp,0.125f,mStagger,Sim::TASK_FRAME_FIXED),IPursuitAI(bp.fowner),
      mInPursuit(false),mBreaker(false),mChicken(false),mDamagedByPerp(false),
      mSirenState(static_cast<Sound::SirenState>(-1)),mSirenInit(false),
      mInFormation(false),mInPosition(false),mWithinEngagementRadius(false),
      mPursuitOffset(UMath::Vector3::kZero)
{
    const float nextStagger=static_cast<float>(mStagger)+0.125f;
    mStagger=static_cast<float>(nextStagger);
    if(nextStagger>=1.0f) mStagger=0.0f;
    mVisibiltyTestTimer=0.0f;
    mTimeSinceTargetSeen=99.0f;
    mSupportGoal=UCrc32(static_cast<const char*>(0));
    mT_siren[0]=mT_siren[1]=mT_siren[2]=WorldTimer;
}

bool AIVehiclePursuit::StartSupportGoal()
{
    const UCrc32 empty(static_cast<const char*>(0));
    if(mSupportGoal.GetValue()!=empty.GetValue())
    {
        SetGoal(mSupportGoal);
        return true;
    }
    return false;
}

namespace VehicleClass { extern const UCrc32 CHOPPER; }

#pragma optimize("y", off)
void AIVehiclePursuit::StartFlee()
{
    GetVehicle()->GlareOff(static_cast<VehicleFX::ID>(0x7000));
    UCrc32 goal("AIGoalFleePursuit");
    IVehicle* vehicle;
    GetSimable()->PcQueryInterface(&vehicle);
    if(vehicle && vehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue())
        goal=UCrc32("AIGoalHeliExit");
    if(GetGoalName().GetValue()!=goal.GetValue()) {
        ClearGoal();
        SetGoal(goal);
    }
}
#pragma optimize("", on)

void AIVehiclePursuit::StartRoadBlock()
{
    GetVehicle()->GlareOn(static_cast<VehicleFX::ID>(0x7000));
    SetInPursuit(true);
    GetTarget()->Clear();
    if(GetVehicle()->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue())
        SetGoal(UCrc32("AIGoalHeliRoadBlock"));
    else
        SetGoal(UCrc32("AIGoalStaticRoadBlock"));
}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../VehicleBehaviorBindings.hpp"
// Integer-only view of the existing SoundAI singleton; no additional storage.
SoundAI* __cdecl ReadCurrentSoundAI() { return SoundAI::Get(); }

#include "../../Interfaces/simables/ICollisionBody.h"

void AIVehiclePursuit::StartPursuit(AITarget* target,ISimable* itargetSimable)
{
    GetVehicle()->GlareOn(static_cast<VehicleFX::ID>(0x7000));
    if (target)
    {
        AITarget* destination=GetTarget();
        if (target!=destination && target->IsValid())
        {
            if (target->GetSimable()) destination->Aquire(target->GetSimable());
            else destination->Aquire(target->GetPosition());
        }
    }
    else if (itargetSimable) GetTarget()->Aquire(itargetSimable);
    if (mTarget->IsValid())
    {
        const UMath::Vector3& position=GetPosition();
        mDrivableToTargetPos=!WorldCollision(position,mTarget->GetPosition());
    }
    SetInPursuit(true);
    SetGoal(UCrc32(GetVehicle()->GetVehicleClass()==VehicleClass::CHOPPER?"AIGoalHeliPursuit":"AIGoalPursuit"));
}

// PC 00416B90, slot +0x50 in the Sim::IServiceable table.
void AIVehiclePursuit::UpdateSiren(float dT)
{
    IPursuit* ipursuit=GetPursuit();
    SoundAI* soundai=SoundAI::Get();
    IVehicle* cop_car=GetVehicle();
    bool is_dday=false;
    bool inRoadBlock=false;
    bool doAI=true;
    if (GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters()) {
        parameters->GetIsPursuitRace();
        is_dday=GRaceStatus::Get().GetRaceParameters()->GetIsDDayRace();
    }
    const IRoadBlock::List& blocks = IRoadBlock::GetList();
    for (IRoadBlock* const* item = blocks.begin(); item != blocks.end(); ++item) {
        IRoadBlock* roadBlock = *item;
        if (roadBlock && GetVehicle() == roadBlock->IsComprisedOf(GetSimable()->GetOwnerHandle())) {
            inRoadBlock=true;
            break;
        }
    }

    if (!soundai || !ipursuit || !mInPursuit || !soundai->GetPursuitSpecs().mCollection) {
        mSirenState=Sound::SIREN_OFF;
    } else {
        const Attrib::Gen::pursuitlevels& parameters=soundai->GetPursuitSpecs();
        if (ipursuit->IsPlayerPursuit() && !is_dday && soundai->NumPursuits()<=1) {
            if (soundai->GetFocus()==SoundAI::kPursuitFlow && soundai->GetPursuitDuration()<5.0f) {
                const float dt=(WorldTimer-mT_siren[0]).GetSeconds();
                doAI=false;
                static float variation=bRandom(parameters.SirenInitVariation())+parameters.SirenInitMinPeriod();
                if (dt>variation && mSirenState==Sound::SIREN_OFF) {
                    mT_siren[1]=WorldTimer;
                    mSirenState=Sound::SIREN_YELP;
                }
                if (mSirenState==Sound::SIREN_YELP &&
                    (WorldTimer-mT_siren[1]).GetSeconds()>0.5f) {
                    mSirenState=Sound::SIREN_OFF;
                    variation=bRandom(parameters.SirenInitVariation())+parameters.SirenInitMinPeriod();
                    mT_siren[0]=WorldTimer;
                }
            } else if (soundai->GetFocus()==SoundAI::kLost) {
                mSirenState=Sound::SIREN_OFF;
                doAI=false;
                mT_siren[0]=WorldTimer;
            }
        }

        if (!cop_car->IsGlareOn(static_cast<VehicleFX::ID>(0x7000)))
        {
            // PC 00416E41 stores DIE before the shared assignment at 00416E4B.
            const Sound::SirenState state = cop_car->IsDestroyed()
                ? (mSirenState = Sound::SIREN_DIE) : Sound::SIREN_OFF;
            mSirenState=state;
        }

        if (doAI) {
            Timer now(static_cast<int>(static_cast<const volatile Timer&>(WorldTimer).GetPackedTime()));
            const float t_start=(now-mT_siren[0]).GetSeconds();
            // PC 00416E7D calls SoundAI::IsHighIntensity at 00701510.
#pragma inline_depth(0)
            const bool high_heat=soundai->IsHighIntensity();
#pragma inline_depth()
            const bool siren_initializing=t_start<6.0f;
            if (!siren_initializing && mSirenInit) {
                const int transitionTick=static_cast<int>(static_cast<const volatile Timer&>(WorldTimer).GetPackedTime());
                mT_siren[1]=Timer(transitionTick);
                mSirenState=high_heat?Sound::SIREN_YELP:Sound::SIREN_WAIL;
            }
            mSirenInit=siren_initializing;
            if (siren_initializing) {
                if (!high_heat) mSirenState=Sound::SIREN_YELP;
                else mSirenState=t_start<3.0f?Sound::SIREN_SCREAM:Sound::SIREN_YELP;
            } else if ((ipursuit->IsCollapseActive() || ipursuit->IsFinisherActive() ||
                        Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(160)) ||
                        Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(214)) ||
                        Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(222)) ||
                        Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(64))) && mInFormation) {
                if (high_heat) {
                    Timer currentTime(static_cast<int>(static_cast<const volatile Timer&>(WorldTimer).GetPackedTime()));
                    const float t_screaming=(currentTime-mT_siren[2]).GetSeconds();
                    if (mSirenState!=Sound::SIREN_SCREAM && t_screaming>parameters.SirenScreamPeriod()) {
                        mSirenState=Sound::SIREN_SCREAM;
                        mT_siren[2]=WorldTimer;
                    } else if (t_screaming>parameters.SirenMaxScreamTime()) {
                        mSirenState=Sound::SIREN_YELP;
                        mT_siren[2]=WorldTimer;
                    }
                } else {
                    mSirenState=Sound::SIREN_YELP;
                }
                mT_siren[1]=WorldTimer;
            } else {
                const float t_constant=(WorldTimer-mT_siren[1]).GetSeconds();
                if (t_constant>parameters.SirenWailPeriod()+parameters.SirenMaxYelpTime()) {
                    mSirenState=Sound::SIREN_WAIL;
                    mT_siren[1]=WorldTimer;
                } else if (t_constant>parameters.SirenWailPeriod()) {
                    mSirenState=Sound::SIREN_YELP;
                }
            }
        }
    }
    if (inRoadBlock) mSirenState=Sound::SIREN_WAIL;
}
