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

class speed_delay_traits {
public:
    typedef float time_type;
    typedef float value_type;
    typedef float value_arg;
    float maximum_delay() const;
    float lerp(float a, float b, float l) const;
    static const std::size_t sample_count = 16;
};
template <class T> class time_delay_filter {
public:
    typedef T traits_type;
    typedef typename T::time_type time_type;
    
    void reset(float init);
    void add_sample(float sample, time_type dt);
    float get_sample(time_type delay) const;
private:
    const float& at(unsigned int off) const;
    float resolution() const;
    static const std::size_t sample_count = T::sample_count;
    traits_type traits;
    float samples[sample_count];
    float lastsample;
    float offset;
    std::size_t cursor;
};

// Original named fields and method declarations. Legacy base ABI remains open.
class AIActionPursuitOffRoad : public AIAction, public Debugable {
  public:
    typedef time_delay_filter<speed_delay_traits> speed_delay_filter;

    AIActionPursuitOffRoad(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    
    bool CanBeAttempted(float dT);
    bool IsFinished();
    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

    virtual void OnDebugDraw();

  private:
    void UpdateAvoidWalls(UMath::Vector3 &avoid);
    void UpdateSeek(UMath::Vector3 &seek);
    void UpdateSeparation(UMath::Vector3 &separation);
    void UpdateRoadAffinity(UMath::Vector3 &affinity);
    bool ShouldDoIt();

  private:
    IVehicleAI *mIVehicleAI;        
    IRigidBody *mIRigidBody;        
    IVehicle *mIVehicle;            
    IPursuitAI *mIPursuitAI;        
    ITransmission *mITransmission;  
    IInput *mIInput;                
    speed_delay_filter mSpeedDelay; 
    performance_limiter mLimiter;   
    bool mBrakeLeft;                
    float mNOSCountDown;            
    bool mUserNOSLastTime;          
};


void AIActionPursuitOffRoad::FinishAction(float dT )
{

}


void AIActionPursuitOffRoad::OnDebugDraw()
{

}


AIAction* AIActionPursuitOffRoad::Construct(AIActionParams* params)
{
    return new AIActionPursuitOffRoad(params, 0.01f);
}

AIAction::Prototype _AIActionPursuitOffRoad(UCrc32("AIActionPursuitOffRoad"), AIActionPursuitOffRoad::Construct);


bool AIActionPursuitOffRoad::CanBeAttempted(float dT )
{
    if (!mIVehicleAI || !mIPursuitAI || !mITransmission || !mIRigidBody)
        return false;
    if (mIPursuitAI->GetChicken())
        return false;
    if (ShouldDoIt()) return true;
    return false;
}


bool AIActionPursuitOffRoad::IsFinished()
{
    if (!mIVehicleAI->GetTarget()->IsValid())
        return true;
    return (!ShouldDoIt()) ? true : false;
}

#include "../../world/WRoadNetwork.h"
#include "../../interfaces/simables/ISimable.h"

template<class T> void time_delay_filter<T>::reset(float init)
{
    cursor=0;
    lastsample=init;
    offset=0.0f;
    for(std::size_t i=0;i<sample_count;++i) samples[i]=init;
}

// Complete PC body with the original reset and limiter boundaries retained.
void AIActionPursuitOffRoad::BeginAction(float dT )
{
    if(mIVehicleAI->GetLastSpawnTime()<=0.0f)
        mIVehicle->SetSpeed(26.821800231933594f);
    WRoadNav* road_nav=mIVehicleAI->GetDriveToNav();
    road_nav->SetNavType(WRoadNav::kTypeDirection);
    road_nav->SetLaneType(WRoadNav::kLaneCop);
    road_nav->SetCookieTrail(true);
    road_nav->ResetCookieTrail();
    mIVehicleAI->ResetDriveToNav(SELECT_CURRENT_LANE);
    ISimable* target=mIVehicleAI->GetTarget()->GetSimable();
    float speed=target?target->GetRigidBody()->GetSpeedXZ():0.0f;
    mSpeedDelay.reset(speed);
    mLimiter.init(mIVehicle->GetSpeed());
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Itransmission.h"
void AIActionPursuitOffRoad::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mIRigidBody);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<ITransmission>(&mITransmission);
    }
}

