#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class induction : public Instance {
public:
    struct _LayoutStruct
    {
        float LOW_BOOST;
        float SPOOL_TIME_DOWN;
        float VACUUM;
        float SPOOL;
        float SPOOL_TIME_UP;
        float PSI;
        float HIGH_BOOST;
    };
    // R26: complete inlined original generated field accessor.
    float& VACUUM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->VACUUM; }

    // PC 0068B170.
    static unsigned int ClassKey() { return 0xC92A0142u; }
    // PC 0068B160.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00696870.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0066B9F0: named layout field +0x18.
    float& HIGH_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->HIGH_BOOST; }

    // PC 0066BA00: named layout field +0x0.
    float& LOW_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LOW_BOOST; }

    // PC 0066BA10: named layout field +0x14.
    float& PSI() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->PSI; }

    // PC 0066BA20: named layout field +0xC.
    float& SPOOL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL; }

    // PC 0068B180: named layout field +0x4.
    float& SPOOL_TIME_DOWN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL_TIME_DOWN; }

    // PC 0068B190: named layout field +0x10.
    float& SPOOL_TIME_UP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SPOOL_TIME_UP; }

    // PC 0066B970; original explicit ref constructor.
    induction(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    // PC 0068B0F0; original explicit collection constructor.
    induction(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    // PC 006967F0; original explicit key constructor.
    induction(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(28);
    }

    // PC 0066B9E0; explicit original destructor calls the Instance base destructor.
    ~induction() {}

};

} }
