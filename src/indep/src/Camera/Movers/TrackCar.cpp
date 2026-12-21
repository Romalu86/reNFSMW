#include "../../camera/CameraMover.hpp"

// PC 0046B630 | PS2 GetTarget__19TrackCarCameraMover
bVector3* TrackCarCameraMover::GetTarget()
{ return CarToFollow?CarToFollow->GetGeometryPosition():pCamera->GetTarget(); }


TrackCarCameraMover::TrackCarCameraMover(int view_id,CameraAnchor* car,bool focus_effects)
    : CameraMover(view_id,CM_TRACK_CAR),CarToFollow(car),FocalDistCubic(1,1.0f),FocusEffects(focus_effects),CameraType(0)
{
    Init();
}


TrackCarCameraMover::~TrackCarCameraMover()
{
    pCamera->SetSimTimeMultiplier(1.0f);
    pCamera->SetFocalDistance(0.0f);
    pCamera->SetDepthOfField(0.0f);
    pCamera->ClearVelocity();
}

#include "../../camera/CameraAI.hpp"
#include "../../World/WRoadNetwork.h"
#include "../../misc/GameFlow.hpp"
#include "../../Interfaces/simentities/IPlayer.h"
#include "../../Interfaces/simables/IVehicle.h"
#include "../../Interfaces/simables/IAI.h"
#include "../../ecstasy/eMath.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"
extern "C" float rsqrt(float);

bool UseTotaledCarCamera;
static bVector3 previousTrackingCameraEye;

static bool HasNearbyActiveCop(CameraAnchor* car)
{
    for (IVehicle** iter=IVehicle::GetList(VEHICLE_AICOPS).begin();
         iter!=IVehicle::GetList(VEHICLE_AICOPS).end();++iter)
    {
        IVehicle* vehicle=*iter;
        if (!vehicle || !vehicle->IsActive()) continue;
        const UMath::Vector3& position=vehicle->GetPosition();
        const bVector3& anchor=*car->GetGeometryPosition();
        const float x=position.z-anchor.x;
        const float y=-position.x-anchor.y;
        const long double z=static_cast<long double>(position.y)-anchor.z;
        if (std::sqrt(z*z+static_cast<long double>(y)*y+static_cast<long double>(x)*x)<30.0L)
            return true;
    }
    return false;
}

bool IsBeingPursued(int view)
{
    for (IPlayer** iter=IPlayer::GetList(PLAYER_LOCAL).begin();iter!=IPlayer::GetList(PLAYER_LOCAL).end();++iter)
    {
        IPlayer* player=*iter;
        if (player->GetRenderPort()!=view) continue;
        ISimable* simable=player->GetSimable();
        if (!simable) return false;
        const IPerpetrator* perpetrator=simable->PcQueryInterface<IPerpetrator>();
        if (perpetrator && perpetrator->IsBeingPursued()) return true;
        return false;
    }
    return false;
}

void FixWorldHeight(UMath::Vector3* point,int type)
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING) return;
    UMath::Vector3 test=*point;
    test.y+=4.0f;
    float ground_elevation=0.0f;
    WCollisionMgr manager(0,3);
    const bool hit=manager.GetWorldHeightAtPointRigorous(test,ground_elevation,0);
    if ((hit && type==3) || ground_elevation>point->y) point->y=ground_elevation;
    static const float heightOffsets[4]={0.10000000149011612f,3.0f,3.5f,2.0f};
    point->y+=heightOffsets[type];
}

static inline float scorePosition(TrackCarCameraMover& mover,const int& cameraType,
                                  const UMath::Vector4& carPos,const UMath::Vector4& carPosQuarterTime,
                                  const bVector3& future,UMath::Vector3 point,bVector3& output,
                                  int type,bool high)
{
    FixWorldHeight(&point,type);
    if (high) output.z=point.y;
    const UMath::Vector4 candidate={point.x,point.y,point.z,1.0f};
    if (mover.IsSomethingInBetween(candidate,carPos) &&
        (mover.IsSomethingInBetween(candidate,carPosQuarterTime) || cameraType==2)) return 0.0f;
    if (!high)
    {
        output.x=point.z;
        output.y=-point.x;
        output.z=point.y;
    }
    if (!(PcDistanceVector3(&previousTrackingCameraEye,&output)>3.0f)) return 0.0f;
    if (high) return PcDistanceVector3(&future,&output)*0.10000000149011612f;
    return PcDistanceVector3(&future,&output);
}