AIActionPursuitOffRoad::AIActionPursuitOffRoad(AIActionParams* params,float score)
    : AIAction(params,score)
{
    // Original constructor-local brakeLeft, PS2 record0073ED58; PC90D97C.
    static int brakeLeft;
    mIVehicleAI=params->mOwner->PcQueryInterface<IVehicleAI>();
    mIPursuitAI=params->mOwner->PcQueryInterface<IPursuitAI>();
    mIVehicle=params->mOwner->PcQueryInterface<IVehicle>();
    mITransmission=params->mOwner->PcQueryInterface<ITransmission>();
    mIInput=params->mOwner->PcQueryInterface<IInput>();
    mIRigidBody=params->mOwner->GetRigidBody();
    brakeLeft=static_cast<int>(static_cast<unsigned int>(brakeLeft)+1u);
    mBrakeLeft=(brakeLeft&1)!=0;
    mUserNOSLastTime=false;
    mNOSCountDown=-1.0f;
}

// Complete driving, pursuit and steering chain; all external operands own relocatable symbols.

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
extern "C" float rsqrt(float);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
unsigned int stringhash32(const char*);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3&,const UMath::Vector3*);
namespace AISteer {
void Seperation(UMath::Vector3&,IBody*,IBody*,float,float);
void VehicleSeperation(UMath::Vector3&,IVehicle*,const AIAvoidable::Neighbors&,float,float);
void Ram(UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&);
void Separation(UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&,float);
void SetupCapsule(const IBody*,UMath::Vector3&,UMath::Vector3&,float&);
}
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(AIActionPursuitOffRoad)==192,"Native complete action extent");
#endif

bool AIActionPursuitOffRoad::ShouldDoIt()
{
    AITarget* target=mIVehicleAI->GetTarget();
    const UMath::Vector3 target_position=target->GetPosition();
    const float distance=PcDistanceUMathVector3(mIRigidBody->GetPosition(),target_position);
    float engagement_distance=60.0f;
    if (target->GetSimable()) {
        IVehicleAI* target_ai;
        target->GetSimable()->PcQueryInterface(&target_ai);
        if (target_ai) engagement_distance=PcDistanceUMathVector3(target_position,target_ai->GetCurrentRoad()->GetPosition())+60.0f;
    }
    if (distance>engagement_distance) return false;
    const UMath::Vector3 target_velocity=target->GetSimable()?
        target->GetSimable()->GetRigidBody()->GetLinearVelocity():UMath::Vector3::kZero;
    const float relative_speed=PcDistanceUMathVector3(target_velocity,mIRigidBody->GetLinearVelocity());
    if (relative_speed>38.88888931274414f) return false;
    if (!mIVehicleAI->GetDrivableToTargetPos()) return false;
    if (!(mIVehicleAI->GetDrivableToDriveToNav())) return false;
    return true;
}


#include <cmath>

template<> void time_delay_filter<speed_delay_traits>::add_sample(float sample,float dt)
{
    const float steps=(dt+offset)*8.0f;
    const unsigned int count=static_cast<unsigned int>(std::floor(steps));
    for (unsigned int i=0;i<count;++i) {
        cursor=(cursor+1)&15u;
        const long double fraction=(static_cast<long double>(i+1)*0.125f-offset)/dt;
        samples[cursor]=static_cast<float>(lastsample+(static_cast<long double>(sample)-lastsample)*fraction);
    }
    lastsample=sample;
    offset=static_cast<float>(dt-static_cast<long double>(count)*0.125f+offset);
}

template<> float time_delay_filter<speed_delay_traits>::get_sample(float delay) const
{
    if (delay<=offset) {
        if (offset<0.0001f) return lastsample;
        const float previous=samples[cursor&15u];
        return static_cast<float>(previous+(static_cast<long double>(lastsample)-previous)*(offset-delay)/offset);
    }
    const float steps=(delay-offset)*8.0f;
    const unsigned int count=static_cast<unsigned int>(std::floor(steps))+1;
    if (count>=16) return samples[(cursor+1)&15u];
    const float previous=samples[(cursor-count)&15u];
    const float next=samples[(cursor-count+1)&15u];
    return static_cast<float>(previous+(static_cast<long double>(next)-previous)*
        (static_cast<long double>(count)*0.125f-delay+offset)*8.0f);
}

