#include "Timer.hpp"
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

#include "BuildRegion.hpp"
#include "Joylog.hpp"
#include "../world/OnlineManager.hpp"
#include "../../bware/inc/bware.hpp"

namespace Sim { float GetTime(); }

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
eLanguages GetCurrentLanguage();

int FrameCounter;
unsigned int LastFrameCounterTick;
#pragma data_seg(push, ".data$W47")
VIDEO_MODE CurrentVideoMode = MODE_NTSC;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$A12")
Timer RealTimer;
#pragma bss_seg(pop)
#pragma data_seg(".data$060")
int RealTimeFrames = 1;
#pragma data_seg()
#pragma data_seg(".data$150")
int RealTime = 1;
#pragma data_seg()
#pragma data_seg(".data$151")
int RealTimeFramesElapsed = 2;
#pragma data_seg()
#pragma bss_seg(".bss$354")
float RealTimeElapsed;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$A13")
float RealTimeElapsedFrame;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$346")
int RealLoopCounter;
#pragma bss_seg()
#pragma data_seg(".data$062")
float DefaultLimitMinimumVideoTimeElapsed = 0.008333333767950535f;
#pragma data_seg()
#pragma bss_seg(".bss$352")
float LimitMinimumVideoTimeElapsed;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$X50")
Timer WorldTimer;
#pragma bss_seg(pop)
#pragma data_seg(".data$064")
float WorldTimeSeconds = 1.0f;
#pragma data_seg()
#pragma data_seg(".data$152")
int WorldTime = 1;
#pragma data_seg()
#pragma data_seg(".data$153")
int WorldTimeFrames = 1;
#pragma data_seg()
#pragma bss_seg(push, ".bss$TE2")
int WorldTimeFramesElapsed;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$348")
float WorldTimeElapsed;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$TE3")
float WorldTimeElapsedFrame;
#pragma bss_seg(pop)
#pragma data_seg(".data$066")
int WorldLoopCounter = 100000;
#pragma data_seg()
#pragma data_seg(".data$067")
int NeedToPrepareWorldTimestep = 1;
#pragma data_seg()
#pragma bss_seg(".bss$344")
int RealTimeElapsedQuantized;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$TE1")
float RealTimeElapsedError;
#pragma bss_seg(pop)
float MaxTicksPerTimestep=4.0f;

VIDEO_MODE GetVideoMode() { return CurrentVideoMode; }
VIDEO_MODE SetVideoMode(VIDEO_MODE video_mode)
{
    VIDEO_MODE old = CurrentVideoMode;
    CurrentVideoMode = video_mode;
    return old;
}
VIDEO_MODE GetBuildRegionVideoMode()
{
    VIDEO_MODE mode = MODE_NTSC;
    eBuildRegion region = GetBuildRegion();
    if (region == BUILD_REGION_EU || region == BUILD_REGION_UK ||
        region == BUILD_REGION_FRANCE || region == BUILD_REGION_GERMANY ||
        region == BUILD_REGION_ITALY || region == BUILD_REGION_SPAIN)
        mode = MODE_PAL;
    return mode;
}
void SetFPSLimiter(float fps) { LimitMinimumVideoTimeElapsed = 1.0f / fps; }
void ResetFPSLimiter() { LimitMinimumVideoTimeElapsed = DefaultLimitMinimumVideoTimeElapsed; }
float GetMaxFPS() { return 1.0f / DefaultLimitMinimumVideoTimeElapsed; }
float GetRealTimeElapsedFromQuantized(int real_time_elapsed_quantized) { return real_time_elapsed_quantized * 0.00027777778450399637f; }
int GetQuantizedRealTimeElapsed(float real_time_elapsed)
{
    return static_cast<int>(static_cast<long long>(real_time_elapsed * 3600.0f + 0.5f));
}

