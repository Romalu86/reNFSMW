#pragma once
#include <windows.h>
#include <cstring>

inline BOOL QueryApplicationWindowsVersion(OSVERSIONINFOA* version)
{
    typedef BOOL (WINAPI*QueryVersion)(OSVERSIONINFOA*);
    const HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    if (!kernel)
        return FALSE;
    const FARPROC address = GetProcAddress(kernel, "GetVersionExA");
    QueryVersion query;

    std::memcpy(&query, &address, sizeof(query));
    return query ? query(version) : FALSE;
}
