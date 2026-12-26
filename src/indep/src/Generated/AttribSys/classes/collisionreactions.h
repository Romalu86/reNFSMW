#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"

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

    collisionreactions(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }
    ~collisionreactions() {}
    void Change(const RefSpec& refspec) { Instance::Change(refspec); }

    CollisionReactionRecord& FRONT_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FRONT_REACTION; }

    CollisionReactionRecord& FRONTSIDE_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FRONTSIDE_REACTION; }

    CollisionReactionRecord& REAR_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->REAR_REACTION; }

    CollisionReactionRecord& REARSIDE_REACTION() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->REARSIDE_REACTION; }

};
}}

inline Attrib::Gen::collisionreactions& Attrib::Gen::collisionreactions::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

inline Attrib::Gen::collisionreactions& Attrib::Gen::collisionreactions::operator=(const collisionreactions& rhs)
{
    return operator=(rhs.GetBase());
}
