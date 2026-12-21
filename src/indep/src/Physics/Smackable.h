#pragma once
#include "../Sim/SimTypes.h"
#include "../../libs/support/utility/UMath.h"
class IModel;
struct SmackableParams : public Sim::Param
{
    static UCrc32 TypeName();
    SmackableParams(const UMath::Matrix4&,bool,IModel*,bool);
    UMath::Matrix4 fMatrix;
    bool fVirginSpawn;
    IModel* fScenery;
    bool fSimplePhysics;
};
static_assert(sizeof(SmackableParams)==0x5C,"Native PC smackable parameters");


inline UCrc32 SmackableParams::TypeName() { static UCrc32 value("SmackableParams"); return value; }


inline SmackableParams::SmackableParams(const UMath::Matrix4& matrix,bool virgin,IModel* scenery,bool simple_physics)
    : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this),fMatrix(matrix),fVirginSpawn(virgin),fScenery(scenery),fSimplePhysics(simple_physics) {}
