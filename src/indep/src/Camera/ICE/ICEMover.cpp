#include "ICEMover.hpp"
#include "ICEMath.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "ICEManager.hpp"
#include "ICEReplay.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../animation/AnimScene.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../World/ScreenEffects.hpp"
#include "../../Misc/GameFlow.hpp"
#include <cmath>

namespace ICE { void HideOverlay();void ShowOverlay(unsigned char);ICEScene* FindAnimScene(); }
extern bool bMirrorICEData;

unsigned short ConvertLensLengthToFovAngle(float);
float ConvertFovAngleToLensLength(unsigned short);
float ConvertLensDeltaToFovDelta(float,float);
float ConvertApertureNumberToFStop(float);

namespace {
bMatrix4 ToCameraMatrix(const ICE::Matrix4& matrix)
{
    bMatrix4 result;
    struct VectorCopy { static void copy(bVector4& to,const ICE::Vector4& from) {
        to.x=from.x;to.y=from.y;to.z=from.z;to.w=from.w;
    } };
    VectorCopy::copy(result.v0,matrix.v0);VectorCopy::copy(result.v1,matrix.v1);VectorCopy::copy(result.v2,matrix.v2);VectorCopy::copy(result.v3,matrix.v3);
    return result;
}
ICE::Matrix4 ToICEMatrix(const bMatrix4& matrix)
{
    ICE::Matrix4 result;
    struct VectorCopy { static void copy(ICE::Vector4& to,const bVector4& from) {
        to.x=from.x;to.y=from.y;to.z=from.z;to.w=from.w;
    } };
    VectorCopy::copy(result.v0,matrix.v0);VectorCopy::copy(result.v1,matrix.v1);VectorCopy::copy(result.v2,matrix.v2);VectorCopy::copy(result.v3,matrix.v3);
    return result;
}
}

ICEMover::ICEMover(int view,ICEAnchor* car)
    : CameraMover(view,CM_ICE),pCar(car),fParameter0(0.0f),fParameter1(0.0f),
      nSpaceEye(0),nSpaceLook(0),pICEData(0),bViolatesTopology(false)
{
    pCamera->ClearVelocity();
    pEye=new (__FILE__, __LINE__) ICE::Cubic3D(0,1.0f);
    pLook=new (__FILE__, __LINE__) ICE::Cubic3D(0,1.0f);
    pDutch=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pFov=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pNearClip=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pNoiseAmplitude=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pNoiseFrequency=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pFocalDistance=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pAperture=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pLetterbox=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pSimSpeed=new (__FILE__, __LINE__) ICE::Cubic1D(0,1.0f);
    pAccelOffset=new (__FILE__, __LINE__) ICE::Cubic3D(1,1.0f);
    ICE::HideOverlay();
    mHybridToWorld.v0.x=1.0f;mHybridToWorld.v1.y=1.0f;
    mHybridToWorld.v2.z=1.0f;mHybridToWorld.v3.w=1.0f;
    const ICE::Vector3& position=*pCar->GetGeometryPosition();
    vSmoothCarPos.x=position.x;vSmoothCarPos.y=position.y;vSmoothCarPos.z=position.z;
    const ICE::Vector3& forward=*pCar->GetForwardVector();
    vSmoothCarFwd.x=forward.x;vSmoothCarFwd.y=forward.y;vSmoothCarFwd.z=forward.z;
    SetDesired(true,true);
}

ICEMover::~ICEMover()
{
    ICE::HideOverlay();
    delete pEye;delete pLook;delete pDutch;delete pFov;delete pNearClip;
    delete pNoiseAmplitude;delete pNoiseFrequency;delete pFocalDistance;
    delete pAperture;delete pLetterbox;delete pSimSpeed;delete pAccelOffset;
    pCamera->SetSimTimeMultiplier(1.0f);
    pCamera->SetLetterBox(0.0f);
    pCamera->SetDepthOfField(0.0f);
    pCamera->SetFocalDistance(0.0f);
    pCamera->ClearVelocity();
}

