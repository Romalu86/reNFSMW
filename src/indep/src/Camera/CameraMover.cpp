#include "CameraMover.hpp"
#include "../Misc/Table.hpp"
#include "../World/WCollider.h"
#include "../World/WWorldMath.h"
#include "../ecstasy/eMath.hpp"
#include "../../../pc/src/ecstasy/eViewPlat.hpp"
int AmIinATunnel(eView*,int);
#include "../World/CarInfo.hpp"
#include "../ecstasy/Ecstasy.hpp"


void CameraMover::Update(float)
{

}


void CameraMover::Render(eView*)
{

}


void CameraMover::Enable()
{
    if (Enabled) return;
    Enabled=1;
    pCamera->SetRenderDash(RenderDash);
    pView->AttachCameraMover(this);
    pCamera->SetNearZ(0.5f);
}


void CameraMover::Disable()
{
    if (Enabled)
    {
        Enabled=0;
        RenderDash=pCamera->GetRenderDash();
        pView->UnattachCameraMover(this);
    }
}


float CameraMover::MinDistToWall()
{
    return 0.699999988079071f;
}


bool CameraMover::OnWCollide(const WCollisionMgr::WorldCollisionInfo&,const UMath::Vector3&,void*)
{
    return true;
}


unsigned int CameraMover::GetAnchorID()
{
    CameraAnchor* anchor=GetAnchor();
    return anchor ? anchor->GetWorldID() : 0;
}


void CameraMover::FovCubicInit(tCubic1D* pFov)
{
    const float velocity=static_cast<float>(pCamera->GetVelocityFov());
    const float value=static_cast<float>(pCamera->GetFov()) + velocity*0.03333333507180214f;
    const float derivative=velocity*pFov->duration;
    pFov->SetVal(value);
    pFov->SetdVal(derivative);
}

#pragma optimize("y", off)
void CameraMover::EyeCubicInit(tCubic3D* p,bMatrix4* matrix,bVector3* velocity)
{
    bVector3 value;
    PcScaleAddVector3(&value,pCamera->GetPosition(),pCamera->GetVelocityPosition(),0.03333333507180214f);
    if(matrix)
        bMulMatrix(&value,matrix,&value);
    p->SetVal(&value);
    const bVector3& cameraVelocity=*pCamera->GetVelocityPosition();
    long double x=cameraVelocity.x,y=cameraVelocity.y;
    float z=cameraVelocity.z;
    if(velocity)
    {
        x-=velocity->x;
        y-=velocity->y;
        z=static_cast<float>(static_cast<float>(z)-velocity->z);
    }
    const float duration=p->x.duration;
    bVector4 derivative={static_cast<float>(x*duration),static_cast<float>(y*duration),
        static_cast<float>(static_cast<float>(z)*duration),0.0f};
    if(matrix)
        bMulMatrix(&derivative,matrix,&derivative);
    bVector3 firstThree(derivative.x, derivative.y, derivative.z, 0.0f);
    p->SetdVal(&firstThree);
}
#pragma optimize("", on)

#pragma optimize("y", off)
void CameraMover::LookCubicInit(tCubic3D* p,bMatrix4* matrix,bVector3* velocity)
{
    bVector3 value;
    PcScaleAddVector3(&value,pCamera->GetTarget(),pCamera->GetVelocityTarget(),0.03333333507180214f);
    if(matrix)
        bMulMatrix(&value,matrix,&value);
    p->SetVal(&value);
    const bVector3& cameraVelocity=*pCamera->GetVelocityTarget();
    long double x=cameraVelocity.x,y=cameraVelocity.y;
    float z=cameraVelocity.z;
    if(velocity)
    {
        x-=velocity->x;
        y-=velocity->y;
        z=static_cast<float>(static_cast<float>(z)-velocity->z);
    }
    const float duration=p->x.duration;
    bVector4 derivative={static_cast<float>(x*duration),static_cast<float>(y*duration),
        static_cast<float>(static_cast<float>(z)*duration),0.0f};
    if(matrix)
        bMulMatrix(&derivative,matrix,&derivative);
    bVector3 firstThree(derivative.x, derivative.y, derivative.z, 0.0f);
    p->SetdVal(&firstThree);
}
#pragma optimize("", on)

bool CameraMover::IsSomethingInBetween(const UMath::Vector4& first,const UMath::Vector4& second)
{
    UMath::Vector4 segment[2]={first,second};
    segment[0].y+=0.5f;
    segment[1].y+=0.5f;
    WCollisionMgr::WorldCollisionInfo info;
    WCollisionMgr manager(0,3);
    manager.CheckHitWorld(segment,info,3);
    return info.HitSomething();
}


void CameraMover::SetEyeLook(tCubic3D* pEye,tCubic3D* pLook,bMatrix4* pMatrix,bVector3* pVelocity)
{
    EyeCubicInit(pEye,pMatrix,pVelocity);
    LookCubicInit(pLook,pMatrix,pVelocity);
}


void CameraMover::SetEyeLook(tCubic3D* pEye,tCubic3D* pLook,tCubic1D* pFov,bMatrix4* pMatrix,bVector3* pVelocity)
{
    FovCubicInit(pFov);
    EyeCubicInit(pEye,pMatrix,pVelocity);
    LookCubicInit(pLook,pMatrix,pVelocity);
}


bool CameraMover::IsSomethingInBetween(const bVector3* v0,const bVector3* v1)
{
    UMath::Vector4 from,to;
    from.x=-v0->y; from.y=v0->z; from.z=v0->x;
    to.x=-v1->y; to.y=v1->z; to.z=v1->x;
    return IsSomethingInBetween(from,to);
}

