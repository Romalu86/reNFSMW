#pragma once
#include <stddef.h>
namespace EA { namespace Allocator { class IAllocator; } }

namespace Realmc {
void SetMemAllocator(EA::Allocator::IAllocator* allocator);
void* DefaultSizeAlloc(const char* blockName,int size,int align,int alignmentOffset,int flags);
void DefaultSizeFree(void* pBlock,int size);
void* AllocateMem(const char* blockName,int size,int align,int alignmentOffset,int flags);
void* AllocateMemSize(const char* blockName,int size,int align,int alignmentOffset,int flags);
void FreeMem(void* pBlock);
void FreeMemSize(void* pBlock,int size);
namespace Locale {
void SetLocaleGetStrCallback(const char* (*callback)(int));
const wchar_t* GetString(int strID,const char* parameterTypes,...);
int GetWstrLength(const wchar_t* text);
void ConvertAsciiToUnicode(const char* source,unsigned short* destination);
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
    virtual void SetStackSize(unsigned int stackSize)=0;
    virtual void Begin(ThreadEntryFunc threadEntryFunc)=0;
    virtual void WaitForEnd(int timeout)=0;virtual void Sleep(int ticks)=0;virtual void SetPriority(int priority)=0;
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
