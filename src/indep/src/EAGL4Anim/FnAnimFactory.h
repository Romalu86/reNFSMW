#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
// Original empty factory type has native size1; implicit construction adds no source definition.
class FnAnimFactory {
public:
    static FnAnimFactory* mpFactory;
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    bool Init(AnimMemoryMap*) const;
    FnAnimMemoryMap* Borrow(AnimMemoryMap*);
    FnAnim* Create(AnimTypeId) const;
    FnAnimMemoryMap* Create(AnimMemoryMap*) const;
    void Delete(FnAnim*) const;
};
}
