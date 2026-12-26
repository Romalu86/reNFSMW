#include "../../Identifiers/Gameplay.hpp"
#include "../../Physics/Behavior.h"
#include "../AIAction.h"
#include "../AITarget.h"
#include "../../Debug/Debugable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../misc/Hermes.h"
class IArticulatedVehicle; class IEngine; class ICheater;
class MSetTrafficSpeed; class MJackKnife;
namespace Attrib { namespace Gen { class pursuitlevels; } }

class AIActionJackKnife : public AIAction {
  public:
    AIActionJackKnife(AIActionParams *params, float score);

    ~AIActionJackKnife() ;

    static AIAction *Construct(AIActionParams *params);

    bool CanBeAttempted(float dT);

    bool IsFinished() ;

    void BeginAction(float dT) ;

    void FinishAction(float dT) ;

    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    void MessageJackKnife(const MJackKnife &message);

    IVehicle *mIVehicle;
    IArticulatedVehicle *mArticulation;
    IInput *mIInput;
    ISuspension *mISuspension;
    Hermes::HHANDLER mMsgJackKnife;
    float mAccelTime;
    bool mForceJackKnife;
    bool SentAudioMsg;
};

AIActionJackKnife::~AIActionJackKnife()
{
    if(mMsgJackKnife)
        Hermes::Handler::Destroy(mMsgJackKnife);
}

bool AIActionJackKnife::IsFinished()
{
    return false;
}

void AIActionJackKnife::BeginAction(float dT )
{

}

void AIActionJackKnife::FinishAction(float dT )
{

}

AIAction* AIActionJackKnife::Construct(AIActionParams* params)
{
    return new AIActionJackKnife(params, 1.0f);
}

AIAction::Prototype _AIActionJackKnife(UCrc32("AIActionJackKnife"), AIActionJackKnife::Construct);

#include "../../Generated/Messages/MJackKnife.h"

void AIActionJackKnife::MessageJackKnife(const MJackKnife& message)
{
    if (mIVehicle && message.GetID() == mIVehicle->GetSimable()->GetWorldID())
        mForceJackKnife = true;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISuspension.h"
void AIActionJackKnife::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mISuspension);
    }
}

#include "../../interfaces/simables/IArticulatedVehicle.h"

AIActionJackKnife::AIActionJackKnife(AIActionParams* params,float score)
    : AIAction(params,score)
{
    params->mOwner->PcQueryInterface(&mIVehicle);
    params->mOwner->PcQueryInterface(&mIInput);
    params->mOwner->PcQueryInterface(&mArticulation);
    params->mOwner->PcQueryInterface(&mISuspension);
    const unsigned int worldID=mIVehicle->GetSimable()->GetWorldID();
    mMsgJackKnife=Hermes::Handler::PcCreateMember<MJackKnife>(
        this,&AIActionJackKnife::MessageJackKnife,UCrc32("AIAction"),worldID);
    mForceJackKnife=false;
    SentAudioMsg=false;
}

#include "../../world/WRoadNetwork.h"
#include "../../world/WCollisionMgr.h"
#include "../../world/WWorldMath.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../Generated/attribsys/classes/pursuitlevels.h"
#include "../AIAction.h"
#include "../../Main/Event.h"
#include <new>
#include "../../interfaces/simentities/IPlayer.h"
#include "../AIAvoidable.h"
#include "../../Misc/Table.hpp"
#include "../../../bware/inc/bMath.hpp"
extern "C" float rsqrt(float x);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source,UMath::Vector3& destination);
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
float PcDistanceUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second);
float PcMagnitudeUMathVector3(const UMath::Vector3& vector);
unsigned int stringhash32(const char* k);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3& vec,const UMath::Vector3* InUp);
namespace AISteer {
void Seperation(UMath::Vector3& separation,IBody* my_body,IBody* target_body,float absolute,float relative);
void VehicleSeperation(UMath::Vector3& separation,IVehicle* myvehicle,const AIAvoidable::Neighbors& avoidList,float absolute,float relative);
void Ram(UMath::Vector3& result,const UMath::Vector3& myPos,float mySpeed,const UMath::Vector3& targetPos,const UMath::Vector3& targetVelocity);
void Separation(UMath::Vector3& result,const UMath::Vector3& myHead,const UMath::Vector3& myTail,float myRadius,const UMath::Vector3& otherHead,const UMath::Vector3& otherTail,float otherRadius);
void SetupCapsule(const IBody* body,UMath::Vector3& head,UMath::Vector3& tail,float& radius);
}

#include "../../interfaces/simentities/IPlayer.h"
#include "../../world/WWorldMath.h"
#include "../../Generated/Events/EMomentStrm.h"
#include <cmath>

void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source,UMath::Vector3& destination);
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
float kActionJackKnifeSpeed=50.0f;

static float JackKnifeApproachAngle(const UMath::Vector3& position,const UMath::Vector3& forward,
                                    const UMath::Vector3& target)
{
    UMath::Vector3 direction={target.x-position.x,target.y-position.y,target.z-position.z};
    PcNormalizeUMathVector3Threshold(direction,direction);
    float cosine=static_cast<float>((static_cast<long double>(direction.y)*forward.y+
        static_cast<long double>(direction.z)*forward.z)+static_cast<long double>(direction.x)*forward.x);
    if (cosine>1.0f) cosine=1.0f;
    if (cosine<-1.0f) cosine=-1.0f;
    return static_cast<float>(std::acos(static_cast<long double>(cosine))*0.15915493667125702f);
}

