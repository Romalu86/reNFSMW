#include "eViewPlat.hpp"
#include <d3d9.h>
#include "../../../indep/src/camera/Camera.hpp"
#include "../../../indep/src/world/ScreenEffects.hpp"
#include "../../../indep/src/world/Rain.hpp"
#include "../../../indep/src/world/FacePixelate.hpp"

// PC counterpart source placement is provisional. Original names are kept
// where independently proved; the extra PC camera/table names are journaled.
#pragma bss_seg(push, ".bss$831")
eViewPlatInfo ViewPlatInfoTable[24];       //00984130,24*0x1A0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$838")
Camera FlailerCamera;                     //009877F0, CRT00888BE0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$832")
Camera Player1Camera;                     //00986870, CRT00888BF0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$833")
Camera Player2Camera;                     //00986B30, CRT00888C00
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$830")
Camera Player1RVMCamera;                   //00983E70, CRT00888C10
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$842")
Camera SpecularCamera;                     //009880E0, CRT00888C20
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$835")
Camera ShadowMapCameras[3];                //00986F70, CRT00888C30
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$801")
eRenderTarget RenderTargets[11];          //0093DAB8, native28-byte records
#pragma bss_seg(pop)

// PC006BE9E0..006BE9F0; original protected static method.
eViewPlatInfo* eViewPlatInterface::GimmeMyViewPlatInfo(int view_id)
{
    return &ViewPlatInfoTable[view_id];
}

// PC006C06A0..006C089E. Existing ScreenEffectDB/Rain/FacePixelation and
// Camera constructors are reused; all unconditional post-allocation accesses
// and the native ordering of the shared precipitation assignments remain.
void epInitViews()
{
    eViews[0].pCamera = &FlailerCamera;
    eViews[0].RenderTargetTable[0] = &RenderTargets[2];
    eViews[0].Active = 1;
    eViews[1].pCamera = &Player1Camera;
    eViews[1].RenderTargetTable[0] = &RenderTargets[0];
    eViews[1].Active = 1;
    eViews[1].ScreenEffects = new ScreenEffectDB;
    eViews[1].ScreenEffects->SetMyView(&eViews[1]);
    eViews[1].Precipitation = new Rain(&eViews[1], RAIN);
    eViews[1].facePixelation = new FacePixelation(&eViews[1]);
    eViews[2].pCamera = &Player2Camera;
    eViews[2].ScreenEffects = new ScreenEffectDB;
    eViews[2].ScreenEffects->SetMyView(&eViews[2]);
    eViews[2].Precipitation = new Rain(&eViews[2], RAIN);

    eViews[8].Active = 1;
    eViews[3].Active = 1;
    eViews[4].Active = 1;
    eViews[15].Active = 1;
    eViews[8].pCamera = &SpecularCamera;
    eViews[8].RenderTargetTable[0] = &RenderTargets[0];
    eViews[3].pCamera = &Player1RVMCamera;
    eViews[3].RenderTargetTable[0] = &RenderTargets[3];
    eViews[3].Precipitation = eViews[1].Precipitation;
    eViews[3].facePixelation = 0;
    eViews[4].RenderTargetTable[0] = &RenderTargets[1];
    eViews[4].pCamera = &Player1Camera;
    eViews[4].Precipitation = eViews[1].Precipitation;
    eViews[15].RenderTargetTable[0] = &RenderTargets[4];
    eViews[15].pCamera = &ShadowMapCameras[0];
    eViews[15].Precipitation = eViews[1].Precipitation;
}

