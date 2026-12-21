#include "interfaceimp.h"
#include "../../../../../allocator/1.5.0/include/allocator/iallocator.h"
namespace Realmc {
InterfaceImp* backendInstance;
InterfaceImp::InterfaceImp(const SystemInterface& system)
    : mISystem(system),mMutex(0),mRefcount(1)
{
    mISystem.mAllocator->AddRef();
    mISystem.mMutex->AddRef();
    mISystem.mThread->AddRef();
    Locale::SetLocaleGetStrCallback(mISystem.mGetStrCallback);
    mMutex=mISystem.mMutex->CreateInstance();
}
InterfaceImp::~InterfaceImp()
{
    mMutex->Release();
    mISystem.mThread->Release();
    mISystem.mMutex->Release();
    mISystem.mAllocator->Release();
}
int InterfaceImp::AddRef() { return ++mRefcount; }
int InterfaceImp::Release()
{
    ClearTask();
    if(--mRefcount==0)
    {
        if(this==backendInstance)backendInstance=0;
        delete this;
    }
    return mRefcount;
}
void InterfaceImp::CheckMessageCompatibility()
{
    mISystem.mGetStrCallback(1);
    mISystem.mGetStrCallback(2);
}
void InterfaceImp::LockInterfaceMutex() { mMutex->Lock(); }
void InterfaceImp::UnlockInterfaceMutex() { mMutex->Unlock(); }
static_assert(sizeof(InterfaceImp)==28,"Native Realmc::InterfaceImp");
}
