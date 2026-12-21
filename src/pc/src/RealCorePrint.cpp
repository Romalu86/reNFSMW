#include <C99Format.h>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "RealCorePrint.hpp"
#include <cstdio>
#include <cwchar>
#include <cstdlib>
#include <cstring>
#include <memory>

// Native RealCore print initialization and its actual callees; SDK credit0.
// The descriptive names and PC source placement have separate journal records.
static void PrintConsoleText(int, const char* text) {
    std::printf("%s", text);
}
static void PrintDebuggerText(int, const char* text) {
    OutputDebugStringA(text);
}

struct PrintChannelState {
    const char* name;
    bool enabled;
    bool predefined;
};
struct PrintDeviceState {
    const char* name;
    void (*output)(int, const char*);
    bool enabled;
};

// Exact native tables:64 channel slots and8 output-device slots. Natural
// alignment supplies their8/12-byte strides; there are no fabricated fields.
static PrintChannelState PrintChannels[64] = {
    { "print_ch_all", false, true },
    { "print_ch_real", false, true },
    { "print_ch_alert", true, true },
    { "print_ch_debug", false, true },
    { "print_ch_std", false, true },
    { "print_ch_system", false, true },
    { "print_ch_codec", false, true },
    { "print_ch_math", false, true },
    { "print_ch_memory", false, true },
    { "print_ch_file", false, true },
    { "print_ch_stream", false, true },
    { "print_ch_input", false, true },
    { "print_ch_eaglcore", false, true },
    { "print_ch_eaglanim", false, true },
    { "print_ch_eaglrend", false, true }
};
static PrintDeviceState PrintDevices[8] = {
    { "print_dev_console", PrintConsoleText, true },
    { "print_dev_debugger", PrintDebuggerText, true }
};
static bool PrintInitialized;

// PC007F3611..007F364C. Original register-internal arguments are normalized
// to typed parameters;0 selects all slots,1 only the predefined channels.
static void SetPrintChannelFlag(int channel, bool enabled) {
    if (!channel) {
        for (int index = 0; index < 64; ++index)
            PrintChannels[index].enabled = enabled;
    } else if (channel == 1) {
        for (int index = 0; index < 64; ++index)
            if (PrintChannels[index].predefined)
                PrintChannels[index].enabled = enabled;
    } else {
        PrintChannels[channel].enabled = enabled;
    }
}

// PC007F364C..007F369D. The result is the matching prefix length, not an
// equality predicate; a longer common prefix wins the table lookup.
static int CountPrintNamePrefix(const char* registered, const char* requested) {
    int length = 0;
    while (*registered && *requested) {
        int first = static_cast<signed char>(*registered);
        int second = static_cast<signed char>(*requested);
        if (first >= 'A' && first <= 'Z')
            first += 'a' - 'A';
        if (second >= 'A' && second <= 'Z')
            second += 'a' - 'A';
        if (first != second)
            break;
        ++length;
        ++registered;
        ++requested;
    }
    return length;
}

// PC007F369D..007F36F5. Retain both native length scans and the extra NUL
// after the copied range. The callers preserve the contiguous260-byte frame
// region, so a full-length value can overwrite its adjacent delimiter byte.
static void CopyLowercasePrintOption(char* destination, const char* text, unsigned int capacity) {
    unsigned int length = static_cast<unsigned int>(std::strlen(text));
    if (length >= capacity - 1u)
        length = capacity - 1u;
    else
        length = static_cast<unsigned int>(std::strlen(text));
    for (unsigned int index = 0; index <= length; ++index) {
        int value = static_cast<signed char>(text[index]);
        if (value >= 'A' && value <= 'Z')
            value += 'a' - 'A';
        destination[index] = static_cast<char>(value);
    }
    destination[length + 1u] = 0;
}

// PC007F36F5..007F3732.
static int FindPrintDevice(const char* name) {
    int selected = -1;
    int bestLength = 0;
    for (int index = 0; index < 8; ++index) {
        if (PrintDevices[index].name) {
            const int length = CountPrintNamePrefix(PrintDevices[index].name, name);
            if (length > bestLength) {
                selected = index;
                bestLength = length;
            }
        }
    }
    return selected;
}

// PC007F3732..007F3767.
static int FindPrintChannel(const char* name) {
    int selected = -1;
    int bestLength = 0;
    for (int index = 0; index < 64; ++index) {
        if (PrintChannels[index].name) {
            const int length = CountPrintNamePrefix(PrintChannels[index].name, name);
            if (length > bestLength) {
                selected = index;
                bestLength = length;
            }
        }
    }
    return selected;
}