// PC006CEFA0..006CF09E. These are the actual PC indices; the PS2 enum
// has two extra views and its environment-map indices cannot be transplanted.
void eInitEnvMap()
{
    Rain* precipitation = eViews[1].Precipitation;
    eViews[19].pCamera = &TheOnlyEnvMap.Cameras[0];
    eViews[19].RenderTargetTable[0] = &RenderTargets[5];
    eViews[19].Active = 1;
    eViews[19].Precipitation = precipitation;
    TheOnlyEnvMap.Views[0] = &eViews[19];
    eViews[21].pCamera = &TheOnlyEnvMap.Cameras[1];
    eViews[21].RenderTargetTable[0] = &RenderTargets[6];
    eViews[21].Active = 1;
    eViews[21].Precipitation = precipitation;
    TheOnlyEnvMap.Views[1] = &eViews[21];
    eViews[22].pCamera = &TheOnlyEnvMap.Cameras[2];
    eViews[22].RenderTargetTable[0] = &RenderTargets[7];
    eViews[22].Active = 1;
    eViews[22].Precipitation = precipitation;
    TheOnlyEnvMap.Views[2] = &eViews[22];
    eViews[23].pCamera = &TheOnlyEnvMap.Cameras[3];
    eViews[23].RenderTargetTable[0] = &RenderTargets[8];
    eViews[23].Active = 1;
    eViews[23].Precipitation = precipitation;
    TheOnlyEnvMap.Views[3] = &eViews[23];
    eViews[18].pCamera = &TheOnlyEnvMap.Cameras[4];
    eViews[18].RenderTargetTable[0] = &RenderTargets[9];
    eViews[18].Active = 1;
    eViews[18].Precipitation = precipitation;
    TheOnlyEnvMap.Views[4] = &eViews[18];
    eViews[20].pCamera = &TheOnlyEnvMap.Cameras[5];
    eViews[20].RenderTargetTable[0] = &RenderTargets[10];
    eViews[20].Active = 1;
    eViews[20].Precipitation = precipitation;
    TheOnlyEnvMap.Views[5] = &eViews[20];
}

#include "../../../dependencies/DirectX9/D3DX26Math.hpp"
#include <cmath>

float projectionDepthBias = -2.604166638775496e-06f; //008F9210
bMatrix4 environmentLightingMatrix;                 //00987FC0
extern float CalculateH(unsigned short,eView*);

// PC006CF0A0..006CF22C. Keep the negative-up cross products and all three
// normalizations, followed by the original D3DX translation multiplication.
void BuildGraphicsLookAtMatrix(bMatrix4* output,const bVector3* eye,
                               const bVector3* target,const bVector3* up)
{
    bVector3 direction;
    direction.x = target->x - eye->x;
    direction.y = target->y - eye->y;
    direction.z = target->z - eye->z;
    PcNormalizeVector3(&direction,&direction);
    bVector3 negativeUp;
    negativeUp.x = -up->x;
    negativeUp.y = -up->y;
    negativeUp.z = -up->z;
    bVector3 right;
    PcCrossVector3(&right,&negativeUp,&direction);
    PcCrossVector3(&negativeUp,&direction,&right);
    PcNormalizeVector3(&right,&right);
    PcNormalizeVector3(&negativeUp,&negativeUp);
    { const bVector4 row = {right.x,negativeUp.x,direction.x,0.0f}; output->v0 = row; }
    { const bVector4 row = {right.y,negativeUp.y,direction.y,0.0f}; output->v1 = row; }
    { const bVector4 row = {right.z,negativeUp.z,direction.z,0.0f}; output->v2 = row; }
    { const bVector4 row = {0.0f,0.0f,0.0f,1.0f}; output->v3 = row; }
    bMatrix4 translation;
    { const bVector4 row = {1.0f,0.0f,0.0f,0.0f}; translation.v0 = row; }
    { const bVector4 row = {0.0f,1.0f,0.0f,0.0f}; translation.v1 = row; }
    { const bVector4 row = {0.0f,0.0f,1.0f,0.0f}; translation.v2 = row; }
    { const bVector4 row = {-eye->x,-eye->y,-eye->z,1.0f}; translation.v3 = row; }
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(output),
        reinterpret_cast<const D3DXMATRIX*>(&translation),
        reinterpret_cast<const D3DXMATRIX*>(output));
}