#include "CameraAI.hpp"
#include "../World/WCollider.h"
extern int DisablePrecullerCounter; // Original Scenery.cpp global, PC009A3A70.
#pragma bss_seg(push, ".bss$JR2")
int WeHaveCheckedIfJR2ServerExists; // Original CameraMover.cpp global, PC0091102C.
#pragma bss_seg(pop)
bool DoesCameraTypeDisablePreculler(CameraMoverTypes);


bool DoesCameraTypeDisablePreculler(CameraMoverTypes type)
{
    if (type == CM_DEBUG_WORLD) return true;
    if (type == CM_TRACK_CAR) return true;
    return false;
}


CameraMover::CameraMover(int view_id,CameraMoverTypes type)
    : mCollider(WCollider::Create(0,WCollider::kColliderShape_Sphere,28,0)),mWPos(0.025f)
{
    ViewID=view_id;
    Enabled=0;
    Type=type;
    fAccumulatedClearance=0.0f;
    fAccumulatedAdjust=0.0f;
    fSavedAdjust=0.0f;
    vSavedForward.z=0.0f;
    vSavedForward.y=0.0f;
    vSavedForward.x=0.0f;
    if (view_id==-1) {
        pView=0; pCamera=0; RenderDash=0;
    } else {
        pView=eGetView(view_id,false);
        pCamera=pView->GetCamera();
        pCamera->SetFarZ(10000.0f);
        RenderDash=pCamera->GetRenderDash();
        Enable();
    }
    if (DoesCameraTypeDisablePreculler(Type)) ++DisablePrecullerCounter;
}


CameraMover::~CameraMover()
{
    WCollider::Destroy(mCollider);
    if (DoesCameraTypeDisablePreculler(Type)) --DisablePrecullerCounter;
    Disable();
}


void CameraMoverRestartRace()
{
    WeHaveCheckedIfJR2ServerExists=0;
    CameraAI::Reset();
    for (char* cursor = reinterpret_cast<char*>(&eViews[1].CameraMoverList.HeadNode);
         reinterpret_cast<int>(cursor) <= reinterpret_cast<int>(reinterpret_cast<char*>(&eViews[3].CameraMoverList.HeadNode)); cursor += sizeof(eView)) {
        eView* view = reinterpret_cast<eView*>(cursor - offsetof(eView, CameraMoverList));
        if (!view) continue;
        CameraMover* cm=view->GetCameraMover();
        if (cm) cm->ResetState();
    }
}


char* GetCameraMoverTypeName(CameraMoverTypes type)
{
    switch (type) {
    case CM_NONE_TYPE: return const_cast<char*>("CM_NONE_TYPE");
    case CM_DRIVE_CUBIC: return const_cast<char*>("CM_DRIVE_CUBIC");
    case CM_DEBUG_WORLD: return const_cast<char*>("CM_DEBUG_WORLD");
    case CM_ROAD_EDITOR: return const_cast<char*>("CM_ROAD_EDITOR");
    case CM_ORBIT_CAR: return const_cast<char*>("CM_ORBIT_CAR");
    case CM_REAR_VIEW_MIRROR: return const_cast<char*>("CM_REAR_VIEW_MIRROR");
    case CM_TRACK_CAR: return const_cast<char*>("CM_TRACK_CAR");
    case CM_TRACK_COP: return const_cast<char*>("CM_TRACK_COP");
    case CM_MAX: return const_cast<char*>("CM_MAX");
    case CM_SELECT_CAR: return const_cast<char*>("CM_SELECT_CAR");
    case CM_STILL: return const_cast<char*>("CM_STILL");
    case CM_ZONE_FREEZE: return const_cast<char*>("CM_ZONE_FREEZE");
    case CM_ZONE_PREVIEW: return const_cast<char*>("CM_ZONE_PREVIEW");
    case CM_AUTO_PILOT: return const_cast<char*>("CM_AUTO_PILOT");
    case CM_ICE: return const_cast<char*>("CM_ICE");
    case CM_ANIMATION_CONTROLLER: return const_cast<char*>("CM_ANIMATION_CONTROLLER");
    case CM_COP_VIEW: return const_cast<char*>("CM_COP_VIEW");
    case CM_ANIMATION_ENTITY: return const_cast<char*>("CM_ANIMATION_ENTITY");
    case CM_SHOWCASE: return const_cast<char*>("CM_SHOWCASE");
    default: return const_cast<char*>("CM_UNKNOWN(?)");
    }
}