void PrepareRealTimestep(float video_time_elapsed)
{
    int loopCounter=RealLoopCounter&15;
    int quantized;
    if (Joylog::ReplayActive())
    {
        quantized=Joylog::GetData(16,JOYLOG_CHANNEL_TIMESTEP);
        Joylog::GetData(4,JOYLOG_CHANNEL_LOOP_COUNTER);
    }
    else
    {
        video_time_elapsed+=RealTimeElapsedError;
        if (!TheOnlineManager.IsOnlineRace())
        {
            float maximum = GetVideoMode() == MODE_PAL ? 0.02f * MaxTicksPerTimestep : 0.01666666753590107f * MaxTicksPerTimestep;
            if (!(video_time_elapsed<maximum)) video_time_elapsed=maximum;
        }
        quantized=GetQuantizedRealTimeElapsed(video_time_elapsed);
        int packed=static_cast<int>(static_cast<long long>(quantized*1.1111111640930176f+0.5f));
        RealTimeElapsedError=video_time_elapsed-packed*0.00025f;
        Joylog::Capture(quantized,16,JOYLOG_CHANNEL_TIMESTEP);
        Joylog::Capture(loopCounter,4,JOYLOG_CHANNEL_LOOP_COUNTER);
    }
    RealTimeElapsedQuantized=quantized;
    RealTimeElapsed=GetRealTimeElapsedFromQuantized(quantized);
}

void ResetWorldTime()
{
    WorldTimer.SetTime(Sim::GetTime());
    const float seconds = WorldTimer.GetSeconds();
    WorldTimeFrames = WorldTime = 1;
    _ReadWriteBarrier();
    WorldTimeSeconds = seconds;
    WorldTimeFramesElapsed = 0;
    WorldTimeElapsed = 0;
    WorldTimeElapsedFrame = 0;
    WorldLoopCounter = 0;
}

void PrepareWorldTimestep(float elapsed_time)
{
    if (NeedToPrepareWorldTimestep)
    {
        NeedToPrepareWorldTimestep = 0;
        WorldTimeElapsed = elapsed_time;
    }
}

void AdvanceWorldTime()
{
    if (NeedToPrepareWorldTimestep)
        return;
    NeedToPrepareWorldTimestep = 1;
    if (WorldTimeElapsed == 0.0f)
        return;
    float elapsed = WorldTimeElapsedFrame + WorldTimeElapsed;
    int frames = static_cast<int>(static_cast<long long>(elapsed * 60.0f));
    WorldTimeFrames += frames;
    WorldTimeFramesElapsed = frames;
    WorldTime = WorldTimeFrames;
    WorldTimeElapsedFrame = elapsed - frames * 0.01666666753590107f;
    WorldTimer.SetTime(Sim::GetTime());
    WorldTimeElapsed = 0;
    ++WorldLoopCounter;
    WorldTimeSeconds = WorldTimer.GetSeconds();
}

void AdvanceRealTime()
{
    float elapsed = RealTimeElapsedFrame + RealTimeElapsed;
    int frames = static_cast<int>(static_cast<long long>(elapsed * 60.0f));
    RealTimeElapsedFrame = elapsed - frames * 0.01666666753590107f;
    if (!frames)
        frames = 1;
    RealTimeFrames += frames;
    RealTimeFramesElapsed = frames;
    RealTime = RealTimeFrames;
    RealTimer = RealTimer + Timer(RealTimeElapsed);
    ++RealLoopCounter;
}

float GetDebugRealTime()
{
    const int num_frames = FrameCounter;
    const float frameSeconds = CurrentVideoMode == MODE_PAL ? 0.02f : 0.01666666753590107f;
    float frame_counter_seconds = num_frames * frameSeconds;
    if (LastFrameCounterTick)
    {
        const unsigned int ticker = bGetTicker();
        float fractional_time = bGetTickerDifference(LastFrameCounterTick, ticker) * 0.001f;
        float max_fractional_time = CurrentVideoMode == MODE_PAL ? 0.02f : 0.01666666753590107f;
        if (fractional_time > max_fractional_time)
            fractional_time = max_fractional_time;
        frame_counter_seconds += fractional_time;
    }
    return frame_counter_seconds;
}