// PC006CF400..006CF897, including all six actual jump-table branches.
// A camera-less view resets just the first two matrices. For view1 with a
// zero far override, the original leaves its far local uninitialized.
void eViewPlatInfo::CalculateViewMatricies(eView* view,float nearOverride,
                                         float farOverride,float unused,bool buildPlanes)
{
    (void)unused;
    projectionDepthBias = -3.333333370392211e-05f;
    Camera* camera = view->pCamera;
    if (!camera)
    {
        { const bVector4 row = {1,0,0,0}; WorldViewMatrix.v0 = row; }
        { const bVector4 row = {0,1,0,0}; WorldViewMatrix.v1 = row; }
        { const bVector4 row = {0,0,1,0}; WorldViewMatrix.v2 = row; }
        { const bVector4 row = {0,0,0,1}; WorldViewMatrix.v3 = row; }
        { const bVector4 row = {1,0,0,0}; ViewScreenMatrix.v0 = row; }
        { const bVector4 row = {0,1,0,0}; ViewScreenMatrix.v1 = row; }
        { const bVector4 row = {0,0,1,0}; ViewScreenMatrix.v2 = row; }
        { const bVector4 row = {0,0,0,1}; ViewScreenMatrix.v3 = row; }
        return;
    }
    PcCopyMatrix4(&WorldViewMatrix,camera->GetCameraMatrix());
    float nearPlane = camera->GetNearZ();
    float farPlane = farOverride;
    if (view->ID != 1 || farOverride == 0.0f)
        farPlane = camera->GetFarZ();
    if (nearOverride != 0.0f)
        nearPlane = nearOverride;
    if (farOverride != 0.0f)
        farPlane = farOverride;
    float aspect = static_cast<float>(static_cast<long double>(
        static_cast<int>(view->RenderTargetTable[0]->FrameHeight))
        / static_cast<int>(view->RenderTargetTable[0]->FrameWidth));
    if (view->ID == 1 || view->ID == 4 || view->ID == 2 || view->ID == 5)
        aspect = static_cast<float>(static_cast<float>(aspect) * 1.149999976158142f);
    if (view->ID == 8 || view->ID == 9)
        aspect = 0.60024011135101318f;
    unsigned short angle = static_cast<unsigned short>(static_cast<long long>(
        static_cast<float>(camera->GetFieldOfView()) * 0.5f));
    float sine = bSin(angle);
    float cosine = bCos(angle);
    const float horizontalScale = static_cast<float>(1.0f / (static_cast<float>(sine) / cosine));
    angle = static_cast<unsigned short>(static_cast<long long>(
        static_cast<float>(camera->GetFieldOfView()) * aspect * 0.5f));
    sine = bSin(angle);
    cosine = bCos(angle);
    const long double verticalScale = 1.0L / (static_cast<long double>(sine) / cosine);
    const long double depthScale = static_cast<long double>(farPlane)
        / (static_cast<long double>(farPlane) - nearPlane);
    { const bVector4 row = {horizontalScale,0,0,0}; ViewScreenMatrix.v0 = row; }
    { const bVector4 row = {0,static_cast<float>(-verticalScale),0,0}; ViewScreenMatrix.v1 = row; }
    { const bVector4 row = {0,0,static_cast<float>(depthScale),1}; ViewScreenMatrix.v2 = row; }
    { const bVector4 row = {0,0,static_cast<float>(-depthScale * nearPlane),0}; ViewScreenMatrix.v3 = row; }
    view->H = CalculateH(camera->GetFieldOfView(),view);
    WorldViewMatrix.v0.w = 0;
    WorldViewMatrix.v1.w = 0;
    WorldViewMatrix.v2.w = 0;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&ViewScreenMatrix));
    if (!buildPlanes)
        return;
    const bMatrix4& screen = WorldScreenMatrix;
    for (int i = 0; i < 6; ++i)
    {
        bVector4& plane = FrustumPlanes[i];
        switch (i)
        {
        case 0:
            { const bVector4 newValue={screen.v0.w + screen.v0.x, screen.v1.w + screen.v1.x,
                     screen.v2.w + screen.v2.x, screen.v3.w + screen.v3.x}; plane=newValue; }
            break;
        case 1:
            { const bVector4 newValue={screen.v0.w - screen.v0.x, screen.v1.w - screen.v1.x,
                     screen.v2.w - screen.v2.x, screen.v3.w - screen.v3.x}; plane=newValue; }
            break;
        case 2:
            { const bVector4 newValue={screen.v0.w + screen.v0.y, screen.v1.w + screen.v1.y,
                     screen.v2.w + screen.v2.y, screen.v3.w + screen.v3.y}; plane=newValue; }
            break;
        case 3:
            { const bVector4 newValue={screen.v0.w - screen.v0.y, screen.v1.w - screen.v1.y,
                     screen.v2.w - screen.v2.y, screen.v3.w - screen.v3.y}; plane=newValue; }
            break;
        case 4:
            { const bVector4 newValue={screen.v0.z,screen.v1.z,screen.v2.z,screen.v3.z}; plane=newValue; }
            break;
        case 5:
            { const bVector4 newValue={screen.v0.w - screen.v0.z, screen.v1.w - screen.v1.z,
                     screen.v2.w - screen.v2.z, screen.v3.w - screen.v3.z}; plane=newValue; }
            break;
        }
        const long double reciprocal = 1.0L / std::sqrt(
            static_cast<long double>(plane.x) * plane.x
            + static_cast<long double>(plane.y) * plane.y
            + static_cast<long double>(plane.z) * plane.z);
        plane.x = static_cast<float>(reciprocal * plane.x);
        plane.y = static_cast<float>(reciprocal * plane.y);
        plane.z = static_cast<float>(reciprocal * plane.z);
        plane.w = static_cast<float>(reciprocal * plane.w);
    }
    PcCopyMatrix4(&AlternateViewScreenMatrix,&ViewScreenMatrix);
    AlternateViewScreenMatrix.v2.z += projectionDepthBias;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&AlternateWorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&AlternateViewScreenMatrix));
}

