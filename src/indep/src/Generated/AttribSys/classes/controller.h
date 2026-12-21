#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class controller : public Instance {
public:
    controller(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    ~controller();
    controller(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    // Original raw19:01247F00 names this layout; PC reads Pauseable at+4.
    struct _LayoutStruct { const char* CollectionName; bool Pauseable; };
    bool& Pauseable() const;
    // PC 006E8540.
    static unsigned int ClassKey() { return 0x2DEE1998u; }
};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::controller::controller(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(8);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::controller::~controller()
{

}

// R24 native effect and original own header definition scope.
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