static void IntToString2(char* string, int value, int num_digits, bool bLeadZero)
{
    if (num_digits <= 0)
        return;
    char* out = string + num_digits - 1;
    int remaining = num_digits;
    do
    {
        const int digit = value % 10;
        const int quotient = value / 10;
        if (!bLeadZero && digit == 0 && value < 10)
            *out-- = ' ';
        else
            *out-- = static_cast<char>('0' + digit);
        value = quotient;
    } while (--remaining);
}

static void PrintToString(char* string, int flags, int hours, int minutes, int seconds, int hundredths)
{
    bool keep_last_digit = (flags & 8) != 0;
    const char* format;
    int number;
    if (hours)
    {
        int minute_offset = 3;
        int second_offset = 6;
        switch (GetCurrentLanguage())
        {
        case eLANGUAGE_FRENCH:
            format = flags & 4 ? "00h00'00" : "--h--'--";
            minute_offset = 4;
            second_offset = 7;
            break;
        case eLANGUAGE_SWEDISH: case eLANGUAGE_DANISH: case eLANGUAGE_FINNISH:
            format = flags & 4 ? "00.00.00" : "--.--.--";
            break;
        default:
            format = flags & 4 ? "00:00:00" : "--:--:--";
            break;
        }
        bStrCpy(string, format);
        IntToString2(string, hours, 2, false);
        IntToString2(string + minute_offset, minutes, 2, true);
        IntToString2(string + second_offset, seconds, 2, true);
        if ((flags & 3) && hours > 9)
        {
            char temporary[32];
            int length = bStrLen(string);
            bStrCpy(temporary, string);
            if (!keep_last_digit)
                temporary[length - 1] = 0;
            bStrCpy(string + 1, temporary);
        }
    }
    else
    {
        if (minutes)
        {
            switch (GetCurrentLanguage())
            {
            case eLANGUAGE_FRENCH: format = flags & 4 ? "00'00\"00" : "--'--\"--"; break;
            case eLANGUAGE_GERMAN: format = flags & 4 ? "00:00:00" : "--:--:--"; break;
            case eLANGUAGE_DUTCH: case eLANGUAGE_POLISH:
                format = flags & 4 ? "00:00,00" : "--:--,--"; break;
            case eLANGUAGE_SWEDISH: case eLANGUAGE_DANISH: case eLANGUAGE_FINNISH:
                format = flags & 4 ? "00.00,00" : "--.--,--"; break;
            default: format = flags & 4 ? "00:00.00" : "--:--.--"; break;
            }
            bStrCpy(string, format);
            IntToString2(string, minutes, 2, false);
            IntToString2(string + 3, seconds, 2, true);
            IntToString2(string + 6, hundredths, 2, true);
            number = minutes;
        }
        else if (seconds)
        {
            switch (GetCurrentLanguage())
            {
            case eLANGUAGE_FRENCH: format = flags & 4 ? "00\"00" : "--\"--"; break;
            case eLANGUAGE_GERMAN: format = flags & 4 ? "00:00" : "--:--"; break;
            case eLANGUAGE_DUTCH: case eLANGUAGE_SWEDISH: case eLANGUAGE_DANISH:
            case eLANGUAGE_POLISH: case eLANGUAGE_FINNISH:
                format = flags & 4 ? "00,00" : "--,--"; break;
            default: format = flags & 4 ? "00.00" : "--.--"; break;
            }
            bStrCpy(string, format);
            IntToString2(string, seconds, 2, false);
            IntToString2(string + 3, hundredths, 2, true);
            number = seconds;
        }
        else
        {
            switch (GetCurrentLanguage())
            {
            case eLANGUAGE_FRENCH: format = flags & 4 ? "0\"00" : "0\"--"; break;
            case eLANGUAGE_GERMAN: format = flags & 4 ? "0:00" : "0:--"; break;
            case eLANGUAGE_DUTCH: case eLANGUAGE_SWEDISH: case eLANGUAGE_DANISH:
            case eLANGUAGE_POLISH: case eLANGUAGE_FINNISH:
                format = flags & 4 ? "0,00" : "0,--"; break;
            default: format = flags & 4 ? "0.00" : "0.--"; break;
            }
            bStrCpy(string, format);
            IntToString2(string + 2, hundredths, 2, true);
            number = 10;
        }
        if ((flags & 3) && number > 9)
        {
            char temporary[32];
            int length = bStrLen(string);
            bStrCpy(temporary, string);
            if (!keep_last_digit)
                temporary[length - 1] = 0;
            bStrCpy(string + 1, temporary);
        }
        if (flags & 16)
            string[bStrLen(string) - 3] = 0;
    }
    if (flags & 1)
        string[0] = '-';
    else if (flags & 2)
        string[0] = '+';
}

