#include "OnlineMutex.hpp"
#include <windows.h>

bool OnlineMutex::IsLocked() const
{
    return lockCount>0;
}

OnlineMutex::OnlineMutex(const char* mutexname) : lockCount(0)
{
    (void)mutexname;
}
