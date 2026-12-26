#pragma once
#include "../../bware/inc/bMath.hpp"

class CAnimLocator {
public:
    static void SetAnimOriginPosition(const bVector3& nis_scene_origin,unsigned short pnis_scene_angle);
    static bool GetAnimOriginPosition(bVector3* nis_scene_origin,unsigned short* pnis_scene_angle,bool at_start_line);
    static bool GetInitialAnimMatricies(bMatrix4* scene_rotation_matrix,bMatrix4* scene_translation_matrix,bool at_start_line);
};
namespace UMath { struct Vector3; }
bool ANIM_GetWorldHeight(const UMath::Vector3& point,float& height,UMath::Vector3& norm);
extern bVector3 gNISSceneOrigin;
extern unsigned short gNISSceneAngle;
