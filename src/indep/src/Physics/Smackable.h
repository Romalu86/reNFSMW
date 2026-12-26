#pragma once
#include "../Identifiers/Attributes.hpp"
#include "../Sim/SimTypes.h"
#include "../../libs/support/utility/UMath.h"
class IModel;
struct SmackableParams : public Sim::Param
{
    static UCrc32 TypeName();
    SmackableParams(const UMath::Matrix4& matrix,bool virgin,IModel* scenery,bool simple_physics);
    UMath::Matrix4 fMatrix;
    bool fVirginSpawn;
    IModel* fScenery;
    bool fSimplePhysics;
};

inline UCrc32 SmackableParams::TypeName() { static UCrc32 value("SmackableParams"); return value; }

inline SmackableParams::SmackableParams(const UMath::Matrix4& matrix,bool virgin,IModel* scenery,bool simple_physics)
    : Sim::Param(TypeName(),UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER),this),fMatrix(matrix),fVirginSpawn(virgin),fScenery(scenery),fSimplePhysics(simple_physics) {}