void Timer::GetHoursMinsSeconds(int* hours, int* minutes, int* seconds, int* thousandths_seconds)
{
    int whole_seconds = PackedTime / 4000;
    int fraction = (PackedTime - whole_seconds * 4000) * 1000;
    *hours = whole_seconds / 3600;
    whole_seconds -= *hours * 3600;
    *minutes = whole_seconds / 60;
    *seconds = whole_seconds - *minutes * 60;
    *thousandths_seconds = fraction / 4000;
}

void Timer::PrintToString(char* string, int flags)
{
    if (!IsSet())
    {
        ::PrintToString(string, flags, 0, 0, 0, 0);
    }
    else
    {
        int hours, minutes, seconds, thousandths_seconds;
        if (PackedTime < 0)
        {
            PackedTime = -PackedTime;
            GetHoursMinsSeconds(&hours, &minutes, &seconds, &thousandths_seconds);
            PackedTime = -PackedTime;
        }
        else
            GetHoursMinsSeconds(&hours, &minutes, &seconds, &thousandths_seconds);
        if (PackedTime < 0)
            flags |= 1;
        ::PrintToString(string, flags, hours, minutes, seconds, thousandths_seconds / 10);
    }
}

int Timer::CountDown(float fSeconds)
{
    if (IsSet())
    {
        PackedTime -= static_cast<long>(static_cast<long long>(fSeconds * 4000.0f));
        if (PackedTime < 0)
            ResetLow();
    }
    return IsSet();
}

float Timer::GetSecondsRounded(float fIotaSeconds)
{
    float fSeconds = GetSeconds();
    float fIotaUnits = fSeconds / fIotaSeconds;
    float fTruncated = static_cast<float>(static_cast<int>(static_cast<long long>(fIotaUnits)));
    if (fTruncated > fIotaUnits)
        fTruncated -= 1.0f;

    const float fFractional =
        static_cast<const volatile float&>(fIotaUnits) -
        static_cast<const volatile float&>(fTruncated);
    if (fFractional >= 0.5f)
        fTruncated = static_cast<const volatile float&>(fTruncated) + 1.0f;
    static_cast<volatile float&>(fSeconds) = fTruncated * fIotaSeconds * 4000.0f;
    float t = static_cast<float>(static_cast<int>(static_cast<long long>(fSeconds)));
    if (t < fSeconds)
        t += 1.0f;
    return t * 0.00025f;
}

void Timer::PrintToString(char* string, float increment, int flags)
{
    Timer timer(GetSecondsRounded(increment));
    timer.PrintToString(string, flags);
}

void Timer::RoundTime(float fIotaSeconds)
{
    SetTime(GetSecondsRounded(fIotaSeconds));
}

void Timer::SetPackedTime(int packedTime)
{
    PackedTime=packedTime;
}
