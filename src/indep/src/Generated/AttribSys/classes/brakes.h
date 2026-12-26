#pragma once
#include "../../../Identifiers/Vehicles.hpp"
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

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_BRAKES; }

    void Change(const Collection *collection) { Instance::Change(collection); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    AxlePair& BRAKE_LOCK() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BRAKE_LOCK; }

    AxlePair& BRAKES() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BRAKES; }

    float& EBRAKE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EBRAKE; }

    brakes(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(20);
    }

};

} }

inline Attrib::Gen::brakes::brakes(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(20);
}

inline Attrib::Gen::brakes::~brakes()
{

}
