#pragma once
#include <cstddef>

namespace EAGL4Internal {
typedef void* (*MallocFunctionType)(std::size_t,const char*);
typedef void (*FreeFunctionType)(void*,std::size_t);
extern MallocFunctionType EAGL4Malloc;
extern FreeFunctionType EAGL4Free;
void SetMallocOverride(MallocFunctionType nFunc);
void SetFreeOverride(FreeFunctionType nFunc);
}
