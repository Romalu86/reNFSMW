#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

// Original20-byte Instance-derived declaration. Only independently recovered
// authored boundaries are supplied here; no unproved constructors or layout.
class music : public Instance
{
public:
    // PS2 raw0x00F3C470, native field consumers5AB6D7..5AB742.
    // The final four bytes are ordinary eight-byte alignment, not a new field.
    struct __declspec(align(8)) _LayoutStruct
    { StringKey Artist, SongName, Album; int PathEvent; };
    StringKey& Artist() const;
    StringKey& SongName() const;
    StringKey& Album() const;
    int& PathEvent() const;
    music(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    ~music();
    StringKey& DefPlay() const;
    void ChangeWithDefault(const RefSpec& refspec);
};

} }

// PC 0056D2F0; R24 independent native audit in evidence.
inline void Attrib::Gen::music::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::music::music(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(56);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::music::~music()
{

}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::music::DefPlay() const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(0x58F80E5Eu, 0));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline Attrib::StringKey& Attrib::Gen::music::Artist() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Artist; }
inline Attrib::StringKey& Attrib::Gen::music::SongName() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->SongName; }
inline Attrib::StringKey& Attrib::Gen::music::Album() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->Album; }
inline int& Attrib::Gen::music::PathEvent() const
{ return static_cast<_LayoutStruct*>(mLayoutPtr)->PathEvent; }