#pragma inline_depth(0)
void ICEMover::EyeCubicInit(ICE::Cubic3D* cubic,ICE::Matrix4* space,ICE::Vector3* motion)
{
    bVector3 position;
    PcScaleAddVector3(&position,pCamera->GetPosition(),pCamera->GetVelocityPosition(),0.03333333507180214f);
    if(space) bMulMatrix(&position,reinterpret_cast<const bMatrix4*>(space),&position);
    cubic->SetVal(position.x,position.y,position.z);
    const bVector3& source=*pCamera->GetVelocityPosition();
    bVector4 velocity={source.x,source.y,source.z,0.0f};
    if(motion) { velocity.x-=motion->x;velocity.y-=motion->y;velocity.z-=motion->z; }
    const float duration=cubic->x.duration;
    velocity.x*=duration;velocity.y*=duration;velocity.z*=duration;
    if(space) bMulMatrix(&velocity,reinterpret_cast<const bMatrix4*>(space),&velocity);
    cubic->SetdVal(velocity.x,velocity.y,velocity.z);
}
#pragma inline_depth()

#pragma inline_depth(0)
void ICEMover::LookCubicInit(ICE::Cubic3D* cubic,ICE::Matrix4* space,ICE::Vector3* motion)
{
    bVector3 position;
    PcScaleAddVector3(&position,pCamera->GetTarget(),pCamera->GetVelocityTarget(),0.03333333507180214f);
    if(space) bMulMatrix(&position,reinterpret_cast<const bMatrix4*>(space),&position);
    cubic->SetVal(position.x,position.y,position.z);
    const bVector3& source=*pCamera->GetVelocityTarget();
    bVector4 velocity={source.x,source.y,source.z,0.0f};
    if(motion) { velocity.x-=motion->x;velocity.y-=motion->y;velocity.z-=motion->z; }
    const float duration=cubic->x.duration;
    velocity.x*=duration;velocity.y*=duration;velocity.z*=duration;
    if(space) bMulMatrix(&velocity,reinterpret_cast<const bMatrix4*>(space),&velocity);
    cubic->SetdVal(velocity.x,velocity.y,velocity.z);
}
#pragma inline_depth()

#pragma inline_depth(0)
void ICEMover::GetEye(ICE::Vector3* value,float parameter)
{
    if (pICEData && pICEData->bCubicEye) {
        pEye->GetVal(value,parameter);
        return;
    }
    const bVector3 desired(pEye->x.ValDesired, pEye->y.ValDesired, pEye->z.ValDesired, 0.0f);
    const float first=1.0f-parameter;
    value->x=pEye->x.Val*first;
    value->y=pEye->y.Val*first;
    value->z=pEye->z.Val*first;
    bVector3* position=reinterpret_cast<bVector3*>(value);
    PcScaleAddVector3(position,position,&desired,parameter);
}
#pragma inline_depth()

#pragma inline_depth(0)
void ICEMover::GetLook(ICE::Vector3* value,float parameter)
{
    if (pICEData && pICEData->bCubicLook) {
        pLook->GetVal(value,parameter);
        return;
    }
    const bVector3 desired(pLook->x.ValDesired, pLook->y.ValDesired, pLook->z.ValDesired, 0.0f);
    const float first=1.0f-parameter;
    value->x=pLook->x.Val*first;
    value->y=pLook->y.Val*first;
    value->z=pLook->z.Val*first;
    bVector3* position=reinterpret_cast<bVector3*>(value);
    PcScaleAddVector3(position,position,&desired,parameter);
}
#pragma inline_depth()

