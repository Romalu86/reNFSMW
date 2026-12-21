#include "../../camera/CameraMover.hpp"

// PC 0046AE40 | PS2 bClamp__FP8bVector3PC8bVector3T1
bVector3* bClamp(bVector3* dest,const bVector3* pMin,const bVector3* pMax)
{
    const float x = bMath::Clamp(dest->x, pMin->x, pMax->x);
    const float y = bMath::Clamp(dest->y, pMin->y, pMax->y);
    const float z = bMath::Clamp(dest->z, pMin->z, pMax->z);
    dest->x=x; dest->y=y; dest->z=z;
    return dest;
}

// PC 0046AF00 | PS2 OutsidePovType__Fi
bool OutsidePovType(int nType)
{ return nType==2 || nType==3 || nType==4 || nType==6 || nType==5; }

// PC 0046AF30 | PS2 RenderCarPovType__Fib
bool RenderCarPovType(int nType,bool bLookBack)
{
    return nType == 2 || nType == 3 || nType == 4 ||
           (nType == 1 && !bLookBack) || nType == 6 || nType == 5;
}

// PC 0046AF90 | PS2 MinDistToWall__16CubicCameraMover
float CubicCameraMover::MinDistToWall()
{ return 0.7f; }

// PC 0046AFA0 | PS2 OutsidePOV__16CubicCameraMover
bool CubicCameraMover::OutsidePOV()
{ return OutsidePovType(nPovTypeUsed); }

// PC 0046AFD0 | PS2 RenderCarPOV__16CubicCameraMover
bool CubicCameraMover::RenderCarPOV()
{ return RenderCarPovType(nPovTypeUsed,bLookBack); }

// PC 0046B050 | PS2 SetPovType__16CubicCameraMoveri
void CubicCameraMover::SetPovType(int pov_type)
{
    if (pov_type != nPovTypeUsed)
    {
        const bool old_outside = OutsidePovType(nPovTypeUsed);
        bSnapNext |= !(OutsidePovType(pov_type) && old_outside);
        nPovType = pov_type;
    }
}

// PC 0046B0C0 | PS2 ResetState__16CubicCameraMover
void CubicCameraMover::ResetState()
{
    pUp->Snap(); pFov->Snap(); pEye->Snap(); pLook->Snap(); pForward->Snap();
    pCamera->ClearVelocity();
    vCameraImpcat.y=0.0f; vCameraImpcat.x=0.0f;
    vCameraImpcatTimer.y=0.0f; vCameraImpcatTimer.x=0.0f;
}

#include "../../Misc/Table.hpp"
// Original mutable globals FDR4 00958838/0095882C; PC data008EDE54/008EE0CC.
#pragma data_seg(push, ".data$451")
float CameraAccelerationCurve[5]={-1.0f,-0.1f,0.0f,0.1f,1.0f};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$W62")
bVector2 CameraSpeedHugData[5]= {bVector2(1.0f, 1.0f),bVector2(1.0f, 1.0f),bVector2(1.02f, 1.0f),bVector2(1.125f, 1.0f),bVector2(1.2f, 1.0f)};
#pragma data_seg(pop)


void CubicCameraMover::CameraAccelCurve(bVector3* pAccel)
{
    tTable<float> accel_table(CameraAccelerationCurve,5,-30.0f,30.0f);
    accel_table.GetValue(&pAccel->x,pCar->GetAcceleration()->x);
    accel_table.GetValue(&pAccel->y,pCar->GetAcceleration()->y);
    accel_table.GetValue(&pAccel->z,pCar->GetAcceleration()->z);
    pAccel->x=static_cast<float>(static_cast<float>(pAccel->x)*30.0f);
    pAccel->y=static_cast<float>(static_cast<float>(pAccel->y)*30.0f);
    pAccel->z=static_cast<float>(static_cast<float>(pAccel->z)*30.0f);
}


