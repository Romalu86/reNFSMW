#pragma once
#include "../../../libs/support/utility/UMath.h"
#include <cmath>

namespace {
using UMath::Vector3;
inline Vector3 add(const Vector3& a, const Vector3& b)
{
    const Vector3 result = {a.x+b.x, a.y+b.y, a.z+b.z};
    return result;
}

inline Vector3 subtractVectors(const Vector3& a, const Vector3& b)
{
    const Vector3 result = {a.x-b.x, a.y-b.y, a.z-b.z};
    return result;
}

inline Vector3 scale(const Vector3& a, float s)
{
    const Vector3 result = {a.x*s, a.y*s, a.z*s};
    return result;
}

inline float dot(const Vector3& a, const Vector3& b)
{
    return (a.z*b.z+a.y*b.y)+a.x*b.x;
}

inline float horizontalLength(const Vector3& v)
{
    return std::sqrt(v.x*v.x+v.z*v.z);
}

inline float unitClamp(float value)
{
    return value>0.0f ? (value<1.0f ? value : 1.0f) : 0.0f;
}
}
