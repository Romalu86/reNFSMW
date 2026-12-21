#include "Ecstasy.hpp"
#include "../camera/Camera.hpp"
#include "../camera/CameraMover.hpp"
#include <cmath>
#include <cstring>

// Original eViews global; actual PC extent differs from the PS2 array.
eView eViews[24];

// PC00505F80..00506011; original eView.cpp constructor.
eView::eView()
{
    std::memset(this, 0, sizeof(*this));
    CameraMoverList.InitList();
    FovBias = 1.0f;
    ID = static_cast<EVIEW_ID>(this - eViews);
    PlatInfo = GimmeMyViewPlatInfo(ID);
    ScreenEffects = 0;
    Precipitation = 0;
    facePixelation = 0;
    PixelMinSize = 4;
}

// PC00506020..00506028. Member cleanup owns the complete camera-mover
// deletion loop00504350; no independent second template definition is added.
eView::~eView() {}

// PC 00502980..005029A7; original AttachCameraMover definition.
void eView::AttachCameraMover(CameraMover* camera_mover)
{
    bNode* node=static_cast<bNode*>(camera_mover);
    bNode* first=CameraMoverList.HeadNode.Next;
    CameraMoverList.HeadNode.Next=node;
    first->Prev=node;
    node->Prev=&CameraMoverList.HeadNode;
    node->Next=first;
    eUpdateViewMode();
}

// PC 005029B0..005029E2; original UnattachCameraMover definition.
void eView::UnattachCameraMover(CameraMover* camera_mover)
{
    bNode* node = camera_mover;
    bNode* next_node = node->Next;
    bNode* prev_node = node->Prev;
    prev_node->Next = next_node;
    next_node->Prev = prev_node;
    eUpdateViewMode();
}

// PC 004FCA70..004FCA75; PS2 GetVisibleState__5eViewPC8bVector3T1P8bMatrix4.
eVisibleState eView::GetVisibleState(const bVector3* aabb_min,const bVector3* aabb_max,bMatrix4* local_world)
{
    return GetVisibleStateSB(aabb_min,aabb_max,local_world);
}

// PC 00502860..0050289A; PS2 GetVisibleState__5eViewP6eModelP8bMatrix4.
eVisibleState eView::GetVisibleState(eModel* model,bMatrix4* local_world)
{
    __declspec(align(16)) bVector3 aabb_min,aabb_max;
    model->GetBoundingBox(&aabb_min,&aabb_max);
    return GetVisibleStateSB(&aabb_min,&aabb_max,local_world);
}

// PC 004FCA80..004FCAB2; PS2 GetPixelSize__5eViewff.
int eView::GetPixelSize(float radius,float distance)
{
    float pixel_size;
    if (distance>radius*0.5f) pixel_size=(H/distance)*radius;
    else pixel_size=H+H;
    return static_cast<int>(pixel_size);
}

// PC 004FCAC0..004FCB54; PS2 GetPixelSize__5eViewPC8bVector3f.
int eView::GetPixelSize(const bVector3* position,float radius)
{
    bVector3* cam_position=pCamera->GetPosition();
    bVector3* cam_direction=pCamera->GetDirection();
    float dir_x=position->x-cam_position->x;
    float dir_y=position->y-cam_position->y;
    float dir_z=position->z-cam_position->z;
    if ((dir_z*cam_direction->z+dir_y*cam_direction->y)+dir_x*cam_direction->x < -radius) return 0;
    float distance_away=std::sqrt((dir_z*dir_z+dir_y*dir_y)+dir_x*dir_x)-radius;
    float pixel_size;
    if (distance_away>radius*0.5f) pixel_size=(H/distance_away)*radius;
    else pixel_size=H+H;
    return static_cast<int>(pixel_size);
}

// PC 004FCB60..004FCC3E; PS2 GetPixelSize__5eViewPC8bVector3T1.
int eView::GetPixelSize(const bVector3* bbox_min,const bVector3* bbox_max)
{
    float pos_x=bbox_min->x-bbox_max->x;
    float pos_y=bbox_min->y-bbox_max->y;
    float pos_z=bbox_min->z-bbox_max->z;
    float radius=std::sqrt((pos_z*pos_z+pos_y*pos_y)+pos_x*pos_x)*0.5f;
    bVector3* cam_position=pCamera->GetPosition();
    bVector3* cam_direction=pCamera->GetDirection();
    float dir_x=(bbox_min->x+bbox_max->x)*0.5f-cam_position->x;
    float dir_y=(bbox_min->y+bbox_max->y)*0.5f-cam_position->y;
    float dir_z=(bbox_min->z+bbox_max->z)*0.5f-cam_position->z;
    if ((dir_z*cam_direction->z+dir_y*cam_direction->y)+dir_x*cam_direction->x < -radius) return 0;
    float distance_away=std::sqrt((dir_z*dir_z+dir_y*dir_y)+dir_x*dir_x)-radius;
    float pixel_size=H;
    if (distance_away>radius) pixel_size=(H/distance_away)*radius;
    return static_cast<int>(pixel_size);
}

// PC 004FCC40..004FCC62; PS2 GetPlayerNumFromViewID__5eView.
int eView::GetPlayerNumFromViewID()
{
    switch (ID)
    {
    case EVIEW_PLAYER2:
    case EVIEW_PLAYER2_REFLECTION:
    case EVIEW_PLAYER2_GLOW:
    case EVIEW_PLAYER2_SPECULAR:
        return 1;
    default:
        return 0;
    }
}