void CubicCameraMover::CameraSpeedHug(bVector3* pEyeOffset)
{
    CameraAnchor* anchor=pCar;
    float top_speed=anchor->GetTopSpeed();
    if (top_speed<=0.0f) return;
    tTable<bVector2> speed_table(CameraSpeedHugData,5,0.0f,top_speed);
    bVector2 v_speed_hug;
    speed_table.GetValue(&v_speed_hug,anchor->GetVelocityMagnitude());
    pEyeOffset->x=static_cast<float>(static_cast<float>(v_speed_hug.x)*pEyeOffset->x);
    pEyeOffset->z=static_cast<float>(static_cast<float>(v_speed_hug.y)*pEyeOffset->z);
}

// Native PC0046AF70..0046AF8C, the extra PC bool virtual slot+40.
// Private descriptive spelling; original PS2 class has no corresponding slot.
bool CubicCameraMover::RenderDashboard()
{
    return nPovTypeUsed==1 && !bLookBack;
}

#include "../../Misc/Timer.hpp"
#include "../../ecstasy/eMath.hpp"

#include "CubicTweaks.hpp"

void CubicCameraMover::SetSnapNext()
{
    if (smoothTransitionSeconds<=0.0f) bSnapNext=true;
    bFirstTime=true;
}

CubicCameraMover::~CubicCameraMover()
{
    delete pUp;
    delete pFov;
    delete pEye;
    delete pLook;
    delete pForward;
    delete pAvgAccel;
}

CubicCameraMover::CubicCameraMover(int nView,CameraAnchor* p_car,int pov_type,bool smooth,
    bool disable_lag,bool look_back,bool perfect_focus)
    : CameraMover(nView,CM_DRIVE_CUBIC),pCar(p_car),nPovType(pov_type),nPovTypeUsed(pov_type),
      bAccelLag(!disable_lag),bLookBack(look_back),bSnapNext(false),bPerfectFocus(perfect_focus),bFirstTime(true),
      tLastGrounded(WorldTimer-Timer(8000)),tLastUnderVehicle(WorldTimer-Timer(6400)),
      tLastGearChange(WorldTimer-Timer(6000)),smoothTransitionSeconds(0.0f)
{
    POV* pov=pCar->GetPov(nPovType);
    CubicPovData data;
    aCubicPovTables[nPovType].GetValue(&data,0.0f);
    pFov=new tCubic1D(1,data.fFovDuration);
    pEye=new tCubic3D(1,data.fEyeDuration);
    pLook=new tCubic3D(1,data.fLookDuration);
    pForward=new tCubic3D(1,&data.vForwardDuration);
    pUp=new tCubic3D(1,&data.vForwardDuration);
    pAvgAccel=new tAverage<bVector3>(5);
    bMatrix4 space,inverse;
    SetDesired(&space,pov,&data,true);
    eInvertTransformationMatrix(&inverse,&space);
    if (bLookBack)
    {
        inverse.v0.x=-inverse.v0.x; inverse.v0.y=-inverse.v0.y;
        inverse.v1.x=-inverse.v1.x; inverse.v1.y=-inverse.v1.y;
        inverse.v2.x=-inverse.v2.x; inverse.v2.y=-inverse.v2.y;
        inverse.v3.x=-inverse.v3.x; inverse.v3.y=-inverse.v3.y;
    }
    FovCubicInit(pFov);
    EyeCubicInit(pEye,&inverse,pCar->GetVelocity());
    LookCubicInit(pLook,&inverse,pCar->GetVelocity());
    bVector3 currentEye,currentLook,desiredEye,desiredLook;
    pEye->GetVal(&currentEye);
    pLook->GetVal(&currentLook);
    pEye->GetValDesired(&desiredEye);
    pLook->GetValDesired(&desiredLook);
    const bVector3 eyeChange(desiredEye.x-currentEye.x, desiredEye.y-currentEye.y, desiredEye.z-currentEye.z, 0.0f);
    bVector3 currentDirection(currentLook.x-currentEye.x, currentLook.y-currentEye.y, currentLook.z-currentEye.z, 0.0f);
    bVector3 desiredDirection(desiredLook.x-desiredEye.x, desiredLook.y-desiredEye.y, desiredLook.z-desiredEye.z, 0.0f);
    PcNormalizeVector3(&currentDirection,&currentDirection);
    PcNormalizeVector3(&desiredDirection,&desiredDirection);
    vSavedEye.x=vSavedEye.y=vSavedEye.z=0.0f;
    vCameraImpcat.x=vCameraImpcat.y=0.0f;
    vCameraImpcatTimer.x=vCameraImpcatTimer.y=0.0f;
    const float changeDistance=std::sqrt(eyeChange.z*eyeChange.z+eyeChange.y*eyeChange.y+eyeChange.x*eyeChange.x);
    const float directionDot=currentDirection.z*desiredDirection.z+currentDirection.y*desiredDirection.y+
        currentDirection.x*desiredDirection.x;
    if (smooth && !(changeDistance>50.0f) && !(directionDot<-0.8999999761581421f))
        smoothTransitionSeconds=1.0f;
    else
    {
        pUp->Snap();
        pFov->Snap();
        pEye->Snap();
        pLook->Snap();
    }
}