#pragma inline_depth(2)
void ICEMover::SetDesired(bool,bool refresh)
{
    ICETrack* track=TheICEManager.GetPlaybackTrack();
    ICEData* previous=pICEData;
    ICEData* data=track?track->GetCameraData(&fParameter0,&fParameter1,0):0;
    const bool newCamera=data!=previous;
    if(!refresh && !newCamera) return;
    bool hardCut=newCamera && data && previous && !ICE::KeysShared(previous,1,data,0);
    hardCut=hardCut || (data && !previous && !(data->bSmooth&1));
    hardCut=hardCut || (previous && !data && !(previous->bSmooth&1));
    pICEData=data;
    if(hardCut) {
        FlushAccumulationBuffer();
        const ICE::Vector3& position=*pCar->GetGeometryPosition();
        vSmoothCarPos.x=position.x;vSmoothCarPos.y=position.y;vSmoothCarPos.z=position.z;
        const ICE::Vector3& forward=*pCar->GetForwardVector();
        vSmoothCarFwd.x=forward.x;vSmoothCarFwd.y=forward.y;vSmoothCarFwd.z=forward.z;
    }
    if(newCamera) {
        const int key=track?track->GetKeyNumber((fParameter0+fParameter1)*0.5f):0;
        if(INIS* nis=INIS::Get()) {
            char tag[32];
            bSPrintf(tag,"ICECut%d",key);
            nis->FireEventTag(tag);
        }
    }
    if(!data) return;
    nSpaceEye=data->nSpaceEye;nSpaceLook=data->nSpaceLook;
    ICE::Vector3 eye[2],look[2],eyeSlope[2],lookSlope[2];
    float dutchSlope[2],lensSlope[2];
    data->GetEye(0,&eye[0]);data->GetEye(1,&eye[1]);
    data->GetLook(0,&look[0]);data->GetLook(1,&look[1]);
    TheICEManager.GetSlope(&eyeSlope[0],&lookSlope[0],&dutchSlope[0],&lensSlope[0],data,0,track);
    TheICEManager.GetSlope(&eyeSlope[1],&lookSlope[1],&dutchSlope[1],&lensSlope[1],data,1,track);
    pEye->SetVal(&eye[0]);pEye->SetdVal(&eyeSlope[0]);
    pEye->SetValDesired(&eye[1]);pEye->SetdValDesired(&eyeSlope[1]);
    pLook->SetVal(&look[0]);pLook->SetdVal(&lookSlope[0]);
    pLook->SetValDesired(&look[1]);pLook->SetdValDesired(&lookSlope[1]);
    pDutch->SetVal(data->fDutch[0]);pDutch->SetdVal(dutchSlope[0]);
    pDutch->SetValDesired(data->fDutch[1]);pDutch->SetdValDesired(dutchSlope[1]);
    pFov->SetVal(static_cast<float>(ConvertLensLengthToFovAngle(data->fLens[0])));
    pFov->SetdVal(ConvertLensDeltaToFovDelta(data->fLens[0],lensSlope[0]));
    pFov->SetValDesired(static_cast<float>(ConvertLensLengthToFovAngle(data->fLens[1])));
    pFov->SetdValDesired(ConvertLensDeltaToFovDelta(data->fLens[1],lensSlope[1]));
    struct CameraSpace { static bMatrix4 make(ICEAnchor* pCar) {
        bMatrix4 result=ToCameraMatrix(*pCar->GetGeometryOrientation());
        const ICE::Vector3& position=*pCar->GetGeometryPosition();
        { const bVector4 row = {position.x,position.y,position.z,1.0f}; result.v3 = row; }
        return result;
    } };
    if(hardCut) mHybridToWorld=ToICEMatrix(CameraSpace::make(pCar));
    if(newCamera) {
        TheICEManager.SetSmoothExit((data->bSmooth&2)!=0);
        if(data->bSmooth&1) {
            bMatrix4 carInverse,hybridInverse;
            const bMatrix4 car=CameraSpace::make(pCar);
            const bMatrix4 hybrid=ToCameraMatrix(mHybridToWorld);
            eInvertTransformationMatrix(&carInverse,&car);
            eInvertTransformationMatrix(&hybridInverse,&hybrid);
            ICE::Matrix4 carToLocal=ToICEMatrix(carInverse),hybridToLocal=ToICEMatrix(hybridInverse);
            ICE::Matrix4 sceneToLocal;
            ICE::Matrix4* sceneSpace=0;
            if(nSpaceEye==3 || nSpaceLook==3) {
                if(ICEScene* scene=ICE::FindAnimScene()) {
                    bMatrix4 inverse;
                    eInvertTransformationMatrix(&inverse,&scene->GetSceneTransformMatrix());
                    sceneToLocal=ToICEMatrix(inverse);
                    sceneSpace=&sceneToLocal;
                }
            }
            struct Space { static ICE::Matrix4* select(ICE::Matrix4& carToLocal,ICE::Matrix4& hybridToLocal,ICE::Matrix4* sceneSpace,int space) {
                switch(space) { case 0:return &carToLocal;case 2:return &hybridToLocal;case 3:return sceneSpace;default:return 0; }
            } };
            ICE::Cubic3D eyeNow(1,1.0f),lookNow(1,1.0f);
            ICE::Cubic1D dutchNow(1,1.0f),fovNow(1,1.0f);
            EyeCubicInit(&eyeNow,Space::select(carToLocal,hybridToLocal,sceneSpace,nSpaceEye),nSpaceEye==0?pCar->GetVelocity():0);
            LookCubicInit(&lookNow,Space::select(carToLocal,hybridToLocal,sceneSpace,nSpaceLook),nSpaceLook==0?pCar->GetVelocity():0);
            DutchCubicInit(&dutchNow);FovCubicInit(&fovNow);
            const float routeParameter=TheICEManager.GetParameter();
            const bool nearStart=std::fabs(routeParameter-fParameter0)<std::fabs(routeParameter-fParameter1);
            if(nearStart) {
                pEye->SetVal(eyeNow.x.Val,eyeNow.y.Val,eyeNow.z.Val);
                pEye->SetdVal(eyeNow.x.dVal,eyeNow.y.dVal,eyeNow.z.dVal);
                pLook->SetVal(lookNow.x.Val,lookNow.y.Val,lookNow.z.Val);
                pLook->SetdVal(lookNow.x.dVal,lookNow.y.dVal,lookNow.z.dVal);
                pDutch->SetVal(dutchNow.Val);pDutch->SetdVal(dutchNow.dVal);
                pFov->SetVal(fovNow.Val);pFov->SetdVal(fovNow.dVal);
            }
            else {
                pEye->SetValDesired(eyeNow.x.Val,eyeNow.y.Val,eyeNow.z.Val);
                pEye->SetdValDesired(eyeNow.x.dVal,eyeNow.y.dVal,eyeNow.z.dVal);
                pLook->SetValDesired(lookNow.x.Val,lookNow.y.Val,lookNow.z.Val);
                pLook->SetdValDesired(lookNow.x.dVal,lookNow.y.dVal,lookNow.z.dVal);
                pDutch->SetValDesired(dutchNow.Val);pDutch->SetdValDesired(dutchNow.dVal);
                pFov->SetValDesired(fovNow.Val);pFov->SetdValDesired(fovNow.dVal);
            }
        }
    }
    pEye->MakeCoeffs();pLook->MakeCoeffs();pDutch->MakeCoeffs();pFov->MakeCoeffs();
    struct Cubic { static void endpoints(ICE::Cubic1D* cubic,float first,float second) {
        cubic->SetVal(first);cubic->SetValDesired(second);cubic->MakeCoeffs();
    } };
    Cubic::endpoints(pNearClip,data->fNearClip[0],data->fNearClip[1]);
    Cubic::endpoints(pNoiseAmplitude,data->fNoiseAmplitude[0],data->fNoiseAmplitude[1]);
    Cubic::endpoints(pNoiseFrequency,data->fNoiseFrequency[0],data->fNoiseFrequency[1]);
    Cubic::endpoints(pFocalDistance,data->fFocalDistance[0],data->fFocalDistance[1]);
    Cubic::endpoints(pAperture,data->fAperture[0],data->fAperture[1]);
    Cubic::endpoints(pLetterbox,data->fLetterbox[0],data->fLetterbox[1]);
    Cubic::endpoints(pSimSpeed,data->fSimSpeed[0],data->fSimSpeed[1]);
    const int state=TheICEManager.GetState();
    if((state==0 || state==5 || state==7) && (!previous || previous->nOverlay!=data->nOverlay)) {
        ICE::HideOverlay();ICE::ShowOverlay(data->nOverlay);
    }
}
#pragma inline_depth()

