#pragma once
#include "../../../tools/attribsys/runtime/attribsys.h"

namespace Attrib { namespace Gen {
// Original partial class, raw GenericAccessor type; no storage beyond Instance.
class GenericAccessor : private Instance
{
public:
    unsigned int Num_BEHAVIOR_ORDER() const;
    StringKey& BEHAVIOR_ORDER(unsigned int nativeIndex) const;
    unsigned int Num_DESCRIPTION() const;
    StringKey& DESCRIPTION(unsigned int nativeIndex) const;
    StringKey& MODEL(unsigned int nativeIndex) const;
    bool NO_CAR_EFFECT(bool& nativeResult, unsigned int nativeIndex) const;
private:
    GenericAccessor();
};
} }

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::GenericAccessor::Num_BEHAVIOR_ORDER() const
{
    return Get(0x104E9D16u).GetLength();
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::GenericAccessor::Num_DESCRIPTION() const
{
    return Get(0x09925106u).GetLength();
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::GenericAccessor::BEHAVIOR_ORDER(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(0x104E9D16u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::GenericAccessor::DESCRIPTION(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(0x09925106u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(16));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::GenericAccessor::MODEL(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(0x9047C9E0u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(16));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline bool Attrib::Gen::GenericAccessor::NO_CAR_EFFECT(bool& nativeResult, unsigned int nativeIndex) const
{
    TAttrib<bool> attr(Get(0x1F989F01u));
    if (attr.IsValid())
    {
        nativeResult = attr.Get(nativeIndex);
        return true;
    }
    return false;
}
