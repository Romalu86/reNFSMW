#pragma once
#include "../../misc/Timer.hpp"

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

inline Timer& OnlineTimer::GetTimer() { return ServerTimer; }
