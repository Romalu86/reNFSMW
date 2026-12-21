#include "../../camera/CameraMover.hpp"

// PC 0046B730 | PS2 GetTarget__19TrackCopCameraMover
bVector3* TrackCopCameraMover::GetTarget()
{ return CarToFollow?CarToFollow->GetGeometryPosition():pCamera->GetTarget(); }

#pragma bss_seg(".bss$011")
bool TrackCopCameraMover_IdleSim; // Original raw0096F854, native00911092.
#pragma bss_seg(MW_ZERO_SECTION)


Bezier::Bezier()
{
    pControlPoints=0;
    mBasis.v0.x=1.0f; mBasis.v0.y=-3.0f; mBasis.v0.z=3.0f; mBasis.v0.w=-1.0f;
    mBasis.v1.x=0.0f; mBasis.v1.y=3.0f; mBasis.v1.z=-6.0f; mBasis.v1.w=3.0f;
    mBasis.v2.x=0.0f; mBasis.v2.y=0.0f; mBasis.v2.z=3.0f; mBasis.v2.w=-3.0f;
    mBasis.v3.x=0.0f; mBasis.v3.y=0.0f; mBasis.v3.z=0.0f; mBasis.v3.w=1.0f;
}


void Bezier::GetPoint(bVector3* pPoint,float parameter)
{
    if (!pControlPoints) return;
    bVector4 t,tb;
    const long double u=1.0L-parameter;
    t.z=static_cast<float>(u);
    t.y=static_cast<float>(static_cast<float>(t.z)*u);
    t.x=static_cast<float>(u*t.y);
    t.w=1.0f;
    bMulMatrix(&tb,&mBasis,&t);
    bMulMatrix(reinterpret_cast<bVector4*>(pPoint),pControlPoints,&tb);
}


TrackCopCameraMover::TrackCopCameraMover(int view_id,CameraAnchor* car,bool focus_effects)
    : CameraMover(view_id,CM_TRACK_COP),ZoomSplineParam(0.0f),EyeSplineParam(0.0f),LookSplineParam(0.0f),CarToFollow(car),FocalDistCubic(1,1.0f),FocusEffects(focus_effects),bRenderCarPOV(true)
{
    Init();
}


TrackCopCameraMover::~TrackCopCameraMover()
{
    TrackCopCameraMover_IdleSim=false;
    pCamera->SetSimTimeMultiplier(1.0f);
    pCamera->SetFocalDistance(0.0f);
    pCamera->SetDepthOfField(0.0f);
    pCamera->ClearVelocity();
}

#include "../CameraAI.hpp"
#include "../../AI/AITarget.h"
#include "../../Interfaces/simables/IVehicle.h"
#include "../../Interfaces/simables/IAI.h"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/hud/FEPkg_Hud.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"
namespace VehicleClass { extern const UCrc32 CAR; }

#pragma inline_depth(0)
bool TrackCopCameraMover::FindPursuitVehiclePosition(bVector3* copPos)
{
    float minDist=300.0f;
    for (IVehicle** iter=IVehicle::GetList(VEHICLE_AICOPS).begin();
         iter!=IVehicle::GetList(VEHICLE_AICOPS).end();++iter)
    {
        IVehicle* p_car=*iter;
        if (!p_car || !p_car->IsActive() || p_car->GetVehicleClass()!=VehicleClass::CAR) continue;
        IVehicleAI* ai=p_car->PcQueryInterface<IVehicleAI>();
        if (!ai) continue;
        AITarget* p_target=ai->GetTarget();
        if (!p_target || !p_target->IsValid() || !p_target->GetSimable() ||
            p_target->GetSimable()->GetWorldID()!=CarToFollow->GetWorldID()) continue;
        IPursuitAI* pursuit=p_car->PcQueryInterface<IPursuitAI>();
        if (!pursuit || !pursuit->GetInPursuit() || !(pursuit->GetTimeSinceTargetSeen()<=0.0f)) continue;
        const UMath::Vector3& vehiclePosition=p_car->GetPosition();
        const bVector3 candidate(vehiclePosition.z, -vehiclePosition.x, vehiclePosition.y, 0.0f);
        if (IsSomethingInBetween(pCamera->GetPosition(),&candidate)) continue;
        const float distance=PcDistanceVector3(CarToFollow->GetGeometryPosition(),&candidate);
        if (distance<minDist)
        {
            minDist=distance;
            copPos->x=candidate.x;
            copPos->y=candidate.y;
            copPos->z=candidate.z;
        }
    }
    return minDist<300.0f;
}
#pragma inline_depth()

