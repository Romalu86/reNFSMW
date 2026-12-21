#pragma once
#if !defined(_MSC_FULL_VER) || _MSC_FULL_VER != 13103077 || !defined(_M_IX86)
#error Requires the VC++ 7.1 13.10.3077 x86 compiler
#endif
#define MW_JOIN_INNER(a,b) a##b
#define MW_JOIN(a,b) MW_JOIN_INNER(a,b)
#define MW_COMPILE_CHECK(expression) typedef char MW_JOIN(MwCompileCheck,__COUNTER__)[(expression) ? 1 : -1]
#ifdef __cplusplus
#define static_assert(expression, message) MW_COMPILE_CHECK(expression)
#define noexcept throw()
#else
#define _Static_assert(expression, message) MW_COMPILE_CHECK(expression)
#endif

#ifdef MW_ZERO_SECTION
#pragma bss_seg(MW_ZERO_SECTION)
#endif

#ifdef MW_INITIALIZED_SECTION
#pragma data_seg(MW_INITIALIZED_SECTION)
#endif

#ifdef __cplusplus
#include "../../indep/libs/support/utility/NativeStlAllocator.h"
#endif
