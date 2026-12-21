#pragma once
#include <cmath>
#include <climits>
#include <cstring>
#include <float.h>
#include <ymath.h>

// The x86 static CRT rounds in the current x87 direction, including ties to
// even. Its status helper accepts native exception bits, not _SW_* masks.
extern "C" double __cdecl _frnd(double);
extern "C" void __cdecl _set_statfp(unsigned int);

inline unsigned int GinsuSign(float value)
{
    unsigned int bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits >> 31;
}

inline int RoundGinsuSamplePosition(float x)
{
    // Binary32 has no fractional values near either signed 32-bit boundary.
    if (x >= -2147483648.0f && x < 2147483648.0f)
        return static_cast<int>(_frnd(x));
    _set_statfp(_FE_INVALID);
    return INT_MIN;
}

inline int CeilGinsuSamplePosition(float x)
{
    const int i = RoundGinsuSamplePosition(x);
    const float difference = static_cast<float>(static_cast<long double>(i) - x);
    return static_cast<int>(static_cast<unsigned int>(i) + GinsuSign(difference));
}

inline int FloorGinsuSamplePosition(float x)
{
    const int i = RoundGinsuSamplePosition(x);
    const float difference = static_cast<float>(static_cast<long double>(x) - i);
    return static_cast<int>(static_cast<unsigned int>(i) - GinsuSign(difference));
}

inline short QuantizeGinsuPcmSample(float x)
{
    // Overflow must raise only invalid. Test the two fractional boundary
    // intervals before rounding so an invalid conversion cannot set inexact.
    if (x >= -32768.0f && x <= 32767.0f)
        return static_cast<short>(_frnd(x));
    if (x > -32769.0f && x < 32768.0f) {
        const unsigned int mode = _controlfp(0, 0) & _MCW_RC;
        if (mode == _RC_CHOP ||
            (mode == _RC_UP && x < 0.0f) ||
            (mode == _RC_DOWN && x > 0.0f) ||
            (mode == _RC_NEAR && x >= -32768.5f && x < 32767.5f))
            return static_cast<short>(_frnd(x));
    }
    _set_statfp(_FE_INVALID);
    return GinsuSign(x) ? SHRT_MIN : SHRT_MAX;
}