#include "../../../indep/src/camera/CameraMover.hpp"
#include "../../../indep/src/frontend/hud/FEPkg_Hud.hpp"
#include "../../../indep/src/world/Car.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
extern bTList<FrontEndRenderingCar> FrontEndRenderingCarList;
int IsAnyFrontEndCars();
extern int ScreenWidth,ScreenHeight;

// PC006BE940..006BE9DC. Own original PS2 eViewPlat.cpp scope00CE89E8.
// Native homogeneous division rounds X/Y before their viewport conversion;
// Z remains extended until its final output store.
void eViewPlatInterface::GetScreenPosition(bVector3* output,const bVector3* worldPosition)
{
    D3DXVECTOR4 point={worldPosition->x,worldPosition->y,worldPosition->z,1.0f};
    D3DXVECTOR4 projected;
    D3DXVec4Transform(&projected,&point,
        reinterpret_cast<const D3DXMATRIX*>(&PlatInfo->WorldScreenMatrix));
    const float reciprocal=1.0f/projected.w;
    projected.x=static_cast<float>(static_cast<float>(projected.x)*reciprocal);
    projected.y=static_cast<float>(static_cast<float>(projected.y)*reciprocal);
    const float depth=static_cast<float>(projected.z)*reciprocal;
    output->x=static_cast<float>((static_cast<float>(projected.x)+1.0f)*ScreenWidth*0.5f);
    output->y=static_cast<float>((static_cast<float>(projected.y)-1.0f)*ScreenHeight*(-0.5f));
    output->z=static_cast<float>(depth);
}

