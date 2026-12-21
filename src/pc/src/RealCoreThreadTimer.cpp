#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#ifndef WINVER
#define WINVER 0x0501
#endif
#include "../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#if defined(_MSC_VER)
#include <process.h>
#define THREAD_ENTRY_CALL __stdcall
#else
#define THREAD_ENTRY_CALL __attribute__((stdcall))
extern "C" std::uintptr_t _beginthreadex(void*, unsigned int,
    unsigned int (THREAD_ENTRY_CALL *)(void*), void*, unsigned int, unsigned int*);
extern "C" void _endthreadex(unsigned int);
#endif

// Native SDK runtime dependencies. These implementations carry no authored
// game-function credit; original PC file placement is unconfirmed.
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT01")
#endif
static int MainThreadInitialized;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT02")
#endif
static DWORD MainThreadId;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT03")
#endif
static HANDLE MainThreadHandle;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif

struct ThreadStartParameters {
    volatile int ready;
    int (*function)(void*);
    void* context;
};

// PC007EC1D3..007EC1F9. Copy the stack packet before acknowledging the parent.
static unsigned int THREAD_ENTRY_CALL ExecuteThreadStart(void* parameter) {
    ThreadStartParameters* packet = static_cast<ThreadStartParameters*>(parameter);
    const ThreadStartParameters copied = *packet;
    packet->ready = 1;
    return static_cast<unsigned int>(copied.function(copied.context));
}

// PC007EC1F9..007EC23D.
void THREAD_init() {
    if (!MainThreadInitialized) {
        MainThreadId = GetCurrentThreadId();
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(),
            &MainThreadHandle, 0, FALSE, DUPLICATE_SAME_ACCESS);
        MainThreadInitialized = 1;
    }
}

// PC007EC23D..007EC268; descriptive name for the original Windows cleanup.
void ReleaseMainThreadHandle() {
    if (MainThreadInitialized) {
        const HANDLE handle = MainThreadHandle;
        MainThreadInitialized = 0;
        CloseHandle(handle);
        MainThreadHandle = 0;
        MainThreadId = 0;
    }
}

// PC007EC268..007EC298. No source-visible reset of THREAD storage follows.
void THREAD_destroy(THREAD* thread) {
    const HANDLE handle = thread == reinterpret_cast<THREAD*>(~std::uintptr_t(0))
        ? GetCurrentThread()
        : reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(thread->reserved[1]));
    if (handle)
        TerminateThread(handle, 0);
    CloseHandle(handle);
}

// PC007EC298..007EC2A8.
#pragma optimize("s", on)
#pragma optimize("y", off)
void THREAD_yield(int duration) {
    SleepEx(static_cast<DWORD>(duration), TRUE);
}
#pragma optimize("", on)

// PC007EC2A8..007EC2D0; the multiplication wraps before signed division.
void THREAD_yieldticks(int ticks) {
    int frequency = TIMER_getfrequency();
    if (!frequency)
        frequency = 100;
    const int duration = static_cast<int>(static_cast<unsigned int>(ticks) * 1000u) / frequency;
    SleepEx(static_cast<DWORD>(duration), TRUE);
}

// PC007EC2D0..007EC30A.
bool THREAD_iscurrent(THREAD* thread) {
    if (!thread)
        return GetCurrentThreadId() == MainThreadId;
    if (thread == reinterpret_cast<THREAD*>(~std::uintptr_t(0)))
        return true;
    const DWORD current = GetCurrentThreadId();
    return static_cast<DWORD>(thread->reserved[2]) == current;
}

// PC007EC30A..007EC377. Unknown Win32 priority values map to normal.
int THREAD_getpriority(THREAD* thread) {
    HANDLE handle;
    if (!thread)
        handle = MainThreadHandle;
    else if (thread == reinterpret_cast<THREAD*>(~std::uintptr_t(0)))
        handle = GetCurrentThread();
    else
        handle = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(thread->reserved[1]));
    if (handle) {
    switch (GetThreadPriority(handle)) {
    case THREAD_PRIORITY_TIME_CRITICAL: return 3;
    case THREAD_PRIORITY_HIGHEST: return 2;
    case THREAD_PRIORITY_ABOVE_NORMAL: return 1;
    case THREAD_PRIORITY_NORMAL: return 0;
    case THREAD_PRIORITY_BELOW_NORMAL: return -1;
    case THREAD_PRIORITY_LOWEST: return -2;
    case THREAD_PRIORITY_IDLE: return -3;
    default: return 0;
    }    }
    return 0;
}

