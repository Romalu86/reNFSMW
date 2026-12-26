#pragma once
#include <cstdarg>
void PrintFormattedChannel(int channel,const char* format,std::va_list arguments);
void PrintFormattedChannel(int channel,const wchar_t* format,std::va_list arguments);
