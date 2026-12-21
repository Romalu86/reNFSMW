#pragma once
#include <float.h>
#include <limits.h>
#include <math.h>

#if !defined(_MSC_VER) || _MSC_VER != 1310 || !defined(_M_IX86)
#error Requires Visual C++ 7.1 x86
#endif

// Audio samples and time conversions enter this operation as binary32.
// The x87 control word determines how fractional values become integers.
// This preserves the numeric result, not the floating exception flags.
inline long VC71LRint(float value)
{
    if (!_finite(value) || value < -2147483648.0 || value >= 2147483648.0)
        return LONG_MIN;
    // A binary32 number at or above 2^23 already has an integral value.
    if (value <= -8388608.0f || value >= 8388608.0f)
        return static_cast<long>(value);

    // With the same sign as value, the sum has unit spacing in binary32.
    // The float store applies the current x87 rounding mode before subtraction.
    const float bias = value < 0.0f ? -8388608.0f : 8388608.0f;
    const volatile float rounded = value + bias;
    return static_cast<long>(rounded - bias);
}
