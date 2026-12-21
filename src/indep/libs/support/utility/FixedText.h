#pragma once
#include <cstddef>

// Fixed-width fields are zero-filled after the source ends. A field
// filled to capacity has no implicit extra byte for a terminator.
inline void CopyFixedText(char* field, const char* value, std::size_t width)
{
    std::size_t index = 0;
    for (; index < width && value[index]; ++index)
        field[index] = value[index];
    for (; index < width; ++index)
        field[index] = 0;
}
