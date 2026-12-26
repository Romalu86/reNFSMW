#pragma once
#include "../Identifiers/GameplayFlags.hpp"

enum VIDEO_MODE
{
    MODE_PAL, MODE_PAL60, MODE_NTSC, NUM_VIDEO_MODES
};

class Timer
{
    long PackedTime;
public:
    Timer() : PackedTime(0) {}
    Timer(float seconds)
        : PackedTime(static_cast<long>(static_cast<long long>(seconds * 4000.0f + 0.5f))) {}
    Timer(int packedTime) : PackedTime(packedTime) {}
    int operator==(const Timer& other) const;
    int operator!=(const Timer& other) const { return PackedTime!=other.PackedTime; }
    Timer& operator=(const Timer& other) { PackedTime = other.PackedTime; return *this; }
    int operator>(const Timer& other) const { return PackedTime>other.PackedTime; }
    int operator>=(const Timer& other) const { return PackedTime >= other.PackedTime; }
    int operator<(const Timer& other) const { return PackedTime<other.PackedTime; }
    int operator<=(const Timer& other) const;
    Timer operator+(const Timer& other) const { return Timer(static_cast<int>(PackedTime + other.PackedTime)); }
    Timer operator-(const Timer& other) const
    {

        return Timer(static_cast<int>(static_cast<unsigned int>(PackedTime)-
                                      static_cast<unsigned int>(other.PackedTime)));
    }
    Timer& operator+=(const Timer& other) { PackedTime += other.PackedTime; return *this; }
    Timer& operator-=(const Timer& timer);
    Timer& operator-();
    void ResetLow() { PackedTime = 0; }
    void ResetHigh() { PackedTime=TIMER_HIGH_RESET_VALUE; }
    void UnSet() { PackedTime=0; }
    int IsSet() { return PackedTime != 0 && PackedTime != TIMER_HIGH_RESET_VALUE; }
    void SetTime(float seconds)
    {
        PackedTime = static_cast<long>(static_cast<long long>(seconds * 4000.0f + 0.5f));
    }
    void GetHoursMinsSeconds(int* hours, int* minutes, int* seconds, int* milliseconds);
    float GetSeconds() { return PackedTime * 0.00025f; }
    float GetSecondsRounded(float fIotaSeconds);
    void RoundTime(float fIotaSeconds);
    void PrintToString(char* string, int flags);
    void PrintToString(char* string, float increment, int flags);
    long GetPackedTime() { return PackedTime; }
    long GetPackedTime() const volatile { return PackedTime; }
    void SetPackedTime(int packedTime);
    int CountDown(float fSeconds);
};

VIDEO_MODE GetVideoMode();
VIDEO_MODE SetVideoMode(VIDEO_MODE mode);
VIDEO_MODE GetBuildRegionVideoMode();
void SetFPSLimiter(float fps);
void ResetFPSLimiter();
float GetMaxFPS();
float GetRealTimeElapsedFromQuantized(int elapsed);
int GetQuantizedRealTimeElapsed(float elapsed);
void PrepareRealTimestep(float elapsed);
void AdvanceRealTime();
void ResetWorldTime();
void PrepareWorldTimestep(float elapsed);
void AdvanceWorldTime();
float GetDebugRealTime();

extern int FrameCounter;
extern unsigned int LastFrameCounterTick;
extern VIDEO_MODE CurrentVideoMode;
extern Timer RealTimer;
extern int RealTimeFrames;
extern int RealTime;
extern int RealTimeFramesElapsed;
extern float RealTimeElapsed;
extern float RealTimeElapsedFrame;
extern int RealTimeElapsedQuantized;
extern float RealTimeElapsedError;
extern float MaxTicksPerTimestep;
extern int RealLoopCounter;
extern float DefaultLimitMinimumVideoTimeElapsed;
extern float LimitMinimumVideoTimeElapsed;
extern Timer WorldTimer;
extern float WorldTimeSeconds;
extern int WorldTime;
extern int WorldTimeFrames;
extern int WorldTimeFramesElapsed;
extern float WorldTimeElapsed;
extern float WorldTimeElapsedFrame;
extern int WorldLoopCounter;
extern int NeedToPrepareWorldTimestep;