// PC007EC377..007EC3EA; the native return is true even if Win32 rejects it.
bool THREAD_setpriority(THREAD* thread, int priority) {
    HANDLE handle;
    if (!thread)
        handle = MainThreadHandle;
    else if (thread == reinterpret_cast<THREAD*>(~std::uintptr_t(0)))
        handle = GetCurrentThread();
    else
        handle = reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(thread->reserved[1]));
    if (handle) {
        int nativePriority;
        switch (priority) {
        case -3: nativePriority = THREAD_PRIORITY_IDLE; break;
        case -2: nativePriority = THREAD_PRIORITY_LOWEST; break;
        case -1: nativePriority = THREAD_PRIORITY_BELOW_NORMAL; break;
        case 0: nativePriority = THREAD_PRIORITY_NORMAL; break;
        case 1: nativePriority = THREAD_PRIORITY_ABOVE_NORMAL; break;
        case 2: nativePriority = THREAD_PRIORITY_HIGHEST; break;
        case 3: nativePriority = THREAD_PRIORITY_TIME_CRITICAL; break;
        default: nativePriority = THREAD_PRIORITY_NORMAL; break;
        }
        SetThreadPriority(handle, nativePriority);
    }
    return true;
}

// PC007EC3EA..007EC413.
bool HasThreadExited(THREAD* thread) {
    DWORD code;
    if (GetExitCodeThread(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(thread->reserved[1])), &code))
        return code != STILL_ACTIVE;
    return false;
}

// PC007EC413..007EC446. A zero timeout is an unbounded native polling loop.
// THREAD_waitexit is defined with the other OS wait primitives in RealSystemMutex.cpp.


// PC007EC446..007EC44F. Preserve CRT thread cleanup before the OS exit.
void THREAD_exit() {
    _endthreadex(0);
}

// PC007EC44F..007EC4D2. The ready word retains the native memory handshake;
// volatile prevents a modern compiler from caching that stack word.
bool THREAD_create(THREAD* volatile thread, int (*function)(void*), void* context,
                   void*, int stackSize, int priority) {
    THREAD temporary;
    THREAD* result = thread;
    if (!thread)
        result = &temporary;
    ThreadStartParameters start = { 0, function, context };
    result->reserved[1] = static_cast<int>(_beginthreadex(0, static_cast<unsigned int>(stackSize),
        ExecuteThreadStart, &start, CREATE_SUSPENDED,
        reinterpret_cast<unsigned int*>(&result->reserved[2])));
    if (result->reserved[1]) {
    THREAD_setpriority(result, priority);
    ResumeThread(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(result->reserved[1])));
    while (!start.ready)
        SleepEx(1, TRUE);
    if (!thread)
        CloseHandle(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(result->reserved[1])));
    return true;
    }
    return false;
}

struct TimerStorage {
    HANDLE handle;
    LARGE_INTEGER nextExpiration;
    long long interval;
};
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma data_seg(".bss$RT00")
#endif
static TimerStorage PeriodicTimer = { INVALID_HANDLE_VALUE, {}, 0 };
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma data_seg(MW_INITIALIZED_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT07")
#endif
static int TimerInitialized;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT12")
#endif
static volatile unsigned int TimerTickCount;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT13")
#endif
static volatile unsigned int TimerTotalTicks;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
// Shared actual PC cell9BB12C, also read directly by the PATH SDK's time math.
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT11")
#endif
volatile int TimerFrequency;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT09")
#endif
static unsigned int LastElapsedTick;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT08")
#endif
static unsigned int TimerTimeoutTick;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT10")
#endif
static void (*TimerCallbacks[8])();
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif

struct SynchronousTask {
    void (*function)(void*, int);
    void* context;
    int interval;
    int deadline;
    int running;
};
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT04")
#endif
static SynchronousTask SynchronousTasks[16];
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT05")
#endif
static int TaskReservationCount;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(".bss$RT06")
#endif
static unsigned int LastTaskDispatchTick;
#if defined(_MSC_VER) && _MSC_VER == 1310
#pragma bss_seg(MW_ZERO_SECTION)
#endif

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(THREAD) == 12, "Native PC thread storage");
static_assert(sizeof(SIGNAL) == 8, "Native PC signal storage");
static_assert(sizeof(ThreadStartParameters) == 12, "Native thread start packet");
static_assert(sizeof(TimerStorage) == 24, "Native periodic timer storage");
static_assert(sizeof(SynchronousTask) == 20, "Native synchronous task storage");
#endif

