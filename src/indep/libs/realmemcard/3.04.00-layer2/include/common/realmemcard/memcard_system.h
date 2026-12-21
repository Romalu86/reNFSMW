#pragma once
#include <stddef.h>
namespace EA { namespace Allocator { class IAllocator; } }
// Original Realmc interfaces. Native vtables retain CreateInstance as slot0;
// no destructor is inserted into either SDK base interface.
namespace Realmc {
void SetMemAllocator(EA::Allocator::IAllocator*);
void* DefaultSizeAlloc(const char*,int,int,int,int);
void DefaultSizeFree(void*,int);
void* AllocateMem(const char*,int,int,int,int);
void* AllocateMemSize(const char*,int,int,int,int);
void FreeMem(void*);
void FreeMemSize(void*,int);
namespace Locale {
void SetLocaleGetStrCallback(const char* (*)(int));
const wchar_t* GetString(int,const char*,...);
int GetWstrLength(const wchar_t*);
void ConvertAsciiToUnicode(const char*,unsigned short*);
}
typedef int (*ThreadEntryFunc)(void*);
class IMutex {
public:
    virtual IMutex* CreateInstance()=0;
    virtual int AddRef()=0;virtual int Release()=0;
    virtual void Lock()=0;virtual void Unlock()=0;
};
class IThread {
public:
    virtual IThread* CreateInstance()=0;
    virtual int AddRef()=0;virtual int Release()=0;
    virtual void SetStackSize(unsigned int)=0;
    virtual void Begin(ThreadEntryFunc)=0;
    virtual void WaitForEnd(int)=0;virtual void Sleep(int)=0;virtual void SetPriority(int)=0;
};
struct SystemInterface
{
    EA::Allocator::IAllocator* mAllocator;
    IThread* mThread;
    IMutex* mMutex;
    const char* (*mGetStrCallback)(int);
    SystemInterface() { Clear(); }
    void Clear()
    {
        mAllocator=0;
        mThread=0;
        mMutex=0;
        mGetStrCallback=0;
    }
};
}
