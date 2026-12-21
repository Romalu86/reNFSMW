#include "../../../include/common/realgraph/fontold.h"

namespace RealFontOld
{
const FontDriver* gFontDriver;

Font* Font::Create(void* data)
{
    if (gFontDriver != 0)
    {
        typedef void (*FontOperation)(Font*);
        const unsigned char* driver = reinterpret_cast<const unsigned char*>(gFontDriver);
        FontOperation create = *reinterpret_cast<const FontOperation*>(driver + 0x18);
        if (create != 0) create(static_cast<Font*>(data));
    }
    return static_cast<Font*>(data);
}

void Font::Destroy(Font* font)
{
    if (gFontDriver != 0)
    {
        typedef void (*FontOperation)(Font*);
        const unsigned char* driver = reinterpret_cast<const unsigned char*>(gFontDriver);
        FontOperation destroy = *reinterpret_cast<const FontOperation*>(driver + 0x1C);
        if (destroy != 0) destroy(font);
    }
}
}