bVector2 aDriftData[2]= {bVector2(8.0f, 0.0f),bVector2(13.0f, 1.0f)};
Graph gDriftSpeed(aDriftData,2);

void CubicCameraMover::SetForward(POV* pov,bool bSnap)
{
    const volatile float groundBlendRate = 0.5f;
    if (pov && OutsidePovType(pov->Type))
    {
        bVector3 direction=*pCar->GetVelocity();
        const bVector3& forward=*pCar->GetForwardVector();
        const float along=direction.z*forward.z+direction.y*forward.y+direction.x*forward.x;
        if (along<0.0f) PcScaleAddVector3(&direction,&direction,&forward,along*-2.0f);
        const float fDrift=gDriftSpeed.GetValue(pCar->GetVelocityMagnitude());
        PcNormalizeVector3(&direction,&direction);
        direction.x*=fDrift;
        direction.y*=fDrift;
        direction.z*=fDrift;
        PcScaleAddVector3(&direction,&direction,&forward,1.0f-fDrift);
        float groundedBlend=1.0f-(WorldTimer-tLastGrounded).GetSeconds()*groundBlendRate;
        if (groundedBlend>0.0f)
        {
            if (1.0f<groundedBlend) groundedBlend=1.0f;
        }
        else groundedBlend=0.0f;
        direction.z*=groundedBlend;
        direction.z*=1.0f-forward.z*forward.z;
        pForward->SetValDesired(&direction);
        if (bSnap) pForward->Snap();
    }
    else if (pCar)
    {
        pForward->SetValDesired(pCar->GetForwardVector());
        pForward->Snap();
    }
}

#pragma optimize("y", off)
void CubicCameraMover::MakeSpace(bMatrix4* pMatrix)
{
    if (OutsidePOV())
    {
        const bMatrix4 identity={{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},
                {0.0f,0.0f,1.0f,0.0f},{0.0f,0.0f,0.0f,1.0f}};
        *pMatrix=identity;
        bVector3 direction;
        pForward->GetVal(&direction);
        PcNormalizeVector3(&direction,&direction);
        const bVector3 vertical(0.0f, 0.0f, 1.0f, 0.0f);
        bVector3 side,up;
        PcCrossVector3(&side,&vertical,&direction);
        PcCrossVector3(&up,&direction,&side);
        pMatrix->v0.x=direction.x; pMatrix->v0.y=direction.y; pMatrix->v0.z=direction.z;
        pMatrix->v1.x=side.x; pMatrix->v1.y=side.y; pMatrix->v1.z=side.z;
        pMatrix->v2.x=up.x; pMatrix->v2.y=up.y; pMatrix->v2.z=up.z;
        const bVector3& position=*pCar->GetGeometryPosition();
        { const bVector4 value = {position.x,position.y,position.z,1.0f}; pMatrix->v3 = value; }
    }
    else
    {
        PcCopyBasisAndPositionMatrix4(pMatrix,pCar->GetGeometryOrientation(),pCar->GetGeometryPosition());
        if (pCar->GetUpVector()->z<0.0f)
        {
            pMatrix->v1.x=-pMatrix->v1.x; pMatrix->v1.y=-pMatrix->v1.y;
            pMatrix->v1.z=-pMatrix->v1.z; pMatrix->v1.w=-pMatrix->v1.w;
            pMatrix->v2.x=-pMatrix->v2.x; pMatrix->v2.y=-pMatrix->v2.y;
            pMatrix->v2.z=-pMatrix->v2.z; pMatrix->v2.w=-pMatrix->v2.w;
        }
    }
}
#pragma optimize("", on)

