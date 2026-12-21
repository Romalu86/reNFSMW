#include "GraphicsShadowPass.hpp"
#include "GraphicsEffect.hpp"
#include "GraphicsSubmission.hpp"
#include "GraphicsShadowMeshes.hpp"
#include "../../../indep/src/misc/Timer.hpp"
#include "../../../indep/src/world/Scenery.hpp"
#include "../../../indep/src/world/WorldModel.hpp"
#include "../../../indep/src/world/VehicleRenderConn.h"
#include <cmath>
#include <cstring>
#include <functional>

// Every word is initialized data from the three native20-byte records.
// Only the first byte and final float of a record are read by this family;
// no names or object members are invented for the other stored words.
unsigned int shadowCascadeSettings[15]={ //008FAED0..008FAF0B
    1,9,1,0x3F59999Au,0x41200000u,
    1,2,2,0x3F59999Au,0x40400000u,
    1,4,4,0x3F59999Au,0x41880000u
};
float shadowLightDistance=2000.0f;        //008FAEB8
float shadowCameraNear=1650.0f;           //008FAEC0
float shadowCameraFar=2250.0f;            //008FAEC4
int useMergedShadowMeshes=1;             //008FAECC
int currentShadowCascade;               //00982CFC
bool shadowCascadeActive;               //00982D01
D3DXVECTOR3 shadowMainCameraPosition;    //00982D30..00982D3B
#pragma bss_seg(push, ".bss$950")
D3DXVECTOR3 shadowCameraPosition;        //00982D50..00982D5B
#pragma bss_seg(pop)
ShadowCullingFrustum shadowReceiverFrustum; //00986DF0, CRT00888E50
bMatrix4 shadowFrustumProjection;        //00983E00
ShadowBoxVector shadowCasterBounds;     //00988050
#pragma bss_seg(push, ".bss$951")
ShadowBoxVector shadowReceiverBounds;   //00987B54
#pragma bss_seg(pop)
float shadowOrthographicWidth=2.0f;      //00901A84
float shadowOrthographicHeight=1.0f;     //00901A88
float shadowOrthographicNear=0.5f;       //00901A8C
float shadowOrthographicFar=2.5f;        //00901A90
float shadowPerspectiveWidthScale=1.5f;  //00901A94
float shadowPerspectiveHeightScale=10.0f;//00901A98
float shadowPerspectiveFarScale=10.0f;  //00901A9C
float shadowNearOffset=20.0f;            //00901AA0
float shadowSecondaryFovScale=0.5f;      //00901AA4
float shadowSecondaryAspectScale=1.0f;   //00901AA8
float shadowFrustumNear=0.01f;           //00901AAC
float shadowFrustumFar=50.0f;            //00901AB0
float shadowPrimaryFovScale=0.75f;       //00901AB4
float shadowPrimaryAspectScale=1.0f;     //00901AB8
float shadowSlopeScaleDepthBias=4.0f;    //00901ABC
int shadowDepthBiasUnits=4;              //00901AC0
#pragma bss_seg(push, ".bss$952")
float shadowCentreOffsetX;              //009885C0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$953")
float shadowCentreOffsetY;              //009885BC
#pragma bss_seg(pop)
// Original CarRender.cpp owns the single shared PC903320/903328 storage.
extern int DrawCars,DrawCarShadow;
unsigned int lastShadowCameraWorldID=0xFFFFFFFFu; //00901940
int pcSceneryRenderVariant;              //00982B9C, shared existing scenery alias
extern unsigned char* pcTimeOfDayState;
void RenderWorldModels(eView* view,int reflection);

// PC006D7950..006D79C9. The native StopUpdating condition guards the
// calculation as well as the FOV store; near/far updates remain unconditional.
void ConfigureShadowViewCamera(int cascadeIndex)
{
    eView* shadowView=&eViews[15+cascadeIndex];
    Camera* camera=shadowView->pCamera;
    if (!Camera::StopUpdating)
    {
        const float degrees=*reinterpret_cast<const float*>(
            &shadowCascadeSettings[cascadeIndex*5+4]);
        const int scaled=static_cast<int>(static_cast<unsigned int>(
            static_cast<long long>(static_cast<float>(degrees)*65536.0f)));
        camera->SetFieldOfView(static_cast<unsigned short>(scaled/360));
    }
    camera->SetNearZ(shadowCameraNear);
    camera->SetFarZ(shadowCameraFar);
    shadowView->PlatInfo->CalculateViewMatricies(shadowView,0.0f,0.0f,0.0f,true);
}

