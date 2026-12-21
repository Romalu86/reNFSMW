#include "../../../include/common/realgraph/fontold.h"

namespace RealFontOld
{
Glyph* BSearch(wchar_t unicode, const Glyph* glyphs, unsigned int count, int stride)
{
    const unsigned char* first = reinterpret_cast<const unsigned char*>(glyphs);
    while (count != 0)
    {
        const Glyph* glyph = reinterpret_cast<const Glyph*>(first + (count >> 1) * stride);
        int difference = static_cast<unsigned short>(unicode) - glyph->mUnicode;
        if (difference == 0) return const_cast<Glyph*>(glyph);
        if (difference > 0)
        {
            first = reinterpret_cast<const unsigned char*>(glyph) + stride;
            --count;
        }
        count >>= 1;
    }
    return 0;
}
}
