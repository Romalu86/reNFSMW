#pragma once
#include "../miscellaneous/stringhash.h"

class UCrc32
{
public:
    UCrc32() : mCRC(0) {}
    UCrc32(unsigned int value) : mCRC(value) {}
    UCrc32(const char* text) : mCRC(stringhash32(text)) {}
    UCrc32(const UCrc32& other) : mCRC(other.mCRC) {}
    UCrc32(const void* data, unsigned int length);
    UCrc32& operator=(const UCrc32& other)
    {
        mCRC = other.mCRC;
        return *this;
    }
    UCrc32& operator=(const char* text)
    {
        mCRC = stringhash32(text);
        return *this;
    }
    bool operator<(const UCrc32& other) const { return mCRC < other.mCRC; }
    unsigned int GetValue() const { return mCRC; }
    void SetValue(unsigned int value);
    static const UCrc32 kNull;
private:
    unsigned int mCRC;
};


inline bool operator==(const UCrc32& first, const UCrc32& second)
{ return first.GetValue()==second.GetValue(); }


inline bool operator!=(const UCrc32& first, const UCrc32& second)
{ return first.GetValue()!=second.GetValue(); }


inline bool operator!=(const UCrc32& first, const char* text)
{ const unsigned int hash=stringhash32(text); return first.GetValue()!=hash; }


inline bool operator==(const char* text, const UCrc32& second)
{ const unsigned int hash=stringhash32(text); return hash==second.GetValue(); }