void Slerp(bQuaternion& pQRes,bQuaternion& pQ1,bQuaternion& pQ2,float t)
{
    const float dot=((static_cast<float>(pQ1.x)*pQ2.x
                           +static_cast<float>(pQ1.z)*pQ2.z)
                           +static_cast<float>(pQ1.y)*pQ2.y)
                           +static_cast<float>(pQ2.w)*pQ1.w;
    float fCosTheta=static_cast<float>(dot);
    if (dot<0.0f) {
        pQ1.x=-pQ1.x; pQ1.y=-pQ1.y; pQ1.z=-pQ1.z; pQ1.w=-pQ1.w;
        fCosTheta=-fCosTheta;
    }
    float fScale1;
    float fScale2;
    if (static_cast<float>(fCosTheta)+1.0f>0.05f) {
        if (1.0f-fCosTheta<0.05f) {
            fScale1=static_cast<float>(1.0f-t);
            fScale2=t;
        } else {
            const unsigned short theta=static_cast<unsigned short>(0x4000-bASin(fCosTheta));
            const float sine=bSin(theta);
            const float theta_float=static_cast<float>(theta);
            const float fSinTheta=static_cast<float>(1.0f/sine);
            fScale1=static_cast<float>(static_cast<float>(bSin(static_cast<unsigned short>(static_cast<long long>((1.0f-t)*theta_float))))*fSinTheta);
            fScale2=static_cast<float>(bSin(static_cast<unsigned short>(static_cast<long long>(static_cast<float>(theta_float)*t))))*fSinTheta;
        }
    } else {
        pQ2.x=-pQ1.y;
        pQ2.y=pQ1.x;
        pQ2.z=-pQ1.w;
        pQ2.w=pQ1.z;
        fScale1=bSin(static_cast<unsigned short>(static_cast<long long>((0.5f-t)*32768.0f)));
        fScale2=bSin(static_cast<unsigned short>(static_cast<long long>(static_cast<float>(t)*32768.0f)));
    }
    pQRes.w=static_cast<float>(fScale2*pQ2.w+static_cast<float>(fScale1)*pQ1.w);
    pQRes.x=static_cast<float>(static_cast<float>(fScale1)*pQ1.x+fScale2*pQ2.x);
    pQRes.y=static_cast<float>(static_cast<float>(fScale1)*pQ1.y+fScale2*pQ2.y);
    pQRes.z=static_cast<float>(static_cast<float>(fScale1)*pQ1.z+fScale2*pQ2.z);
}


BBController::BBController(float start,float end) : DomainStart(start),DomainEnd(end) {}


BBController::~BBController() {}


float BBController::GetValue(float param)
{
    param=static_cast<float>((static_cast<long double>(DomainEnd)-DomainStart)*param+DomainStart);
    return Function(param);
}


SinController::SinController(float start,float end,float rangemin,float rangemax)
    : BBController(start,end),RangeMin(rangemin),RangeMax(rangemax) {}


SinController::~SinController() {}


LinController::LinController(float start,float end,float rangemin,float rangemax)
    : BBController(start,end),RangeMin(rangemin),RangeMax(rangemax) {}


LinController::~LinController() {}


float SinController::Function(float domain)
{
    const float v=(static_cast<float>(bSin(domain))-(-1.0f))*0.5f;
    return static_cast<float>(v*(static_cast<float>(RangeMax)-RangeMin)+RangeMin);
}


float LinController::Function(float domain)
{
    return static_cast<float>((static_cast<float>(RangeMax)-RangeMin)*domain+RangeMin);
}

// Original static CameraMover.cpp globals, raw FDR4 009C60E0/009C60EC.
static bVector4 CameraNoiseHandheldFrequency={0.213f,0.175f,0.153f,0.192f};
static bVector4 CameraNoiseHandheldAmplitude={0.01f,0.01f,0.03f,0.03f};


#pragma optimize("y", off)
void CameraMover::HandheldNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer)
{
    if (!(f_scale>0.0f)) return;
    bVector4 v_frequency=CameraNoiseHandheldFrequency;
    bVector4 v_magnitude;
    v_magnitude.x=CameraNoiseHandheldAmplitude.x*f_scale;
    v_magnitude.y=CameraNoiseHandheldAmplitude.y*f_scale;
    v_magnitude.z=CameraNoiseHandheldAmplitude.z*f_scale;
    v_magnitude.w=CameraNoiseHandheldAmplitude.w*f_scale;
    pCamera->SetNoiseFrequency1(&v_frequency);
    pCamera->SetNoiseAmplitude1(&v_magnitude);
    const float time=useWorldTimer ? WorldTimer.GetSeconds() : RealTimer.GetSeconds();
    pCamera->ApplyNoise(world_to_camera,time,1.0f);
}
#pragma optimize("", on)


void RenderCameraMovers(eView* pView)
{
    if (pView->GetCameraMover()) pView->GetCameraMover()->Render(pView);
}

#include "../interfaces/simables/IVehicle.h"
// Original qualified global declaration, raw FDR23 0137339C and ELF symbol
// _12VehicleClass$CHOPPER. No new initialization/body/source credit.
namespace VehicleClass { extern const UCrc32 CHOPPER; }
// Original file-static globals FDR4 009C60C8/009C60D4. PC values are read
// independently from008EDF60 and008EDF50, respectively.
static bVector4 CameraNoiseChopperFrequency={3.1410000324249268f,2.9709999561309814f,0.8423399925231934f,0.9234499931335449f};
static bVector4 CameraNoiseChopperAmplitude={0.009999999776482582f,0.05000000074505806f,1.100000023841858f,2.700000047683716f};


#pragma optimize("y", off)
void CameraMover::ChopperNoise(bMatrix4* world_to_camera,float f_scale,bool useWorldTimer)
{
    if (!(f_scale>0.0f)) return;
    for (IVehicle** iter=IVehicle::GetList(VEHICLE_ALL).begin();iter!=IVehicle::GetList(VEHICLE_ALL).end();++iter) {
        IVehicle* vehicle=*iter;
        if (!vehicle->IsActive()) continue;
        if (vehicle->GetVehicleClass().GetValue()!=VehicleClass::CHOPPER.GetValue()) continue;
        const UMath::Vector3& position=vehicle->GetPosition();
        const bVector3* camera_position=pCamera->GetPosition();
        const float rounded_x=static_cast<float>(static_cast<float>(position.z)-camera_position->x);
        const float unrounded_y=-static_cast<float>(position.x)-camera_position->y;
        const float unrounded_distance=std::sqrt(unrounded_y*unrounded_y+static_cast<float>(rounded_x)*rounded_x);
        const float f=static_cast<float>(unrounded_distance);
        if (unrounded_distance<40.0f) {
            bVector4 v_frequency=CameraNoiseChopperFrequency;
            const float intensity=(1.0f-static_cast<float>(f)*0.02500000037252903f)*f_scale;
            bVector4 v_magnitude;
            v_magnitude.x=static_cast<float>(CameraNoiseChopperAmplitude.x*intensity);
            v_magnitude.y=static_cast<float>(CameraNoiseChopperAmplitude.y*intensity);
            v_magnitude.z=static_cast<float>(CameraNoiseChopperAmplitude.z*intensity);
            v_magnitude.w=static_cast<float>(CameraNoiseChopperAmplitude.w*intensity);
            pCamera->SetNoiseFrequency1(&v_frequency);
            pCamera->SetNoiseAmplitude1(&v_magnitude);
            const float time=useWorldTimer?WorldTimer.GetSeconds():RealTimer.GetSeconds();
            pCamera->ApplyNoise(world_to_camera,time,1.0f);
        }
    }
}
#pragma optimize("", on)