// PC007EC4D2..007EC567. Keep the original fixed-slot selection and write order.
void SYNCTASK_add(void (*function)(void*, int), int interval, int delay, void* context) {
    if (interval == -1)
        interval = 0;
    else if (!interval)
        interval = 1;
    int skip = TaskReservationCount++;
    int selected = -1;
    for (int index = 0; index < 16; ++index) {
        if (SynchronousTasks[index].function != function) {
            if (SynchronousTasks[index].function || selected != -1)
                continue;
            if (skip) {
                --skip;
                continue;
            }
        }
        selected = index;
    }
    SynchronousTasks[selected].running = 0;
    SynchronousTasks[selected].context = context;
    const int deadline = static_cast<int>(TimerTotalTicks + static_cast<unsigned int>(delay));
    --TaskReservationCount;
    SynchronousTasks[selected].interval = interval;
    SynchronousTasks[selected].function = function;
    SynchronousTasks[selected].deadline = deadline;
}

// PC007EC567..007EC59C.
void SYNCTASK_del(void (*function)(void*, int)) {
    int index;
    for (index = 0; index < 16; ++index)
        if (SynchronousTasks[index].function == function)
            break;
    if (index < 16 && SynchronousTasks[index].function == function)
        SynchronousTasks[index].function = 0;
}

// PC007EC59C..007EC601. Callbacks run only on the captured main thread.
void SYNCTASK_run() {
    if (THREAD_iscurrent(0)) {
        LastTaskDispatchTick = TimerTotalTicks;
        for (int index = 0; index < 16; ++index) {
            SynchronousTask& task = SynchronousTasks[index];
            if (task.function && static_cast<int>(TimerTotalTicks) >= task.deadline && !task.running) {
                task.running = 1;
                task.function(task.context, static_cast<int>(TimerTotalTicks - task.deadline));
                task.deadline = static_cast<int>(TimerTotalTicks + task.interval);
                task.running = 0;
            }
        }
    }
}

// PC007EC601..007EC67E. Timer callbacks may change later callback slots.
static int RunPeriodicTimer(void*) {
    for (;;) {
        WaitForSingleObject(PeriodicTimer.handle, INFINITE);
        if (!PeriodicTimer.interval)
            break;
        TimerTickCount = TimerTickCount + 1u;
        TimerTotalTicks = TimerTotalTicks + 1u;
        for (int index = 0; index < 8; ++index) {
            void (*function)() = TimerCallbacks[index];
            if (function)
                function();
        }
        PeriodicTimer.nextExpiration.QuadPart = static_cast<long long>(
            static_cast<unsigned long long>(PeriodicTimer.nextExpiration.QuadPart) +
            static_cast<unsigned long long>(PeriodicTimer.interval));
        SetWaitableTimer(PeriodicTimer.handle, &PeriodicTimer.nextExpiration, 0, 0, 0, FALSE);
    }
    TimerFrequency = 0;
    return 0;
}

// PC007EC67E..007EC750. Interval is signed100ns units; start a detached thread.
int TIMER_init(int frequency) {
    if (!TimerInitialized) {
        MEM_clear(const_cast<void (**)()>(TimerCallbacks), sizeof(TimerCallbacks));
        MEM_clear(&PeriodicTimer, sizeof(PeriodicTimer));
        TimerTotalTicks = 0;
        TimerInitialized = 1;
    }
    TimerTickCount = 0;
    PeriodicTimer.handle = CreateWaitableTimerA(0, TRUE, 0);
    PeriodicTimer.interval = 10000000 / frequency;
    THREAD_create(0, RunPeriodicTimer, 0, 0, 0, 2);
    SYSTEMTIME now;
    FILETIME fileTime;
    GetSystemTime(&now);
    SystemTimeToFileTime(&now, &fileTime);
    const unsigned long long absoluteTime =
        static_cast<unsigned long long>(fileTime.dwLowDateTime) |
        (static_cast<unsigned long long>(fileTime.dwHighDateTime) << 32);
    PeriodicTimer.nextExpiration.QuadPart = static_cast<long long>(absoluteTime +
        static_cast<unsigned long long>(PeriodicTimer.interval));
    TimerFrequency = frequency;
    SetWaitableTimer(PeriodicTimer.handle, &PeriodicTimer.nextExpiration, 0, 0, 0, FALSE);
    return TimerFrequency;
}

// PC007EC750..007EC79F. Preserve the original SetEvent boundary and wait loop.
void TIMER_restore() {
    const HANDLE handle = PeriodicTimer.handle;
    PeriodicTimer.interval = 0;
    SetEvent(handle);
    while (TimerFrequency)
        THREAD_yield(1);
    CloseHandle(PeriodicTimer.handle);
    MEM_clear(&PeriodicTimer, sizeof(PeriodicTimer));
    PeriodicTimer.handle = INVALID_HANDLE_VALUE;
}

