#include "AnimLocator.hpp"
bVector3 gNISSceneOrigin;
#pragma bss_seg(".bss$132")
unsigned short gNISSceneAngle;
#pragma bss_seg(MW_ZERO_SECTION)


void CAnimLocator::SetAnimOriginPosition(const bVector3& position,unsigned short angle)
{
    gNISSceneOrigin.x=position.x;
    gNISSceneOrigin.y=position.y;
    gNISSceneOrigin.z=position.z;
    gNISSceneAngle=angle;
}


bool CAnimLocator::GetAnimOriginPosition(bVector3* position,unsigned short* angle,bool startline)
{
    if(startline) {
        position->x=gNISSceneOrigin.x;
        position->y=gNISSceneOrigin.y;
        position->z=gNISSceneOrigin.z;
        *angle=gNISSceneAngle;
    } else {
        position->x=0.0f;
        position->y=0.0f;
        position->z=0.0f;
        *angle=0;
    }
    return true;
}


// Complete native scene and character providers
#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;


#include "../world/WWorldPos.h"
#include "../world/WWorldMath.h"
#include "../world/WCollisionMgr.h"
bool ANIM_GetWorldHeight(const UMath::Vector3& point,float& height,UMath::Vector3& normal)
{
    WWorldPos position(0.025f);
    position.FindClosestFace(point,true);
    if(position.OnValidFace()) {
        position.UNormal(&normal);
        const UMath::Vector4& face=position.FacePoint(0);
        const UMath::Vector3& plane=reinterpret_cast<const UMath::Vector3&>(face);
        height=WWorldMath::GetPlaneY(normal,plane,point);
        return true;
    }
    UMath::Vector4 start={point.x,point.y,point.z,1.0f};
    UMath::Vector4 segment[2];
    segment[1]=start;
    segment[0]=start;
    segment[1].y+=4000.0f;
    WCollisionMgr::WorldCollisionInfo collision;
    WCollisionMgr(0,3).CheckHitWorld(segment,collision,1);
    if(!collision.HitSomething() || collision.fType!=1) return false;
    height=collision.fCollidePt.y;
    normal.x=-collision.fNormal.x;normal.y=-collision.fNormal.y;normal.z=-collision.fNormal.z;
    return true;
}
bool CAnimLocator::GetInitialAnimMatricies(bMatrix4* rotation,bMatrix4* translation,bool startline)
{
    rotation->v0.x=1.0f;rotation->v0.y=0.0f;rotation->v0.z=0.0f;rotation->v0.w=0.0f;
    rotation->v1.x=0.0f;rotation->v1.y=1.0f;rotation->v1.z=0.0f;rotation->v1.w=0.0f;
    rotation->v2.x=0.0f;rotation->v2.y=0.0f;rotation->v2.z=1.0f;rotation->v2.w=0.0f;
    rotation->v3.x=0.0f;rotation->v3.y=0.0f;rotation->v3.z=0.0f;rotation->v3.w=1.0f;
    translation->v0.x=1.0f;translation->v0.y=0.0f;translation->v0.z=0.0f;translation->v0.w=0.0f;
    translation->v1.x=0.0f;translation->v1.y=1.0f;translation->v1.z=0.0f;translation->v1.w=0.0f;
    translation->v2.x=0.0f;translation->v2.y=0.0f;translation->v2.z=1.0f;translation->v2.w=0.0f;
    translation->v3.x=0.0f;translation->v3.y=0.0f;translation->v3.z=0.0f;translation->v3.w=1.0f;
    struct GroundPoint { UMath::Vector3 position; float pad; };
    __declspec(align(16)) GroundPoint sample;
    UMath::Vector3& point=sample.position;
    __declspec(align(16)) bVector3 origin;
    unsigned short angle;
    if(startline) {
        origin.x=gNISSceneOrigin.x;
        origin.y=gNISSceneOrigin.y;
        origin.z=gNISSceneOrigin.z;
        angle=gNISSceneAngle;
    } else {
        origin.x=0.0f;origin.y=0.0f;origin.z=0.0f;
        angle=0;
    }
    point.x=-origin.y;
    point.y=origin.z;
    point.z=origin.x;
    UMath::Vector3 normal={0,1,0};
    float height=point.y;
    if(ANIM_GetWorldHeight(point,height,normal)) origin.z=height;
    eCreateTranslationMatrix(translation,origin);
    __declspec(align(16)) bMatrix4 identity;
    identity.v0.x=1.0f;identity.v0.y=0.0f;identity.v0.z=0.0f;identity.v0.w=0.0f;
    identity.v1.x=0.0f;identity.v1.y=1.0f;identity.v1.z=0.0f;identity.v1.w=0.0f;
    identity.v2.x=0.0f;identity.v2.y=0.0f;identity.v2.z=1.0f;identity.v2.w=0.0f;
    identity.v3.x=0.0f;identity.v3.y=0.0f;identity.v3.z=0.0f;identity.v3.w=1.0f;
    if(startline) {
        eRotateZ(&identity,&identity,static_cast<int>(angle)-0x4000);
        *rotation=identity;
    }
    return true;
}
