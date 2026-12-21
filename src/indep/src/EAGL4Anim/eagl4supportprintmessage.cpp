#include <cstdarg>
#include <cstdio>
namespace EAGL4 { typedef int (*PrintHandler)(const char*,std::va_list); }
static EAGL4::PrintHandler gPrintHandler;
namespace EAGL4 {
int gPrintVerboseness=2;
void SetPrintHandler(PrintHandler handler) { gPrintHandler=handler; }
PrintHandler GetPrintHandler() { return gPrintHandler; }
int PrintVaList(const char* format,std::va_list argptr)
{
    PrintHandler handler=gPrintHandler;
    if (handler) return handler(format,argptr);
    return std::vprintf(format,argptr);
}
int Print(const char* format,...)
{
    std::va_list argptr;
    va_start(argptr,format);
    const int result=PrintVaList(format,argptr);
    va_end(argptr);
    return result;
}
void SetPrintVerboseness(int level) { gPrintVerboseness=level; }
int PrintMessage(int verboseLevel,const char* format,...)
{
    if (verboseLevel>gPrintVerboseness) return 0;
    std::va_list argptr;
    va_start(argptr,format);
    const int result=PrintVaList(format,argptr);
    va_end(argptr);
    return result;
}
}
