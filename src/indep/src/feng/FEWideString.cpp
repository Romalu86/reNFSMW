#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "FEWideString.h"
#include "FETypes.h"
#include <cstring>

static void GenerateEscapeSequence(char* pDest, const char* pSrcString, unsigned int Value)
{
    *pDest++ = '\\';
    if (pSrcString)
        while (*pSrcString)
            *pDest++ = *pSrcString++;
    unsigned int Divisor = 1;
    if (Value >= 10)
    {
        unsigned int next = 10;
        do
        {
            Divisor = next;
            next = Divisor * 10;
        }
        while (Value >= next);
    }
    do
    {
        *pDest++ = static_cast<char>('0' + Value / Divisor);
        Value %= Divisor;
        Divisor /= 10;
    }
    while (Divisor);
    *pDest++ = '\\';
    *pDest = 0;
}

struct ColorSpecialSequence
{
    char* pCharString;
    short ConvertedCode;

    bool operator==(const short* string)
    {
        const char* textCursor = pCharString;
        if (!textCursor) return false;
        const short* wideText = string;
        while (*textCursor && *wideText)
        {
            const short wideChar = *wideText;
            if (static_cast<short>(*textCursor) != wideChar) return false;
            ++textCursor;
            ++wideText;
        }
        return true;
    }

    bool operator==(const char* string)
    {
        if (!pCharString) return false;
        const char* textCursor = pCharString;
        const char* text=string;
        while (*textCursor && *text)
        {
            if (*textCursor != *text) return false;
            ++textCursor;
            ++text;
        }
        return true;
    }

    bool operator==(const unsigned char* string)
    {
        if (!pCharString) return false;
        const unsigned char* textCursor = reinterpret_cast<const unsigned char*>(pCharString);
        const unsigned char* text=string;
        while (*textCursor && *text)
        {
            if (*textCursor != *text) return false;
            ++textCursor;
            ++text;
        }
        return true;
    }
};

ColorSpecialSequence SpecialColorCharacters[14] =
{
    { const_cast<char*>("cmod"), static_cast<short>(FE_FONT_MODE_ORIGINAL) },
    { const_cast<char*>("cset"), static_cast<short>(FE_FONT_MODE_ORIGINAL_ALPHA) },
    { const_cast<char*>("cseta"), static_cast<short>(FE_FONT_MODE_CURRENT) },
    { const_cast<char*>("cadd"), static_cast<short>(FE_FONT_MODE_ADDITIVE) },
    { const_cast<char*>("wa"), static_cast<short>(FE_FONT_MODE_SET_WHITE_ALPHA) },
    { const_cast<char*>("sr"), static_cast<short>(FE_FONT_MODE_SET_SHADOW_RED) },
    { const_cast<char*>("sg"), static_cast<short>(FE_FONT_MODE_SET_SHADOW_GREEN) },
    { const_cast<char*>("sb"), static_cast<short>(FE_FONT_MODE_SET_SHADOW_BLUE) },
    { const_cast<char*>("r"), static_cast<short>(FE_FONT_MODE_SET_RED) },
    { const_cast<char*>("g"), static_cast<short>(FE_FONT_MODE_SET_GREEN) },
    { const_cast<char*>("b"), static_cast<short>(FE_FONT_MODE_SET_BLUE) },
    { const_cast<char*>("a"), static_cast<short>(FE_FONT_MODE_SET_ALPHA) },
    { const_cast<char*>("w"), static_cast<short>(FE_FONT_MODE_SET_WHITE) },
    { 0, 0 }
};

unsigned int GetStringLength(const short* pString)
{
    unsigned int length = 0;
    if (pString)
        while (pString[length])
            ++length;
    return length;
}

FEWideString::FEWideString() : mpsString(0), mulBufferLength(0) {}

FEWideString::FEWideString(const short* string) : mpsString(0), mulBufferLength(0)
{
    *this = string;
    mulBufferLength = Length();
}

FEWideString::FEWideString(const char* string) : mpsString(0), mulBufferLength(0)
{
    *this = string;
    mulBufferLength = Length();
}

