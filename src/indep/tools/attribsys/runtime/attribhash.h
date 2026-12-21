#pragma once
#include "attribsys.h"

// PC 005E2A5E..005E2A8E; both hashes are computed from the caller's string.
inline Attrib::StringKey::StringKey(const char* string)
    : mHash64(StringHash64(string)), mHash32(StringHash32(string)), mString(string)
{
}

// PC 0047985A..00479869; identity compares both words of the64-bit hash.
inline bool Attrib::StringKey::operator==(const StringKey& other) const
{
    return mHash64 == other.mHash64;
}

// PC 005D8521..005D852D; a missing string selects the native empty literal.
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
