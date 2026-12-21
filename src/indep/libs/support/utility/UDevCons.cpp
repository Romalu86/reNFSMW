#include <cstddef>
#include <cstdarg>
#include <cstdio>

void (*UDevCons_Printf)(const char*) = 0;

// Original UDevCons qualification; namespace/class-static choice is recorded.
namespace UDevCons {
void Print(const char* format, ...)
{
    char message[2048];
    if (UDevCons_Printf)
    {
        va_list args;
        va_start(args, format);
        {
            const int formatted = _vsnprintf(message, sizeof(message), format, args);
            if (formatted < 0 || static_cast<std::size_t>(formatted) >= sizeof(message))
                message[sizeof(message) - 1] = 0;
        }
        va_end(args);
        UDevCons_Printf(message);
    }
}
}
