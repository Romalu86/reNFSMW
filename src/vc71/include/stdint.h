#ifndef SPEED_VC71_STDINT_H
#define SPEED_VC71_STDINT_H
#if !defined(_MSC_VER) || _MSC_VER != 1310 || !defined(_M_IX86)
#error This header is for VC++ 7.1 x86 only
#endif
#include <stddef.h>
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifndef _INTPTR_T_DEFINED
typedef int intptr_t;
#define _INTPTR_T_DEFINED
#endif
#ifndef _UINTPTR_T_DEFINED
typedef unsigned int uintptr_t;
#define _UINTPTR_T_DEFINED
#endif
#define UINTPTR_MAX 0xffffffffu
#define UINT32_MAX 0xffffffffu
#define INT32_MAX 2147483647
#define UINT64_C(x) x##ui64
#endif
