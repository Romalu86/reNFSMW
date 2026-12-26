#pragma once
#include "../../Identifiers/Attributes.hpp"
#include "../../../tools/attribsys/runtime/attribsys.h"

namespace Attrib { namespace Gen {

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

inline unsigned int Attrib::Gen::GenericAccessor::Num_BEHAVIOR_ORDER() const
{
    return Get(ATTR_KEY_BEHAVIOR_ORDER).GetLength();
}

inline unsigned int Attrib::Gen::GenericAccessor::Num_DESCRIPTION() const
{
    return Get(ATTR_KEY_DESCRIPTION).GetLength();
}

inline Attrib::StringKey& Attrib::Gen::GenericAccessor::BEHAVIOR_ORDER(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_BEHAVIOR_ORDER, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline Attrib::StringKey& Attrib::Gen::GenericAccessor::DESCRIPTION(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_DESCRIPTION, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(16));
    return *nativeValue;
}

inline Attrib::StringKey& Attrib::Gen::GenericAccessor::MODEL(unsigned int nativeIndex) const
{
    StringKey* nativeValue = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_MODEL, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<StringKey*>(DefaultDataArea(16));
    return *nativeValue;
}

inline bool Attrib::Gen::GenericAccessor::NO_CAR_EFFECT(bool& nativeResult, unsigned int nativeIndex) const
{
    TAttrib<bool> attr(Get(ATTR_KEY_NO_CAR_EFFECT));
    if (attr.IsValid())
    {
        nativeResult = attr.Get(nativeIndex);
        return true;
    }
    return false;
}
