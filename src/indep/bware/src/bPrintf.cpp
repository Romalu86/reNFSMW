// Original bPrintf.cpp source owner and names; all restored operations are PC-derived.
// R26 closes the complete native formatter, including its nonstandard conversions.
#include "bware.hpp"
#include "bMath.hpp"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdarg>
#include <cstddef>
#include <cstring>

struct bPrintfLocaleInfo
{
    char decimal_char;
    char group_char;
    char group_len;
};

struct bOutputInfo
{
    char* DestString; // PC +00
    int DestStringLen; // +04
    bool StdOut; // +08
    int TerminalChannel; // +0C
};

static_assert(sizeof(bOutputInfo) == 16, "PC output record size");
static_assert(offsetof(bOutputInfo, TerminalChannel) == 12, "PC output channel offset");
#pragma data_seg(push, ".data$Y98")
bPrintfLocaleInfo g_locale = {'.', ',', 3}; // PC 008ED3A4
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$669")
int bPutCharBufferPos; // PC 0090E654
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$665")
char bPutCharBuffer[128]; // PC 0090DF50
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$664")
unsigned char bBufferedTerminalChannel; // PC 0090DF08
#pragma bss_seg(pop)
float bVSPrintfTime; // PC 0090E658
int bVSPrintfCount; // PC 0090E65C
extern unsigned int bTickerShift;
int _bOutput(bOutputInfo* output, const char* format, char* arguments); // PC 00462A80, full definition below

// PC 0045EDD0..0045EDED. PS2 bPrintfSetLocaleInfo__Fccc.
void bPrintfSetLocaleInfo(char decimal, char grouping, char groupLength)
{
    g_locale.decimal_char = decimal;
    g_locale.group_char = grouping;
    g_locale.group_len = groupLength;
}

// PC 0045EDF0..0045EE1F. PS2 bFlushBufferedPutChar__Fv.
void bFlushBufferedPutChar()
{
    if (bPutCharBufferPos)
    {
        bPutCharBuffer[bPutCharBufferPos] = 0;
        bReleasePutString(static_cast<char>(bBufferedTerminalChannel), bPutCharBuffer);
        bPutCharBufferPos = 0;
    }
}

// PC 0045EE20..0045EE64. PS2 bBufferedPutChar__Fc.
void bBufferedPutChar(char c)
{
    bPutCharBuffer[bPutCharBufferPos] = c;
    bPutCharBufferPos = (bPutCharBufferPos + 1) & 127;
    if (bPutCharBufferPos == 127)
    {
        bPutCharBuffer[127] = 0;
        bReleasePutString(static_cast<char>(bBufferedTerminalChannel), bPutCharBuffer);
        bPutCharBufferPos = 0;
    }
}

// PC 00464780..004647BD. PS2 bReleasePrintf__FPCce.
int bReleasePrintf(const char* format, ...)
{
    if (!EnableReleasePrintf)
        return 0;
    bOutputInfo output;
    output.DestString = 0;
    output.DestStringLen = 0;
    output.TerminalChannel = 0;
    output.StdOut = true;
    va_list arguments;
    va_start(arguments, format);
    int result = _bOutput(&output, format, arguments);
    va_end(arguments);
    return result;
}

// PC 00464360..0046438C. PS2 bVPrintf__FPCcPc.
int bVPrintf(const char* fmt, char* argList)
{
    bOutputInfo output;
    output.DestString = 0;
    output.DestStringLen = 0;
    output.TerminalChannel = 0;
    output.StdOut = true;
    return _bOutput(&output, fmt, argList);
}

// PC 00464390..004643C1. PS2 bVPrintf__FcPCcPc.
int bVPrintf(char terminal_channel, const char* fmt, char* argList)
{
    bOutputInfo output;
    output.DestString = 0;
    output.DestStringLen = 0;
    output.StdOut = true;
    output.TerminalChannel = static_cast<signed char>(terminal_channel);
    return _bOutput(&output, fmt, argList);
}

// PC 004647C0..004647D7. PS2 bSPrintf__FPcPCce.
int bSPrintf(char* destination, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    int result = bVSPrintf(destination, format, arguments);
    va_end(arguments);
    return result;
}

