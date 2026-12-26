#pragma once

class FEColor;

unsigned int GetStringLength(const short* string);
void HandleWideStringCommand(short command, FEColor& color, FEColor& currentColor,
    const FEColor& originalColor, unsigned int& mode);

template<class T> void CopyString(short* destination, const T* source)
{
    if (destination)
    {
        if (source)
            while (*source)
                *destination++ = static_cast<short>(*source++);
        *destination = 0;
    }
}

template<class T> void CopyString(short* destination, const T* source, unsigned int length)
{
    if (destination && length)
    {
        if (source)
        {
            unsigned int i = 0;
            --length;
            while (*source && length != i)
            {
                *destination++ = static_cast<short>(*source++);
                ++i;
            }
        }
        *destination = 0;
    }
}

class FEWideString
{
public:
    short* mpsString;
    unsigned int mulBufferLength;

    FEWideString();
    FEWideString(const short* string);
    FEWideString(const char* string);
    FEWideString(const FEWideString& string);
    ~FEWideString();
    bool operator==(const FEWideString& string);
    FEWideString& operator=(const FEWideString& string);
    FEWideString& operator=(const short* string);
    FEWideString& operator=(const char* string);
    FEWideString& operator+=(const FEWideString& string);
    FEWideString& operator+=(const short* string);
    FEWideString& operator+=(const char* string);
    void Associate(short* string);
    short* Disaccociate();
    operator short*() { return mpsString; }
    operator const short*() const { return mpsString; }
    unsigned int Length() const;
    short operator[](int index) const;
    short& operator[](int index);
    void SetLength(unsigned int newLength);
    char* Convert(char* pString) const;
    short* AllocateString(unsigned int newLength);
    void ConvertToSpecial(const char* string);
    void ConvertToSpecial(const unsigned char* string);
    void ConvertToSpecial(const short* string);
    void ConvertToSpecial(const FEWideString& string);
    void ConvertFromSpecial(char* destination);
    void ConvertFromSpecial(short* destination);
    void ConvertFromSpecial(FEWideString& destination);
};