// Original three globals, raw FDR11 C8C8F4/C8C900/C8C90C.
#pragma bss_seg(push, ".bss$811")
EVIEWMODE CurrentViewMode;   //00982B3C
#pragma bss_seg(pop)
EVIEWMODE RenderingViewMode; //00982B40
EVIEWMODE TweakerViewMode;   //00982B44
CameraMover* primaryRenderCameraMover; //0093DA4C, provisional PC spelling.

// PC006CFAD0..006CFCDE. RenderingViewMode is sampled before changing the
// requested mode, preserving the original one-frame ordering.
#pragma optimize("s", on)
#pragma inline_depth(1)
void UpdateActiveRenderViews()
{
    if (TweakerViewMode)
    {
        if (RenderingViewMode!=TweakerViewMode)
            RenderingViewMode=TweakerViewMode;
    }
    else if (RenderingViewMode!=CurrentViewMode)
        RenderingViewMode=CurrentViewMode;
    if (CurrentViewMode==EVIEWMODE_ONE)
    {
        CameraMover* primary=eViews[1].GetCameraMover();
        primaryRenderCameraMover=primary;
        if (primary && eViews[3].GetCameraMover() && !primary->OutsidePOV()
            && FEngHud::ShouldRearViewMirrorBeVisible(EVIEW_PLAYER1))
            CurrentViewMode=EVIEWMODE_ONE_RVM;
    }
    else if (CurrentViewMode==EVIEWMODE_ONE_RVM)
    {
        if (!eViews[3].GetCameraMover() || eViews[1].GetCameraMover()->OutsidePOV()
            || !FEngHud::ShouldRearViewMirrorBeVisible(EVIEW_PLAYER1))
            CurrentViewMode=EVIEWMODE_ONE;
    }
    eRenderTarget* primary=eViews[1].RenderTargetTable[0];
    eRenderTarget* rearView=eViews[3].RenderTargetTable[0];
    eRenderTarget* reflection=eViews[4].RenderTargetTable[0];
    switch (RenderingViewMode)
    {
    case EVIEWMODE_ONE_RVM:
        primary->FrameWidth=ScreenWidth;
        primary->FrameHeight=ScreenHeight;
        primary->Enabled=1;
        eViews[1].Active=1;
        rearView->Enabled=1;
        eViews[3].Active=1;
        reflection->FrameWidth=320;
        reflection->FrameHeight=240;
        reflection->Enabled=1;
        eViews[4].Active=1;
        eViews[8].Active=1;
        break;
    case EVIEWMODE_ONE:
        primary->FrameWidth=ScreenWidth;
        primary->FrameHeight=ScreenHeight;
        primary->Enabled=1;
        eViews[1].Active=1;
        rearView->Enabled=0;
        eViews[3].Active=0;
        reflection->FrameWidth=320;
        reflection->FrameHeight=240;
        reflection->Enabled=1;
        eViews[4].Active=1;
        eViews[8].Active=1;
        break;
    case EVIEWMODE_NONE:
        primary->Enabled=0;
        eViews[1].Active=0;
        rearView->Enabled=0;
        eViews[3].Active=0;
        reflection->Enabled=0;
        eViews[4].Active=0;
        eViews[8].Active=0;
        break;
    default:
        break;
    }
    if (!TheGameFlowManager.IsInGame() && IsAnyFrontEndCars())
        for (FrontEndRenderingCar* car=FrontEndRenderingCarList.GetHead();
             car!=FrontEndRenderingCarList.EndOfList();car=car->GetNext())
            if (!car->Reflection && car->ViewID==1)
                eViews[8].Active=car->RenderInfo!=0;
}
#pragma inline_depth()
#pragma optimize("", on)

#include "../../../indep/src/world/World.hpp"
#include "../../../indep/src/world/RaceParameters.hpp"
float specularViewFarPlane=100.0f; //008F9348