#include "AIActionDriveMath.h"
#include "../../Generated/AttribSys/classes/aivehicle.h"
#include "../../Sim/SimTypes.h"

void AIActionPursuitOffRoad::UpdateRoadAffinity(Vector3& affinity)
{
    const NavCookie& cookie=mIVehicleAI->GetDriveToNav()->GetCurrentCookie();
    const Vector3& position=mIRigidBody->GetPosition();
    const Vector3& velocity=mIRigidBody->GetLinearVelocity();
    const Vector3 right={cookie.Forward.y,0.0f,-cookie.Forward.x};
    float leftDistance=(position.x-cookie.Left.x)*right.x+(position.z-cookie.Left.y)*right.z+1.0f;
    float rightDistance=1.0f-((position.x-cookie.Right.x)*right.x+(position.z-cookie.Right.y)*right.z);
    const float lateral=velocity.x*right.x+velocity.z*right.z;
    if (leftDistance<0.1f) leftDistance=0.1f;
    if (rightDistance<0.1f) rightDistance=0.1f;
    const float leftRate=(lateral<0.0f ? -lateral : 0.0f)/leftDistance;
    const float rightRate=(lateral>0.0f ? lateral : 0.0f)/rightDistance;
    float leftForce=0.5f/(leftDistance*leftDistance)+2.0f*leftRate*leftRate;
    float rightForce=0.5f/(rightDistance*rightDistance)+2.0f*rightRate*rightRate;
    if (leftForce>27.77777863f) leftForce=27.77777863f;
    if (rightForce>27.77777863f) rightForce=27.77777863f;
    affinity=add(scale(right,-rightForce),scale(right,leftForce));
}

void AIActionPursuitOffRoad::UpdateAvoidWalls(Vector3& avoid)
{
    const Vector3 velocity=mIRigidBody->GetLinearVelocity();
    const float speed=PcMagnitudeUMathVector3(velocity);
    const Vector3 position=mIRigidBody->GetPosition();
    if (speed<2.0f) return;
    const float range=speed+10.0f<80.0f ? speed+10.0f : 80.0f;
    const float inverse=1.0f/speed;
    const Vector3 end=add(position,scale(velocity,range*inverse));
    const UMath::Vector4 line[2]={{position.x,position.y,position.z,1.0f},{end.x,end.y,end.z,1.0f}};
    WCollisionMgr::WorldCollisionInfo hit;
    WCollisionMgr world(0,3);
    if (!world.CheckHitWorld(line,hit,2)) return;
    const Vector3 point={hit.fCollidePt.x,hit.fCollidePt.y,hit.fCollidePt.z};
    const Vector3 normal={hit.fNormal.x,hit.fNormal.y,hit.fNormal.z};
    const float time=PcDistanceUMathVector3(point,position)*inverse;
    const float incidence=dot(normal,velocity)*inverse;
    if (incidence<0.0f)
        avoid=scale(normal,incidence*incidence*2.77777791f/(time*time));
}

