#include "OnlineMutex.hpp"
#include <windows.h>



bool OnlineMutex::IsLocked() const
{
    return lockCount>0;
}

// PC78FC50: real SDK mutex initialization then the original counter.
OnlineMutex::OnlineMutex(const char* mutexname) : lockCount(0)
{
    (void)mutexname;
}