#pragma inline_depth(0)
void CreateLookAtMatrix(ICE::Matrix4* matrix,ICE::Vector3& eye,ICE::Vector3& center,unsigned short dutch)
{
    bVector3 forward(center.x-eye.x, center.y-eye.y, center.z-eye.z, 0.0f);
    PcNormalizeVector3(&forward,&forward);
    const bVector3 down(0.0f, 0.0f, -1.0f, 0.0f);
    bVector3 right,up;
    PcCrossVector3(&right,&down,&forward);
    PcCrossVector3(&up,&forward,&right);
    PcNormalizeVector3(&right,&right);PcNormalizeVector3(&up,&up);
    bMatrix4 view={{right.x,up.x,forward.x,0.0f},{right.y,up.y,forward.y,0.0f},
        {right.z,up.z,forward.z,0.0f},{0.0f,0.0f,0.0f,1.0f}};
    eRotateZ(&view,&view,dutch);
    const bMatrix4 translation={{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},
        {0.0f,0.0f,1.0f,0.0f},{-eye.x,-eye.y,-eye.z,1.0f}};
    bMulMatrix(&view,&view,&translation);
    *matrix=ToICEMatrix(view);
}
#pragma inline_depth()

// Native mutable bounds 008EE2F0/008EE300 and scale 008EE310.
// The original names are unavailable; retained provisional names identify storage.
static bVector3 PcIceAccelOffsetMinimum(-1.0f,-1.0f,-0.20000000298023224f,0.0f);
static bVector3 PcIceAccelOffsetMaximum(1.0f,1.0f,1.0f,0.0f);
static bVector3 PcIceAccelOffsetScale(0.05000000074505806f,0.05000000074505806f,0.019999999552965164f,0.0f);