// PC007ECCE4..007ECD1A.
void TIMER_addtask(void (*function)()) {
    for (int existing = 0; existing < 8; ++existing)
        if (TimerCallbacks[existing] == function)
            return;
    for (int index = 0; index < 8; ++index) {
        if (!TimerCallbacks[index]) {
            TimerCallbacks[index] = function;
            return;
        }
    }
}

// PC007ECD1A..007ECD3D.
void TIMER_removetask(void (*function)()) {
    for (int index = 0; index < 8; ++index) {
        if (TimerCallbacks[index] == function) {
            TimerCallbacks[index] = 0;
            return;
        }
    }
}

int TIMER_gettick() { return static_cast<int>(TimerTickCount); }
int TIMER_getfrequency() { return TimerFrequency; }

// PC007ECD43..007ECD56.
int TIMER_elapsedticks() {
    const unsigned int current = TimerTickCount;
    const unsigned int previous = LastElapsedTick;
    LastElapsedTick = current;
    return static_cast<int>(current - previous);
}

// PC007ECD56..007ECD70. Reload after the zero store, as in the native body.
void TIMER_reset() {
    TimerTickCount = 0;
    const unsigned int current = TimerTickCount;
    LastElapsedTick = current;
    TimerTimeoutTick = current;
}

// PC007ECD70..007ECD82.
void TIMER_settimeout(int ticks) {
    TimerTimeoutTick = TimerTickCount + static_cast<unsigned int>(ticks);
}

// PC007ECD82..007ECD94. The comparison is signed and returns an int.
int TIMER_testtimeout() {
    return static_cast<int>(TimerTickCount) >= static_cast<int>(TimerTimeoutTick);
}

// PC007ECD94..007ECDBC. Unlike waittimeout, use the sign of wrapped subtraction.
void TIMER_waitticks(int ticks) {
    const unsigned int deadline = TimerTickCount + static_cast<unsigned int>(ticks);
    while (static_cast<int>(TimerTickCount - deadline) < 0) {
        SYNCTASK_run();
        THREAD_yield(0);
    }
}

// PC007ECDC2..007ECDDF. The initial jump enters the signed deadline comparison.
void TIMER_waittimeout() {
    while (static_cast<int>(TimerTickCount) < static_cast<int>(TimerTimeoutTick)) {
        SYNCTASK_run();
        THREAD_yield(0);
    }
}

// PC007ECC4A..007ECC6D. Failure leaves the caller's opaque handle slot alone.
bool SIGNAL_create(SIGNAL* signal) {
    const HANDLE event = CreateEventA(0, FALSE, FALSE, 0);
    if (event) {
        signal->reserved[1] = static_cast<int>(reinterpret_cast<std::uintptr_t>(event));
        return true;
    }
    return false;
}

void SIGNAL_set(SIGNAL* signal) {
    SetEvent(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(signal->reserved[1])));
}

bool SIGNAL_test(SIGNAL* signal) {
    return WaitForSingleObject(reinterpret_cast<HANDLE>(
        static_cast<std::uintptr_t>(signal->reserved[1])), 0) == WAIT_OBJECT_0;
}

void SIGNAL_wait(SIGNAL* signal) {
    WaitForSingleObject(reinterpret_cast<HANDLE>(
        static_cast<std::uintptr_t>(signal->reserved[1])), INFINITE);
}

// PC007ECCA9..007ECCD3; no zero-frequency fallback in this API.
bool SIGNAL_time(SIGNAL* signal, int ticks) {
    const int frequency = TIMER_getfrequency();
    const int duration = static_cast<int>(static_cast<unsigned int>(ticks) * 1000u) / frequency;
    return WaitForSingleObject(reinterpret_cast<HANDLE>(
        static_cast<std::uintptr_t>(signal->reserved[1])), static_cast<DWORD>(duration)) == WAIT_OBJECT_0;
}

void SIGNAL_destroy(SIGNAL* signal) {
    CloseHandle(reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(signal->reserved[1])));
}

#undef THREAD_ENTRY_CALL

#include <CpuInstructions.h>
#include <cstring>