#pragma optimize("y", off)
void CameraAnchor::Update(float elapsed,const bMatrix4& geometry,const bVector3& velocity,const bVector3&)
{
    const bVector3 position(geometry.v3.x, geometry.v3.y, geometry.v3.z, 0.0f);
    const float distance=PcDistanceVector3(&mGeomPos,&position);
    const float previousSpeed=mVelMag;
    mGeomRot=geometry;
    mGeomRot.v3.x=0.0f;
    mGeomRot.v3.y=0.0f;
    mGeomRot.v3.z=0.0f;
    mGeomPos.x=geometry.v3.x;
    mGeomPos.y=geometry.v3.y;
    mGeomPos.z=geometry.v3.z;
    mVelocity.x=velocity.x;
    mVelocity.y=velocity.y;
    mVelocity.z=velocity.z;
    mVelMag=std::sqrt(mVelocity.y*mVelocity.y+mVelocity.z*mVelocity.z+mVelocity.x*mVelocity.x);
    if (elapsed>0.0f && distance/elapsed<300.0f)
    {
        const bVector3 acceleration((mVelMag-previousSpeed)/elapsed, 0.0f, 0.0f, 0.0f);
        bMulMatrix(&mAccel,&mGeomRot,&acceleration);
    }
    else
    {
        mAccel.x=0.0f;
        mAccel.y=0.0f;
        mAccel.z=0.0f;
    }
}
#pragma optimize("", on)

void CameraAnchor::SetModel(int model)
{
    if (mModel==model) return;
    const CarTypeInfo* info=GetCarTypeInfoFromHash(static_cast<unsigned int>(model));
    const char* name=info?info->CarTypeName:"";
    mModel=model;
    mModelAttributes.ChangeWithDefault(Attrib::StringToLowerCaseKey(name));
}

#pragma optimize("y", off)
void CameraMover::IsoProjectionMatrix(bMatrix4* matrix,bVector3* eye,bVector3* target,bVector2* screenPosition)
{
    const bVector3 up(-matrix->v0.y, -matrix->v1.y, -matrix->v2.y, 0.0f);
    bMatrix4 centered,inverse;
    BuildGraphicsLookAtMatrix(&centered,eye,target,&up);
    eInvertTransformationMatrix(&inverse,&centered);
    bVector3 projected;
    eMulVector(&projected,&centered,target);
    projected.x-=projected.z*screenPosition->x;
    projected.y-=projected.z*screenPosition->y;
    bVector3 adjustedTarget;
    eMulVector(&adjustedTarget,&inverse,&projected);
    BuildGraphicsLookAtMatrix(matrix,eye,&adjustedTarget,&up);
}
#pragma optimize("", on)

#pragma optimize("y", off)
bool CameraMover::EnforceMinGapToWalls(WCollider*,bVector3* target,bVector3* eye,bVector4* adjustment)
{
    float fieldScale=static_cast<float>(pCamera->GetFieldOfView())*0.0000784737712820060551166534423828125f;
    if (fieldScale>1.0f)
    {
        if (fieldScale>1.5f) fieldScale=1.5f;
    }
    else fieldScale=1.0f;
    const bVector3 difference(target->x-eye->x, target->y-eye->y, target->z-eye->z, 0.0f);
    const float distance=std::sqrt(difference.z*difference.z+difference.y*difference.y+difference.x*difference.x);
    if (distance<0.001f) return false;
    const bVector3 direction(difference.x/distance, difference.y/distance, difference.z/distance, 0.0f);
    const bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    bVector3 lateral;
    PcCrossVector3(&lateral,&up,&direction);
    const float width=fieldScale*distance*0.44f;
    bVector3 edges[2];
    PcScaleAddVector3(&edges[0],&difference,&lateral,width);
    PcScaleAddVector3(&edges[1],&difference,&lateral,-width);
    float maximumPush=0.0f;
    bool collided=false;
    for (int edgeIndex=0;edgeIndex<2;++edgeIndex)
    {
        const bVector3& edge=edges[edgeIndex];
        bVector3 rayDirection;
        PcNormalizeVector3(&rayDirection,&edge);
        bVector3 end;
        PcScaleAddVector3(&end,eye,&rayDirection,-0.9f);
        const UMath::Vector4 ray[2]={{-target->y,target->z,target->x,1.0f},{-end.y,end.z,end.x,1.0f}};
        WCollisionMgr::WorldCollisionInfo collision;
        WCollisionMgr query(0,3);
        collided=query.CheckHitWorld(ray,collision,2)!=0;
        if (collided)
        {
            const bVector3 hit(collision.fCollidePt.z, -collision.fCollidePt.x, collision.fCollidePt.y, 0.0f);
            const float dot=collision.fNormal.y*direction.z-collision.fNormal.x*direction.y+collision.fNormal.z*direction.x;
            const float penetration=PcDistanceVector3(target,&end)-PcDistanceVector3(target,&hit);
            const float push=penetration*((1.0f-std::fabs(dot))*0.6f+1.0f);
            if (push>maximumPush) maximumPush=push;
        }
    }
    const float filtered=(maximumPush+fAccumulatedClearance)*0.5f;
    fAccumulatedClearance+=maximumPush-filtered;
    adjustment->x=0.0f;
    adjustment->y=0.0f;
    adjustment->z=0.0f;
    adjustment->w=0.0f;
    if (filtered>0.0f)
    {
        adjustment->x=direction.x*filtered;
        adjustment->y=direction.y*filtered;
        adjustment->z=direction.z*filtered;
    }
    return collided;
}
#pragma optimize("", on)