static inline UMath::Vector3 roadSide(const UMath::Vector3& centre,const UMath::Vector3& side)
{
    const float dx=side.x-centre.x,dz=side.z-centre.z;
    const float navDist=rsqrt(dx*dx+dz*dz);
    const float sideLerp=navDist>10.0f?10.0f/navDist*0.8999999761581421f:0.8999999761581421f;
    const UMath::Vector3 point={static_cast<float>(centre.x+(side.x-centre.x)*sideLerp),
            static_cast<float>(centre.y+(side.y-centre.y)*sideLerp),
            static_cast<float>(centre.z+(side.z-centre.z)*sideLerp)};
    return point;
}

void TrackCarCameraMover::Init()
{
    WRoadNav nav;
    nav.SetCookieTrail(true);
    nav.SetNavType(WRoadNav::kTypeDirection);
    if (UseTotaledCarCamera)
    {
        UseTotaledCarCamera=false;
        CameraType=2;
    }
    else if (IsBeingPursued(ViewID) && HasNearbyActiveCop(CarToFollow)) CameraType=1;

    static const float positionSpeedMultipliers[3]={0.5f,1.2999999523162842f,1.0f};
    const float speed=CarToFollow->GetVelocityMagnitude();
    float positionSpeedMultiplier=positionSpeedMultipliers[CameraType];
    float positionSpeedMultiplier1=1.5f;
    if (static_cast<float>(positionSpeedMultiplier)*speed>150.0f)
        positionSpeedMultiplier=150.0f/speed;
    if (static_cast<float>(speed)*1.5f>150.0f) positionSpeedMultiplier1=150.0f/speed;

    bVector3 vCarPosQuarterTime,vFuture,vFutureHigh;
    const bVector3* position=CarToFollow->GetGeometryPosition();
    const bVector3* velocity=CarToFollow->GetVelocity();
    PcScaleAddVector3(&vCarPosQuarterTime,position,velocity,0.10000000149011612f);
    const UMath::Vector4 carPosQuarterTime={-vCarPosQuarterTime.y,vCarPosQuarterTime.z,vCarPosQuarterTime.x,1.0f};
    PcScaleAddVector3(&vFuture,position,velocity,positionSpeedMultiplier);
    bVector3 vLeft=vFuture,vRight=vFuture;
    PcScaleAddVector3(&vFutureHigh,position,velocity,positionSpeedMultiplier1);
    bVector3 vLeftHigh=vFutureHigh,vRightHigh=vFutureHigh;
    const UMath::Vector4 carPos={-position->y,position->z,position->x,1.0f};
    const bVector3& forward=*CarToFollow->GetForwardVector();
    const UMath::Vector3 carDir={-forward.y,forward.z,forward.x};
    const UMath::Vector3 start={carPos.x,carPos.y,carPos.z};
    float leftDist=0.0f,rightDist=0.0f,leftDistHigh=0.0f,rightDistHigh=0.0f;
    nav.InitAtPoint(start,carDir,true,1.0f);

    if (nav.IsValid())
    {
        nav.IncNavPosition(speed*positionSpeedMultiplier,UMath::Vector3::kZero,0.0f);
        const UMath::Vector3& centre=nav.GetPosition();
        leftDist=scorePosition(*this,CameraType,carPos,carPosQuarterTime,vFuture,
            roadSide(centre,nav.GetLeftPosition()),vLeft,CameraType,false);
        rightDist=scorePosition(*this,CameraType,carPos,carPosQuarterTime,vFuture,
            roadSide(centre,nav.GetRightPosition()),vRight,CameraType,false);
    }
    PcScaleAddVector3(&vLeftHigh,&vFutureHigh,CarToFollow->GetLeftVector(),4.0f);
    const UMath::Vector3 leftPoint={-vLeftHigh.y,vLeftHigh.z,vLeftHigh.x};
    leftDistHigh=scorePosition(*this,CameraType,carPos,carPosQuarterTime,vFutureHigh,
        leftPoint,vLeftHigh,3,true);
    PcScaleAddVector3(&vRightHigh,&vFutureHigh,CarToFollow->GetLeftVector(),-4.0f);
    const UMath::Vector3 rightPoint={-vRightHigh.y,vRightHigh.z,vRightHigh.x};
    rightDistHigh=scorePosition(*this,CameraType,carPos,carPosQuarterTime,vFutureHigh,
        rightPoint,vRightHigh,3,true);

    const bVector3* chosen;
    if (!(leftDist>0.0f || rightDist>0.0f || leftDistHigh>0.0f || rightDistHigh>0.0f))
    {
        const bVector3& current=*pCamera->GetPosition();
        Eye.x=current.x; Eye.y=current.y; Eye.z=current.z+2.0f;
        if (IsSomethingInBetween(&Eye,CarToFollow->GetGeometryPosition())) Eye.z-=2.0f;
    }
    else
    {
        if (static_cast<float>(rightDistHigh)+rightDist<static_cast<float>(leftDistHigh)+leftDist)
            chosen=leftDist>leftDistHigh?&vLeft:&vLeftHigh;
        else chosen=rightDist>rightDistHigh?&vRight:&vRightHigh;
        Eye.x=chosen->x; Eye.y=chosen->y; Eye.z=chosen->z;
    }
    Eye.z+=0.5f;
    previousTrackingCameraEye.x=Eye.x;
    previousTrackingCameraEye.y=Eye.y;
    previousTrackingCameraEye.z=Eye.z;
    FocalDistCubic.duration=0.41999998688697815f;
    FocalDistCubic.flags=1;
    int focal_error=static_cast<int>(bRandom(19))+26;
    if (bRandom(2)) focal_error=-focal_error;
    FocalDistCubic.Val=static_cast<float>(focal_error);
    if (FocalDistCubic.Val!=FocalDistCubic.ValDesired) FocalDistCubic.state=2;
    FocalDistCubic.ValDesired=0.0f;
    if (FocalDistCubic.Val!=0.0f) FocalDistCubic.state=2;
    if (!FocusEffects)
    {
        pCamera->SetFocalDistance(0.0f);
        pCamera->SetDepthOfField(0.0f);
    }
}

