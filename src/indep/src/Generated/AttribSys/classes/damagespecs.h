#pragma once
#include "attribsys.h"

// Original type FDR24@01441F1C. Exact standalone declaration owner is not claimed.
struct DamageScaleRecord { float VisualScale,HitPointScale; };

namespace Attrib { namespace Gen {

class damagespecs : public Instance {
public:
    // Native104-byte layout. PC-only data spellings are provisional R20 names.
    struct _LayoutStruct {
        DamageScaleRecord DZ_LFRONT,DZ_FRONT,DZ_BOTTOM,DZ_LEFT,DZ_RREAR,DZ_LREAR,DZ_RIGHT,DZ_REAR,DZ_TOP,DZ_RFRONT;
        float SHOCK_TIME,HP_THRESHOLD,SUPPRESS_DIST,SHOCK_FORCE,FORCE,HIT_POINTS;
    };
    // PC0068ADC0; original own-header line317.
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

    // PC 0068ACD0.
    static unsigned int ClassKey() { return 0xC1F0B434u; }
    // PC 0068ACC0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00696450.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 006963D0; original explicit key constructor.
    damagespecs(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(104);
    }

    // PC 0068ACB0; explicit original destructor calls the Instance base destructor.
    ~damagespecs() {}
    // PC0068AD80; original own-header line297.
    const float& FORCE() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->FORCE; }
    // PC0068AD90; original own-header line302.
    const float& HIT_POINTS() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->HIT_POINTS; }
    // PC0068ADA0; original own-header line307.
    const float& HP_THRESHOLD() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->HP_THRESHOLD; }
    // PC0068ADD0; original own-header line322.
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
