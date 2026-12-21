#pragma once
#include <cstdarg>
void PrintFormattedChannel(int,const char*,std::va_list);
void PrintFormattedChannel(int,const wchar_t*,std::va_list);