#pragma inline_depth(1)
#pragma auto_inline(off)
void ICEMover::Update(float elapsed)
{
    if(TheICEManager.IsUsingRealTime()==0.0f && TheGameFlowManager.IsPaused()) return;
    ICETrack* track=TheICEManager.GetPlaybackTrack();
    const bool lerpLag=track && track->GetContext()==eDCE_GENERIC;
    if(track && track->GetContext()!=eDCE_REPLAY) bMirrorICEData=false;
    bViolatesTopology=false;
    SetDesired(false,false);
    bMatrix4 sceneMatrix={{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},
        {0.0f,0.0f,1.0f,0.0f},{0.0f,0.0f,0.0f,1.0f}};
    if(nSpaceEye==3 || nSpaceLook==3) {
        ICEScene* scene=ICE::FindAnimScene();
        if(!scene) return;
        PcCopyMatrix4(&sceneMatrix,&scene->GetSceneTransformMatrix());
    }
    const float routeParameter=track?track->GetParameter():TheICEManager.GetParameter();
    float parameter=0.0f;
    const float parameterLength=fParameter1-fParameter0;
    if(std::fabs(parameterLength)>9.999999747378752e-05f)
        parameter=(routeParameter-fParameter0)/parameterLength;
    if(routeParameter>=1.0f) TheICEManager.SetGenericCameraToPlay("","");
    float simspeed=pSimSpeed->GetVal(parameter);
    if(simspeed>=0.0f) {
        if(!(simspeed<100.0f)) simspeed=100.0f;
        simspeed*=0.01f;
        pCamera->SetSimTimeMultiplier(simspeed);
        if(simspeed<0.01f) simspeed=0.01f;
    }
    else simspeed=0.01f;
    const float nearClip=pNearClip->GetVal(parameter);
    if(nearClip>=0.0f) pCamera->SetNearZ(nearClip);
    const unsigned short fov=GetFOV(parameter);
    if(fov>0) pCamera->SetFieldOfView(fov);
    ICE::Vector3 eye,look;
    GetEye(&eye,parameter);GetLook(&look,parameter);
    bMatrix4 carMatrix;
    const ICE::Vector3& carPosition=*pCar->GetGeometryPosition();
    if(pICEData && pICEData->bIgnoreOrientation) carMatrix=ToCameraMatrix(mHybridToWorld);
    else if(pICEData && pICEData->bCarSpaceLag && lerpLag) {
        const float fraction=routeParameter*0.9f+0.1f;
        struct Smooth { static void lerp(float fraction,ICE::Vector3& current,const ICE::Vector3& desired) {
            const float dx=desired.x-current.x,dy=desired.y-current.y,dz=desired.z-current.z;
            current.x+=dx*fraction;current.y+=dy*fraction;current.z+=dz*fraction;
        } };
        Smooth::lerp(fraction,vSmoothCarPos,carPosition);Smooth::lerp(fraction,vSmoothCarFwd,*pCar->GetForwardVector());
        bVector3 forward(vSmoothCarFwd.x, vSmoothCarFwd.y, vSmoothCarFwd.z, 0.0f);
        PcNormalizeVector3(&forward,&forward);
        vSmoothCarFwd.x=forward.x;vSmoothCarFwd.y=forward.y;vSmoothCarFwd.z=forward.z;
        const bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
        bVector3 side,vertical;
        PcCrossVector3(&side,&up,&forward);PcCrossVector3(&vertical,&forward,&side);
        { const bMatrix4 basis={{forward.x,forward.y,forward.z,0.0f},{side.x,side.y,side.z,0.0f},
            {vertical.x,vertical.y,vertical.z,0.0f},{vSmoothCarPos.x,vSmoothCarPos.y,vSmoothCarPos.z,1.0f}};carMatrix=basis; }
    }
    else carMatrix=ToCameraMatrix(*pCar->GetGeometryOrientation());
    if(!(pICEData && pICEData->bCarSpaceLag && lerpLag && !pICEData->bIgnoreOrientation))
        { const bVector4 row = {carPosition.x,carPosition.y,carPosition.z,1.0f}; carMatrix.v3 = row; }
    struct WorldSpace { static void apply(const ICE::Vector3& carPosition,bMatrix4& carMatrix,bMatrix4& sceneMatrix,ICE::Vector3& point,int space) {
        if(space==2) { point.x+=carPosition.x;point.y+=carPosition.y;point.z+=carPosition.z; }
        else if(space==0 || space==3) {
            bVector3* value=reinterpret_cast<bVector3*>(&point);
            bMulMatrix(value,space==0?&carMatrix:&sceneMatrix,value);
        }
    } };
    WorldSpace::apply(carPosition,carMatrix,sceneMatrix,eye,nSpaceEye);WorldSpace::apply(carPosition,carMatrix,sceneMatrix,look,nSpaceLook);
    if(pICEData && pICEData->bCarSpaceLag) {
        const ICE::Vector3& acceleration=*pCar->GetAcceleration();
        pAccelOffset->SetValDesired(acceleration.x,acceleration.y,acceleration.z);
        pAccelOffset->Update(simspeed*elapsed,0.0f,0.0f);
        bVector3 offset(pAccelOffset->x.Val*PcIceAccelOffsetScale.x, pAccelOffset->y.Val*PcIceAccelOffsetScale.y, pAccelOffset->z.Val*PcIceAccelOffsetScale.z, 0.0f);
        PcClampVector3(&offset,&PcIceAccelOffsetMinimum,&PcIceAccelOffsetMaximum);
        eye.x-=offset.x;eye.y-=offset.y;eye.z-=offset.z;
        look.x-=offset.x;look.y-=offset.y;look.z-=offset.z;
    }
    const unsigned short dutch=static_cast<unsigned short>(static_cast<long long>(GetDutch(parameter)*65536.0f));
    ICE::Matrix4 view;
    CreateLookAtMatrix(&view,eye,look,dutch);
    bMatrix4 matrix=ToCameraMatrix(view);
    float amplitude=pNoiseAmplitude->GetVal(parameter),frequency=pNoiseFrequency->GetVal(parameter);
    if(amplitude<0.0f) amplitude=0.0f;
    if(frequency<0.0f) frequency=0.0f;
    const float routeLength=track?track->GetLength():TheICEManager.GetParameterLength();
    if(pICEData && pICEData->nShakeType) {
        if(ICEShakeTrack* shake=TheICEManager.GetShakeTrack(pICEData->nShakeType)) {
            const int frame=PcWrapPositivePeriod(static_cast<int>(routeLength*routeParameter*frequency*30.0f),shake->GetNumKeys());
            ICEShakeData* sample=shake->GetKey(frame);
            bQuaternion rotation={sample->q[0]*amplitude,sample->q[1]*amplitude,sample->q[2]*amplitude,0.0f};
            rotation.w=std::sqrt(1.0f-std::sqrt((rotation.x*rotation.x+rotation.y*rotation.y)+rotation.z*rotation.z));
            bMatrix4 transform;
            rotation.GetMatrix(&transform);
            const bVector3 position(sample->p[0]*amplitude, sample->p[1]*amplitude, sample->p[2]*amplitude, 0.0f);
            PcCopyBasisAndPositionMatrix4(&transform,&transform,&position);
            bMulMatrix(&matrix,&transform,&matrix);
        }
    }
    else {
        pCamera->SetNoiseAmplitude1(0.0f,0.0f,amplitude,amplitude);
        pCamera->SetNoiseFrequency1(0.0f,0.0f,frequency*1.6180000305175781f,frequency*1.3819999694824219f);
        pCamera->SetNoiseAmplitude2(0.0f,0.0f,0.0f,0.0f);
        pCamera->SetNoiseFrequency2(0.0f,0.0f,0.0f,0.0f);
        pCamera->ApplyNoise(&matrix,routeLength*routeParameter,1.0f);
    }
    bVector3 anchorPosition(carPosition.x, carPosition.y, carPosition.z, 0.0f);
    const ICE::Vector3& sourceVelocity=*pCar->GetVelocity();
    bVector3 velocity(sourceVelocity.x, sourceVelocity.y, sourceVelocity.z, 0.0f);
    if(track && track->GetContext()==eDCE_REPLAY) {
        bViolatesTopology=MinGapTopology(&matrix,&anchorPosition);
        bViolatesTopology=MinGapCars(&matrix,&anchorPosition,&velocity) || bViolatesTopology;
    }
    else if(TheICEManager.GetState()<=8 && pICEData) {
        if(pICEData->bConstrainToWorld) MinGapTopology(&matrix,&anchorPosition);
        if(pICEData->bConstrainToCars) MinGapCars(&matrix,&anchorPosition,&velocity);
    }
    const float letterbox=pLetterbox->GetVal(parameter);
    if(letterbox>=0.0f) pCamera->SetLetterBox(letterbox*0.0012499999720603228f);
    const float aperture=pAperture->GetVal(parameter);
    if(aperture>=0.0f && aperture<37.0f) {
        float focal=pFocalDistance->GetVal(parameter);
        if(focal<0.01f) focal=0.01f;
        focal*=1000.0f;
        const float lens=ConvertFovAngleToLensLength(GetFOV(parameter));
        const float hyperFocal=lens*lens/(ConvertApertureNumberToFStop(aperture)*0.03f)+lens;
        const float numerator=(hyperFocal-lens)*focal;
        const float dofNear=numerator/(hyperFocal+focal-lens*2.0f)*0.001f;
        const float difference=hyperFocal-focal;
        float dofFar=100000.0f;
        if(difference>9.999999747378752e-06f) dofFar=numerator/difference*0.001f;
        if(dofFar<dofNear) dofFar=dofNear+0.01f;
        pCamera->SetFocalDistance((dofNear+dofFar)*0.5f);
        pCamera->SetDepthOfField(dofFar-dofNear);
    }
    else { pCamera->SetFocalDistance(0.0f);pCamera->SetDepthOfField(0.0f); }
    const bVector3 eyePosition(eye.x, eye.y, eye.z, 0.0f),lookPosition(look.x, look.y, look.z, 0.0f);
    pCamera->SetTargetDistance(PcDistanceVector3(&eyePosition,&lookPosition));
    pCamera->SetCameraMatrix(matrix,simspeed*elapsed);
}
#pragma auto_inline(on)
#pragma inline_depth()