#include "../../Interfaces/simables/IVehicle.h"
#include "../../Interfaces/simables/IRigidBody.h"
#include "../../World/RaceParameters.hpp"
extern int g_tweakIsBurnout;
void FlushAccumulationBuffer();
static bVector3 BurnoutCameraEyeOffset(-10.0f, 0.0f, 5.0f, 0.0f);
static unsigned short BurnoutCameraPitch=3003;
static unsigned short CameraNosFieldOfViewIncrease=1638;

bool CubicCameraMover::IsUnderVehicle()
{
    for (IVehicle** iter=IVehicle::GetList(VEHICLE_TRAILERS).begin();
         iter!=IVehicle::GetList(VEHICLE_TRAILERS).end();++iter)
    {
        IVehicle* vehicle=*iter;
        if (!vehicle->IsActive() || vehicle->IsLoading()) continue;
        ISimable* simable=vehicle->GetSimable();
        if (!simable || simable->GetWorldID()==pCar->GetWorldID()) continue;
        const IRigidBody* body=simable->GetRigidBody();
        if (!body) continue;
        const UMath::Vector3 vehiclePosition=vehicle->GetPosition();
        UMath::Vector3 dimension,forward;
        UMath::Matrix4 transform;
        dimension=body->GetDimension();
        body->GetMatrix4(transform);
        body->GetForwardVector(forward);
        const bVector3& cameraDirection=*pCamera->GetDirection();
        const float alignment=std::fabs(-forward.x*cameraDirection.y+forward.y*cameraDirection.z+
            forward.z*cameraDirection.x);
        if (!(alignment<0.7070000171661377f)) continue;
        const bVector3& position=*pCar->GetGeometryPosition();
        const bVector3& velocity=*pCar->GetVelocity();
        const bVector3 predicted(position.x+velocity.x*0.05000000074505806f, position.y+velocity.y*0.05000000074505806f, position.z+velocity.z*0.05000000074505806f, 0.0f)
;
        const UMath::Vector3 delta={-predicted.y-vehiclePosition.x,predicted.z-vehiclePosition.y,
            predicted.x-vehiclePosition.z};
        const float distance=std::sqrt(delta.x*delta.x+delta.y*delta.y+delta.z*delta.z);
        if (!(body->GetRadius()>distance)) continue;
        const float x=delta.x*transform.v0.x+delta.y*transform.v0.y+delta.z*transform.v0.z;
        const float z=delta.x*transform.v2.x+delta.y*transform.v2.y+delta.z*transform.v2.z;
        if (std::fabs(x)<dimension.x && std::fabs(z)<dimension.z) return true;
    }
    return false;
}