// PC 004647E0..00464821. PS2 bSNPrintf__FPciPCce.
int bSNPrintf(char* destination, int count, const char* format, ...)
{
    if (count <= 0)
        return 0;
    bOutputInfo output;
    output.DestString = destination;
    output.DestStringLen = count;
    output.StdOut = false;
    output.TerminalChannel = 0;
    va_list arguments;
    va_start(arguments, format);
    int result = _bOutput(&output, format, arguments);
    va_end(arguments);
    return result;
}

// PC 004643D0..0046444C. PS2 bVSPrintf__FPcPCcT0.
int bVSPrintf(char* destString, const char* fmt, char* argList)
{
    union
    {
        LARGE_INTEGER counter;
        bOutputInfo output;
    };
    QueryPerformanceCounter(&counter);
    unsigned int start = static_cast<unsigned int>(counter.QuadPart >> bTickerShift);
    output.DestString = destString;
    output.DestStringLen = 0x7FFFFFFF;
    output.StdOut = false;
    output.TerminalChannel = 0;
    int result = _bOutput(&output, fmt, argList);
    bVSPrintfTime += bGetTickerDifference(start);
    ++bVSPrintfCount;
    return result;
}

// PC 00464450..00464491. PS2 bVSNPrintf__FPciPCcT0.
int bVSNPrintf(char* destString, int max_len, const char* fmt, char* argList)
{
    if (max_len <= 0)
        return 0;
    bOutputInfo output;
    output.DestString = destString;
    output.DestStringLen = max_len;
    output.StdOut = false;
    output.TerminalChannel = 0;
    return _bOutput(&output, fmt, argList);
}

// PC 0045EE70..0045EEB2. PS2 _stuff_char__FP11bOutputInfocPi.
void _stuff_char(bOutputInfo* output_info, char ch, int* outLen)
{
    if (output_info->StdOut)
    {
        bBufferedPutChar(ch);
        ++*outLen;
    }
    else if (*outLen < output_info->DestStringLen - 1)
    {
        if (output_info->DestString)
            *output_info->DestString++ = ch;
        ++*outLen;
    }
}

// PC 0045EEC0..0045EF93. PS2 _stuff_str__FP11bOutputInfoPCciPi.
void _stuff_str(bOutputInfo* output_info, const char* str, int strLen, int* outLen)
{
    if (output_info->StdOut)
    {
        // Each iteration re-reads StdOut because the output callback can mutate it.
        while (strLen)
        {
            char character = *str++;
            if (output_info->StdOut)
            {
                bBufferedPutChar(character);
                ++*outLen;
            }
            else if (*outLen < output_info->DestStringLen - 1)
            {
                if (output_info->DestString)
                    *output_info->DestString++ = character;
                ++*outLen;
            }
            --strLen;
        }
    }
    else
    {
        int remaining = output_info->DestStringLen - *outLen - 1;
        if (strLen > remaining)
            strLen = remaining;
        *outLen += strLen;
        if (output_info->DestString)
            while (strLen > 0)
            {
                *output_info->DestString++ = *str++;
                --strLen;
            }
    }
}

// Original enum/variable spellings: bPrintf.cpp FDR3, 008E148C..008E14BC.
// PC literal pointers at 008ED38C..008ED3A0; their pointees retain read-only data.
enum STATE { ST_NORMAL, ST_PERCENT, ST_FLAG, ST_WIDTH, ST_DOT, ST_PRECIS, ST_SIZE, ST_TYPE };
enum CHARTYPE { CH_REGULAR, CH_PERCENT, CH_DOT, CH_STAR, CH_ZERO, CH_DIGIT, CH_FLAG, CH_SIZE, CH_TYPE };
char* _nan_table[4] = {const_cast<char*>("-1.#INF"), const_cast<char*>("1.#INF "),
                      const_cast<char*>("1.#QNAN"), const_cast<char*>("1.#SNAN")};
static char* nullstr = const_cast<char*>("(null)");
static char* badptr = const_cast<char*>("(badptr)");

