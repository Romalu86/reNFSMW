#include "../Sim/SimActivity.h"
#include "../Sim/SimTypes.h"
#include "../Sim/Simulation.h"
#include "../world/WRoadNetwork.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../../bware/inc/bware.hpp"

// Original CPP-local declaration FDR0 007E2168; native WRoadNav is2E8 bytes.
class Gps : public Sim::Activity, public UTL::Collections::Singleton<Gps>
{
public:
    using Sim::Object::operator new;
    using Sim::Object::operator delete;
    Gps();
    virtual ~Gps();
    static Sim::IActivity* Construct(Sim::Param params);
    virtual bool OnTask(HSIMTASK htask,float dT);
    void Render(eView* view);
    bool IsEngaged() const;
    void Disengage();
    bool Engage(const UMath::Vector3& target,float maxDeviation);
    void Update(float dT);
private:
    UMath::Vector3 mTarget;
    HSIMTASK mTask;
    UMath::Vector3 mPosition;
    eModel* mArrowModel;
    UMath::Vector3 mDirection;
    enum eGPSState { GPS_DOWN=0,GPS_SEARCHING=1,GPS_TRACKING=2 };
    eGPSState mState;
    WRoadNav mRoadNav;
    float mPathDist;
    bool mDrawn;
    float mAngle;
    float mScale;
    float mMaxDeviation;
    float mDeviation;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Gps)==0x378,"Native Gps layout");
#endif

Sim::IActivity* Gps::Construct(Sim::Param params )
{
    return Gps::Get() ? Gps::Get() : new Gps;
}

Sim::IActivity::Prototype _Gps(UCrc32("Gps"),&Gps::Construct);

// PC 0041A5E0 | PS2 __3Gps
Gps::Gps() : Sim::Activity(0)
{
    mArrowModel=new eModel;
    mArrowModel->Init(bStringHash("MARKER_DIRECTION_AID"));
    mTask=AddTask(UCrc32("WorldUpdate"),1.0f,0.0f,static_cast<Sim::TaskMode>(1));
    Sim::ProfileTask(mTask,"GPS");
    mTarget=UMath::Vector3::kZero;
    mPosition=UMath::Vector3::kZero;
    mDirection=UMath::Vector3::kZero;
    mState=GPS_DOWN;
    mRoadNav.SetNavType(WRoadNav::kTypePath);
    mRoadNav.SetPathType(WRoadNav::kPathGPS);
    mRoadNav.SetLaneType(WRoadNav::kLaneRacing);
    mDrawn=false;
    mAngle=0.0f;
    mScale=0.0f;
    mDeviation=0.0f;
    mPathDist=20.0f;
    mMaxDeviation=200.0f;
}

// PC 004243F0 | PS2 _$_3Gps. Deleting wrapper42C360 is not a definition.
Gps::~Gps()
{
    mRoadNav.CancelPathFinding();
    RemoveTask(mTask);
    delete mArrowModel;
    mArrowModel=0;
}

// PC 0042FBB0 | PS2 OnTask__3GpsP10HSIMTASK__f
// The native entry receives the ITaskable subobject and adjusts this by-8.
bool Gps::OnTask(HSIMTASK htask,float dT)
{
    if (htask==mTask) {
        Update(dT);
        return true;
    }
    return false;
}

// Original own inline definitions; native fragments are in GPS wrappers.
void Gps::Disengage()
{
    mState=GPS_DOWN;
}

bool Gps::IsEngaged() const
{
    return mState!=GPS_DOWN;
}

// PC 0041ACE0 | PS2 GPS_Disengage__Fv
void GPS_Disengage()
{
    if(Gps::Get())Gps::Get()->Disengage();
}

// PC 0042C830 | PS2 GPS_Engage__FRCQ25UMath7Vector3f
bool GPS_Engage(const UMath::Vector3& target,float maxDeviation)
{
    if(Gps::Get())return Gps::Get()->Engage(target,maxDeviation);
    return false;
}

// PC 0041AD00 | PS2 GPS_IsEngaged__Fv
bool GPS_IsEngaged()
{
    if(Gps::Get())return Gps::Get()->IsEngaged();
    return false;
}

// PC 0041AD20 | PS2 RenderGpsArrows__FP5eView
void RenderGpsArrows(eView* view)
{
    if(Gps::Get())Gps::Get()->Render(view);
}

#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../interfaces/simables/ICollisionBody.h"
#include "../interfaces/simactivities/INIS.h"
#include "../frontend/FEManager.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../world/Scenery.hpp"
#include "../ecstasy/eMath.hpp"
#include "../Main/Event.h"
#include <cmath>