void CubicCameraMover::SetDesired(bMatrix4* pCarToWorld,POV* pov,CubicPovData* pov_data,bool bSnapForward)
{
    const bool bOutside=OutsidePovType(pov->Type);
    if (pCar->IsTouchingGround()) tLastGrounded=WorldTimer;
    if (IsUnderVehicle()) tLastUnderVehicle=WorldTimer;
    SetForward(pov,bSnapForward);
    MakeSpace(pCarToWorld);
    bMatrix4 inverse;
    eInvertTransformationMatrix(&inverse,pCarToWorld);
    bVector4 acceleration={0.0f,0.0f,0.0f,0.0f};
    if (bAccelLag)
    {
        const bVector3& average=*pAvgAccel->GetValue();
        { const bVector4 value = {average.x,average.y,average.z,0.0f}; acceleration = value; }
        bMulMatrix(&acceleration,&inverse,&acceleration);
    }
    bVector3 eyeOffset;
    unsigned short aAngle;
    if (TheRaceParameters.bBurnoutFlag || g_tweakIsBurnout)
    {
        eyeOffset.x=BurnoutCameraEyeOffset.x;
        eyeOffset.y=BurnoutCameraEyeOffset.y;
        eyeOffset.z=BurnoutCameraEyeOffset.z;
        aAngle=BurnoutCameraPitch;
    }
    else
    {
        { const bVector3 value(pov->Lag, pov->LatOffset, pov->Height, 0.0f); eyeOffset = value; }
        CameraSpeedHug(&eyeOffset);
        aAngle=pov->Angle;
    }
    const float fTan=bSin(aAngle)/bCos(aAngle);
    const float lookDistance=bOutside?0.0f:eyeOffset.x+1.0f;
    const float lookHeight=bOutside?eyeOffset.z+eyeOffset.x*fTan:eyeOffset.z-fTan;
    bVector3 eye(acceleration.x*pov_data->vEyeAccel.x, acceleration.y*pov_data->vEyeAccel.y, acceleration.z*pov_data->vEyeAccel.z, 0.0f)
;
    bClamp(&eye,&pov_data->vEyeAccelMin,&pov_data->vEyeAccelMax);
    eye.x+=eyeOffset.x; eye.y+=eyeOffset.y; eye.z+=eyeOffset.z;
    pEye->SetValDesired(&eye);
    bVector3 look(acceleration.x*pov_data->vLookAccel.x, acceleration.y*pov_data->vLookAccel.y, acceleration.z*pov_data->vLookAccel.z, 0.0f)
;
    bClamp(&look,&pov_data->vLookAccelMin,&pov_data->vLookAccelMax);
    look.x+=lookDistance;
    look.z+=lookHeight;
    pLook->SetValDesired(&look);
    bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    if (pov->AllowTilting)
    {
        const bVector3& average=*pAvgAccel->GetValue();
        { const bVector3 value(average.x*pov_data->vUpAccel.x, average.y*pov_data->vUpAccel.y, 1.0f+average.z*pov_data->vUpAccel.z, 0.0f); up = value; }
        bClamp(&up,&pov_data->vUpAccelMin,&pov_data->vUpAccelMax);
    }
    if (pCar->GetVelocityMagnitude()>5.0f)
    {
        const bVector3& correction=*DutchAroundCar(pCar->GetGeometryPosition(),pCar->GetVelocity());
        up.x+=correction.x; up.y+=correction.y; up.z+=correction.z;
    }
    PcNormalizeVector3(&up,&up);
    pUp->SetValDesired(&up);
    unsigned short aFov=pov->Fov;
    if (bOutside && pCar->IsNosEngaged() && pCar->GetVelocityMagnitude()>0.0f)
        aFov=static_cast<unsigned short>(aFov+CameraNosFieldOfViewIncrease);
    pFov->SetValDesired(static_cast<float>(aFov));
    if (bSnapNext || !bOutside)
    {
        pUp->Snap();
        pFov->Snap();
        pEye->Snap();
        pLook->Snap();
    }
    if (bSnapNext) FlushAccumulationBuffer();
}

#include "../../Misc/GameFlow.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"
void ApplyCameraShake(int,bMatrix4*);
int AmIinATunnel(eView*,int);
static float CameraImpactAccelerationThreshold=24.0f;
float PovHandheldNoiseScale[7]={0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f};
float PovHandheldChopperScale[7]={1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f};
float PovVelocityNoiseScale[7]={1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f};
float PovTerrainNoiseScale[7]={1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f};
float CameraGearChangingCurve[9]={0.0f,0.20000000298023224f,0.12999999523162842f,-0.07999999821186066f,-0.20000000298023224f,-0.12999999523162842f,-0.07000000029802322f,-0.029999999329447746f,0.0f};
float CameraImpcatCurveH[5]={0.0f,0.019999999552965164f,0.25f,0.9900000095367432f,0.0f};
float CameraImpcatCurveV[5]={0.0f,0.0f,0.0f,0.0f,0.0f};

