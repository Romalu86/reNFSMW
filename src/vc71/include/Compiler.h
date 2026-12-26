#pragma once
#if !defined(_MSC_FULL_VER) || _MSC_FULL_VER != 13103077 || !defined(_M_IX86)
#error Requires the VC++ 7.1 13.10.3077 x86 compiler
#endif

#ifdef __cplusplus

#define noexcept throw()
#else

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
