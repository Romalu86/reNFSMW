#pragma once
#include "attribsys.h"

inline Attrib::StringKey::StringKey(const char* string)
    : mHash64(StringHash64(string)), mHash32(StringHash32(string)), mString(string)
{
}

inline bool Attrib::StringKey::operator==(const StringKey& other) const
{
    return mHash64 == other.mHash64;
}

inline const char* Attrib::StringKey::GetString() const
{
    return mString ? mString : "";
}

inline unsigned int Attrib::StringKey::GetHash32() const
{
    return mHash32;
}

inline bool Attrib::StringKey::IsValid() const
{
    return mString != 0;
}
