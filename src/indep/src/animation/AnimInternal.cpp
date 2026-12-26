#include "AnimBank.hpp"
#include <new>
#include "../eagl4anim/eagl4runtimetransform.h"
namespace EAGL4Internal {
    extern void* (*EAGL4Malloc)(unsigned int,const char*);
    extern void (*EAGL4Free)(void*,unsigned int);
}

EAGL4::DynamicLoader* AnimBridgeNewDynamicLoader(char* name,char* data,int size)
{
    return new (name) EAGL4::DynamicLoader(data,size,0);
}

void AnimBridgeDeleteDynamicLoader(EAGL4::DynamicLoader* pDynLoader)
{
    delete pDynLoader;
}

EAGL4::Transform* AnimBridgeNewTransform(char* name,int size)
{
    return static_cast<EAGL4::Transform*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(size)*64u,0));
}

void AnimBridgeDeleteTransform(EAGL4::Transform* pTransform)
{
    EAGL4Internal::EAGL4Free(pTransform,64);
}
