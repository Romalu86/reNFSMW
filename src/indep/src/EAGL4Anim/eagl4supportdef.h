#pragma once
#include <cstddef>
// Declaration-only temporary filename. Raw N_SOL00A36DCC spells the original
// path eagl4supportdef.h. with a trailing dot; ORIGINAL_TREE is unchanged.
namespace EAGL4Internal {
typedef void* (*MallocFunctionType)(std::size_t,const char*);
typedef void (*FreeFunctionType)(void*,std::size_t);
extern MallocFunctionType EAGL4Malloc;
extern FreeFunctionType EAGL4Free;
void SetMallocOverride(MallocFunctionType);
void SetFreeOverride(FreeFunctionType);
}