FEWideString::FEWideString(const FEWideString& string) : mpsString(0), mulBufferLength(0)
{
    *this = string;
    mulBufferLength = Length();
}

FEWideString::~FEWideString()
{
    if (mpsString)
        delete[] mpsString;
}

bool FEWideString::operator==(const FEWideString& string)
{
    const short* p1 = mpsString;
    const short* p2 = string.mpsString;
    if (!p1 && !p2) return true;
    if (!p1 || !p2) return false;
    while (*p1 && *p2)
        if (*p1++ != *p2++) return false;
    return *p1 == *p2;
}

FEWideString& FEWideString::operator=(const FEWideString& string)
{
    if (string.mpsString)
        CopyString(AllocateString(string.Length() + 1), string.mpsString);
    return *this;
}

FEWideString& FEWideString::operator=(const short* string)
{
    if (string)
        CopyString(AllocateString(GetStringLength(string) + 1), string);
    return *this;
}

FEWideString& FEWideString::operator+=(const FEWideString& string)
{
    if (!mpsString)
        return *this = string;
    if (!string.mpsString) return *this;
    unsigned int length = string.Length();
    if (length)
    {
        unsigned int old_length = Length();
        AllocateString(old_length + length + 1);
        CopyString(mpsString + old_length, string.mpsString);
    }
    return *this;
}

FEWideString& FEWideString::operator+=(const short* string)
{
    if (!mpsString)
        return *this = string;
    if (!string) return *this;
    unsigned int length = GetStringLength(string);
    if (length)
    {
        unsigned int old_length = Length();
        AllocateString(old_length + length + 1);
        CopyString(mpsString + old_length, string);
    }
    return *this;
}

FEWideString& FEWideString::operator+=(const char* string)
{
    if (!mpsString)
        return *this = string;
    if (string)
    {
        unsigned int length = static_cast<unsigned int>(std::strlen(string));
        if (length)
        {
            unsigned int old_length = Length();
            AllocateString(old_length + length + 1);
            for (unsigned int i = old_length; i < old_length + length; ++i)
                mpsString[i] = static_cast<short>(string[i]);
            mpsString[length] = 0;
        }
    }
    return *this;
}

unsigned int FEWideString::Length() const
{
    return GetStringLength(mpsString);
}

void FEWideString::SetLength(unsigned int newLength)
{
    if (newLength > Length())
    {
        mulBufferLength = newLength;
        short* string = new short[newLength + 1];
        CopyString(string, mpsString);
        delete[] mpsString;
        mpsString = string;
    }
}

char* FEWideString::Convert(char* pString) const
{
    if (!pString)
        return 0;
    pString[0] = 0;
    if (mpsString)
    {
        unsigned int i = 0;
        while (mpsString[i])
        {
            pString[i] = static_cast<char>(mpsString[i]);
            ++i;
        }
        pString[i] = 0;
    }
    return pString;
}

short* FEWideString::AllocateString(unsigned int newLength)
{
    if (newLength > mulBufferLength)
        SetLength(newLength);
    return mpsString;
}

void FEWideString::ConvertFromSpecial(char* destination)
{
    if (!mpsString)
    {
        *destination = 0;
        return;
    }
    unsigned int output = 0;
    for (unsigned int i = 0; mpsString[i]; ++i)
    {
        unsigned short character = static_cast<unsigned short>(mpsString[i]);
        if (character & FE_STRING_SPECIAL_MARKER)
        {
            for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
                if (static_cast<unsigned short>(special->ConvertedCode) == (character & FE_STRING_SPECIAL_CODE_MASK))
                {
                    GenerateEscapeSequence(destination + output, special->pCharString, character & 255);
                    output += static_cast<unsigned int>(std::strlen(destination + output));
                    break;
                }
        }
        else
            destination[output++] = static_cast<char>(character);
    }
    destination[output] = 0;
}

