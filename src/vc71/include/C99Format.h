#pragma once
#include <stdio.h>
#include <stdarg.h>
namespace C99Format {
inline int VPrint(char* output, size_t size, const char* format, va_list arguments)
{
    if (size == 0) return _vscprintf(format, arguments);
    va_list original = arguments;
    const int n = _vsnprintf(output, size, format, arguments);
    if (n >= 0 && static_cast<size_t>(n) < size) return n;
    output[size-1] = '\0';
    return n >= 0 ? n : _vscprintf(format, original);
}
inline int Print(char* output, size_t size, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    const int n = VPrint(output, size, format, arguments);
    va_end(arguments);
    return n;
}
}