// PC006D0B00..006D0E92. Native release legacy Car getters are literal NULL
// reads in the gameplay branch. Unmatched frontend/non-game views leave the
// two local vectors unwritten; neither behavior is replaced by an assumption.
void UpdateSpecularViewCamera(eView* view,int playerIndex)
{
    Camera* camera=view->pCamera;
    bVector3 position(0.0f, 0.0f, 0.0f, 0.0f),forward(0.0f, 0.0f, 0.0f, 0.0f);
    if (TheGameFlowManager.GetState()==3 && IsAnyFrontEndCars())
    {
        for (FrontEndRenderingCar* car=FrontEndRenderingCarList.GetHead();
             car!=FrontEndRenderingCarList.EndOfList();car=car->GetNext())
        {
            if (car->ViewID!=static_cast<int>(view->ID)-7 || car->Reflection)
                continue;
            const float scaledX=static_cast<float>(static_cast<long double>(car->BodyMatrix.v0.x)
                *-0.44999998807907104f);
            position.x=scaledX+car->Position.x;
            position.y=static_cast<float>(static_cast<long double>(car->BodyMatrix.v0.y)
                *-0.44999998807907104f+car->Position.y);
            const long double positionZ=static_cast<long double>(car->BodyMatrix.v0.z)
                *-0.44999998807907104f+car->Position.z;
            forward.x=car->BodyMatrix.v0.x;
            forward.y=car->BodyMatrix.v0.y;
            forward.z=car->BodyMatrix.v0.z;
            const float offsetZ=static_cast<float>(static_cast<float>(car->BodyMatrix.v2.z)*0.75f);
            position.x=static_cast<float>(static_cast<float>(car->BodyMatrix.v2.x)*0.75f+position.x);
            position.y=static_cast<float>(static_cast<float>(car->BodyMatrix.v2.y)*0.75f+position.y);
            position.z=static_cast<float>(offsetZ+positionZ);
        }
    }
    else if (TheGameFlowManager.IsInGame() && playerIndex<pCurrentWorld->GetNumPlayerCars())
    {
        pCurrentWorld->GetCarByNumber(TheRaceParameters.GetDriverNumber(playerIndex));
        const volatile float* legacyVector=0;
        position.x=legacyVector[0];position.y=legacyVector[1];position.z=legacyVector[2];
        pCurrentWorld->GetCarByNumber(TheRaceParameters.GetDriverNumber(playerIndex));
        forward.x=legacyVector[0];forward.y=legacyVector[1];forward.z=legacyVector[2];
        pCurrentWorld->GetCarByNumber(TheRaceParameters.GetDriverNumber(playerIndex));
        bVector3 side;
        side.x=legacyVector[0];side.y=legacyVector[1];side.z=legacyVector[2];
        pCurrentWorld->GetCarByNumber(TheRaceParameters.GetDriverNumber(playerIndex));
        const float x=legacyVector[0],y=legacyVector[1],z=legacyVector[2];
        const float offsetZ=static_cast<float>(static_cast<float>(side.z)*0.0f);
        position.x=static_cast<float>(static_cast<float>(side.x)*0.0f+position.x);
        position.y=static_cast<float>(static_cast<float>(side.y)*0.0f+position.y);
        position.z=offsetZ+position.z;
        const float scaledX=static_cast<float>(static_cast<float>(x)*0.75f);
        position.x=scaledX+position.x;
        position.y=static_cast<float>(static_cast<float>(y)*0.75f+position.y);
        position.z=static_cast<float>(static_cast<float>(z)*0.75f+position.z);
    }
    forward.z=forward.z-0.10000000149011612f;
    PcNormalizeVector3(&forward,&forward);
    bVector3 up(0.0f, 0.0f, 1.0f, 0.0f);
    bVector3 target;
    target.x=forward.x+position.x;
    target.y=forward.y+position.y;
    target.z=forward.z+position.z;
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&position,&target,&up);
    camera->SetCameraMatrix(matrix,0.0f);
    camera->SetRenderDash(0);
    camera->SetFocalDistance(0.0f);
    camera->SetNearZ(1.0f);
    camera->SetFarZ(specularViewFarPlane);
    camera->SetFieldOfView(0x65DB);
}
