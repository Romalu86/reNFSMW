#include "../../../../../../src/Identifiers/EngineFlags.hpp"
#include "../../../include/common/realgraph/fontold.h"

namespace RealFontOld
{
int Font::GetKern(const Glyph* glyph, wchar_t previous) const
{
    int count = glyph->mNumKern;
    if (count == 0) return 0;
    const unsigned char* table = reinterpret_cast<const unsigned char*>(this) + mKernTbl;
    const unsigned char* entry = 0;
    if ((mFlags & FONT_EXTENDED_GLYPH_RECORDS) != 0)
    {
        table += 4 + glyph->mKernIndex * 4;
        for (int index = 0; index < count; ++index)
        {
            const unsigned char* candidate = table + index * 4;
            if (*reinterpret_cast<const unsigned short*>(candidate) == static_cast<unsigned short>(previous))
            {
                entry = candidate;
                break;
            }
        }
    }
    else
    {
        count = *reinterpret_cast<const int*>(table);
        table += 4;
        for (int index = 0; index < count; ++index)
        {
            const unsigned char* candidate = table + index * 4;
            if (*reinterpret_cast<const unsigned short*>(candidate) == static_cast<unsigned short>(previous) &&
                static_cast<unsigned short>(candidate[3]) == glyph->mUnicode)
            {
                entry = candidate;
                break;
            }
        }
    }
    return entry != 0 ? static_cast<int>(*reinterpret_cast<const signed char*>(entry + 2)) : 0;
}
}
