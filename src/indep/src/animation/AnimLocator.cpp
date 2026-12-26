#include "../Identifiers/EngineLimits.hpp"
#include "AnimLocator.hpp"
bVector3 gNISSceneOrigin;
#pragma bss_seg(".bss$132")
unsigned short gNISSceneAngle;
#pragma bss_seg(MW_ZERO_SECTION)

void CAnimLocator::SetAnimOriginPosition(const bVector3& nis_scene_origin,unsigned short pnis_scene_angle)
{
    gNISSceneOrigin.x=nis_scene_origin.x;
    gNISSceneOrigin.y=nis_scene_origin.y;
    gNISSceneOrigin.z=nis_scene_origin.z;
    gNISSceneAngle=pnis_scene_angle;
}

bool CAnimLocator::GetAnimOriginPosition(bVector3* nis_scene_origin,unsigned short* pnis_scene_angle,bool at_start_line)
{
    if(at_start_line) {
        nis_scene_origin->x=gNISSceneOrigin.x;
        nis_scene_origin->y=gNISSceneOrigin.y;
        nis_scene_origin->z=gNISSceneOrigin.z;
        *pnis_scene_angle=gNISSceneAngle;
    } else {
        nis_scene_origin->x=0.0f;
        nis_scene_origin->y=0.0f;
        nis_scene_origin->z=0.0f;
        *pnis_scene_angle=0;
    }
    return true;
}

#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;

#include "../world/WWorldPos.h"
#include "../world/WWorldMath.h"
#include "../world/WCollisionMgr.h"
bool ANIM_GetWorldHeight(const UMath::Vector3& point,float& height,UMath::Vector3& norm)
{
    WWorldPos position(0.025f);
    position.FindClosestFace(point,true);
    if(position.OnValidFace()) {
        position.UNormal(&norm);
        const UMath::Vector4& face=position.FacePoint(0);
        const UMath::Vector3& plane=reinterpret_cast<const UMath::Vector3&>(face);
        height=WWorldMath::GetPlaneY(norm,plane,point);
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
    norm.x=-collision.fNormal.x;norm.y=-collision.fNormal.y;norm.z=-collision.fNormal.z;
    return true;
}
bool CAnimLocator::GetInitialAnimMatricies(bMatrix4* scene_rotation_matrix,bMatrix4* scene_translation_matrix,bool at_start_line)
{
    scene_rotation_matrix->v0.x=1.0f;scene_rotation_matrix->v0.y=0.0f;scene_rotation_matrix->v0.z=0.0f;scene_rotation_matrix->v0.w=0.0f;
    scene_rotation_matrix->v1.x=0.0f;scene_rotation_matrix->v1.y=1.0f;scene_rotation_matrix->v1.z=0.0f;scene_rotation_matrix->v1.w=0.0f;
    scene_rotation_matrix->v2.x=0.0f;scene_rotation_matrix->v2.y=0.0f;scene_rotation_matrix->v2.z=1.0f;scene_rotation_matrix->v2.w=0.0f;
    scene_rotation_matrix->v3.x=0.0f;scene_rotation_matrix->v3.y=0.0f;scene_rotation_matrix->v3.z=0.0f;scene_rotation_matrix->v3.w=1.0f;
    scene_translation_matrix->v0.x=1.0f;scene_translation_matrix->v0.y=0.0f;scene_translation_matrix->v0.z=0.0f;scene_translation_matrix->v0.w=0.0f;
    scene_translation_matrix->v1.x=0.0f;scene_translation_matrix->v1.y=1.0f;scene_translation_matrix->v1.z=0.0f;scene_translation_matrix->v1.w=0.0f;
    scene_translation_matrix->v2.x=0.0f;scene_translation_matrix->v2.y=0.0f;scene_translation_matrix->v2.z=1.0f;scene_translation_matrix->v2.w=0.0f;
    scene_translation_matrix->v3.x=0.0f;scene_translation_matrix->v3.y=0.0f;scene_translation_matrix->v3.z=0.0f;scene_translation_matrix->v3.w=1.0f;
    struct GroundPoint { UMath::Vector3 position; float pad; };
    __declspec(align(16)) GroundPoint sample;
    UMath::Vector3& point=sample.position;
    __declspec(align(16)) bVector3 origin;
    unsigned short angle;
    if(at_start_line) {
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
    eCreateTranslationMatrix(scene_translation_matrix,origin);
    __declspec(align(16)) bMatrix4 identity;
    identity.v0.x=1.0f;identity.v0.y=0.0f;identity.v0.z=0.0f;identity.v0.w=0.0f;
    identity.v1.x=0.0f;identity.v1.y=1.0f;identity.v1.z=0.0f;identity.v1.w=0.0f;
    identity.v2.x=0.0f;identity.v2.y=0.0f;identity.v2.z=1.0f;identity.v2.w=0.0f;
    identity.v3.x=0.0f;identity.v3.y=0.0f;identity.v3.z=0.0f;identity.v3.w=1.0f;
    if(at_start_line) {
        eRotateZ(&identity,&identity,static_cast<int>(angle)-B_ANGLE_QUARTER_TURN);
        *scene_rotation_matrix=identity;
    }
    return true;
}
