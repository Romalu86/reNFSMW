#pragma once
#include "../../bware/inc/bMath.hpp"
// Original class/API names are proved by AnimLocator.cpp records. A separate
// historical header path is unproved; this is the shared host declaration.
class CAnimLocator {
public:
    static void SetAnimOriginPosition(const bVector3&,unsigned short);
    static bool GetAnimOriginPosition(bVector3*,unsigned short*,bool);
    static bool GetInitialAnimMatricies(bMatrix4*,bMatrix4*,bool);
};
namespace UMath { struct Vector3; }
bool ANIM_GetWorldHeight(const UMath::Vector3&,float&,UMath::Vector3&);
extern bVector3 gNISSceneOrigin;
extern unsigned short gNISSceneAngle;
