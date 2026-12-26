#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {

class FnAnimFactory {
public:
    static FnAnimFactory* mpFactory;
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    bool Init(AnimMemoryMap* animMemoryMap) const;
    FnAnimMemoryMap* Borrow(AnimMemoryMap* animMemoryMap);
    FnAnim* Create(AnimTypeId animTypeId) const;
    FnAnimMemoryMap* Create(AnimMemoryMap* animMemoryMap) const;
    void Delete(FnAnim* fnAnim) const;
};
}