// PC 00462A80..00463917. The source state/type names come from the original
// bPrintf.cpp records. Every conversion and literal table is read from PC.
int _bOutput(bOutputInfo* output_info, const char* fmt, char* argList)
{
    static const unsigned char nativeStateTable[91] = {
        6,0,0,6,6,1,0,0,16,0,3,6,0,6,2,16,4,69,69,69,5,5,5,5,5,53,48,0,80,0,0,0,
        0,32,40,56,80,88,7,8,0,55,48,48,87,80,7,0,0,32,32,8,0,0,0,0,8,96,96,96,
        96,96,96,0,0,112,120,120,120,120,120,8,7,8,0,0,7,0,8,8,8,0,0,8,8,8,8,8,8,8,8
    };
    unsigned int flags = 0;
    STATE state = ST_NORMAL;
    int outLen = 0;
    int width = 0;
    int precision = 0;
    char* stringOut = 0;
    int stringLength = 0;
    char prefix[2];
    int prefixSz = 0;
    char cvtbuf[64];
    cvtbuf[63] = 0;
    if (output_info->StdOut)
        bBufferedTerminalChannel = static_cast<unsigned char>(output_info->TerminalChannel);

    for (char ch = *fmt; ch; ch = *fmt)
    {
        ++fmt;
        if (outLen < 0) break;
        const CHARTYPE charType = static_cast<CHARTYPE>(
            ch >= ' ' && ch <= 'z' ? nativeStateTable[ch - ' '] & 15 : 0);
        state = static_cast<STATE>(nativeStateTable[static_cast<int>(charType) * 8 + state] >> 4);
        switch (state)
        {
        case ST_NORMAL:
            _stuff_char(output_info, ch, &outLen);
            break;
        case ST_PERCENT:
            flags = 0;
            width = 0;
            prefixSz = 0;
            stringOut = cvtbuf;
            precision = -1;
            break;
        case ST_FLAG:
            switch (ch)
            {
            case ' ': flags |= 2; break;
            case '#': flags |= 0x80; break;
            case '$': flags |= 0x2000; break;
            case '+': flags |= 1; break;
            case '-': flags |= 4; break;
            case '0': flags |= 8; break;
            }
            break;
        case ST_WIDTH:
            if (ch == '*')
            {
                width = *reinterpret_cast<int*>(argList);
                argList += 4;
                if (width < 0)
                {
                    flags |= 4;
                    width = static_cast<int>(0u - static_cast<unsigned int>(width));
                }
            }
            else
                width = static_cast<int>(static_cast<unsigned int>(width) * 10u + static_cast<unsigned int>(ch) - '0');
            break;
        case ST_DOT:
            precision = 0;
            break;
        case ST_PRECIS:
            if (ch == '*')
            {
                precision = *reinterpret_cast<int*>(argList);
                argList += 4;
                if (precision < 0) precision = -1;
            }
            else
                precision = static_cast<int>(static_cast<unsigned int>(precision) * 10u + static_cast<unsigned int>(ch) - '0');
            break;
        case ST_SIZE:
            if (ch == 'l') flags |= 0x10;
            else if (ch == 'h') flags |= 0x20;
            else if ((ch == 'I' || ch == 'i') && fmt[0] == '6' && fmt[1] == '4')
            {
                flags |= 0x4000;
                fmt += 2;
            }
            break;
        case ST_TYPE:
        {
            int hexAdd = 0;
            switch (ch)
            {
            case 'c':
                cvtbuf[0] = *argList;
                argList += 4;
                stringLength = 1;
                break;
            case 'd': case 'i': case 'u': case 'o': case 'b': case 'p': case 'x': case 'X':
            {
                int radix;
                if (ch == 'x' || ch == 'X' || ch == 'p')
                {
                    if (ch == 'p') precision = 8;
                    hexAdd = ch == 'x' ? 0x27 : 7;
                    if (flags & 0x80)
                    {
                        prefix[0] = '0';
                        prefix[1] = static_cast<char>(hexAdd + 0x51);
                        prefixSz = 2;
                    }
                    radix = 16;
                }
                else if (ch == 'b') radix = 2;
                else if (ch == 'o')
                {
                    radix = 8;
                    if (flags & 0x80) flags |= 0x200;
                }
                else
                {
                    radix = 10;
                    if (ch == 'd' || ch == 'i') flags |= 0x400;
                }
                unsigned long long number;
                int size;
                if (flags & 0x20)
                {
                    number = flags & 0x400
                        ? static_cast<unsigned long long>(static_cast<long long>(*reinterpret_cast<short*>(argList)))
                        : *reinterpret_cast<unsigned short*>(argList);
                    argList += 4;
                    size = 16;
                }
                else if (flags & 0x4000)
                {
                    number = *reinterpret_cast<unsigned long long*>(argList);
                    argList += 8;
                    size = 64;
                }
                else
                {
                    number = flags & 0x400
                        ? static_cast<unsigned long long>(static_cast<long long>(*reinterpret_cast<int*>(argList)))
                        : *reinterpret_cast<unsigned int*>(argList);
                    argList += 4;
                    size = 32;
                }
                if (radix == 16 && width)
                {
                    long long tempNumber = static_cast<long long>(number << (64 - size));
                    tempNumber >>= 64 - size;
                    const unsigned int shift = static_cast<unsigned char>(static_cast<unsigned int>(width) << 2);
                    tempNumber = shift >= 64 ? (tempNumber < 0 ? -1 : 0) : tempNumber >> shift;
                    if (tempNumber == -1)
                        number &= (shift >= 64 ? 0ull : 1ull << shift) - 1ull;
                }
                if ((flags & 0x400) && static_cast<long long>(number) < 0)
                {
                    number = 0ull - number;
                    flags |= 0x100;
                }
                if (precision < 0) precision = 1;
                else flags &= ~8u;
                if (!number) prefixSz = 0;
                const bool group_flag = (flags & 0x2000) && static_cast<signed char>(g_locale.group_len) > 0;
                int digit_count = 0;
                char* p = &cvtbuf[62];
                for (;;)
                {
                    const int previousPrecision = precision;
                    precision = static_cast<int>(static_cast<unsigned int>(precision) - 1u);
                    if (previousPrecision <= 0 && !number) break;
                    if (group_flag && ++digit_count > static_cast<signed char>(g_locale.group_len))
                    {
                        *p-- = g_locale.group_char;
                        digit_count = 1;
                    }
                    char digit = static_cast<char>(number % static_cast<unsigned int>(radix)) + '0';
                    number /= static_cast<unsigned int>(radix);
                    if (digit > '9') digit = static_cast<char>(digit + hexAdd);
                    *p-- = digit;
                }
                stringLength = static_cast<int>(&cvtbuf[62] - p);
                if ((flags & 0x200) && (!stringLength || p[1] != '0'))
                {
                    *p-- = '0';
                    ++stringLength;
                }
                stringOut = p + 1;
                break;
            }
            case 'e': case 'g': case 'E': case 'G': case 'f':
            {
                if (ch != 'f')
                {
                    prefix[0] = (ch == 'e' || ch == 'g') ? 'e' : 'E';
                    flags |= 0x800;
                }
                const double incomingNumber = *reinterpret_cast<double*>(argList);
                argList += 8;
                unsigned int upperVal;
                std::memcpy(&upperVal, reinterpret_cast<const unsigned char*>(&incomingNumber) + 4, sizeof(upperVal));
                long double number = incomingNumber;
                flags |= 0x400;
                if ((upperVal & 0x7FF00000u) == 0x7FF00000u)
                {
                    stringOut = upperVal == 0xFFF00000u ? _nan_table[0]
                              : upperVal == 0x7FF00000u ? _nan_table[1] : _nan_table[2];
                    stringLength = 7;
                    if (stringOut) break;
                }
                long double d = 1.0;
                cvtbuf[0] = '0';
                stringOut = &cvtbuf[1];
                char* p = stringOut;
                if ((flags & 0x400) && number < 0.0)
                {
                    flags |= 0x100;
                    number = -number;
                }
                if (precision == -1) precision = 3;
                int count = 0;
                const bool exponential = (flags & 0x800) != 0;
                if (exponential && number != 0.0)
                {
                    if (number >= 1.0)
                    {
                        do { ++count; number *= static_cast<long double>(0.1); }
                        while (number >= 1.0);
                    }
                    while (number < 1.0)
                    {
                        --count;
                        number *= 10.0;
                    }
                }
                else
                {
                    while (d < number) { d *= 10.0; ++count; }
                    if (d > number) { d *= static_cast<long double>(0.1); --count; }
                }
                int digit_pos = count + 1;
                const bool group_flag = (flags & 0x2000) && static_cast<signed char>(g_locale.group_len) > 0;
                const char decimalChar = flags & 0x2000 ? g_locale.decimal_char : '.';
                while (d >= 1.0)
                {
                    if (group_flag)
                    {
                        if (digit_pos % static_cast<signed char>(g_locale.group_len) == 0 && digit_pos != count + 1)
                            *p++ = g_locale.group_char;
                        --digit_pos;
                    }
                    const signed char digit = static_cast<signed char>(static_cast<long long>(number / d));
                    *p++ = static_cast<char>(digit + '0');
                    number -= static_cast<long double>(digit) * d;
                    d *= static_cast<long double>(0.1);
                }
                if (p == &cvtbuf[1]) *p++ = '0';
                if (precision || (flags & 0x80)) *p++ = decimalChar;
                if (precision)
                {
                    int size = precision;
                    precision = 0;
                    do
                    {
                        number *= 10.0;
                        const signed char digit = static_cast<signed char>(static_cast<long long>(number));
                        *p++ = static_cast<char>(digit + '0');
                        number -= digit;
                        size = static_cast<int>(static_cast<unsigned int>(size) - 1u);
                    } while (size);
                }
                precision = static_cast<int>(static_cast<unsigned int>(precision) - 1u);
                if (number * 10.0 >= 5.0)
                {
                    char* q = p - 1;
                    for (;;)
                    {
                        if (*q == '9') { *q-- = '0'; continue; }
                        if (*q == decimalChar || (group_flag && *q == g_locale.group_char)) { --q; continue; }
                        ++*q;
                        if (q < &cvtbuf[1]) stringOut = cvtbuf;
                        break;
                    }
                }
                if (exponential)
                {
                    *p++ = prefix[0];
                    if (count < 0) { count = -count; *p++ = '-'; }
                    else *p++ = '+';
                    const signed char hundreds = static_cast<signed char>(count / 100);
                    *p++ = static_cast<char>(hundreds + '0');
                    count -= hundreds * 100;
                    const signed char tens = static_cast<signed char>(count / 10);
                    *p++ = static_cast<char>(tens + '0');
                    *p++ = static_cast<char>((count - tens * 10) % 10 + '0');
                    prefixSz = 0;
                }
                stringLength = static_cast<int>(p - stringOut);
                break;
            }
            case 'z':
            {
                unsigned int tempNumber = *reinterpret_cast<unsigned int*>(argList);
                argList += 4;
                flags |= 0x400;
                if (tempNumber >= 0x7FFFFFFFu)
                {
                    tempNumber = 0u - tempNumber;
                    flags |= 0x100;
                }
                unsigned int upperVal = tempNumber >> 16;
                unsigned int lowerVal = tempNumber & 0xFFFF;
                if (precision < 0) precision = 2;
                const int fractionalPrecision = precision;
                char* p = &cvtbuf[62];
                if (lowerVal || precision)
                {
                    p = &cvtbuf[63] - precision;
                    if (precision > 0)
                    {
                        int size = precision;
                        precision = 0;
                        do
                        {
                            if (lowerVal < 0x10000) lowerVal *= 10;
                            unsigned int divisor = 0;
                            int goesInto = 0;
                            do { divisor += 0x10000; ++goesInto; } while (divisor <= lowerVal);
                            --goesInto;
                            lowerVal -= static_cast<unsigned int>(goesInto) << 16;
                            *p++ = static_cast<char>(goesInto + '0');
                            --size;
                        } while (size);
                    }
                    if (!lowerVal && precision > 0)
                    {
                        std::memset(p, '0', static_cast<unsigned int>(precision));
                        p += precision;
                        precision = 0;
                    }
                    *p = 0;
                    p -= fractionalPrecision + 1;
                    *p-- = '.';
                    if (lowerVal)
                    {
                        if (lowerVal < 0x10000) lowerVal *= 10;
                        unsigned int divisor = 0;
                        int goesInto = 0;
                        do { divisor += 0x10000; ++goesInto; } while (divisor <= lowerVal);
                        --goesInto;
                        if (goesInto >= 5)
                        {
                            char* q = &cvtbuf[62];
                            for (;;)
                            {
                                if (*q != '9') { ++*q; break; }
                                *q = '0';
                                if (q[-1] == '.') { ++upperVal; break; }
                                --q;
                            }
                        }
                    }
                }
                if (upperVal)
                {
                    do
                    {
                        const char digit = static_cast<char>(upperVal % 10);
                        upperVal /= 10;
                        *p-- = static_cast<char>(digit + '0');
                    } while (upperVal);
                }
                else *p-- = '0';
                stringLength = static_cast<int>(&cvtbuf[62] - p);
                stringOut = p + 1;
                break;
            }
            case 'v':
            {
                if (precision < 0 && width == 0) { precision = 2; width = 8; }
                const int vectType = *fmt - '0';
                char tempBuffer[64] = {};
                if (vectType >= 2 && vectType <= 4)
                {
                    bVector4* vect = *reinterpret_cast<bVector4**>(argList);
                    argList += 4;
                    if (bIsValidPointer(vect, 1))
                    {
                        if (vectType == 2)
                        {
                            const double secondValue = vect->y;
                            const double firstValue = vect->x;
                            bSPrintf(tempBuffer, "[%*.*f,%*.*f]", width, precision, firstValue, width, precision, secondValue);
                        }
                        else if (vectType == 3)
                        {
                            const double thirdValue = vect->z;
                            const double secondValue = vect->y;
                            const double firstValue = vect->x;
                            bSPrintf(tempBuffer, "[%*.*f,%*.*f,%*.*f]", width, precision, firstValue, width, precision, secondValue,
                                     width, precision, thirdValue);
                        }
                        else
                        {
                            const double fourthValue = vect->w;
                            const double thirdValue = vect->z;
                            const double secondValue = vect->y;
                            const double firstValue = vect->x;
                            bSPrintf(tempBuffer, "[%*.*f,%*.*f,%*.*f,%*.*f]", width, precision, firstValue, width, precision, secondValue,
                                     width, precision, thirdValue, width, precision, fourthValue);
                        }
                    }
                    else bStrCpy(tempBuffer, badptr);
                }
                _stuff_str(output_info, tempBuffer, bStrLen(tempBuffer), &outLen);
                flags |= 0x1000;
                ++fmt;
                break;
            }
            case 's':
            {
                stringOut = *reinterpret_cast<char**>(argList);
                argList += 4;
                if (!stringOut) stringOut = nullstr;
                else if (!bIsValidPointer(stringOut, 1)) stringOut = badptr;
                int size = precision < 0 ? 0x7FFFFFFF : precision;
                const char* p = stringOut;
                while (*p++ && size-- != 0) {}
                stringLength = static_cast<int>(p - stringOut) - 1;
                break;
            }
            case 'n':
                *(*reinterpret_cast<int**>(argList)) = outLen;
                argList += 4;
                flags |= 0x1000;
                break;
            }
            if (flags & 0x1000) break;
            if (flags & 0x400)
            {
                if (flags & 0x100) { prefix[0] = '-'; prefixSz = 1; }
                else if (flags & 1) { prefix[0] = '+'; prefixSz = 1; }
                else if (flags & 2) { prefix[0] = ' '; prefixSz = 1; }
            }
            int padding = static_cast<int>(static_cast<unsigned int>(width) - static_cast<unsigned int>(prefixSz) -
                                           static_cast<unsigned int>(stringLength));
            if (padding < 0) padding = 0;
            if (padding && !(flags & 12))
                while (padding-- > 0) _stuff_char(output_info, ' ', &outLen);
            if (prefixSz) _stuff_str(output_info, prefix, prefixSz, &outLen);
            if (padding > 0 && !(flags & 4))
                while (padding-- > 0) _stuff_char(output_info, '0', &outLen);
            _stuff_str(output_info, stringOut, stringLength, &outLen);
            if (padding > 0)
                while (padding-- > 0) _stuff_char(output_info, ' ', &outLen);
            break;
        }
        }
    }
    if (output_info->StdOut) bFlushBufferedPutChar();
    if (output_info->DestString && outLen != -1) *output_info->DestString = 0;
    return outLen;
}