#include "eMath.hpp"

// PC 005028A0..0050297F; PS2 BiasMatrixForZSorting__5eViewP8bMatrix4f.
#pragma inline_depth(0)
void eView::BiasMatrixForZSorting(bMatrix4* pL2W,float zBias)
{
    if (!pCamera) return;
    bMatrix4 scale={};
    scale.v0.x=zBias;
    scale.v1.y=zBias;
    scale.v2.z=zBias;
    scale.v3.w=1.0f;
    bVector3* position=pCamera->GetPosition();
    float x=(pL2W->v3.x-position->x)*zBias;
    float y=(pL2W->v3.y-position->y)*zBias;
    const float z=pL2W->v3.z-position->z;
    x+=position->x;
    y+=position->y;
    pL2W->v3.x=0.0f;
    pL2W->v3.y=0.0f;
    pL2W->v3.z=0.0f;
    scale.v3.y=y;
    scale.v3.x=x;
    scale.v3.z=z*zBias+position->z;
    scale.v3.w=1.0f;
    pL2W->v3.w=1.0f;
    eMulMatrix(pL2W,pL2W,&scale);
}
#pragma inline_depth()

// Native float cells9B0C60/64/68 and9B0C70/74/78. No aggregate size,
// initializer or original camera/plane identifier is inferred.
extern float pcPlaneOriginX,pcPlaneOriginY,pcPlaneOriginZ;
extern float pcPlaneAxisX,pcPlaneAxisY,pcPlaneAxisZ;


#pragma optimize("y", off)
bool PcWithinReferencePlaneSlab(const bVector3& point)
{
    const long double x=static_cast<float>(point.x)-pcPlaneOriginX;
    const long double y=static_cast<float>(point.y)-pcPlaneOriginY;
    const long double z=static_cast<float>(point.z)-pcPlaneOriginZ;
    long double distance=(x*pcPlaneAxisX+z*pcPlaneAxisZ)+y*pcPlaneAxisY;
    if(distance<0.0L)distance=-distance;
    return distance<20.0L;
}
#pragma optimize("", on)

#include "eLight.hpp"
extern unsigned char *CurrentBufferPos,*CurrentBufferEnd;
extern unsigned int FrameMallocFailed,FrameMallocFailAmount;
extern eShaperLightRig ShaperLightsDefault;
extern bMatrix4 eMathIdentityMatrix;
extern bVector3 SunPosition;
extern bMatrix4 environmentLightingMatrix;
extern void BuildGraphicsLookAtMatrix(bMatrix4*,const bVector3*,const bVector3*,const bVector3*);
extern int elSetupLightContext(eDynamicLightContext*,eShaperLightRig*,bMatrix4*,bMatrix4*,bVector4*,eView*);
extern void eMulMatrix(bMatrix4*,bMatrix4*,bMatrix4*);

// PC005029F0..00502BDC. Original own eView.cpp method00C6266C/00C62660.
#pragma inline_depth(0)
void eView::SetupWorldLightContext()
{
    WorldLightContext = 0;
    Camera* camera = pCamera;
    if (!camera)
        return;
    unsigned char* next = CurrentBufferPos + 304;
    if (next >= CurrentBufferEnd)
    {
        FrameMallocFailAmount += 304;
        FrameMallocFailed = 1;
        WorldLightContext = 0;
    }
    else
    {
        WorldLightContext = reinterpret_cast<eDynamicLightContext*>(CurrentBufferPos);
        CurrentBufferPos = next;
    }
    if (!WorldLightContext)
        return;
    bVector4 eyePosition;
    const bMatrix4* cameraMatrix = camera->GetCameraMatrix();
    eyePosition.x = static_cast<float>(static_cast<float>(camera->GetPosition()->x)
        - static_cast<float>(cameraMatrix->v0.z) * 10.0f);
    eyePosition.y = static_cast<float>(static_cast<float>(camera->GetPosition()->y)
        - static_cast<float>(cameraMatrix->v1.z) * 10.0f);
    eyePosition.z = static_cast<float>(static_cast<float>(camera->GetPosition()->z)
        - static_cast<float>(cameraMatrix->v2.z) * 10.0f + 4.0f);
    eyePosition.w = 1.0f;
    elSetupLightContext(WorldLightContext,&ShaperLightsDefault,&eMathIdentityMatrix,
                        &environmentLightingMatrix,&eyePosition,this);
    bVector3 origin;
    origin.x = origin.y = origin.z = 0.0f;
    bVector3 up;
    up.x = up.y = 0.0f;
    up.z = 1.0f;
    bMatrix4 lightMatrix;
    BuildGraphicsLookAtMatrix(&lightMatrix,&SunPosition,&origin,&up);
    bMatrix4 identity;
    identity.v0.x=1.0f;identity.v0.y=0.0f;identity.v0.z=0.0f;identity.v0.w=0.0f;
    identity.v1.x=0.0f;identity.v1.y=1.0f;identity.v1.z=0.0f;identity.v1.w=0.0f;
    identity.v2.x=0.0f;identity.v2.y=0.0f;identity.v2.z=1.0f;identity.v2.w=0.0f;
    identity.v3.x=0.0f;identity.v3.y=0.0f;identity.v3.z=0.0f;identity.v3.w=1.0f;
    eMulMatrix(&lightMatrix,&identity,&lightMatrix);
    PcCopyMatrix4(&WorldLightContext->LocalLightPositions,&lightMatrix);
}
#pragma inline_depth()
