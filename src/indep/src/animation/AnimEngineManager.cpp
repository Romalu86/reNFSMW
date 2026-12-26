#include "../Identifiers/EngineLimits.hpp"
#include "../../bware/inc/bware.hpp"
namespace EAGL4Internal {
    void SetMallocOverride(void* (*nFunc)(unsigned int,const char*));
    void SetFreeOverride(void (*nFunc)(void*,unsigned int));
}
#include "../eagl4anim/System.h"
class CAnimEngineManager {
public: static void Init(); static void Purge();
private: CAnimEngineManager(); ~CAnimEngineManager();
};

void* MyEAGLMallocOverride(unsigned int size,const char* name)
{
    return bMalloc(size,0);
}

void MyEAGLFreeOverride(void* pointer,unsigned int size)
{
    bFree(pointer);
}

void CAnimEngineManager::Init()
{
    EAGL4Internal::SetMallocOverride(MyEAGLMallocOverride);
    EAGL4Internal::SetFreeOverride(MyEAGLFreeOverride);
    EAGL4Anim::Init(EAGL_ANIM_INIT_SIZE,true);
}