void FEWideString::ConvertFromSpecial(short* destination)
{
    if (!mpsString)
    {
        *destination = 0;
        return;
    }
    unsigned int output = 0;
    for (unsigned int i = 0; mpsString[i]; ++i)
    {
        unsigned short character = static_cast<unsigned short>(mpsString[i]);
        if (character & FE_STRING_SPECIAL_MARKER)
        {
            for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
                if (static_cast<unsigned short>(special->ConvertedCode) == (character & FE_STRING_SPECIAL_CODE_MASK))
                {
                    char string[256];
                    GenerateEscapeSequence(string, special->pCharString, character & 255);
                    CopyString(destination + output, string, 255);
                    output += static_cast<unsigned int>(std::strlen(string));
                    break;
                }
        }
        else
        {
            if (character == '\n')
                destination[output++] = '\r';
            destination[output++] = static_cast<short>(character);
        }
    }
    destination[output] = 0;
}

void FEWideString::ConvertFromSpecial(FEWideString& destination)
{
    unsigned int length = 0;
    for (unsigned int i = 0; mpsString[i]; ++i)
    {
        unsigned short character = static_cast<unsigned short>(mpsString[i]);
        if (character & FE_STRING_SPECIAL_MARKER)
        {
            for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
                if (static_cast<unsigned short>(special->ConvertedCode) == (character & FE_STRING_SPECIAL_CODE_MASK))
                {
                    char string[256];
                    GenerateEscapeSequence(string, special->pCharString, character & 255);
                    length += static_cast<unsigned int>(std::strlen(string));
                    break;
                }
        }
        else
        {
            if (character == '\n')
                ++length;
            ++length;
        }
    }
    ConvertFromSpecial(destination.AllocateString(length + 1));
}

void HandleWideStringCommand(short usCommand, FEColor& stRet, FEColor& currentColor,
    const FEColor& stColour, unsigned int& ulMode)
{
    if (!ulMode)
        ulMode = FE_FONT_MODE_WIDE_STRING_ORIGINAL;
    unsigned int value = static_cast<unsigned char>(usCommand);
    int operation = static_cast<short>(usCommand & FE_STRING_SPECIAL_CODE_MASK);
    switch (operation)
    {
    case static_cast<short>(FE_FONT_MODE_SET_RED): currentColor.r = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_GREEN): currentColor.g = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_BLUE): currentColor.b = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_ALPHA): currentColor.a = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_WHITE): currentColor.b = currentColor.g = currentColor.r = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_WHITE_ALPHA): currentColor.a = currentColor.b = currentColor.g = currentColor.r = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_SHADOW_RED): currentColor.b = currentColor.g = 0; currentColor.r = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_SHADOW_GREEN): currentColor.b = currentColor.r = 0; currentColor.g = value; break;
    case static_cast<short>(FE_FONT_MODE_SET_SHADOW_BLUE): currentColor.g = currentColor.r = 0; currentColor.b = value; break;
    case static_cast<short>(FE_FONT_MODE_ORIGINAL):
    case static_cast<short>(FE_FONT_MODE_ORIGINAL_ALPHA):
    case static_cast<short>(FE_FONT_MODE_CURRENT):
    case static_cast<short>(FE_FONT_MODE_ADDITIVE): ulMode = static_cast<unsigned int>(operation); break;
    }
    switch (ulMode)
    {
    case FE_FONT_MODE_WIDE_STRING_ORIGINAL: stRet = stColour.Modulate(currentColor); break;
    case FE_FONT_MODE_WIDE_STRING_ORIGINAL_ALPHA: stRet = currentColor; stRet.a = stColour.a; break;
    case FE_FONT_MODE_WIDE_STRING_CURRENT: stRet = currentColor; break;
    case FE_FONT_MODE_WIDE_STRING_ADDITIVE: stRet = stColour; stRet += currentColor; break;
    }
}