static inline float clampUnit(float value)
{
    if (!(value>0.0f)) return 0.0f;
    return 1.0f<value?1.0f:value;
}

static inline void setDuration(tCubic3D* value,float duration)
{
    value->x.duration=value->y.duration=value->z.duration=duration;
}

void CubicCameraMover::Update(float dT)
{
    const volatile float recoveryRate = 1.25f;
    if (TheGameFlowManager.IsPaused() && !bFirstTime) return;
    bFirstTime=false;
    if (smoothTransitionSeconds>0.0f) smoothTransitionSeconds-=dT;
    nPovTypeUsed=nPovType;
    POV* pov=pCar->GetPov(nPovType);
    const float collision_damper=pCar->GetCollisionDamping();
    const float drift_damper=pCar->GetDrift();
    CubicPovData data;
    aCubicPovTables[nPovTypeUsed].GetValue(&data,clampUnit(pCar->GetVelocityMagnitude()*0.014084506779909134f));
    if (TheRaceParameters.IsDriftRace() || TheRaceParameters.bBurnoutFlag || g_tweakIsBurnout)
        data.vEyeAccel.x=data.vEyeAccel.y=data.vEyeAccel.z=0.0f;
    bVector3 acceleration(0.0f, 0.0f, 0.0f, 0.0f);
    if (smoothTransitionSeconds<=0.0f) CameraAccelCurve(&acceleration);
    pAvgAccel->Record(&acceleration);
    const float absX=std::fabs(acceleration.x),absY=std::fabs(acceleration.y);
    if ((absX>absY?absX:absY)>=CameraImpactAccelerationThreshold &&
        pCar->GetCollisionDamping()>0.0f && pCar->GetCollisionDamping()>vCameraImpcat.x)
    {
        vCameraImpcat.x=pCar->GetCollisionDamping();
        vCameraImpcatTimer.x=1.0f;
    }
    if (acceleration.z>=CameraImpactAccelerationThreshold)
    {
        const float strength=clampUnit((acceleration.z-CameraImpactAccelerationThreshold)/
            (30.0f-CameraImpactAccelerationThreshold));
        if (strength>vCameraImpcat.y)
        {
            vCameraImpcat.y=strength;
            vCameraImpcatTimer.y=1.0f;
        }
    }
    setDuration(pUp,data.fUpDuration);
    pFov->duration=data.fFovDuration;
    setDuration(pLook,data.fLookDuration);
    pForward->x.duration=data.vForwardDuration.x+drift_damper+collision_damper;
    pForward->y.duration=data.vForwardDuration.y+drift_damper+collision_damper;
    pForward->z.duration=data.vForwardDuration.z+drift_damper+collision_damper;
    setDuration(pEye,data.fEyeDuration);
    pUp->Update(dT,0.0f,0.0f);
    pFov->Update(dT,0.0f,0.0f);
    pEye->Update(dT,0.0f,0.0f);
    pLook->Update(dT,0.0f,0.0f);
    pForward->Update(dT,0.0f,0.0f);

    const bool bOutside=OutsidePovType(pov->Type);
    pCamera->SetTargetDistance(PcDistanceVector3(pCamera->GetPosition(),pCar->GetGeometryPosition()));
    pCamera->SetFocalDistance(bPerfectFocus?0.0f:15.0f);
    pCamera->SetDepthOfField(bPerfectFocus?0.0f:65.0f);
    bMatrix4 space;
    SetDesired(&space,pov,&data,bSnapNext);
    bSnapNext=false;
    const float fSign=bLookBack?-1.0f:1.0f;
    bVector3 up(pUp->x.Val, pUp->y.Val, 1.0f, 0.0f);
    if (!bOutside)
    {
        const bVector3& carUp=*pCar->GetUpVector();
        up.x=carUp.x; up.y=carUp.y; up.z=carUp.z;
    }
    bVector3 eye(fSign*pEye->x.Val, fSign*pEye->y.Val, pEye->z.Val, 0.0f);
    bVector3 look(fSign*pLook->x.Val, fSign*pLook->y.Val, pLook->z.Val, 0.0f);
    if (vCameraImpcat.x>0.0f && vCameraImpcatTimer.x>0.0f)
    {
        tTable<float> impact(CameraImpcatCurveH,5,0.0f,1.0f);
        float value;
        impact.GetValue(&value,vCameraImpcatTimer.x);
        const float strength=value*vCameraImpcat.x*0.25f;
        eye.x*=1.0f-strength;
        look.x*=1.0f+strength;
    }
    if (vCameraImpcatTimer.x>0.0f) vCameraImpcatTimer.x-=dT;
    if (vCameraImpcatTimer.x<=0.0f) vCameraImpcat.x=0.0f;
    if (vCameraImpcat.y>0.0f && vCameraImpcatTimer.y>0.0f)
    {
        tTable<float> impact(CameraImpcatCurveV,5,0.0f,1.0f);
        float value;
        impact.GetValue(&value,vCameraImpcatTimer.y);
        eye.z*=1.0f-value*vCameraImpcat.y*0.25f;
    }
    if (vCameraImpcatTimer.y>0.0f) vCameraImpcatTimer.y-=dT;
    if (vCameraImpcatTimer.y<=0.0f) vCameraImpcat.y=0.0f;
    if (bOutside)
    {
        const float gearChangeAge=(WorldTimer-tLastGearChange).GetSeconds();
        if (gearChangeAge<1.5f)
        {
            tTable<float> gear(CameraGearChangingCurve,9,0.0f,1.5f);
            float value=0.0f;
            gear.GetValue(&value,gearChangeAge);
            const float speedBlend=clampUnit(pCar->GetVelocityMagnitude()*0.009999999776482582f);
            eye.x+=std::fabs(eye.x)*0.20000000298023224f*(1.0f-speedBlend)*value;
        }
        else if (pCar->GetVelocityMagnitude()>10.0f && pCar->IsGearChanging())
            tLastGearChange=WorldTimer;
    }
    bool isUnder=false;
    if (bOutside)
    {
        float strength=1.2000000476837158f-(WorldTimer-tLastUnderVehicle).GetSeconds()*recoveryRate;
        if (strength>0.0f)
        {
            if (1.2000000476837158f<strength) strength=1.2000000476837158f;
        }
        else strength=0.0f;
        if (strength>1.0f) strength=2.0f-strength;
        eye.z-=0.8999999761581421f*strength;
        isUnder=strength>0.0f;
    }
    bMulMatrix(&eye,&space,&eye);
    bMulMatrix(&look,&space,&look);
    const bVector3 relative(eye.x-look.x, eye.y-look.y, eye.z-look.z, 0.0f);
    eye.x=look.x+relative.x; eye.y=look.y+relative.y; eye.z=look.z+relative.z;
    const unsigned short halfFov=static_cast<unsigned short>(static_cast<int>(
        static_cast<long long>(pFov->Val)))>>1;
    const float tangent=bSin(halfFov)/bCos(halfFov);
    pCamera->SetFieldOfView(static_cast<unsigned short>(bATan(1.0f,tangent)*2));
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&eye,&look,&up);
    ApplyCameraShake(ViewID,&matrix);
    HandheldNoise(&matrix,PovHandheldNoiseScale[nPovTypeUsed],true);
    if (!AmIinATunnel(eGetView(ViewID,false),1))
        ChopperNoise(&matrix,PovHandheldChopperScale[nPovTypeUsed]*
            (1.0f-clampUnit(pCar->GetVelocityMagnitude()*0.03333333507180214f)*0.800000011920929f),true);
    TerrainVelocityNoise(&matrix,pCar,PovVelocityNoiseScale[nPovTypeUsed],PovTerrainNoiseScale[nPovTypeUsed]);
    if (bOutside)
    {
        MinGapTopology(&matrix,pCar->GetGeometryPosition());
        if (!isUnder) MinGapCars(&matrix,pCar->GetGeometryPosition(),pCar->GetVelocity());
    }
    pCamera->SetCameraMatrix(matrix,dT);
}
