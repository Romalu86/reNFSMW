#pragma once
#if !defined(_M_IX86) || _MSC_VER != 1310
#error This header is specific to Visual C++ 7.1 on x86.
#endif

extern "C" void* __cdecl _AddressOfReturnAddress(void);
#pragma intrinsic(_AddressOfReturnAddress)

namespace CpuInstructions
{
    // Keep POPFD and PUSHFD adjacent. A caller cleaning its argument stack
    // between the two would change arithmetic flags before the comparison.
    inline bool ToggleIdFlag()
    {
        unsigned int changed;
        __asm
        {
            pushfd
            pop eax
            mov ebx, eax
            xor eax, 00200000h
            push eax
            popfd
            pushfd
            pop eax
            xor eax, ebx
            mov changed, eax
        }
        return changed ? true : false;
    }

    // Audio probes support without leaving the ID bit changed.
    inline unsigned int TestAndRestoreIdFlag()
    {
        unsigned int changed;
        __asm
        {
            pushfd
            pop eax
            mov ecx, eax
            xor eax, 00200000h
            push eax
            popfd
            pushfd
            pop eax
            xor eax, ecx
            push ecx
            popfd
            mov changed, eax
        }
        return changed;
    }

    // Match the register order expected by the C++ callers of __cpuid.
    inline void Identify(int registers[4], int leaf)
    {
        __asm
        {
            mov eax, leaf
            cpuid
            mov esi, registers
            mov [esi], eax
            mov [esi + 4], ebx
            mov [esi + 8], ecx
            mov [esi + 12], edx
        }
    }

    inline unsigned __int64 ReadTimestamp()
    {
        unsigned __int64 counter;
        __asm
        {
            rdtsc
            mov dword ptr counter[4], edx
            mov dword ptr counter, eax
        }
        return counter;
    }

    inline unsigned int ReadTimestampLow()
    {
        unsigned int lowPart = 0;
        __asm
        {
            rdtsc
            mov lowPart, eax
        }
        return lowPart;
    }

    inline unsigned int ReadSerializedTimestampLow()
    {
        unsigned int lowPart;
        __asm
        {
            push ebx
            xor eax, eax
            cpuid
            rdtsc
            pop ebx
            mov lowPart, eax
        }
        return lowPart;
    }
}