bool CameraMover::MinGapTopology(bMatrix4* matrix,bVector3* target)
{
    bMatrix4 cameraToWorld;
    eInvertTransformationMatrix(&cameraToWorld,matrix);
    bVector3 eye(cameraToWorld.v3.x, cameraToWorld.v3.y, cameraToWorld.v3.z, 0.0f);
    bVector3 center(eye.x*0.5f, eye.y*0.5f, eye.z*0.5f, 0.0f);
    PcScaleAddVector3(&center,&center,target,0.5f);
    float radius=(PcDistanceVector3(target,&eye)+1.0f)*0.5f;
    if (radius>24.9f) radius=24.9f;
    const UMath::Vector3 collisionCenter={-center.y,center.z,center.x};
    mCollider->Refresh(collisionCenter,radius,true);
    bVector4 adjustment={0.0f,0.0f,0.0f,0.0f};
    const bool adjusted=EnforceMinGapToWalls(mCollider,target,&eye,&adjustment);
    eye.x+=adjustment.x;
    eye.y+=adjustment.y;
    eye.z+=adjustment.z;
    const bool tunnel=AmIinATunnel(eGetView(ViewID,false),1)!=0;
    UMath::Vector3 position={-eye.y,eye.z,eye.x};
    if (!tunnel && eye.z<target->z+0.5f) position.y=target->z+0.5f;
    WWorldPos worldPosition(0.025f);
    worldPosition.FindClosestFace(mCollider,position,true);
    if (worldPosition.OnValidFace())
    {
        UMath::Vector3 normal;
        worldPosition.UNormal(&normal);
        const UMath::Vector4& vertex=worldPosition.FacePoint(0);
        const UMath::Vector3 planePoint={vertex.x,vertex.y,vertex.z};
        const float height=WWorldMath::GetPlaneY(normal,planePoint,position);
        if (eye.z<height+0.25f) eye.z=height+0.25f;
        if (tunnel && eye.z>height+4.5f) eye.z=height+4.5f;
    }
    bVector3 projected;
    eMulVector(&projected,matrix,target);
    if (projected.z<=0.0f) return false;
    bVector2 screenPosition(projected.x/projected.z, projected.y/projected.z);
    IsoProjectionMatrix(matrix,&eye,target,&screenPosition);
    if (!(adjusted)) return false;
    return true;
}

CameraAnchor::CameraAnchor(int model)
    : mVelMag(0.0f),mTopSpeed(0.0f),mModel(0),mWorldID(0),mSurface(SimSurface::kNull),
      mCollisionDamping(0.0f),mDrift(0.0f),mGroundCollision(0.0f),mObjectCollision(0.0f),
      mIsNosEngaged(false),mIsBrakeEngaged(false),mIsDragRace(false),mIsOverRev(false),
      mIsTouchingGround(false),mIsVehicleDestroyed(false),mIsGearChanging(false),
      mIsCloseToRoadBlock(false),mZoom(1.0f),mModelAttributes(0xEEC2271Au,0,0),
      mCameraInfoAttributes(0xEEC2271Au,0,0)
{
    mVelocity.x=mVelocity.y=mVelocity.z=0.0f;
    mGeomPos.x=mGeomPos.y=mGeomPos.z=0.0f;
    mDimension.x=mDimension.y=mDimension.z=0.0f;
    mAccel.x=mAccel.y=mAccel.z=0.0f;
    mPOV.Type=3;
    ApplyCameraInfo(0,1.0f);
    SetModel(model);
    mGeomRot.v0.x=1.0f;mGeomRot.v0.y=0.0f;mGeomRot.v0.z=0.0f;mGeomRot.v0.w=0.0f;
    mGeomRot.v1.x=0.0f;mGeomRot.v1.y=1.0f;mGeomRot.v1.z=0.0f;mGeomRot.v1.w=0.0f;
    mGeomRot.v2.x=0.0f;mGeomRot.v2.y=0.0f;mGeomRot.v2.z=1.0f;mGeomRot.v2.w=0.0f;
    mGeomRot.v3.x=0.0f;mGeomRot.v3.y=0.0f;mGeomRot.v3.z=0.0f;mGeomRot.v3.w=1.0f;
}

CameraAnchor::~CameraAnchor() {}

void CameraAnchor::ApplyCameraInfo(unsigned int index,float zoom)
{
    mPOV.Angle=static_cast<unsigned short>(static_cast<int>(
        static_cast<long double>(mCameraInfoAttributes.ANGLE(index))*65536.0L)/360);
    mPOV.Lag=mCameraInfoAttributes.LAG(index)/zoom;
    mPOV.Height=mCameraInfoAttributes.HEIGHT(index);
    mPOV.LatOffset=mCameraInfoAttributes.LATOFFSET(index);
    mPOV.Fov=static_cast<unsigned short>(static_cast<int>(
        static_cast<long double>(zoom)*mCameraInfoAttributes.FOV(index)*65536.0L)/360);
    mPOV.AllowTilting=mCameraInfoAttributes.TILTING(index);
    mPOV.Stiffness=mCameraInfoAttributes.STIFFNESS(index);
}

