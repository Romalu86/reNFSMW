#include "../eagl4anim/eagl4supportdef.h"
namespace EAGL4Internal {
MallocFunctionType gEAGL4ANIM_Malloc=0;
FreeFunctionType gEAGL4ANIM_Free=0;
void* DefaultMalloc(unsigned int size,const char* name)
{ return gEAGL4ANIM_Malloc(size,name); }
void DefaultFree(void* block,unsigned int size)
{ gEAGL4ANIM_Free(block,size); }
MallocFunctionType EAGL4Malloc=DefaultMalloc;
FreeFunctionType EAGL4Free=DefaultFree;
void SetMallocOverride(MallocFunctionType nFunc) { gEAGL4ANIM_Malloc=nFunc; }
void SetFreeOverride(FreeFunctionType nFunc) { gEAGL4ANIM_Free=nFunc; }
}
