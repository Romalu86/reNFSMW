#pragma once
#include <windows.h>
#include <cstring>

// The game uses the version Windows reports to this application, including
// compatibility settings. Keep both sizes of the ANSI version structure.
inline BOOL QueryApplicationWindowsVersion(OSVERSIONINFOA* version)
{
    typedef BOOL (WINAPI*QueryVersion)(OSVERSIONINFOA*);
    const HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    if (!kernel)
        return FALSE;
    const FARPROC address = GetProcAddress(kernel, "GetVersionExA");
    QueryVersion query;
    static_assert(sizeof(query) == sizeof(address),"GetVersionExA pointer");
    std::memcpy(&query, &address, sizeof(query));
    return query ? query(version) : FALSE;
}
