#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class music : public Instance
{
public:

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

inline void Attrib::Gen::music::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

inline Attrib::Gen::music::music(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(56);
}

inline Attrib::Gen::music::~music()
{

}

inline Attrib::StringKey& Attrib::Gen::music::DefPlay() const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_DEFAULT_PLAY, 0));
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
