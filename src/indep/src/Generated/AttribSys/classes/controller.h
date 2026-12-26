#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class controller : public Instance {
public:
    controller(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    ~controller();
    controller(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);

    struct _LayoutStruct { const char* CollectionName; bool Pauseable; };
    bool& Pauseable() const;

    static unsigned int ClassKey() { return ATTR_CLASS_CONTROLLER; }
};

} }

inline Attrib::Gen::controller::controller(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(8);
}

inline Attrib::Gen::controller::~controller()
{

}

inline Attrib::Gen::controller::controller(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(8);
}

inline bool& Attrib::Gen::controller::Pauseable() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Pauseable;
}
