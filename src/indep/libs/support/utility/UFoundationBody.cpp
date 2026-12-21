#include <cstddef>
#include <windows.h>
#include "FixedText.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Original enum spelling and values: FDR15/01061318.
enum FoundationVideoMode
{
    kFoundationVideoMode_Undefined = 0,
    kFoundationVideoMode_NTSC = 1,
    kFoundationVideoMode_PAL = 2,
    kFoundationVideoMode_PAL60 = 3,
    kFoundationVideoMode_NumModes = 4
};

#pragma bss_seg(push, ".bss$X59")
static FoundationVideoMode gMasterVideoMode;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X60")
void (*UFoundation_AssertMessage)(const char*);
#pragma bss_seg(pop)
const char* gPcFoundationAbortFile = "<unknown>";
int gPcFoundationAbortLine = 0;
extern "C" {
    __declspec(selectany) extern const float kPcFoundationVideoModeRates[4] = {60.0f, 60.0f, 50.0f, 60.0f};
}

void SetFoundationVideoMode(FoundationVideoMode fdm)
{
    gMasterVideoMode = fdm;
}

FoundationVideoMode GetFoundationVideoMode()
{
    return gMasterVideoMode;
}

float GetFoundationVideoModeRate()
{
    return kPcFoundationVideoModeRates[gMasterVideoMode];
}

__declspec(noreturn) void FoundationAbort(const char* msgin)
{
    char message[256];
    std::strncpy(message, msgin, 253);
    message[253] = '\0';
    std::strcat(message, "\n");
    OutputDebugStringA(message);
    std::printf("ABORTING:  %s\n", message);
    std::exit(1);
}

extern "C" __declspec(noreturn) void Platform_Abort(const char* format, ...)
{
    char message[1024];
    va_list args;
    va_start(args, format);
    {
        const int formatted = _vsnprintf(message, sizeof(message), format, args);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message))
            message[sizeof(message) - 1] = 0;
    }
    va_end(args);
    const std::size_t length = std::strlen(message);
    const int line = gPcFoundationAbortLine;
    const char* file = gPcFoundationAbortFile;
    {
        const int formatted = _snprintf(message + length, sizeof(message) - length, " [FILE=%s, LINE=%d]", file, line);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message) - length)
            message[sizeof(message) - 1] = 0;
    }
    FoundationAbort(message);
}

void AssertMessage(const char* format, ...)
{
    char message[1024];
    va_list args;
    va_start(args, format);
    {
        const int formatted = _vsnprintf(message, sizeof(message), format, args);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message))
            message[sizeof(message) - 1] = 0;
    }
    va_end(args);
    void (*callback)(const char*) = UFoundation_AssertMessage;
    if (callback)
        callback(message);
    else
        FoundationAbort(message);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void AssertFileLineMessage(const char* file, int line, const char* format, ...)
{
    char message[1024];
    {
        const int formatted = _snprintf(message, sizeof(message) - 2, "ASSERTION FAILURE\n------------------------------------------------------------------------------------------------------------\n%s(%d):\n(", file, line);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message) - 2)
            message[sizeof(message) - 3] = 0;
    }
    const std::size_t length = std::strlen(message);
    va_list args;
    va_start(args, format);
    {
        const int formatted = _vsnprintf(message + length, sizeof(message) - 2 - length, format, args);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message) - 2 - length)
            message[sizeof(message) - 3] = 0;
    }
    va_end(args);
    char* end = message;
    while (*end)
        ++end;
    void (*callback)(const char*) = UFoundation_AssertMessage;
    end[0] = ')';
    end[1] = '\n';
    end[2] = '\0';
    if (callback)
        callback(message);
    else
        FoundationAbort(message);
}
#pragma inline_depth()
#pragma optimize("", on)

void AssertFileLine(const char* file, int line)
{
    char message[512];
    {
        const int formatted = _snprintf(message, sizeof(message), "ASSERT  -- %s(%d)\n", file, line);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message))
            message[sizeof(message) - 1] = 0;
    }
    void (*callback)(const char*) = UFoundation_AssertMessage;
    if (callback)
        callback(message);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void AssertLineMessage(int line, const char* format, ...)
{
    char message[1024];
    {
        const int formatted = _snprintf(message, sizeof(message) - 2, "ASSERTION FAILURE\n------------------------------------------------------------------------------------------------------------\n%s(%d):\n(", "Some file", line);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message) - 2)
            message[sizeof(message) - 3] = 0;
    }
    const std::size_t length = std::strlen(message);
    va_list args;
    va_start(args, format);
    {
        const int formatted = _vsnprintf(message + length, sizeof(message) - 2 - length, format, args);
        if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message) - 2 - length)
            message[sizeof(message) - 3] = 0;
    }
    va_end(args);
    char* end = message;
    while (*end)
        ++end;
    end[0] = ')';
    end[1] = '\n';
    void (*callback)(const char*) = UFoundation_AssertMessage;
    end[2] = '\0';
    if (callback)
        callback(message);
    else
        FoundationAbort(message);
}
#pragma inline_depth()
#pragma optimize("", on)

void AssertLine(int line)
{
    char message[1024];
    std::sprintf(message, "ASSERTION FAILURE\n------------------------------------------------------------------------------------------------------------\n%s(%d):\n", "Some file", line);
    void (*callback)(const char*) = UFoundation_AssertMessage;
    if (callback)
        callback(message);
    else
        FoundationAbort(message);
}
