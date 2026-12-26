#include "UByteReverse.h"
#include <stdarg.h>
#include <new>

unsigned int GetIntBitField(const void* data, unsigned int start, unsigned int length);
void SetIntBitField(unsigned int value, void* data, unsigned int start, unsigned int length);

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

void PrepareBitField(void* fields, int numFields, ...)
{
    if (numFields > 0)
    {
        va_list args;
        va_start(args, numFields);
        int size = 0, offset = 0;
        for (int i = 0; i < numFields; ++i)
        {
            size = va_arg(args, int);
            offset = va_arg(args, int);
            unsigned int value = GetIntBitField(fields, offset, size);
            unsigned int reversed = 0;
            for (int bit = 0; bit < size; ++bit)
                reversed = (reversed << 1) | ((value >> (bit & 31)) & 1);
            SetIntBitField(reversed, fields, offset, size);
        }
        va_end(args);
        int bits = size + offset;
        int bytes = bits > 0 ? ((bits - 1) >> 3) + 1 : 0;
        unsigned char* current = static_cast<unsigned char*>(fields);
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

void UnprepareBitField(void* fields, int numFields, ...)
{
    if (numFields > 0)
    {
        int* sizes = new int[numFields];
        int* offsets = new int[numFields];
        va_list args;
        va_start(args, numFields);
        for (int i = 0; i < numFields; ++i)
        {
            sizes[i] = va_arg(args, int);
            offsets[i] = va_arg(args, int);
        }
        va_end(args);
        int bits = sizes[numFields - 1] + offsets[numFields - 1];
        int bytes = bits > 0 ? ((bits - 1) >> 3) + 1 : 0;
        unsigned char* current = static_cast<unsigned char*>(fields);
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
        for (int i = 0; i < numFields; ++i)
        {
            unsigned int value = GetIntBitField(fields, offsets[i], sizes[i]);
            unsigned int reversed = 0;
            for (int bit = 0; bit < sizes[i]; ++bit)
                reversed = (reversed << 1) | ((value >> (bit & 31)) & 1);
            SetIntBitField(reversed, fields, offsets[i], sizes[i]);
        }
        delete[] offsets;
        delete[] sizes;
    }
}
