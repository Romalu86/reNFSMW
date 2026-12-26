#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

struct DamageScaleRecord { float VisualScale,HitPointScale; };

namespace Attrib { namespace Gen {

class damagespecs : public Instance {
public:

    struct _LayoutStruct {
        DamageScaleRecord DZ_LFRONT,DZ_FRONT,DZ_BOTTOM,DZ_LEFT,DZ_RREAR,DZ_LREAR,DZ_RIGHT,DZ_REAR,DZ_TOP,DZ_RFRONT;
        float SHOCK_TIME,HP_THRESHOLD,SUPPRESS_DIST,SHOCK_FORCE,FORCE,HIT_POINTS;
    };

    const float& SHOCK_TIME() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->SHOCK_TIME; }
    const float& SHOCK_FORCE() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->SHOCK_FORCE;
    }
    const DamageScaleRecord& DZ_BOTTOM() const;
    const DamageScaleRecord& DZ_FRONT() const;
    const DamageScaleRecord& DZ_LEFT() const;
    const DamageScaleRecord& DZ_LFRONT() const;
    const DamageScaleRecord& DZ_LREAR() const;
    const DamageScaleRecord& DZ_REAR() const;
    const DamageScaleRecord& DZ_RFRONT() const;
    const DamageScaleRecord& DZ_RIGHT() const;
    const DamageScaleRecord& DZ_RREAR() const;
    const DamageScaleRecord& DZ_TOP() const;

    static unsigned int ClassKey() { return ATTR_CLASS_DAMAGE_SPECS; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    damagespecs(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(104);
    }

    ~damagespecs() {}

    const float& FORCE() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->FORCE; }

    const float& HIT_POINTS() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->HIT_POINTS; }

    const float& HP_THRESHOLD() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->HP_THRESHOLD; }

    const float& SUPPRESS_DIST() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->SUPPRESS_DIST; }

};

} }

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_BOTTOM() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_BOTTOM;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_FRONT() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_FRONT;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_LEFT() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_LEFT;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_LFRONT() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_LFRONT;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_LREAR() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_LREAR;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_REAR() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_REAR;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_RFRONT() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_RFRONT;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_RIGHT() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_RIGHT;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_RREAR() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_RREAR;
}

inline const DamageScaleRecord& Attrib::Gen::damagespecs::DZ_TOP() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->DZ_TOP;
}