void TrackCarCameraMover::Update(float elapsed)
{
    if (TheGameFlowManager.IsPaused()) return;
    pCamera->SetSimTimeMultiplier(0.2f);
    const bVector3& anchor=*CarToFollow->GetGeometryPosition();
    bVector3 delta(Eye.x-anchor.x, Eye.y-anchor.y, Eye.z-anchor.z, 0.0f);
    float distance=std::sqrt(delta.z*delta.z+delta.y*delta.y+delta.x*delta.x);
    if (distance<1.0f) distance=1.0f;
    static const float framingDistance[3]={3.3f,3.3f,3.3f};
    unsigned short fov=static_cast<unsigned short>(bATan(distance,framingDistance[CameraType])*2);
    if (fov)
    {
        if (fov<800) fov=800;
        else if (fov>13100) fov=13100;
        pCamera->SetFieldOfView(fov);
    }
    Look.x=anchor.x; Look.y=anchor.y; Look.z=anchor.z;
    const float reciprocal=1.0f/distance;
    delta.x*=reciprocal; delta.y*=reciprocal; delta.z*=reciprocal;
    const bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    bVector3 side;
    PcCrossVector3(&side,&delta,&up);
    side.x*=0.0f; side.y*=0.0f; side.z*=0.0f;
    Look.x+=side.x;
    Look.y+=side.y;
    static const float lookOffsets[3][3]={
        {1.2f,-4.0f,1.2f},
        {0.0f,0.0f,0.0f},
        {-0.2f,-0.2f,1.0f}
    };
    bVector3 offset(lookOffsets[0][CameraType], lookOffsets[1][CameraType], lookOffsets[2][CameraType], 0.0f);
    eMulVector(&offset,CarToFollow->GetGeometryOrientation(),&offset);
    Look.x+=offset.x; Look.y+=offset.y; Look.z+=offset.z;
    bVector3 forward(Look.x-Eye.x, Look.y-Eye.y, Look.z-Eye.z, 0.0f);
    PcNormalizeVector3(&forward,&forward);
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&Eye,&Look,&up);
    distance=PcDistanceVector3(&anchor,&Eye);
    pCamera->SetTargetDistance(distance);
    FocalDistCubic.dValDesired=FocalDistCubic.Val*6.269999980926514f;
    cPoint::SplineSeek(&FocalDistCubic,elapsed,0.0f,0.0f);
    float focal=distance+FocalDistCubic.Val;
    if (focal<2.0f) focal=2.0f;
    if (FocusEffects)
    {
        pCamera->SetFocalDistance(focal+FocalDistCubic.Val);
        pCamera->SetDepthOfField(7.5f);
    }
    pCamera->SetCameraMatrix(matrix,elapsed);
    if (IsSomethingInBetween(pCamera->GetPosition(),CarToFollow->GetGeometryPosition()))
        CameraAI::MaybeKillJumpCam(CarToFollow->GetWorldID());
}
