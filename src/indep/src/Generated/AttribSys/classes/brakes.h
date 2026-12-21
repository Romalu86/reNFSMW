#pragma once
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class brakes : public Instance {
public:
    ~brakes();
    brakes(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    struct _LayoutStruct
    {
        AxlePair BRAKE_LOCK;
        AxlePair BRAKES;
        float EBRAKE;
    };
    // PC 0068AFC0.
    static unsigned int ClassKey() { return 0x36350867u; }
    // PC 0068AFB0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00696660.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0068AFD0: named layout field +0x0.
    AxlePair& BRAKE_LOCK() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BRAKE_LOCK; }

    // PC 0068AFE0: named layout field +0x8.
    AxlePair& BRAKES() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BRAKES; }

    // PC 0068AFF0: named layout field +0x10.
    float& EBRAKE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EBRAKE; }

    // PC 006965E0; original explicit key constructor.
    brakes(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(20);
    }

};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::brakes::brakes(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(20);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::brakes::~brakes()
{

}