static float JackKnifeClosingTime(const UMath::Vector3& position,const UMath::Vector3& velocity,
                                  const UMath::Vector3& target_position,const UMath::Vector3& target_velocity)
{
    UMath::Vector3 direction={target_position.x-position.x,target_position.y-position.y,target_position.z-position.z};
    const float distance=PcNormalizeUMathVector3InPlace(direction);
    if (distance==0.0f) return 0.0f;
    const long double closing_speed=((static_cast<long double>(velocity.x)-target_velocity.x)*direction.x+
        (static_cast<long double>(velocity.z)-target_velocity.z)*direction.z)+
        (static_cast<long double>(velocity.y)-target_velocity.y)*direction.y;
    if (!(closing_speed>0.0f)) return 0.0f;
    return static_cast<float>(distance/closing_speed);
}

static float JackKnifeCollisionTime(const UMath::Vector3& position,const UMath::Vector3& velocity,float radius,
                                    const UMath::Vector3& target_position,const UMath::Vector3& target_velocity,float target_radius)
{
    const UMath::Vector3 flat_position={position.x,0.0f,position.z};
    const UMath::Vector3 flat_velocity={velocity.x,0.0f,velocity.z};
    const UMath::Vector3 flat_target={target_position.x,0.0f,target_position.z};
    const UMath::Vector3 flat_target_velocity={target_velocity.x,0.0f,target_velocity.z};
    const float time=JackKnifeClosingTime(flat_position,flat_velocity,flat_target,flat_target_velocity);
    if (time==0.0f) return 0.0f;
    UMath::Vector4 segment[2]={{position.x,0.0f,position.z,1.0f},
        {static_cast<float>((static_cast<long double>(velocity.x)-target_velocity.x)*time+position.x),0.0f,
         static_cast<float>((static_cast<long double>(velocity.z)-target_velocity.z)*time+position.z),1.0f}};
    const UMath::Vector4 point={target_position.x,0.0f,target_position.z,1.0f};
    UMath::Vector4 nearest;
    WWorldMath::NearestPointLine2D(point,segment,nearest);
    const long double dx=static_cast<long double>(point.x)-nearest.x;
    const long double dz=static_cast<long double>(point.z)-nearest.z;
    const float square=static_cast<float>(dx*dx+dz*dz);
    if (static_cast<long double>(radius)+target_radius>=std::sqrt(static_cast<long double>(square))) return time;
    return 0.0f;
}

#pragma optimize("s", on)
bool AIActionJackKnife::CanBeAttempted(float dT )
{
    if (!mIInput || !mIVehicle || !mArticulation || !mArticulation->GetTrailer()) return false;
    if (mForceJackKnife) { mForceJackKnife=false;return true; }
    const float minimum_speed=kActionJackKnifeSpeed*0.4470300078392029f;
    if (mIVehicle->GetSpeed()<=minimum_speed) return false;
    const IRigidBody* rigidBody=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
    const IRigidBody* mine=mIVehicle->GetSimable()->GetRigidBody();
    const UMath::Vector3 player_position=rigidBody->GetPosition();
    const UMath::Vector3 position=mine->GetPosition();
    UMath::Vector3 forward;
    mine->GetForwardVector(forward);
    const UMath::Vector3 player_velocity=rigidBody->GetLinearVelocity();
    const UMath::Vector3 velocity=mine->GetLinearVelocity();
    const float collision_time=JackKnifeCollisionTime(position,velocity,mine->GetRadius(),
        player_position,player_velocity,rigidBody->GetRadius());
    if (!(collision_time<=4.25f) || collision_time==0.0f) return false;
    if (JackKnifeApproachAngle(position,forward,player_position)>0.0694444477558136f) return false;
    mAccelTime=0.5f;
    return true;
}
#pragma optimize("", on)

void AIActionJackKnife::Update(float dT)
{
    mIInput->SetControlGas(1.0f);
    mIInput->SetControlBrake(0.0f);
    const float acceleration_time=mAccelTime-dT;
    mAccelTime=acceleration_time>0.0f?acceleration_time:0.0f;
    if (mAccelTime>0.0f) { mIInput->SetControlSteering(0.0f);return; }
    if (!SentAudioMsg) {
        SentAudioMsg=true;
        const UMath::Vector3 position=mIVehicle->GetPosition();
        const UMath::Vector4 event_position={position.x,position.y,position.z,1.0f};
        new EMomentStrm(event_position,UMath::Vector4::kZero,UMath::Vector4::kZero,0,0,GAMEPLAY_MOMENT_TRUCK_JACKKNIFE);
    }
    mIInput->SetControlHandBrake(1.0f);
    mIInput->SetControlSteering(-1.0f);
    if (mArticulation) {
        IVehicle* trailer=mArticulation->GetTrailer();
        if (mArticulation->IsHitched() && trailer) {
            const float release_speed=kActionJackKnifeSpeed*0.08940600603818893f;
            if (mIVehicle->GetSpeed()<=release_speed) mArticulation->SetHitch(false);
        }
    }
}
