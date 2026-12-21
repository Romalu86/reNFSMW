#pragma once
#include <stddef.h>
namespace RealFontOld
{
struct FontDriver;
extern const FontDriver* gFontDriver;
struct Glyph
{
    unsigned short mUnicode;
    unsigned char mWidth, mHeight;
    unsigned short mU, mV;
    signed char mAdvanceY, mOffsetX, mOffsetY;
    unsigned char mNumKern;
    unsigned short mKernIndex;
    short mAdvanceX;
};
Glyph* BSearch(wchar_t, const Glyph*, unsigned int, int);
class Font
{
public:
    static Font* Create(void*);
    static void Destroy(Font*);
    int GetHeight() const;
    Glyph* GetGlyph(wchar_t unicode) const;
    int GetKern(const Glyph*, wchar_t) const;
private:
    char mSignature[4];
    unsigned int mSize;
    unsigned short mVersion, mNum;
    int mFlags;
    signed char mCenterX, mCenterY;
    unsigned char mAscent, mDescent;
    int mGlyphTbl, mKernTbl, mShape;
    int mStates[24];
};
}

inline RealFontOld::Glyph* RealFontOld::Font::GetGlyph(wchar_t unicode) const
{
    int stride = (mFlags & 0x40000) ? 16 : 12;
    char* table = reinterpret_cast<char*>(const_cast<Font*>(this)) + mGlyphTbl;
    int index = static_cast<unsigned short>(unicode) - 0x20;
    if (index < static_cast<int>(mNum))
    {
        Glyph* glyph = reinterpret_cast<Glyph*>(table + index * stride);
        if (glyph->mUnicode == static_cast<unsigned short>(unicode)) return glyph;
    }
    return BSearch(unicode, reinterpret_cast<const Glyph*>(table), mNum, stride);
}


inline int RealFontOld::Font::GetHeight() const { return mStates[1]; }