#pragma optimize("y", off)
POV* CameraAnchor::GetPov(int type)
{
    mPOV.Type=static_cast<short>(type);
    switch(type)
    {
    case 0: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Bumper()); break;
    case 1: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Hood()); break;
    case 2: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Close()); break;
    case 3: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Far()); break;
    case 4: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_SuperFar()); break;
    case 5: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Drift()); break;
    case 6: mCameraInfoAttributes.ChangeWithDefault(mModelAttributes.CameraInfo_Pursuit()); break;
    default:
        mPOV.Type=3;
        mCameraInfoAttributes.Change(Attrib::FindCollection(Attrib::Gen::camerainfo::ClassKey(),0xEEC2271Au));
        break;
    }
    const float zoom=mZoom>0.0f?mZoom:1.0f;
    ApplyCameraInfo(eGetCurrentViewMode()==EVIEWMODE_TWOH?1u:0u,zoom);
    return &mPOV;
}
#pragma optimize("", on)

#pragma optimize("y", off)
void CameraMover::ComputeBankedUpVector(bVector3* up,bVector3* eye,bVector3* target,unsigned short bank)
{
    bVector3 forward(target->x-eye->x, target->y-eye->y, target->z-eye->z, 0.0f);
    PcNormalizeVector3(&forward,&forward);
    bMatrix4 rotation;
    eCreateAxisRotationMatrix(&rotation,forward,bank);
    const bVector3 vertical(0.0f, 0.0f, 1.0f, 0.0f);
    eMulVector(up,&rotation,&vertical);
}
#pragma optimize("", on)

#include "../../bware/inc/bFunk.hpp"
#include "../Gameplay/GManager.h"
#include "../Gameplay/GRaceStatus.h"
#include "../World/TrackStreamer.hpp"
#include "../Interfaces/simactivities/INIS.h"
#include <cstdlib>

int JR2ServerExists;
volatile int LastUpdateTimeJR2;
extern int nisPreloading;

void UpdateCameraMovers(float dT)
{
    for (int view_id=0;view_id<24;++view_id)
        if (CameraMover* m=eViews[view_id].GetCameraMover()) m->Update(dT);
    if (!WeHaveCheckedIfJR2ServerExists)
    {
        JR2ServerExists=bFunkDoesServerExist("JR2Server");
        WeHaveCheckedIfJR2ServerExists=1;
    }
    Camera* camera=eViews[1].GetCamera();
    if (JR2ServerExists && camera && std::abs(RealTime-LastUpdateTimeJR2)>16)
    {
        LastUpdateTimeJR2=RealTime;
        camera->CommunicateWithJollyRancher(const_cast<char*>("SpeedCam"));
    }
    if (GManager::Exists() && GManager::Get().GetIsWarping()) return;
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetIsScriptWaitingForLoading()) return;

    bool set_any_positions=false;
    for (int view_id=1;view_id<=2;++view_id)
    {
        eView& view=eViews[view_id];
        if (!view.IsActive() || !view.GetCameraMover()) continue;
        if (!set_any_positions)
        {
            set_any_positions=true;
            TheTrackStreamer.ClearStreamingPositions();
        }
        Camera* viewCamera=view.GetCamera();
        bVector3 pos=*viewCamera->GetPosition();
        bVector3 vel=*viewCamera->GetVelocityPosition();
        bVector3 dir=*viewCamera->GetDirection();
        if (nisPreloading)
        {
            if (INIS* activity=INIS::Get())
            {
                const UMath::Vector3& start=*activity->GetStartCameraLocation();
                pos.x=start.z;
                pos.y=-start.x;
                pos.z=start.y;
            }
            vel.x=0.0f;
            vel.y=0.0f;
            dir.x=0.0f;
            dir.y=0.0f;
            dir.z=vel.z;
        }
        TheTrackStreamer.PredictStreamingPosition(view_id==2,&pos,&vel,&dir,
            view.GetCameraMover()->GetType()==CM_DRIVE_CUBIC);
    }
}

#include "../Interfaces/IBody.h"

