#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"

// Original raw declaration, FDR0 006F76A0. The defining common
// declaration owner remains open; this consumer carries its exact named record.
struct CollisionReactionRecord
{
    float Elasticity;
    float RollHeight;
    float WeightBias;
    float MassScale;
    float StunSpeed;
    float StunTime;
};

namespace Attrib { namespace Gen {
class collisionreactions : public Instance
{
public:
    collisionreactions& operator=(const collisionreactions& rhs);
    const Instance& GetBase() const
    {
        return *this;
    }
    collisionreactions& operator=(const Instance& rhs);
    struct _LayoutStruct
    {
        CollisionReactionRecord REARSIDE_REACTION;
        CollisionReactionRecord FRONTSIDE_REACTION;
        CollisionReactionRecord FRONT_REACTION;
        CollisionReactionRecord REAR_REACTION;
    };
    // PC00407D50: complete base construction and original 96-byte fallback.
    collisionreactions(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }
    ~collisionreactions() {}
    void Change(const RefSpec& reference) { Instance::Change(reference); }
    // PC 0068BC30: named layout field +0x30.
    CollisionReactionRecord& FRONT_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FRONT_REACTION; }

    // PC 0068BC40: named layout field +0x18.
    CollisionReactionRecord& FRONTSIDE_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FRONTSIDE_REACTION; }

    // PC 0068BC50: named layout field +0x48.
    CollisionReactionRecord& REAR_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->REAR_REACTION; }

    // PC 0068BC60: named layout field +0x0.
    CollisionReactionRecord& REARSIDE_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->REARSIDE_REACTION; }

};
}}

// PC 006B7D73; R24 independent native audit in evidence.
inline Attrib::Gen::collisionreactions& Attrib::Gen::collisionreactions::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::collisionreactions& Attrib::Gen::collisionreactions::operator=(const collisionreactions& rhs)
{
    return operator=(rhs.GetBase());
}