// PC007F3767..007F37E7. The delimiter occupies the last native frame bytes.
static char* PrintToken(char* input,const char* delimiters,char** cursor)
{
    char* begin=input?input:*cursor;
    begin+=std::strspn(begin,delimiters);
    if (!*begin) { *cursor=begin; return 0; }
    char* end=begin+std::strcspn(begin,delimiters);
    if (*end) *end++=0;
    *cursor=end;
    return begin;
}

static void ApplyPrintDeviceOptions(const char* text) {
    char storage[260];
    std::memcpy(storage + 256, " ,", 3);
    CopyLowercasePrintOption(storage, text, 256);
    char* cursor = 0;
    for (char* token = PrintToken(storage, storage + 256, &cursor); token;
         token = PrintToken(0, storage + 256, &cursor)) {
        if (*token == '-') {
            const int index = FindPrintDevice(token + 1);
            if (index >= 0)
                PrintDevices[index].enabled = false;
        } else {
            const int index = FindPrintDevice(token);
            if (index >= 0)
                PrintDevices[index].enabled = true;
        }
    }
}

// PC007F37E7..007F385B. Both '-' and '!' disable the selected channel.
static void ApplyPrintChannelOptions(const char* text) {
    char storage[260];
    std::memcpy(storage + 256, " ,;", 4);
    CopyLowercasePrintOption(storage, text, 256);
    char* cursor = 0;
    for (char* token = PrintToken(storage, storage + 256, &cursor); token;
         token = PrintToken(0, storage + 256, &cursor)) {
        if (*token == '-' || *token == '!') {
            const int index = FindPrintChannel(token + 1);
            if (index >= 0)
                SetPrintChannelFlag(index, false);
        } else {
            const int index = FindPrintChannel(token);
            if (index >= 0)
                SetPrintChannelFlag(index, true);
        }
    }
}

static void ApplyPrintEnvironment(const char* name, void (*apply)(const char*)) {
    const char* text=std::getenv(name);
    if (text) apply(text);
}

// PC007F3952..007F3989; environment overrides follow the explicit selection.
static void SetPrintDeviceEnabled(int device, bool enabled) {
    if (PrintDevices[device].output) {
        PrintDevices[device].enabled = enabled;
        ApplyPrintEnvironment("PRINT_DEVICE", ApplyPrintDeviceOptions);
    }
}

// PC007F39E4..007F3A0B.
static void SetPrintChannelEnabled(int channel, bool enabled) {
    SetPrintChannelFlag(channel, enabled);
    ApplyPrintEnvironment("PRINT_CHANNEL", ApplyPrintChannelOptions);
}

// PC007F3A72..007F3AE4. Preserve predefined records and clear custom slots.
void InitializePrintChannels() {
    if (PrintInitialized)
        return;
    PrintInitialized = true;
    for (int index = 0; index < 8; ++index)
        PrintDevices[index].enabled = false;
    for (int index = 0; index < 64; ++index)
        PrintChannels[index].enabled = false;
    for (int index = 6; index < 8; ++index) {
        PrintDevices[index].name = 0;
        PrintDevices[index].output = 0;
    }
    for (int index = 32; index < 64; ++index) {
        PrintChannels[index].name = 0;
        PrintChannels[index].predefined = false;
    }
    SetPrintChannelEnabled(2, true);
    SetPrintDeviceEnabled(0, true);
}

void PrintFormattedChannel(int channel,const char* format,std::va_list arguments)
{
    if (!PrintChannels[channel].enabled) return;
    char text[2048];
    C99Format::VPrint(text,sizeof(text),format,arguments);text[sizeof(text)-1]=0;
    for (unsigned i=0;i<sizeof(PrintDevices)/sizeof(PrintDevices[0]);++i) {
        const PrintDeviceState& device=PrintDevices[i];
        if (device.enabled && device.output) device.output(channel,text);
    }
}
void PrintFormattedChannel(int channel,const wchar_t* format,std::va_list arguments)
{
    if (!PrintChannels[channel].enabled) return;
    wchar_t wide[2048];char text[2048];
    _vsnwprintf(wide,2048,format,arguments);wide[2047]=0;
    unsigned int length=0;
    while (wide[length]) { text[length]=static_cast<char>(wide[length]);++length; }
    text[length]=0;
    for (unsigned i=0;i<sizeof(PrintDevices)/sizeof(PrintDevices[0]);++i) {
        const PrintDeviceState& device=PrintDevices[i];
        if (device.enabled && device.output) device.output(channel,text);
    }
}
