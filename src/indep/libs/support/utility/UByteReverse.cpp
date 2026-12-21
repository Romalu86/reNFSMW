#include "UByteReverse.h"
#include <stdarg.h>
#include <new>

unsigned int GetIntBitField(const void*, unsigned int, unsigned int);
void SetIntBitField(unsigned int, void*, unsigned int, unsigned int);

void ReverseFourBytes(void* value)
{
    unsigned char* first = static_cast<unsigned char*>(value);
    unsigned char* last = first + 3;
    while (first < last)
    {
        const unsigned char high = *last;
        const unsigned char low = *first;
        *first = high;
        ++first;
        *last = low;
        --last;
    }
}

// PC 005CE3C0..005CE4F7; original PrepareBitField__FPvie.
void PrepareBitField(void* data, int count, ...)
{
    if (count > 0)
    {
        va_list args;
        va_start(args, count);
        int size = 0, offset = 0;
        for (int i = 0; i < count; ++i)
        {
            size = va_arg(args, int);
            offset = va_arg(args, int);
            unsigned int value = GetIntBitField(data, offset, size);
            unsigned int reversed = 0;
            for (int bit = 0; bit < size; ++bit)
                reversed = (reversed << 1) | ((value >> (bit & 31)) & 1);
            SetIntBitField(reversed, data, offset, size);
        }
        va_end(args);
        int bits = size + offset;
        int bytes = bits > 0 ? ((bits - 1) >> 3) + 1 : 0;
        unsigned char* current = static_cast<unsigned char*>(data);
        unsigned char* last = current + bytes;
        for (; current < last; ++current)
        {
            unsigned char value = *current;
            *current = static_cast<unsigned char>(
                ((value & 0x80) >> 7) | ((value & 0x40) >> 5) |
                ((value & 0x20) >> 3) | ((value & 0x10) >> 1) |
                ((value & 8) << 1) | ((value & 4) << 3) |
                ((value & 2) << 5) | ((value & 1) << 7));
        }
    }
}

// PC 005CE500..005CE6CC; original UnprepareBitField__FPvie.
void UnprepareBitField(void* data, int count, ...)
{
    if (count > 0)
    {
        int* sizes = new int[count];
        int* offsets = new int[count];
        va_list args;
        va_start(args, count);
        for (int i = 0; i < count; ++i)
        {
            sizes[i] = va_arg(args, int);
            offsets[i] = va_arg(args, int);
        }
        va_end(args);
        int bits = sizes[count - 1] + offsets[count - 1];
        int bytes = bits > 0 ? ((bits - 1) >> 3) + 1 : 0;
        unsigned char* current = static_cast<unsigned char*>(data);
        unsigned char* last = current + bytes;
        for (; current < last; ++current)
        {
            unsigned char value = *current;
            *current = static_cast<unsigned char>(
                ((value & 0x80) >> 7) | ((value & 0x40) >> 5) |
                ((value & 0x20) >> 3) | ((value & 0x10) >> 1) |
                ((value & 8) << 1) | ((value & 4) << 3) |
                ((value & 2) << 5) | ((value & 1) << 7));
        }
        for (int i = 0; i < count; ++i)
        {
            unsigned int value = GetIntBitField(data, offsets[i], sizes[i]);
            unsigned int reversed = 0;
            for (int bit = 0; bit < sizes[i]; ++bit)
                reversed = (reversed << 1) | ((value >> (bit & 31)) & 1);
            SetIntBitField(reversed, data, offsets[i], sizes[i]);
        }
        delete[] offsets;
        delete[] sizes;
    }
}