// PC006E44C0..006E54DC. The fourth stack argument has no native reads.
// The local point vector uses the observed old STL allocation/copy/unwind
// family; its destruction precedes the final shared render-state writes.
#pragma inline_depth(0)
void RenderShadowCascade(eView* mainView,GrandSceneryCullInfo* scenery,int cascadeIndex,int)
{
    eView* shadowView=&eViews[15+cascadeIndex];
    currentShadowCascade=cascadeIndex;
    shadowCascadeActive=true;
    if (shadowDepthFormatMode)
        SelectRenderTarget(shadowView->RenderTargetTable[0],1);
    shadowMainCameraPosition.x=mainView->pCamera->GetPosition()->x;
    shadowMainCameraPosition.y=mainView->pCamera->GetPosition()->y;
    shadowMainCameraPosition.z=mainView->pCamera->GetPosition()->z;
    bVector3 sunDirection;
    PcNormalizeVector3(&sunDirection,reinterpret_cast<const bVector3*>(pcTimeOfDayState+0x180));
    const long double lightOffsetX=static_cast<long double>(sunDirection.x)*shadowLightDistance;
    const float lightOffsetY=sunDirection.y*shadowLightDistance;
    const float lightOffsetZ=sunDirection.z*shadowLightDistance;
    shadowCameraPosition.z=lightOffsetZ+shadowMainCameraPosition.z;
    shadowCameraPosition.x=static_cast<float>(lightOffsetX+shadowMainCameraPosition.x);
    shadowCameraPosition.y=lightOffsetY+shadowMainCameraPosition.y;
    bVector3 up;
    up.x=0.0f;up.y=0.0f;up.z=1.0f;
    bMatrix4 cameraMatrix;
    // Both compact globals supply only the XYZ values read by the actual
    // look-at boundary; no fourth component is read or claimed as storage.
    BuildGraphicsLookAtMatrix(&cameraMatrix,
        reinterpret_cast<const bVector3*>(&shadowCameraPosition),
        reinterpret_cast<const bVector3*>(&shadowMainCameraPosition),&up);
    shadowView->pCamera->SetCameraMatrix(cameraMatrix,WorldTimeElapsed);
    ConfigureShadowViewCamera(cascadeIndex);
    shadowCasterBounds.ReleaseStorage();
    shadowReceiverBounds.ReleaseStorage();

    for (int index=0;index<2;++index)
    {
        const float aspectScale=index==0 ? shadowPrimaryAspectScale : shadowSecondaryAspectScale;
        const float fovScale=index==0 ? shadowPrimaryFovScale : shadowSecondaryFovScale;
        eRenderTarget* target=mainView->RenderTargetTable[0];
        const float aspect=static_cast<float>((static_cast<long double>(
            static_cast<int>(target->FrameHeight))/static_cast<int>(target->FrameWidth))*aspectScale);
        const unsigned short angleX=static_cast<unsigned short>(static_cast<long long>(
            (static_cast<float>(mainView->pCamera->GetFieldOfView())*fovScale)*0.5f));
        const float sineX=bSin(angleX);
        const float horizontal=static_cast<float>(1.0f/(static_cast<float>(sineX)/bCos(angleX)));
        const unsigned short angleY=static_cast<unsigned short>(static_cast<long long>(
            (static_cast<float>(mainView->pCamera->GetFieldOfView())*aspect)*0.5f));
        const float sineY=bSin(angleY);
        const long double vertical=1.0L/(static_cast<long double>(sineY)/bCos(angleY));
        const long double depth=static_cast<long double>(shadowFrustumFar)/
            (static_cast<long double>(shadowFrustumFar)-shadowFrustumNear);
        shadowFrustumProjection.v0.x=horizontal;
        shadowFrustumProjection.v0.y=0.0f;shadowFrustumProjection.v0.z=0.0f;shadowFrustumProjection.v0.w=0.0f;
        shadowFrustumProjection.v1.x=0.0f;
        shadowFrustumProjection.v1.y=static_cast<float>(-vertical);
        shadowFrustumProjection.v1.z=0.0f;shadowFrustumProjection.v1.w=0.0f;
        shadowFrustumProjection.v2.x=0.0f;shadowFrustumProjection.v2.y=0.0f;
        shadowFrustumProjection.v2.z=static_cast<float>(depth);shadowFrustumProjection.v2.w=1.0f;
        shadowFrustumProjection.v3.x=0.0f;shadowFrustumProjection.v3.y=0.0f;
        shadowFrustumProjection.v3.z=static_cast<float>(-(static_cast<long double>(shadowFrustumNear)*depth));
        shadowFrustumProjection.v3.w=0.0f;
        ShadowCullingFrustum frustum(&shadowFrustumProjection);
        if (index==0)
        {
            shadowReceiverFrustum=frustum;
            shadowCullingTransform=&mainView->PlatInfo->WorldViewMatrix;
        }
        else
            shadowCullingFrustum=frustum;
    }
    SetGraphicsBlendState(0,5,2);
    bMatrix4 copiedWorldView;
    PcCopyMatrix4(&copiedWorldView,&mainView->PlatInfo->WorldViewMatrix);
    sweptShadowVisibilityCount=0;
    float minimumDepth=shadowFrustumNear;
    long double maximumDepth=shadowFrustumFar;
    for (unsigned int index=0;shadowReceiverBounds.data() && index<shadowReceiverBounds.size();++index)
    {
        const ShadowBoundingBox* bounds=shadowReceiverBounds.data()+index;
        if (!(minimumDepth<bounds->Minimum[2])) minimumDepth=bounds->Minimum[2];
        if (!(maximumDepth>bounds->Maximum[2])) maximumDepth=bounds->Maximum[2];
    }
    (void)minimumDepth;(void)maximumDepth;
    {
        ShadowPointVector points;
        points.reserve((shadowCasterBounds.size()+1u)*8u);
        for (int corner=0;corner<8;++corner)
        {
            D3DXVECTOR3 point;
            std::memcpy(&point,shadowReceiverFrustum.Corners[corner],12);
            points.push_back(point);
        }
        for (ShadowBoxVector::iterator bounds=shadowCasterBounds.begin();bounds!=shadowCasterBounds.end();++bounds)
        {
            for (int corner=0;corner<8;++corner)
            {
                D3DXVECTOR3 point;
                point.z=(corner&4) ? bounds->Minimum[2] : bounds->Maximum[2];
                point.y=(corner&2) ? bounds->Minimum[1] : bounds->Maximum[1];
                point.x=(corner&1) ? bounds->Minimum[0] : bounds->Maximum[0];
                points.push_back(point);
            }
        }
        const float nearDepth=shadowNearOffset+0.10000000149011612f;
        D3DXVECTOR3 direction;
        D3DXVec3TransformNormal(&direction,reinterpret_cast<const D3DXVECTOR3*>(&sunDirection),
            reinterpret_cast<const D3DXMATRIX*>(&mainView->PlatInfo->WorldViewMatrix));
        D3DXVec3Normalize(&direction,&direction);
        D3DXVECTOR3 firstBasis,secondBasis;
        const long double zeroZ=static_cast<long double>(direction.z)*0.0f;
        firstBasis.x=static_cast<float>(static_cast<float>(direction.y)*-1.0f-zeroZ);
        firstBasis.y=static_cast<float>(zeroZ-static_cast<float>(direction.x)*-1.0f);
        firstBasis.z=static_cast<float>(static_cast<float>(direction.x)*0.0f-
            static_cast<float>(direction.y)*0.0f);
        D3DXVec3Normalize(&firstBasis,&firstBasis);
        secondBasis.x=static_cast<float>(static_cast<long double>(firstBasis.z)*direction.y-
            static_cast<long double>(direction.z)*firstBasis.y);
        secondBasis.y=static_cast<float>(static_cast<long double>(direction.z)*firstBasis.x-
            static_cast<long double>(firstBasis.z)*direction.x);
        secondBasis.z=static_cast<float>(static_cast<long double>(firstBasis.y)*direction.x-
            static_cast<long double>(direction.y)*firstBasis.x);
        D3DXVec3Normalize(&secondBasis,&secondBasis);
        shadowSweepDirection[0]=direction.x;
        shadowSweepDirection[1]=direction.y;
        shadowSweepDirection[2]=direction.z;
        D3DXMATRIX basis={{
            {firstBasis.x,direction.x,secondBasis.x,0.0f},
            {firstBasis.y,direction.y,secondBasis.y,0.0f},
            {firstBasis.z,direction.z,secondBasis.z,0.0f},
            {0.0f,0.0f,0.0f,1.0f}}};
        D3DXVECTOR3* first=points.data();
        D3DXVECTOR3* last=points.end().operator->();
        D3DXVec3TransformCoordArray(first,12,first,12,&basis,points.size());
        ShadowBoundingBox bounds(&points);
        const float sumY=bounds.Maximum[1]+bounds.Minimum[1];
        const float sumX=bounds.Maximum[0]+bounds.Minimum[0];
        float centre[3];
        centre[0]=sumX*0.5f;
        centre[1]=sumY*0.5f;
        centre[2]=static_cast<float>((static_cast<float>(bounds.Maximum[2])+bounds.Minimum[2])*0.5f);
        const long double centreX=static_cast<long double>(centre[0])+shadowCentreOffsetX;
        const float centreY=centre[1]+shadowCentreOffsetY;
        const float centreZ=bounds.Minimum[2]-nearDepth;
        float maximumHorizontal=0.0f,maximumVertical=0.0f,maximumDistance=0.0f;
        for (D3DXVECTOR3* point=first;point!=last;++point)
        {
            const long double deltaZ=static_cast<long double>(point->z)-centreZ;
            const long double deltaY=static_cast<long double>(point->y)-centreY;
            const float deltaX=static_cast<float>(static_cast<long double>(point->x)-centreX);
            if (deltaZ>0.0f)
            {
                const long double inverse=1.0L/deltaZ;
                const long double horizontal=std::fabs(static_cast<long double>(deltaX)*inverse);
                if (!(horizontal<maximumHorizontal)) maximumHorizontal=static_cast<float>(horizontal);
                const long double vertical=std::fabs(deltaY*inverse);
                if (!(vertical<maximumVertical)) maximumVertical=static_cast<float>(vertical);
                if (!(maximumDistance>deltaZ)) maximumDistance=static_cast<float>(deltaZ);
            }
        }
        D3DXMATRIX translation,perspective,orthographic;
        D3DXMatrixTranslation(&translation,static_cast<float>(-centreX),-centreY,-centreZ);
        const float width=static_cast<float>(((static_cast<long double>(maximumHorizontal)*nearDepth)*shadowPerspectiveWidthScale)*2.0L);
        const float height=static_cast<float>(((static_cast<long double>(maximumVertical)*nearDepth)*shadowPerspectiveHeightScale)*2.0L);
        const float farDepth=maximumDistance*shadowPerspectiveFarScale;
        D3DXMatrixPerspectiveLH(&perspective,width,height,nearDepth,farDepth);
        D3DXMatrixMultiply(&basis,&basis,&translation);
        D3DXMatrixMultiply(&basis,&basis,&perspective);
        D3DXMATRIX clipTransform={{
            {1.0f,0.0f,0.0f,0.0f},{0.0f,0.0f,-1.0f,0.0f},
            {0.0f,1.0f,0.0f,0.0f},{0.0f,-0.5f,1.5f,1.0f}}};
        D3DXMatrixOrthoLH(&orthographic,shadowOrthographicWidth,shadowOrthographicHeight,
            shadowOrthographicNear,shadowOrthographicFar);
        D3DXMatrixMultiply(&clipTransform,&clipTransform,&orthographic);
        D3DXMatrixMultiply(&basis,&basis,&clipTransform);
        D3DXMATRIX shadowTransform;
        D3DXMatrixMultiply(&shadowTransform,
            reinterpret_cast<const D3DXMATRIX*>(&mainView->PlatInfo->WorldViewMatrix),&basis);
        std::memcpy(&shadowView->PlatInfo->ViewScreenMatrix,&shadowTransform,64);
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&shadowView->PlatInfo->WorldScreenMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->WorldViewMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->ViewScreenMatrix));
        const D3DXMATRIX identity={{
            {1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},
            {0.0f,0.0f,1.0f,0.0f},{0.0f,0.0f,0.0f,1.0f}}};
        std::memcpy(&copiedWorldView,&identity,64);
        std::memcpy(&shadowView->PlatInfo->WorldViewMatrix,&copiedWorldView,64);
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&shadowView->PlatInfo->WorldScreenMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->WorldViewMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->ViewScreenMatrix));
        renderingShadowPass=1;
        graphicsEffects[0]->Effect->SetInt(graphicsEffects[0]->Parameters[9].Handle,shadowDepthFormatMode ? 0 : 15);
        textureCullMode=1;
        RenderWorldModels(shadowView,0);
        if (!graphicsSubmissionCount)
            graphicsSubmissionBatchCount=0;
        else
        {
            UTL::Std::NativeSort(graphicsSubmissionOrder.data(),graphicsSubmissionOrder.data()+graphicsSubmissionCount,
                graphicsSubmissionCount,std::less<std::uint64_t>());
            RenderSortedGraphicsSubmissions();
            previousGraphicsSubmissionType=-1;
        }
        if (static_cast<int>(pcVideoSettingsWords[32])>0)
        {
            const int flags=useMergedShadowMeshes ? (pcVideoSettingsWords[32]==1 ? 0x2000 : 0x200) :
                (pcSceneryRenderVariant|0x100);
            scenery->StuffScenery(shadowView,flags);
            if (!graphicsSubmissionCount)
                graphicsSubmissionBatchCount=0;
            else
            {
                UTL::Std::NativeSort(graphicsSubmissionOrder.data(),graphicsSubmissionOrder.data()+graphicsSubmissionCount,
                    graphicsSubmissionCount,std::less<std::uint64_t>());
                RenderSortedGraphicsSubmissions();
                previousGraphicsSubmissionType=-1;
            }
        }
        DrawCarShadow=1;
        if (DrawCars)
        {
            if (shadowDepthFormatMode)
                graphicsEffects[0]->Effect->SetInt(graphicsEffects[0]->Parameters[9].Handle,1);
            VehicleRenderConn* selected=0;
            CameraMover* mover=mainView->GetCameraMover();
            if (mover)
            {
                CameraAnchor* anchor=mover->GetAnchor();
                if (anchor)
                {
                    selected=VehicleRenderConn::Find(anchor->GetWorldID());
                    lastShadowCameraWorldID=anchor->GetWorldID();
                }
                else
                    selected=VehicleRenderConn::Find(lastShadowCameraWorldID);
                if (selected)
                {
                    selected->Render(shadowView,0);
                    if (!graphicsSubmissionCount)
                        graphicsSubmissionBatchCount=0;
                    else
                    {
                        UTL::Std::NativeSort(graphicsSubmissionOrder.data(),graphicsSubmissionOrder.data()+graphicsSubmissionCount,
                            graphicsSubmissionCount,std::less<std::uint64_t>());
                        RenderSortedGraphicsSubmissions();
                        previousGraphicsSubmissionType=-1;
                    }
                }
            }
            VehicleRenderConn::List& list=VehicleRenderConn::GetList();
            for (VehicleRenderConn** current=list.begin();current!=list.end();++current)
                if (*current && *current!=selected && (*current)->GetState()>=VehicleRenderConn::S_Loaded)
                    (*current)->Render(shadowView,0);
            if (!graphicsSubmissionCount)
                graphicsSubmissionBatchCount=0;
            else
            {
                UTL::Std::NativeSort(graphicsSubmissionOrder.data(),graphicsSubmissionOrder.data()+graphicsSubmissionCount,
                    graphicsSubmissionCount,std::less<std::uint64_t>());
                RenderSortedGraphicsSubmissions();
                previousGraphicsSubmissionType=-1;
            }
        }
        DrawCarShadow=1;
        RenderSortedGraphicsSubmissions();
        previousGraphicsSubmissionType=-1;
        if (useMergedShadowMeshes)
            shadowMapMeshManager->Render(shadowView);
        const D3DXMATRIX textureBias={{
            {0.5f,0.0f,0.0f,0.0f},{0.0f,-0.5f,0.0f,0.0f},
            {0.0f,0.0f,1.0f,0.0f},{0.50048828125f,0.50048828125f,0.0f,1.0f}}};
        D3DXMATRIX biasedTransform;
        D3DXMatrixMultiply(&biasedTransform,&shadowTransform,&textureBias);
        std::memcpy(&shadowView->PlatInfo->ViewScreenMatrix,&biasedTransform,64);
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&shadowView->PlatInfo->WorldScreenMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->WorldViewMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&shadowView->PlatInfo->ViewScreenMatrix));
    }
    renderingShadowPass=0;
    graphicsEffects[0]->Effect->SetInt(graphicsEffects[0]->Parameters[9].Handle,7);
    shadowCascadeActive=false;
    textureCullMode=2;
}
#pragma inline_depth()

// PC006E54E0..006E558A. The bias unit is the exact float008B004C;
// no other cascades are dispatched by this native wrapper.
void RenderShadowMaps(eView* mainView,GrandSceneryCullInfo* scenery)
{
    float depthBias=static_cast<float>(static_cast<float>(shadowDepthBiasUnits)*
        5.960465188081798e-08f);
    graphicsDevice->SetRenderState(D3DRS_DEPTHBIAS,
        *reinterpret_cast<unsigned int*>(&depthBias));
    graphicsDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS,
        *reinterpret_cast<const unsigned int*>(&shadowSlopeScaleDepthBias));
    if (static_cast<unsigned char>(shadowCascadeSettings[0]))
        RenderShadowCascade(mainView,scenery,0,1);
    depthBias=0.0f;
    graphicsDevice->SetRenderState(D3DRS_DEPTHBIAS,
        *reinterpret_cast<unsigned int*>(&depthBias));
    graphicsDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS,
        *reinterpret_cast<unsigned int*>(&depthBias));
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
}