#pragma optimize("y", off)
bVector3* CameraMover::DutchAroundCar(bVector3* pCarPos,bVector3* pCarVelocity)
{
    static bVector3 adjustment;
    adjustment.x=adjustment.y=adjustment.z=0.0f;
    for (CameraAI::Avoidables::iterator iter=TheAvoidables->begin();iter!=TheAvoidables->end();++iter)
    {
        IBody* car=*iter;
        UMath::Matrix4 transform;
        car->GetTransform(transform);
        const bMatrix4 source={{transform.v0.x,transform.v0.y,transform.v0.z,transform.v0.w},
            {transform.v1.x,transform.v1.y,transform.v1.z,transform.v1.w},
            {transform.v2.x,transform.v2.y,transform.v2.z,transform.v2.w},
            {transform.v3.x,transform.v3.y,transform.v3.z,transform.v3.w}};
        bMatrix4 graphics;
        bConvertFromBond(graphics,source);
        bVector3 delta(graphics.v3.x-pCarPos->x, graphics.v3.y-pCarPos->y, graphics.v3.z-pCarPos->z, 0.0f);
        const float distanceSquared=delta.z*delta.z+delta.x*delta.x+delta.y*delta.y;
        if (!(distanceSquared>0.64000004529953f && distanceSquared<49.0f)) continue;
        PcNormalizeVector3(&delta,&delta);
        bVector3 direction;
        PcNormalizeVector3(&direction,pCarVelocity);
        const float ahead=delta.z*direction.z+delta.x*direction.x+delta.y*direction.y;
        if (!(ahead>0.5f)) continue;
        float distanceStrength=4.840000152587891f/distanceSquared;
        if (distanceStrength>0.0f)
        {
            if (1.0f<distanceStrength) distanceStrength=1.0f;
        }
        else distanceStrength=0.0f;
        UMath::Vector3 bodyVelocity;
        car->GetLinearVelocity(bodyVelocity);
        const bVector3 graphicsVelocity(bodyVelocity.z, -bodyVelocity.x, bodyVelocity.y, 0.0f);
        float relativeStrength=(PcDistanceVector3(pCarVelocity,&graphicsVelocity)-15.0f)*0.0117647061124444f;
        if (relativeStrength>0.0f)
        {
            if (1.0f<relativeStrength) relativeStrength=1.0f;
        }
        else relativeStrength=0.0f;
        bVector3 otherDirection;
        PcNormalizeVector3(&otherDirection,&graphicsVelocity);
        PcNormalizeVector3(&direction,pCarVelocity);
        const float alignment=otherDirection.z*direction.z+otherDirection.y*direction.y+otherDirection.x*direction.x;
        const float opposing=alignment<0.0f?-alignment:0.0f;
        PcScaleAddVector3(&adjustment,&adjustment,&delta,(relativeStrength+opposing)*distanceStrength);
    }
    return &adjustment;
}
#pragma optimize("", on)

static bVector4 CameraNoiseTerrainAmplitude={0.007000000216066837f,0.009999999776482582f,0.30000001192092896f,0.4000000059604645f};
static bVector4 CameraNoiseTerrainFrequency={3.0f,5.0f,7.0f,5.5f};
static bVector4 CameraNoiseSpeedAmplitude={0.029999999329447746f,0.02500000037252903f,0.6800000071525574f,0.2800000011920929f};
static bVector4 CameraNoiseSpeedFrequency={1.7999999523162842f,2.0f,2.125f,2.0f};
static bVector4 CameraSpeedNoiseData[5]={
    {0.0f,0.0f,0.6000000238418579f,1.0f},
    {0.004999999888241291f,0.5f,1.100000023841858f,1.100000023841858f},
    {0.029999999329447746f,0.800000011920929f,1.2000000476837158f,1.2000000476837158f},
    {0.07000000029802322f,1.0f,1.2999999523162842f,1.2999999523162842f},
    {0.019999999552965164f,1.0f,1.0f,1.399999976158142f}
};

template<> void tTable<bVector4>::Blend(bVector4* result,bVector4* next,bVector4* current,float amount)
{
    const bVector4 scaled={amount*next->x,amount*next->y,amount*next->z,amount*next->w};
    const float remaining=1.0f-amount;
    result->x=scaled.x+remaining*current->x;
    result->y=scaled.y+remaining*current->y;
    result->z=scaled.z+remaining*current->z;
    result->w=scaled.w+remaining*current->w;
}

void CameraMover::TerrainVelocityNoise(bMatrix4* world_to_camera,CameraAnchor* p_car,float f_speed_scale,float f_terrain_scale)
{
    if (!p_car) return;
    tTable<bVector4> speedNoiseTable(CameraSpeedNoiseData,5,0.0f,80.0f);
    bVector4 speedNoise;
    speedNoiseTable.GetValue(&speedNoise,p_car->GetVelocityMagnitude());
    float f_speed_magnitude=speedNoise.x*f_speed_scale;
    float f_speed_frequency=speedNoise.z;
    const float f_road_noise_amplitude=p_car->mSurface.CAMERA_NOISE(0);
    const float f_road_noise_grid_spacing_inverse=p_car->mSurface.CAMERA_NOISE(1);
    float f_terrain_magnitude=speedNoise.y*f_road_noise_amplitude*f_terrain_scale;
    const float f_terrain_frequency=speedNoise.w*f_road_noise_grid_spacing_inverse;
    if (p_car->IsDragRace()) f_speed_magnitude*=1.5f;
    if (p_car->GetVelocityMagnitude()>5.0f)
    {
        const bVector3& forward=*p_car->GetForwardVector();
        const bVector3& acceleration=*p_car->GetAcceleration();
        float accel=forward.x*acceleration.x+forward.y*acceleration.y+forward.z*acceleration.z;
        if (accel>0.0f)
        {
            if (20.0f<accel) accel=20.0f;
        }
        else accel=0.0f;
        const float amount=accel*0.05000000074505806f;
        f_speed_magnitude+=0.15000000596046448f*amount;
        f_speed_frequency+=(0.5f-speedNoise.z)*amount;
    }
    if (p_car->IsOverRev())
    {
        f_speed_magnitude+=0.15000000596046448f;
        f_speed_frequency*=0.699999988079071f;
    }
    if (p_car->IsNosEngaged() && p_car->GetVelocityMagnitude()>5.0f)
    {
        f_speed_magnitude=0.30000001192092896f;
        f_speed_frequency=2.0f;
    }
    if (p_car->IsBrakeEngaged() && p_car->GetVelocityMagnitude()>5.0f)
    {
        f_speed_magnitude=0.30000001192092896f;
        f_speed_frequency=5.0f;
    }
    if (!OutsidePOV())
    {
        f_speed_magnitude*=0.25f;
        f_terrain_magnitude*=0.25f;
    }
    pCamera->SetNoiseFrequency1(CameraNoiseSpeedFrequency.x*f_speed_frequency,CameraNoiseSpeedFrequency.y*f_speed_frequency,
        CameraNoiseSpeedFrequency.z*f_speed_frequency,CameraNoiseSpeedFrequency.w*f_speed_frequency);
    pCamera->SetNoiseAmplitude1(CameraNoiseSpeedAmplitude.x*f_speed_magnitude,CameraNoiseSpeedAmplitude.y*f_speed_magnitude,
        CameraNoiseSpeedAmplitude.z*f_speed_magnitude,CameraNoiseSpeedAmplitude.w*f_speed_magnitude);
    pCamera->SetNoiseFrequency2(CameraNoiseTerrainFrequency.x*f_terrain_frequency,CameraNoiseTerrainFrequency.y*f_terrain_frequency,
        CameraNoiseTerrainFrequency.z*f_terrain_frequency,CameraNoiseTerrainFrequency.w*f_terrain_frequency);
    pCamera->SetNoiseAmplitude2(CameraNoiseTerrainAmplitude.x*f_terrain_magnitude,CameraNoiseTerrainAmplitude.y*f_terrain_magnitude,
        CameraNoiseTerrainAmplitude.z*f_terrain_magnitude,CameraNoiseTerrainAmplitude.w*f_terrain_magnitude);
    pCamera->ApplyNoise(world_to_camera,static_cast<float>(WorldTimer.GetPackedTime())*0.0002500000118743628f,1.0f);
}