unsigned short ConvertLensLengthToFovAngle(float f_lens_mm)
{
    return (bATan(f_lens_mm,15.960000991821289f) & 0xFFFFu) << 1;
}


float ConvertFovAngleToLensLength(unsigned short a_fov)
{
    const unsigned short half=static_cast<unsigned short>(a_fov>>1);
    const float sine=bSin(half);
    float tangent=sine/bCos(half);
    if (tangent<=0.0f) tangent=9.999999747378752e-05f;
    return 15.960000991821289f/tangent;
}


float ConvertLensDeltaToFovDelta(float f_lens_mm,float f_lens_slope)
{
    const short first=static_cast<short>(2u*bATan(f_lens_mm,15.960000991821289f));
    const short second=static_cast<short>(2u*bATan(f_lens_mm+f_lens_slope*0.009999999776482582f,15.960000991821289f));
    return (static_cast<float>(second)-static_cast<float>(first))*100.0f;
}


float ConvertApertureNumberToFStop(float aperture)
{
    const float fStops[37]={
        1.0f,1.1224620342254639f,1.2599210739135742f,1.4142135381698608f,1.587401032447815f,
        1.7817974090576172f,2.0f,2.2449240684509277f,2.5198421478271484f,2.8284270763397217f,
        3.17480206489563f,3.5635948181152344f,4.0f,4.4898481369018555f,5.039684295654297f,
        5.656854152679443f,6.34960412979126f,7.127189636230469f,8.0f,8.979696273803711f,
        10.079368591308594f,11.313708305358887f,12.69920825958252f,14.254379272460938f,16.0f,
        17.959392547607422f,20.158737182617188f,22.627416610717773f,25.39841651916504f,28.508758544921875f,
        32.0f,35.918785095214844f,40.317474365234375f,45.25483322143555f,50.79683303833008f,
        57.01751708984375f,64.0f,
    };
    int a=static_cast<int>(aperture+0.5f);
    if (a<=0) a=0;
    else if (a>36) a=36;
    return fStops[a];
}


