// R26 purpose-based PC platform dependency; original file/function names
// remain unconfirmed. This is the complete native006C1410..006C142C body.
#if defined(_WIN32)
#include <windows.h>
#else
// The GNU/i386 analysis surface preserves the actual imported Win32 ABI.
extern "C" unsigned long __attribute__((stdcall)) ResumeThread(void*);
extern "C" unsigned long __attribute__((stdcall)) SuspendThread(void*);
#endif

void* gPcControlledThread=0;

unsigned long PcSetControlledThreadRunning(int running)
{
    void* thread=gPcControlledThread;
    if (running)
        return ResumeThread(thread);
    return SuspendThread(thread);
}
