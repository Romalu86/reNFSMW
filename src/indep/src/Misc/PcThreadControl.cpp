#if defined(_WIN32)
#include <windows.h>
#else

extern "C" unsigned long __attribute__((stdcall)) ResumeThread(void* thread);
extern "C" unsigned long __attribute__((stdcall)) SuspendThread(void* thread);
#endif

void* gPcControlledThread=0;

unsigned long PcSetControlledThreadRunning(int running)
{
    void* thread=gPcControlledThread;
    if (running)
        return ResumeThread(thread);
    return SuspendThread(thread);
}