bool Gps::Engage(const UMath::Vector3& target,float maxDeviation)
{
    mState=GPS_DOWN;
    mTarget=target;
    mRoadNav.CancelPathFinding();
    mDrawn=false;
    mScale=0.0f;
    mDeviation=0.0f;
    mMaxDeviation=maxDeviation<0.1f?200.0f:maxDeviation;
    IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS);
    if(!vehicle) return false;
    ICollisionBody* body=vehicle->PcQueryInterface<ICollisionBody>();
    if(!body) return false;
    const UMath::Vector3& forward=body->GetForwardVector();
    const UMath::Vector3& position=body->GetPosition();
    mRoadNav.SetNavType(WRoadNav::kTypePath);
    mRoadNav.SetPathType(WRoadNav::kPathGPS);
    mRoadNav.SetLaneType(WRoadNav::kLaneRacing);
    mRoadNav.InitAtPoint(position,forward,true,1.0f);
    if(!mRoadNav.IsValid() || !mRoadNav.FindPathNow(&mTarget,0,0) || !mRoadNav.OnPath())
        return false;
    mPosition=mRoadNav.GetPosition();
    mDirection=mRoadNav.GetForwardVector();
    PcNormalizeUMathVector3Threshold(mDirection,mDirection);
    mState=GPS_TRACKING;
    mPathDist=20.0f;
    return true;
}

void Gps::Update(float dT)
{
    if(mState==GPS_DOWN) return;
    IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS);
    IRigidBody* body;
    if(!vehicle || !(body=vehicle->PcQueryInterface<IRigidBody>())) {
        mState=GPS_DOWN;
        return;
    }
    const UMath::Vector3& position=body->GetPosition();
    const UMath::Vector3& velocity=body->GetLinearVelocity();
    UMath::Vector3 heading;
    vehicle->ComputeHeading(&heading);
    mRoadNav.SetNavType(WRoadNav::kTypePath);
    mRoadNav.InitAtPoint(position,heading,true,1.0f);
    if(mRoadNav.OnPath()) mState=GPS_TRACKING;
    else {
        mState=GPS_SEARCHING;
        mRoadNav.SetNavType(WRoadNav::kTypePath);
        mRoadNav.InitAtPath(position,true);
        if(!mRoadNav.IsValid()) {
            new EGPSLost;
            mState=GPS_DOWN;
            return;
        }
    }
    UMath::Vector3 path_dir=mRoadNav.GetForwardVector();
    PcNormalizeUMathVector3Threshold(path_dir,path_dir);
    float desiredPathDist=PcClampScalarUpperFirst(static_cast<float>(
        ((path_dir.y)*velocity.y+
         (path_dir.z)*velocity.z+
         (path_dir.x)*velocity.x)*3.0f),20.0f,80.0f);
    if(desiredPathDist>mPathDist)
        mPathDist=PcScalarMinimum(static_cast<float>(mPathDist+(dT)*10.0f),desiredPathDist);
    else
        mPathDist=PcScalarMaximum(static_cast<float>(mPathDist-(dT)*10.0f),desiredPathDist);
    mRoadNav.IncNavPosition(mPathDist,path_dir,0.0f);
    mPosition=mRoadNav.GetPosition();
    mDirection=mRoadNav.GetForwardVector();
    PcNormalizeUMathVector3Threshold(mDirection,mDirection);
    if(PcDistanceUMathVector3(mTarget,vehicle->GetPosition())<30.0f) {
        new EGPSFinished;
        mState=GPS_DOWN;
        return;
    }
    if(mMaxDeviation>9.999999974752427e-7f && mState==GPS_SEARCHING) {
        float distance=PcDistanceUMathVector3(mPosition,vehicle->GetPosition());
        if(distance>mMaxDeviation) {
            new EGPSLost;
            mState=GPS_DOWN;
            return;
        }
        mDeviation=distance/mMaxDeviation;
    }
    else mDeviation=0.0f;
}

