#pragma once
#include "../../../Identifiers/Vehicles.hpp"
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class chassis : public Instance {
public:
    ~chassis();
    chassis(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    chassis(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);

    struct _LayoutStruct
    {
        AxlePair SHOCK_DIGRESSION;
        AxlePair SPRING_PROGRESSION;
        AxlePair TRAVEL;
        AxlePair RIDE_HEIGHT;
        AxlePair TRACK_WIDTH;
        AxlePair SHOCK_EXT_STIFFNESS;
        AxlePair SHOCK_STIFFNESS;
        AxlePair SPRING_STIFFNESS;
        AxlePair SHOCK_VALVING;
        AxlePair SWAYBAR_STIFFNESS;
        float ROLL_CENTER;
        float WHEEL_BASE;
        float SHOCK_BLOWOUT;
        float AERO_CG;
        float RENDER_MOTION;
        float FRONT_AXLE;
        float AERO_COEFFICIENT;
        float FRONT_WEIGHT_BIAS;
        float DRAG_COEFFICIENT;
    };

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_CHASSIS; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    float& AERO_CG() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AERO_CG; }

    AxlePair& RIDE_HEIGHT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RIDE_HEIGHT; }

    float& SHOCK_BLOWOUT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SHOCK_BLOWOUT; }

    AxlePair& SHOCK_STIFFNESS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SHOCK_STIFFNESS; }

    AxlePair& SHOCK_EXT_STIFFNESS() const;
    AxlePair& SHOCK_VALVING() const;
    AxlePair& SPRING_PROGRESSION() const;
    AxlePair& SWAYBAR_STIFFNESS() const;
    AxlePair& TRAVEL() const;
    float& FRONT_AXLE() const;
    float& FRONT_WEIGHT_BIAS() const;
    float& WHEEL_BASE() const;
    float& ROLL_CENTER() const;
    AxlePair& TRACK_WIDTH() const;
    float& RENDER_MOTION() const;
    AxlePair& SHOCK_DIGRESSION() const;
    AxlePair& SPRING_STIFFNESS() const;
    float& AERO_COEFFICIENT() const;
    float& DRAG_COEFFICIENT() const;
};

} }

inline float& Attrib::Gen::chassis::FRONT_AXLE() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->FRONT_AXLE; }

inline float& Attrib::Gen::chassis::FRONT_WEIGHT_BIAS() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->FRONT_WEIGHT_BIAS; }

inline float& Attrib::Gen::chassis::RENDER_MOTION() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->RENDER_MOTION; }

inline AxlePair& Attrib::Gen::chassis::SHOCK_DIGRESSION() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->SHOCK_DIGRESSION; }

inline AxlePair& Attrib::Gen::chassis::SPRING_STIFFNESS() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->SPRING_STIFFNESS; }

inline float& Attrib::Gen::chassis::AERO_COEFFICIENT() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->AERO_COEFFICIENT; }

inline float& Attrib::Gen::chassis::DRAG_COEFFICIENT() const
{ return static_cast<_LayoutStruct*>(GetLayoutPointer())->DRAG_COEFFICIENT; }

inline Attrib::Gen::chassis::chassis(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(116);
}

inline Attrib::Gen::chassis::chassis(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(116);
}

inline Attrib::Gen::chassis::~chassis()
{

}

inline float& Attrib::Gen::chassis::ROLL_CENTER() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->ROLL_CENTER; }

inline AxlePair& Attrib::Gen::chassis::SHOCK_EXT_STIFFNESS() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SHOCK_EXT_STIFFNESS; }

inline AxlePair& Attrib::Gen::chassis::SHOCK_VALVING() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SHOCK_VALVING; }

inline AxlePair& Attrib::Gen::chassis::SPRING_PROGRESSION() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SPRING_PROGRESSION; }

inline AxlePair& Attrib::Gen::chassis::SWAYBAR_STIFFNESS() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SWAYBAR_STIFFNESS; }

inline AxlePair& Attrib::Gen::chassis::TRACK_WIDTH() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->TRACK_WIDTH; }

inline AxlePair& Attrib::Gen::chassis::TRAVEL() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->TRAVEL; }

inline float& Attrib::Gen::chassis::WHEEL_BASE() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->WHEEL_BASE; }
