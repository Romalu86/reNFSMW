#pragma once
#include "Joylog.hpp"

#ifndef JOYLOG_INLINE_API
#define JOYLOG_INLINE_API inline
#endif

JOYLOG_INLINE_API unsigned long Joylog::IsCapturing() { return CapturingFlag; }

JOYLOG_INLINE_API int Joylog::IsReplaying() { return ReplayingFlag; }

JOYLOG_INLINE_API void Joylog::AddData(int data, int bits, JoylogChannel channel)
{
    Capture(data, bits, channel);
}