#pragma inline_depth(0)
void TrackCopCameraMover::Init()
{
    TrackCopCameraMover_IdleSim=true;
    HideEverySingleHud();
    const bVector3& eye=*pCamera->GetPosition();
    const bVector3& look=*pCamera->GetTarget();
    const bVector4 eyeStart={eye.x,eye.y,eye.z,0.0f};
    const bVector4 lookStart={look.x,look.y,look.z,0.0f};
    EyeVerts.v0=EyeVerts.v1=EyeVerts.v2=EyeVerts.v3=eyeStart;
    LookVerts.v0=LookVerts.v1=LookVerts.v2=LookVerts.v3=lookStart;

    bVector3 pursuitPosition;
    const bool copFound=FindPursuitVehiclePosition(&pursuitPosition);
    if (copFound)
    {
        const bVector3 previousOffset(eye.x-look.x, eye.y-look.y, eye.z-look.z, 0.0f);
        const float previousDistance=std::sqrt(previousOffset.x*previousOffset.x+
            previousOffset.z*previousOffset.z+previousOffset.y*previousOffset.y);
        const bVector3 relative(look.x-pursuitPosition.x, look.y-pursuitPosition.y, look.z-pursuitPosition.z, 0.0f);
        float horizontalDistance=std::sqrt(relative.x*relative.x+relative.y*relative.y);
        if (horizontalDistance<0.10000000149011612f) horizontalDistance=0.10000000149011612f;
        const float reciprocal=1.0f/horizontalDistance;
        bVector3 nextOffset(relative.x*reciprocal*5.0f, relative.y*reciprocal*5.0f, 0.0f, 0.0f);
        float height=relative.z>previousOffset.z?relative.z:previousOffset.z;
        if (2.25f<height) height=2.25f;
        nextOffset.z=height+0.25f;
        const bVector3 nextEye(look.x+nextOffset.x, look.y+nextOffset.y, look.z+nextOffset.z, 0.0f);
        const float nextDistance=std::sqrt(nextOffset.y*nextOffset.y+nextOffset.x*nextOffset.x+nextOffset.z*nextOffset.z);
        const float cosine=(previousOffset.y*nextOffset.y+previousOffset.z*nextOffset.z+
            previousOffset.x*nextOffset.x)/(nextDistance*previousDistance);
        if (cosine<0.0f)
        {
            float bend=(1.0f-cosine)*0.5f;
            if (previousOffset.x*nextOffset.y-previousOffset.y*nextOffset.x<0.0f) bend=-bend;
            const bVector3 eyeControl(eye.x-previousOffset.y*bend, eye.y+previousOffset.x*bend, eye.z, 0.0f);
            const bVector3 nextControl(nextEye.x+nextOffset.y*bend, nextEye.y-nextOffset.x*bend, nextEye.z, 0.0f);
            if (!IsSomethingInBetween(&eyeControl,&look) && !IsSomethingInBetween(&nextControl,&look))
            {
                { const bVector4 value = {eyeControl.x,eyeControl.y,eyeControl.z,0.0f}; EyeVerts.v1 = value; }
                { const bVector4 value = {nextControl.x,nextControl.y,nextControl.z,0.0f}; EyeVerts.v2 = value; }
                { const bVector4 value = {nextEye.x,nextEye.y,nextEye.z,0.0f}; EyeVerts.v3 = value; }
            }
        }
        { const bVector4 value = {pursuitPosition.x,pursuitPosition.y,pursuitPosition.z,0.0f}; LookVerts.v3 = value; }
    }
    EyeSpline.SetControlPoints(&EyeVerts);
    LookSpline.SetControlPoints(&LookVerts);
    const bVector3 lastEye(EyeVerts.v3.x, EyeVerts.v3.y, EyeVerts.v3.z, 0.0f);
    const bVector3 lastLook(LookVerts.v3.x, LookVerts.v3.y, LookVerts.v3.z, 0.0f);
    float distance=PcDistanceVector3(&lastEye,&lastLook);
    if (distance<1.0f) distance=1.0f;
    unsigned short fov=static_cast<unsigned short>(bATan(distance,3.0f)*2);
    const float currentDegrees=pCamera->GetFieldOfView()*0.0054931640625f;
    float desiredDegrees=currentDegrees;
    if (fov)
    {
        if (fov<=1000) fov=1000;
        else if (fov>13100) fov=13100;
        desiredDegrees=fov*0.0054931640625f;
    }
    { const bVector4 value = {currentDegrees,currentDegrees,currentDegrees,0.0f}; ZoomVerts.v0=ZoomVerts.v1=ZoomVerts.v2 = value; }
    { const bVector4 value = {desiredDegrees,desiredDegrees,desiredDegrees,0.0f}; ZoomVerts.v3 = value; }
    ZoomSpline.SetControlPoints(&ZoomVerts);

    FocalDistCubic.duration=0.41999998688697815f;
    FocalDistCubic.flags=1;
    int focalError=static_cast<int>(bRandom(19))+26;
    if (bRandom(2)) focalError=-focalError;
    FocalDistCubic.Val=static_cast<float>(focalError);
    if (FocalDistCubic.Val!=FocalDistCubic.ValDesired) FocalDistCubic.state=2;
    FocalDistCubic.ValDesired=0.0f;
    if (FocalDistCubic.Val!=0.0f) FocalDistCubic.state=2;
    if (!FocusEffects)
    {
        pCamera->SetFocalDistance(0.0f);
        pCamera->SetDepthOfField(0.0f);
    }
    if (!copFound) CameraAI::MaybeKillPursuitCam(CarToFollow->GetWorldID());
}
#pragma inline_depth()