void AIActionPursuitOffRoad::UpdateSeek(Vector3& seek)
{
    const Vector3 self=mIRigidBody->GetPosition();
    Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    AITarget* target=mIVehicleAI->GetTarget();
    const Vector3 position=target->GetPosition();
    ISimable* sim=target->GetSimable();
    const Vector3 velocity=sim ? sim->GetRigidBody()->GetLinearVelocity() : Vector3::kZero;
    Vector3 direction=velocity;
    if (target->GetSimable() && target->GetSimable()->GetRigidBody()->GetSpeedXZ()>=1.0f)
        PcNormalizeUMathVector3InPlace(direction);
    else
        direction=target->GetDirection();

    IPerpetrator* perp=sim ? sim->PcQueryInterface<IPerpetrator>() : 0;
    IVehicleAI* ai=sim ? sim->PcQueryInterface<IVehicleAI>() : 0;
    WRoadNav* current=ai->GetCurrentRoad();
    WRoadNav* future=ai->GetFutureRoad();
    Vector3 start,end;
    if (current->IsValid() && future->IsValid()) {
        start=current->GetPosition();
        end=future->GetPosition();
        direction=sub(end,start);
    } else {
        start=position;
        end=add(position,velocity);
    }
    const Vector3 desired=mIPursuitAI->GetPursuitOffset();
    Vector3 side={direction.z,0.0f,-direction.x};
    PcNormalizeUMathVector3InPlace(side);
    PcNormalizeUMathVector3InPlace(direction);
    const Vector3 along=scale(direction,desired.z);
    const Vector3 across=scale(side,desired.x);
    start=add(add(start,along),across);
    end=add(add(end,along),across);

    const float delayed=mSpeedDelay.get_sample(perp->GetPursuitLevelAttrib()->SpeedReactionTime());
    Vector3 roadVelocity=sub(end,start);
    float roadSpeed=PcMagnitudeUMathVector3(roadVelocity);
    if (roadSpeed>0.00001f) {
        roadVelocity=scale(roadVelocity,delayed/roadSpeed);
        roadSpeed=delayed;
    }
    Vector3 targetVelocity=velocity;
    const float speed=PcMagnitudeUMathVector3(targetVelocity);
    if (speed>0.00001f) targetVelocity=scale(targetVelocity,delayed/speed);
    Vector3 delta=sub(start,self);
    const float distance=PcMagnitudeUMathVector3(delta);
    if (distance>0.00001f) {
        const float alignment=dot(delta,direction)/distance;
        const float radius=delayed*0.2f>5.55555582f ? delayed*0.2f : 5.55555582f;
        const float close=radius/distance<1.0f ? radius/distance : 1.0f;
        const float blend=unitClamp((alignment*10.0f+1.0f)*0.5f);
        const float gain=(1.0f-blend)*close+blend*1.8f;
        if (roadSpeed>=0.00001f) {
            const Vector3 projection=scale(roadVelocity,dot(delta,roadVelocity)/(roadSpeed*roadSpeed));
            delta=add(sub(delta,projection),scale(projection,gain));
        }
    }

    const float tether=mIVehicleAI->GetAttributes().TETHER_WEIGHT()*0.01f;
    const Vector3 lead=add(roadVelocity,scale(sub(targetVelocity,roadVelocity),tether));
    Vector3 destination=add(add(lead,delta),self);
    WRoadNav* nav=mIVehicleAI->GetDriveToNav();
    nav->SetRaceFilter(perp->IsRacing());
    bool reset=true;
    if (nav->IsValid()) {
        nav->SetLaneType(perp->GetHeat()>=3.0f ? WRoadNav::kLaneCopReckless : WRoadNav::kLaneCop);
        Vector3 navForward=nav->GetForwardVector();
        PcNormalizeUMathVector3InPlace(navForward);
        Vector3 remaining=sub(destination,nav->GetPosition());
        float advance=dot(remaining,navForward);
        if (advance>=-5.0f) {
            PcNormalizeUMathVector3InPlace(direction);
            while (advance>5.0f) {
                nav->IncNavPosition(5.0f,direction,0.0f);
                navForward=nav->GetForwardVector();
                PcNormalizeUMathVector3InPlace(navForward);
                remaining=sub(destination,nav->GetPosition());
                advance=dot(remaining,navForward);
            }
            if (advance<0.1f) advance=0.1f;
            Vector3 right={navForward.z,0.0f,-navForward.x};
            PcNormalizeUMathVector3InPlace(right);
            const float offset=dot(right,remaining)+nav->GetLaneOffset();
            const float lane=nav->SnapToSelectableLane(offset);
            if (std::fabs(lane-offset)<4.0f) {
                reset=false;
                nav->ChangeLanes(lane,0.0f);
                nav->IncNavPosition(advance,direction,0.0f);
                nav->UpdateOccludedPosition(true);
                Vector3 toLane=sub(nav->GetOccludedPosition(),self);
                const float length=PcMagnitudeUMathVector3(toLane);
                if (length>0.00001f)
                    toLane=scale(toLane,PcDistanceUMathVector3(destination,self)/length);
                destination=add(self,toLane);
            }
        }
    }
    seek=sub(destination,self);
    if (reset) {
        nav->SetNavType(WRoadNav::kTypeDirection);
        nav->SetLaneType(WRoadNav::kLaneCop);
        nav->SetCookieTrail(true);
        nav->ResetCookieTrail();
        mIVehicleAI->ResetDriveToNav(SELECT_VALID_LANE);
    }
}

