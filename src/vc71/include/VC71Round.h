#pragma once
#include <float.h>
#include <limits.h>
#include <math.h>

#if !defined(_MSC_VER) || _MSC_VER != 1310 || !defined(_M_IX86)
#error Requires Visual C++ 7.1 x86
#endif

inline long RoundSampleToLong(float value)
{
    if (!_finite(value) || value < -2147483648.0 || value >= 2147483648.0)
        return LONG_MIN;

    if (value <= -8388608.0f || value >= 8388608.0f)
        return static_cast<long>(value);

    const float bias = value < 0.0f ? -8388608.0f : 8388608.0f;
    const volatile float rounded = value + bias;
    return static_cast<long>(rounded - bias);
}