namespace MovieRuntime {
namespace {
struct ProcessorInfo
{
    std::uint64_t frequency;
    unsigned int features;
    unsigned int processorCount;
    unsigned char family,model,stepping,vendor;
    char vendorName[16];
    char name[20];
};

ProcessorInfo processorInfo;
bool processorInfoReady;

const char* ProcessorName(const ProcessorInfo& info)
{
    if (info.vendor == 1)
    {
        if (!(info.features & 0x02000000u)) return "Pentium II";
        return info.features & 0x04000000u ? "Pentium IV" : "Pentium III";
    }
    if (info.vendor == 2)
    {
        if (!(info.features & 0x02000000u)) return "Athlon";
        return info.processorCount >= 2 ? "AthlonMP" : "AthlonXP";
    }
    if (info.vendor == 4) return "Cyrix";
    if (info.vendor == 8) return "WinChip";
    return "Unknown";
}

std::uint64_t ReadProcessorCounter()
{
    LARGE_INTEGER value = {};
    QueryPerformanceCounter(&value);
    return static_cast<std::uint64_t>(value.QuadPart);
}

void WaitForCounter(std::uint64_t period)
{
    const std::uint64_t start = ReadProcessorCounter();
    unsigned int attempts = 1000000;
    for (;;)
    {
        const std::uint64_t now = ReadProcessorCounter();
        if (now == start && --attempts == 0) break;
        if (now-start >= period) break;
    }
}

std::uint64_t ProcessorFrequency()
{
    DWORD mhz = 0,bytes = sizeof(mhz),type = REG_DWORD;
    HKEY key;
    if (RegOpenKeyA(HKEY_LOCAL_MACHINE,"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",&key) == ERROR_SUCCESS)
    {
        RegQueryValueExA(key,"~MHz",0,&type,reinterpret_cast<BYTE*>(&mhz),&bytes);
        RegCloseKey(key);
    }
    if (mhz) return static_cast<std::uint64_t>(mhz)*1000000u;
    LARGE_INTEGER frequency = {};
    QueryPerformanceFrequency(&frequency);
    const std::uint64_t period = static_cast<std::uint64_t>(frequency.QuadPart)/5;
    unsigned int lowest = 0,second = 0;
    for (int i=0; i<5; ++i)
    {
        WaitForCounter(1);
        const unsigned int start = CpuInstructions::ReadTimestampLow();
        WaitForCounter(period);
        const unsigned int elapsed = CpuInstructions::ReadTimestampLow()-start;
        if (!lowest || elapsed < lowest)
        {
            second = lowest;
            lowest = elapsed;
        }
        else if (!second || elapsed < second) second = elapsed;
    }
    return static_cast<std::uint64_t>(second ? second : lowest)*5;
}
}

void InitializeProcessorInfo()
{
    if (processorInfoReady) return;
    processorInfoReady = true;
    ProcessorInfo& info = processorInfo;
    SYSTEM_INFO system;
    GetSystemInfo(&system);
    info.processorCount = system.dwNumberOfProcessors;
    int regs[4];
    CpuInstructions::Identify(regs,0);
    const int maxLeaf = regs[0];
    std::memcpy(info.vendorName,&regs[1],4);
    std::memcpy(info.vendorName+4,&regs[3],4);
    std::memcpy(info.vendorName+8,&regs[2],4);
    if (maxLeaf > 0)
    {
        if (std::strcmp(info.vendorName,"GenuineIntel")==0) info.vendor = 1;
        else if (std::strcmp(info.vendorName,"AuthenticAMD")==0) info.vendor = 2;
        else if (std::strcmp(info.vendorName,"CyrixInstead")==0) info.vendor = 4;
        else if (std::strcmp(info.vendorName,"CentaurHauls")==0) info.vendor = 8;
        CpuInstructions::Identify(regs,1);
        info.family = static_cast<unsigned char>((regs[0] >> 8) & 15);
        info.model = static_cast<unsigned char>((regs[0] >> 4) & 15);
        info.stepping = static_cast<unsigned char>(regs[0] & 15);
        CpuInstructions::Identify(regs,static_cast<int>(0x80000000u));
        if (info.vendor == 2 && static_cast<unsigned int>(regs[0]) > 0x80000000u)
        {
            CpuInstructions::Identify(regs,static_cast<int>(0x80000001u));
            info.features |= regs[3] & 0x80400000u;
        }
        CpuInstructions::Identify(regs,1);
        info.features |= regs[3] & 0x06000000u;
        if (info.features & 0x02000000u) info.features |= 0x00400000u;
        if (maxLeaf >= 2) CpuInstructions::Identify(regs,2);
    }
    info.frequency = ProcessorFrequency();
    if (info.frequency)
    {
        const char* name = ProcessorName(info);
        std::memcpy(info.name,name,std::strlen(name)+1);
    }
    else info = ProcessorInfo();
}
}