void AIActionPursuitOffRoad::Update(float dT)
{
    AITarget* target=mIVehicleAI->GetTarget();
    const float targetSpeed=target->GetSimable() ? target->GetSimable()->GetRigidBody()->GetSpeedXZ() : 0.0f;
    mSpeedDelay.add_sample(targetSpeed,dT);
    const bool previousNOS=mUserNOSLastTime;
    ISimable* sim=target->GetSimable();
    IInput* input=sim ? sim->PcQueryInterface<IInput>() : 0;
    if (input) mUserNOSLastTime=input->GetControls().fNOS;

    Vector3 walls=Vector3::kZero;
    Vector3 seek=Vector3::kZero;
    UpdateAvoidWalls(walls);
    UpdateSeek(seek);
    const float requested=PcMagnitudeUMathVector3(seek);
    float maximum=mIVehicleAI->GetAttributes().MAXIMUM_AI_SPEED()*0.27777779f;
    ISimable* pursued=mIVehicleAI->GetPursuit()->GetTarget()->GetSimable();
    IVehicleAI* ai=pursued ? pursued->PcQueryInterface<IVehicleAI>() : 0;
    if (ai) {
        const float speed=mIVehicle->GetSpeed();
        float speedScale=mIVehicleAI->GetAttributes().TopSpeedMultiplier();
        float accelScale=mIVehicleAI->GetAttributes().AccelerationMultiplier();
        if (mIVehicleAI->GetPursuit() && mIVehicleAI->GetPursuit()->GetIsAJerk()) {
            speedScale*=1.2f;
            accelScale*=1.5f;
            maximum*=1.1f;
        }
        const float scaledSpeed=ai->GetTopSpeed()*speedScale;
        if (scaledSpeed<maximum) maximum=scaledSpeed;
        float acceleration=ai->GetAcceleration(speed)*accelScale;
        Vector3 forward;
        mIRigidBody->GetForwardVector(forward);
        acceleration-=forward.y*9.81f;
        IEngine* engine=ai->PcQueryInterface<IEngine>();
        if (engine && engine->IsNOSEngaged()) acceleration*=0.2f;
        mLimiter.update(speed,maximum,acceleration,dT);
        maximum=mLimiter.get_speed_limit();
    }
    if (requested>maximum) seek=scale(seek,maximum/requested);

    Vector3 separation=Vector3::kZero;
    Vector3 affinity=Vector3::kZero;
    AISteer::VehicleSeperation(separation,mIVehicle,mIVehicleAI->GetAvoidableList(),2.7f,5.3f);
    UpdateRoadAffinity(affinity);
    const Vector3 avoid=add(add(separation,walls),affinity);
    const float projection=dot(avoid,seek);
    const float opposition=(-1.0f/PcMagnitudeUMathVector3(seek))*projection;
    if (opposition>0.0001f) {
        const float gain=unitClamp((9.72222233f-opposition)*0.14399999f);
        const Vector3 along=scale(avoid,projection/dot(avoid,avoid));
        seek=add(sub(seek,along),scale(along,gain));
    }
    Vector3 drive=add(avoid,seek);
    const Vector3& velocity=mIRigidBody->GetLinearVelocity();
    const float speed=PcMagnitudeUMathVector3(velocity);
    const float length=PcMagnitudeUMathVector3(drive);
    if (speed>0.1f && length>0.1f) {
        const float turn=1.0f-dot(drive,velocity)/(length*speed);
        float cornerSpeed=125.00000763f-turn/PcMagnitudeUMathVector3(drive)*speed*263.88891602f;
        if (cornerSpeed<11.11111164f) cornerSpeed=11.11111164f;
        if (cornerSpeed<length) drive=scale(drive,cornerSpeed/length);
    }
    mIVehicleAI->SetDriveSpeed(PcMagnitudeUMathVector3(drive));
    drive=add(drive,mIRigidBody->GetPosition());
    mIVehicleAI->SetDriveTarget(drive);
    mIVehicleAI->DoDriving(7);
    if (mNOSCountDown>0.0f) {
        mNOSCountDown-=dT;
        mIInput->SetControlNOS(false);
    } else if (!mIInput->GetControls().fNOS && mUserNOSLastTime && !previousNOS) {
        mNOSCountDown=1.5f;
    } else {
        mIVehicleAI->DoNOS();
    }
}
