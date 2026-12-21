#pragma once
#include "Behavior.h"
class IVehicle;
class VehicleBehavior : public Behavior
{
public:
    virtual ~VehicleBehavior();
    VehicleBehavior(const BehaviorParams& bp, unsigned int num_interfaces);
    IVehicle* GetVehicle() const;
private:
    IVehicle* mVehicle;
};

// Native00414CC0..00414CD2; automatic Behavior destruction follows.
inline VehicleBehavior::~VehicleBehavior()
{
}


inline IVehicle* VehicleBehavior::GetVehicle() const
{
    return mVehicle;
}

#include "../Sim/SimTypes.h"
struct RBSimpleParams : public Sim::Param {
    RBSimpleParams(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,const UMath::Matrix4&,float,float);
    static UCrc32 TypeName();
    const UMath::Vector3& finitPos;
    const UMath::Vector3& finitVel;
    const UMath::Vector3& finitAngVel;
    const UMath::Matrix4& finitMat;
    float finitRadius,finitMass;
};

namespace CollisionGeometry { struct Bounds; }
// Original parameter declarations; native RBComplexParams layout is 0x38.
struct RBComplexParams : public Sim::Param {
    RBComplexParams(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,const UMath::Matrix4&,float,const UMath::Vector3&,const UMath::Vector3&,const CollisionGeometry::Bounds*,bool,unsigned int);
    static UCrc32 TypeName();
    const UMath::Vector3& finitPos;
    const UMath::Vector3& finitVel;
    const UMath::Vector3& finitAngVel;
    const UMath::Matrix4& finitMat;
    float finitMass;
    const UMath::Vector3& finitMoment;
    const UMath::Vector3& fdimension;
    bool factive;
    const CollisionGeometry::Bounds* fgeoms;
    unsigned int fCollisionMask;
};
struct AIParams : public Sim::Param { AIParams(); static UCrc32 TypeName(); };
struct SuspensionParams : public Sim::Param { SuspensionParams(); static UCrc32 TypeName(); };
struct EngineParams : public Sim::Param { EngineParams(); static UCrc32 TypeName(); };
struct DamageParams : public Sim::Param { DamageParams(); static UCrc32 TypeName(); };


inline UCrc32 AIParams::TypeName() { static UCrc32 value("AIParams"); return value; }


inline UCrc32 RBComplexParams::TypeName() { static UCrc32 value("RBComplexParams"); return value; }


inline UCrc32 RBSimpleParams::TypeName() { static UCrc32 value("RBSimpleParams"); return value; }


inline UCrc32 SuspensionParams::TypeName() { static UCrc32 value("SuspensionParams"); return value; }


inline UCrc32 EngineParams::TypeName() { static UCrc32 value("EngineParams"); return value; }


inline UCrc32 DamageParams::TypeName() { static UCrc32 value("DamageParams"); return value; }


inline AIParams::AIParams() : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this) {}


inline EngineParams::EngineParams() : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this) {}

// Native0066FDA0..0066FDBA.
inline SuspensionParams::SuspensionParams() : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this) {}

// Native0066FDE0..0066FDFA.
inline DamageParams::DamageParams() : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this) {}


inline RBSimpleParams::RBSimpleParams(const UMath::Vector3& initPos,const UMath::Vector3& initVel,const UMath::Vector3& initAngVel,const UMath::Matrix4& initMat,float initRadius,float initMass)
    : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this),finitPos(initPos),finitVel(initVel),finitAngVel(initAngVel),finitMat(initMat),finitRadius(initRadius),finitMass(initMass) {}


inline RBComplexParams::RBComplexParams(const UMath::Vector3& initPos,const UMath::Vector3& initVel,const UMath::Vector3& initAngVel,const UMath::Matrix4& initMat,float initMass,const UMath::Vector3& initMoment,const UMath::Vector3& dimension,const CollisionGeometry::Bounds* geoms,bool active,unsigned int collision_mask)
    : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this),finitPos(initPos),finitVel(initVel),finitAngVel(initAngVel),finitMat(initMat),finitMass(initMass),finitMoment(initMoment),fdimension(dimension),factive(active),fgeoms(geoms),fCollisionMask(collision_mask) {}
