#pragma once
#include <cstring>

inline char* SaveSomeData(void* save_to, void* save_from, int bytes, void* maxptr)
{
    if (static_cast<char*>(save_to)+bytes > static_cast<char*>(maxptr)) return static_cast<char*>(save_to);
    std::memcpy(save_to, save_from, bytes);
    return static_cast<char*>(save_to)+bytes;
}
inline char* LoadSomeData(void* destination, void* source, int bytes, void* end)
{
    char* cursor=static_cast<char*>(source);
    if (cursor+bytes<=static_cast<char*>(end)) std::memcpy(destination,cursor,bytes);
    return cursor+bytes;
}