#pragma optimize("s", on)
void Gps::Render(eView* view)
{
    if(view->GetID()!=1 || INIS::Exists() || FEManager::IsPaused()) return;
    eGPSState state=mState;
    if(state==GPS_DOWN) return;
    CameraMover* camera_mover=view->GetCameraMover();
    if(!camera_mover || camera_mover->GetType()!=CM_DRIVE_CUBIC) return;
    UMath::Vector3 nav_position=mPosition;
    float speed=PcMagnitudeVector3(camera_mover->GetCamera()->GetVelocityPosition());
    if(state==GPS_SEARCHING) {
        mScale=static_cast<float>(mScale+(static_cast<long double>(mDeviation)*2.0L+1.5L)*RealTimeElapsed);
        mScale=UMath::Mod(mScale,1.0f);
    }
    else if(mScale>0.0f)
        mScale=PcScalarMaximum(static_cast<float>(mScale-static_cast<long double>(RealTimeElapsed)*1.5L),0.0f);
    const float twoPi=6.2831854820251465f;
    const float pi=3.1415927410125732f;
    float extra_scale=static_cast<float>(std::sin(static_cast<long double>(mScale)*twoPi)*0.1f+1.0L);
    PcMultiplyAddUMathVector3(mDirection,speed,nav_position,nav_position);
    bVector3 position_to_point_at;
    position_to_point_at.x=nav_position.z;
    position_to_point_at.y=-nav_position.x;
    position_to_point_at.z=nav_position.y;
    Camera* camera=camera_mover->GetCamera();
    bMatrix4 camera_to_world;
    eInvertTransformationMatrix(&camera_to_world,camera->GetCameraMatrix());
    unsigned short half_fov=static_cast<unsigned short>(camera->GetFieldOfView()>>1);
    if(Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN) half_fov>>=1;
    float scale=1.0f;
    if(eGetCurrentViewMode()==EVIEWMODE_ONE_RVM && FEDatabase->GetVideoSettings()->WideScreen)
        scale=1.5f;
    float alt_dist=static_cast<float>((bCos(half_fov))*2.0L);
    float sin,cos;
    bSinCos(&sin,&cos,static_cast<unsigned short>(static_cast<int>(static_cast<short>(half_fov)*-0.5L)));
    bVector3 v_pos;
    v_pos.x=0.0f;
    v_pos.y=sin*alt_dist;
    v_pos.z=static_cast<float>((cos)*alt_dist*scale);
    bMulMatrix(&v_pos,&camera_to_world,&v_pos);
    bVector3 v_ray=v_pos-position_to_point_at;
    v_ray.z=0.0f;
    PcNormalizeVector3(&v_ray,&v_ray);
    float rotation=PcAtan2Radians(v_ray.y,v_ray.x);
    if(mDrawn) {
        float abs_rotation=PcScalarAbsoluteOrdered(static_cast<float>(static_cast<long double>(mAngle)-rotation));
        float arange=PcScalarMinimum(abs_rotation,PcScalarAbsoluteOrdered(static_cast<float>((abs_rotation)-twoPi)));
        const long double magnitude=((PcClampedRangeFraction(arange,0.0f,pi))*0.875L+0.125L)*RealTimeElapsed*twoPi;
        long double increment=magnitude;
        if(mAngle>rotation) increment=-increment;
        if(abs_rotation>pi) increment=-increment;
        if(arange<=magnitude) mAngle=rotation;
        else mAngle=static_cast<float>(mAngle+increment);
        if(mAngle>pi) mAngle=static_cast<float>(static_cast<long double>(mAngle)-twoPi);
        else if(mAngle< -pi) mAngle=static_cast<float>(static_cast<long double>(mAngle)+twoPi);
    }
    else mAngle=rotation;
    bVector3 v_up;
    v_up.x=0.0f;v_up.y=0.0f;v_up.z=1.0f;
    const long double radians=static_cast<long double>(mAngle)*1.0f;
    const float sine=static_cast<float>(std::sin(radians));
    v_ray.x=static_cast<float>(std::cos(radians)*0.2f);
    v_ray.y=sine*0.2f;
    v_ray.z=0.0f;
    bVector3 v_left;
    PcCrossVector3(&v_left,&v_up,&v_ray);
    PcNormalizeVector3Scaled(&v_left,&v_left,0.2f);
    PcCrossVector3(&v_up,&v_ray,&v_left);
    PcNormalizeVector3Scaled(&v_up,&v_up,0.2f);
    bMatrix4* pMatrix=PcAllocateSceneryMatrices(1);
    if(!pMatrix) return;
    v_left*=extra_scale;
    v_up*=extra_scale;
    v_ray*=extra_scale;
    { const bVector4 value = {v_left.x,v_left.y,v_left.z,0.0f}; pMatrix->v0 = value; }
    { const bVector4 value = {v_up.x,v_up.y,v_up.z,0.0f}; pMatrix->v1 = value; }
    { const bVector4 value = {v_ray.x,v_ray.y,v_ray.z,0.0f}; pMatrix->v2 = value; }
    { const bVector4 value = {v_pos.x,v_pos.y,v_pos.z,1.0f}; pMatrix->v3 = value; }
    view->Render(mArrowModel,pMatrix,0,0,0);
    mDrawn=true;
}
#pragma optimize("", on)
