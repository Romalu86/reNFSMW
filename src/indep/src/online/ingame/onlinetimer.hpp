#pragma once
#include "../../misc/Timer.hpp"

// Original static class declaration, FDR32 0x01A074D0.
class OnlineTimer
{
    static bool bIsDirty;
    static Timer ServerTimer;
public:
    static void SetTimestamp(float seconds);
    static float GetTimestamp();
    static bool IsDirty();
    static void ClearDirty();
    static Timer& GetTimer();
    static void AdvanceTimer(float seconds);
    static float GetRealTime();
};

// PC 00734F60..00734F66; original onlinetimer.hpp line35.
inline Timer& OnlineTimer::GetTimer() { return ServerTimer; }