void ICEMover::DutchCubicInit(ICE::Cubic1D* pDutch)
{
    pDutch->SetVal(0.0f);
    pDutch->SetdVal(0.0f);
}


void ICEMover::FovCubicInit(ICE::Cubic1D* pFov)
{
    const float velocity=static_cast<float>(pCamera->GetVelocityFov());
    const float value=static_cast<float>(pCamera->GetFov())+velocity*0.03333333507180214f;
    const float derivative=velocity*pFov->duration;
    pFov->SetVal(value); pFov->SetdVal(derivative);
}


float ICEMover::GetDutch(float f_param)
{
    if (pICEData && pICEData->bCubicEye) return ((f_param * pDutch->Coeff[0] + pDutch->Coeff[1]) * f_param + pDutch->Coeff[2]) * f_param + pDutch->Coeff[3];
    return (1.0f-f_param)*pDutch->Val+f_param*pDutch->ValDesired;
}


unsigned short ICEMover::GetFOV(float f_param)
{
    if (pICEData && pICEData->bCubicEye)
        return static_cast<unsigned short>(static_cast<int>(((f_param * pFov->Coeff[0] + pFov->Coeff[1]) * f_param + pFov->Coeff[2]) * f_param + pFov->Coeff[3]));
    return static_cast<unsigned short>(static_cast<int>(
        (1.0f-f_param)*pFov->Val+f_param*pFov->ValDesired));
}


float ICEMover::GetNearClip(float f_param)
{
    return (1.0f-f_param)*pNearClip->Val+f_param*pNearClip->ValDesired;
}


float ICEMover::GetNoiseAmplitude(float f_param)
{
    return (1.0f-f_param)*pNoiseAmplitude->Val+f_param*pNoiseAmplitude->ValDesired;
}


float ICEMover::GetNoiseFrequency(float f_param)
{
    return (1.0f-f_param)*pNoiseFrequency->Val+f_param*pNoiseFrequency->ValDesired;
}


float ICEMover::GetFocalDistance(float f_param)
{
    return (1.0f-f_param)*pFocalDistance->Val+f_param*pFocalDistance->ValDesired;
}


float ICEMover::GetAperture(float f_param)
{
    return (1.0f-f_param)*pAperture->Val+f_param*pAperture->ValDesired;
}


float ICEMover::GetLetterbox(float f_param)
{
    return (1.0f-f_param)*pLetterbox->Val+f_param*pLetterbox->ValDesired;
}


float ICEMover::GetSimSpeed(float f_param)
{
    return (1.0f-f_param)*pSimSpeed->Val+f_param*pSimSpeed->ValDesired;
}
