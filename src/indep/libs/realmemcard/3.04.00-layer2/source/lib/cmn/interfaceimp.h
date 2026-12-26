#pragma once
#include "../../../include/common/realmemcard/memcard.h"
#include <cstddef>
namespace Realmc {
class InterfaceImp : public Interface
{
protected:
    SystemInterface mISystem;
    IMutex* mMutex;
    int mRefcount;
public:
    explicit InterfaceImp(const SystemInterface& system);
    ~InterfaceImp() ;
    int AddRef() ;
    int Release() ;
    virtual void ClearTask()=0;
    void LockInterfaceMutex();
    void UnlockInterfaceMutex();
    void CheckMessageCompatibility();
    static void* operator new(std::size_t n) { return AllocateMemSize(0,static_cast<int>(n),0,0,0); }
    static void operator delete(void* p,std::size_t n) { FreeMemSize(p,static_cast<int>(n)); }
};
extern InterfaceImp* backendInstance;
}