#pragma inline_depth(0)
void TrackCopCameraMover::Update(float dT)
{
    if (FEManager::Get() && FEManager::ShouldPauseSimulation(true)) return;
    EyeSplineParam+=dT*1.274999976158142f;
    if (EyeSplineParam>1.0f) EyeSplineParam=1.0f;
    bVector3 eye;
    EyeSpline.GetPoint(&eye,EyeSplineParam);
    const float lookStep=dT*0.7649999856948853f;
    LookSplineParam+=lookStep;
    if (LookSplineParam>1.0f) LookSplineParam=1.0f;
    bVector3 look;
    LookSpline.GetPoint(&look,LookSplineParam);
    ZoomSplineParam+=lookStep;
    if (ZoomSplineParam>1.0f) ZoomSplineParam=1.0f;
    bVector3 zoom;
    ZoomSpline.GetPoint(&zoom,ZoomSplineParam);
    const int angle=static_cast<int>(static_cast<long long>(static_cast<float>(zoom.y)*65536.0f));
    pCamera->SetFieldOfView(static_cast<unsigned short>(angle/360));

    bVector3 delta(eye.x-look.x, eye.y-look.y, eye.z-look.z, 0.0f);
    float distance=std::sqrt(delta.z*delta.z+delta.y*delta.y+delta.x*delta.x);
    if (distance<1.0f) distance=1.0f;
    const float reciprocal=1.0f/distance;
    delta.x*=reciprocal; delta.y*=reciprocal; delta.z*=reciprocal;
    const bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    bVector3 side;
    PcCrossVector3(&side,&delta,&up);
    side.x*=0.0f; side.y*=0.0f; side.z*=0.0f;
    look.x+=side.x;
    look.y+=side.y;
    bVector3 offset(0.0f, 0.0f, 0.0f, 0.0f);
    eMulVector(&offset,CarToFollow->GetGeometryOrientation(),&offset);
    look.x+=offset.x; look.y+=offset.y; look.z+=offset.z;
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&eye,&look,&up);
    distance=PcDistanceVector3(CarToFollow->GetGeometryPosition(),&eye);
    pCamera->SetTargetDistance(distance);
    FocalDistCubic.dValDesired=FocalDistCubic.Val*6.269999980926514f;
    cPoint::SplineSeek(&FocalDistCubic,dT,0.0f,0.0f);
    float focal_dist=distance+FocalDistCubic.Val;
    if (focal_dist<2.0f) focal_dist=2.0f;
    if (FocusEffects)
    {
        pCamera->SetFocalDistance(focal_dist+FocalDistCubic.Val);
        pCamera->SetDepthOfField(7.5f);
    }
    pCamera->SetCameraMatrix(matrix,dT);
}
#pragma inline_depth()