#pragma optimize("y", off)
float CameraMover::AdjustHeightAroundCar(const bVector3* position,bVector3*,bVector3*)
{
    for (CameraAI::Avoidables::iterator iter=TheAvoidables->begin();iter!=TheAvoidables->end();++iter)
    {
        IBody* car=*iter;
        UMath::Matrix4 transform;
        car->GetTransform(transform);
        const bMatrix4 source={{transform.v0.x,transform.v0.y,transform.v0.z,transform.v0.w},
            {transform.v1.x,transform.v1.y,transform.v1.z,transform.v1.w},
            {transform.v2.x,transform.v2.y,transform.v2.z,transform.v2.w},
            {transform.v3.x,transform.v3.y,transform.v3.z,transform.v3.w}};
        bMatrix4 graphics;
        bConvertFromBond(graphics,source);
        const bVector3 delta(graphics.v3.x-position->x, graphics.v3.y-position->y, graphics.v3.z-position->z, 0.0f);
        UMath::Vector3 dimension;
        car->GetDimension(dimension);
        const float x=dimension.x+0.8500000238418579f;
        const float z=dimension.z+0.8500000238418579f;
        const float height=dimension.y+0.8500000238418579f;
        const float xSquared=x*x,zSquared=z*z;
        const float radius=std::sqrt(xSquared+zSquared);
        if (!(radius*radius>delta.x*delta.x+delta.y*delta.y && 2.0f*height>std::fabs(delta.z))) continue;
        bMatrix4 inverse;
        eInvertTransformationMatrix(&inverse,&graphics);
        bVector3 localEye;
        eMulVector(&localEye,&inverse,position);
        const float localXSquared=localEye.x*localEye.x,localYSquared=localEye.y*localEye.y;
        const float profile=localYSquared*localYSquared/(xSquared*xSquared)+localXSquared*localXSquared/(zSquared*zSquared);
        if (!(profile<1.0f)) continue;
        const float roof=std::sqrt(std::sqrt(1.0f-profile))*height;
        if (!(roof>localEye.z)) continue;
        localEye.z=roof;
        bVector3 worldRoof;
        eMulVector(&worldRoof,&graphics,&localEye);
        const float lift=worldRoof.z-position->z;
        return lift>radius?0.0f:lift;
    }
    return 0.0f;
}
#pragma optimize("", on)

#pragma optimize("y", off)
bool CameraMover::MinGapCars(bMatrix4* pMatrix,bVector3* pCarPos,bVector3* pCarVelocity)
{
    bMatrix4 inverse;
    eInvertTransformationMatrix(&inverse,pMatrix);
    bVector3 eye(inverse.v3.x, inverse.v3.y, inverse.v3.z, 0.0f);
    const float old_z=eye.z;
    bool ret=false;
    int i=0;
    for (;;)
    {
        const float adjust=AdjustHeightAroundCar(&eye,pCarPos,pCarVelocity);
        if (i>=16 || !(adjust>0.0f)) break;
        eye.z+=adjust;
        ++i;
        ret=true;
        AdjustHeightAroundCar(&eye,pCarPos,pCarVelocity);
    }
    float current_adjust=eye.z-old_z;
    const float forwardDot=vSavedForward.x*pMatrix->v0.x+vSavedForward.y*pMatrix->v0.y+vSavedForward.z*pMatrix->v0.z;
    vSavedForward.x=pMatrix->v0.x;
    vSavedForward.y=pMatrix->v0.y;
    vSavedForward.z=pMatrix->v0.z;
    const float planarSpeed=std::sqrt(pCarVelocity->x*pCarVelocity->x+pCarVelocity->y*pCarVelocity->y);
    if (planarSpeed<1.0f && forwardDot>0.8999999761581421f && current_adjust<fSavedAdjust) current_adjust=fSavedAdjust;
    fSavedAdjust=current_adjust;
    const float average=(current_adjust+fAccumulatedAdjust)*0.5f;
    fAccumulatedAdjust+=current_adjust-average;
    eye.z=old_z+average;
    bVector3 projected;
    eMulVector(&projected,pMatrix,pCarPos);
    if (projected.z<=0.0f) return false;
    bVector2 screenPosition(projected.x/projected.z, projected.y/projected.z);
    IsoProjectionMatrix(pMatrix,&eye,pCarPos,&screenPosition);
    return ret;
}
#pragma optimize("", on)