void FEWideString::ConvertToSpecial(const char* string)
{
    if (!string)
    {
        short empty = 0;
        *this = &empty;
        return;
    }
    unsigned int length = 0;
    unsigned int i = 0;
    while (string[i])
    {
        char character = string[i++];
        if (character != '\r')
            ++length;
        if (character != '\\')
            continue;
        char next = static_cast<char>(string[i]);
        if (next >= 'A' && next <= 'Z')
            next = static_cast<char>(next + 32);
        if (!next)
            break;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    ++j;
                if (string[j] == '\\')
                {
                    i = j + 1;
                    break;
                }
            }
        }
    }
    AllocateString(length + 1);
    unsigned int output = 0;
    i = 0;
    while (string[i])
    {
        char character = string[i++];
        if (character != '\\')
        {
            if (character != '\r')
                mpsString[output++] = static_cast<short>(character);
            continue;
        }
        unsigned int value = 0;
        bool converted = false;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    value = value * 10 + string[j++] - '0';
                if (string[j] == '\\')
                {
                    i = j + 1;
                    mpsString[output++] = static_cast<short>(special->ConvertedCode | (value & 255));
                    converted = true;
                    break;
                }
            }
        }
        if (!converted)
            mpsString[output++] = static_cast<short>(string[i - 1]);
    }
    mpsString[output] = 0;
}

void FEWideString::ConvertToSpecial(const unsigned char* string)
{
    if (!string)
    {
        short empty = 0;
        *this = &empty;
        return;
    }
    unsigned int length = 0;
    unsigned int i = 0;
    while (string[i])
    {
        unsigned char character = string[i++];
        if (character != '\r')
            ++length;
        if (character != '\\')
            continue;
        char next = static_cast<char>(string[i]);
        if (next >= 'A' && next <= 'Z')
            next = static_cast<char>(next + 32);
        if (!next)
            break;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    ++j;
                if (string[j] == '\\')
                {
                    i = j + 1;
                    break;
                }
            }
        }
    }
    AllocateString(length + 1);
    unsigned int output = 0;
    i = 0;
    while (string[i])
    {
        unsigned char character = string[i++];
        if (character != '\\')
        {
            if (character != '\r')
                mpsString[output++] = static_cast<short>(character);
            continue;
        }
        unsigned int value = 0;
        bool converted = false;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    value = value * 10 + string[j++] - '0';
                if (string[j] == '\\')
                {
                    i = j + 1;
                    mpsString[output++] = static_cast<short>(special->ConvertedCode | (value & 255));
                    converted = true;
                    break;
                }
            }
        }
        if (!converted)
            mpsString[output++] = static_cast<short>(string[i - 1]);
    }
    mpsString[output] = 0;
}

void FEWideString::ConvertToSpecial(const short* string)
{
    if (!string)
    {
        short empty = 0;
        *this = &empty;
        return;
    }
    unsigned int length = 0;
    unsigned int i = 0;
    while (string[i])
    {
        short character = string[i++];
        if (character != '\r')
            ++length;
        if (character != '\\')
            continue;
        char next = static_cast<char>(string[i]);
        if (next >= 'A' && next <= 'Z')
            next = static_cast<char>(next + 32);
        if (!next)
            break;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    ++j;
                if (string[j] == '\\')
                {
                    i = j + 1;
                    break;
                }
            }
        }
    }
    AllocateString(length + 1);
    unsigned int output = 0;
    i = 0;
    while (string[i])
    {
        short character = string[i++];
        if (character != '\\')
        {
            if (character != '\r')
                mpsString[output++] = static_cast<short>(character);
            continue;
        }
        unsigned int value = 0;
        bool converted = false;
        for (ColorSpecialSequence* special = SpecialColorCharacters; special->pCharString; ++special)
        {
            if (*special == string + i)
            {
                unsigned int j = i + static_cast<unsigned int>(std::strlen(special->pCharString));
                while (string[j] && string[j] != '\\' && string[j] >= '0' && string[j] <= '9')
                    value = value * 10 + string[j++] - '0';
                if (string[j] == '\\')
                {
                    i = j + 1;
                    mpsString[output++] = static_cast<short>(special->ConvertedCode | (value & 255));
                    converted = true;
                    break;
                }
            }
        }
        if (!converted)
            mpsString[output++] = static_cast<short>(string[i - 1]);
    }
    mpsString[output] = 0;
}
