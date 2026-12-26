#include "../Identifiers/InterfaceValues.hpp"
#include "../Identifiers/InterfaceLimits.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include <cstring>
#include <cstdint>
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../ecstasy/Texture.hpp"
#include "../feng/FEString.h"
#include "FEngFont.hpp"
#include "FERenderObject.hpp"
#include "../feng/FETypes.h"

void WideToCharString(char* destination, unsigned int destlen, const short* source);
unsigned int FEngColorToEpolyColor(FEColor c);

struct ExtraFontData
{
    unsigned int FontHash;
    float BaselineOffset;
    float LeadingScale;
};
ExtraFontData ExtraFontDataTable[4] =
{
    { FE_KEY_PRIMARY_SMALL_FONT, 18.0f, 2.0f }, { FE_KEY_PRIMARY_LARGE_FONT, 22.0f, 2.0f },
    { FE_KEY_ALTERNATE_SMALL_FONT, 18.0f, 1.0f }, { FE_KEY_ALTERNATE_LARGE_FONT, 23.0f, 1.0f }
};
unsigned int FontReplacementTable[2] = { FE_KEY_PRIMARY_REPLACEMENT_FONT, FE_KEY_ALTERNATE_REPLACEMENT_FONT };
#pragma bss_seg(push, ".bss$W69")
bTList<FEngFont> FEngFonts;
#pragma bss_seg(pop)

void FEngFont::PrintCharacter(const RealFontOld::Glyph* glyph, float x, float y,
    unsigned int* colors, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo)
{
    float s0 = static_cast<float>(static_cast<int>(glyph->mU) - 1) / pTextureInfo->Width;
    float s1 = static_cast<float>(glyph->mU + glyph->mWidth + 1) / pTextureInfo->Width;
    float t0 = static_cast<float>(static_cast<int>(glyph->mV) - 1) / pTextureInfo->Height;
    float t1 = static_cast<float>(glyph->mV + glyph->mHeight + 1) / pTextureInfo->Height;
    float width = static_cast<float>(glyph->mWidth);
    if (width < 4.0f) width = 4.0f;
    float x0 = static_cast<float>(glyph->mOffsetX) + x;
    float y0 = (static_cast<float>(glyph->mOffsetY) + fBaselineOffset) + y;
    renderObject->AddPoly(x0, y0, x0 + width, y0 + static_cast<float>(glyph->mHeight),
        1.0f, s0, t0, s1, t1, colors, packageInfo);
}

float FEngFont::PrintSpecialCharacter(TextureInfo* texture, float x, float y,
    unsigned int* colors, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo)
{
    float width = static_cast<float>(texture->Width);
    float height = static_cast<float>(texture->Height);
    float y0 = -(0.5f * height);
    FERenderEPoly* poly = renderObject->AddPoly(x, y0, x + width, y0 + height,
        1.0f, 0.0f, 0.0f, 1.0f, 1.0f, colors, packageInfo);
    if (poly != 0) poly->pTexture = texture;
    return width;
}

float FEngFont::RenderJoyEventTexture(const short* input, float x, float y,
    unsigned int* render_colors, FERenderObject* renderObject, FEPackageRenderInfo* pkg_render_info)
{
    TextureInfo* texture = const_cast<TextureInfo*>(GetJoyEventTextureInfo(input));
    return PrintSpecialCharacter(texture, x, y, render_colors, renderObject, pkg_render_info);
}

const short* FEngFont::HandleJoyEventTexture(const short* input, float x, float y,
    unsigned int* render_colors, FERenderObject* renderObject, float& advance, FEPackageRenderInfo* pkg_render_info)
{
    short textureName[64] = {};
    unsigned int bytes = 0;
    while (*input != '$' && *input != 0 && bytes < 128)
    {
        textureName[bytes / 2] = *input++;
        bytes += 2;
    }
    char name[128];
    WideToCharString(name, 128, textureName);
    TextureInfo* texture = ::GetTextureInfo(bStringHashUpper(name), 1, 0);
    advance = PrintSpecialCharacter(texture, x, y, render_colors, renderObject, pkg_render_info);
    return input + 1;
}

void FEngFont::RenderString(const FEColor& color, const short* pcString, FEString* string,
    bMatrix4* transform, FERenderObject* renderObject, FEPackageRenderInfo* pkg_render_info)
{
    int leading = static_cast<int>(string->Leading * fLeadingScale);
    unsigned int flags = string->Flags;
    unsigned int format = string->Format;
    unsigned int maxWidth = string->MaxWidth;
    bool wrap = (format & FESTRING_FORMAT_WORDWRAP) != 0;
    unsigned int packed = FEngColorToEpolyColor(color);
    unsigned int colors[4] = {packed, packed, packed, packed};
    float lineWidth = GetLineWidth(pcString, flags, maxWidth, wrap);
    float y = CalculateYOffset(format, GetTextHeight(pcString, leading, flags, maxWidth, wrap));
    float x = CalculateXOffset(format, lineWidth);
    float lineStart = x;
    if (pTextureInfo == 0) return;
    renderObject->SetTransform(transform);
    unsigned int index = 0;
    bool rejectSingleDollar = true;
    unsigned short character = static_cast<unsigned short>(*pcString++);
    while (character != 0)
    {
        if (character == ' ' && lineStart == x && (string->Format & FESTRING_FORMAT_WORDWRAP) != 0)
            goto next_character;
        if ((flags & FE_TEXT_PLAIN_INT) == 0 && (character == '\n' || character == '^'))
        {
            if (*pcString == 0) break;
            lineWidth = GetLineWidth(pcString, flags, maxWidth, wrap);
            x = CalculateXOffset(format, lineWidth);
            lineStart = x;
            y = (static_cast<float>(leading) + Height) + y;
            goto next_character;
        }
        if (maxWidth != 0 && character == ' ' && (string->Format & FESTRING_FORMAT_WORDWRAP) != 0)
        {
            float wordWidth = GetNextWordWidth(pcString - 1, string->Flags);
            if (static_cast<float>(maxWidth) < wordWidth + (x - lineStart))
            {
                x = CalculateXOffset(format, GetLineWidth(pcString, flags, maxWidth, wrap));
                lineStart = x;
                y = (static_cast<float>(leading) + Height) + y;
                goto next_character;
            }
        }
        if ((flags & FE_TEXT_PLAIN_INT) == 0 && character == '$')
        {
            if (static_cast<unsigned short>(*pcString) == character)
            {
                ++pcString;
                ++index;
                rejectSingleDollar = false;
            }
            else if (rejectSingleDollar)
                return;
        }
        {
            unsigned short unicode = ConvertCharacter(character);
            const RealFontOld::Glyph* glyph = pFont->GetGlyph(static_cast<wchar_t>(unicode));
            if (glyph != 0)
            {
                short previous = *reinterpret_cast<const volatile short*>(pcString - 2);
                float kern = 0.0f;
                if (previous != 0 && index != 0)
                    kern = static_cast<float>(pFont->GetKern(glyph, static_cast<wchar_t>(previous)));
                PrintCharacter(glyph, kern + x, y, colors, renderObject, pkg_render_info);
                x = GetCharacterWidth(static_cast<short>(unicode), index != 0 ? previous : 0, flags) + x;
            }
        }
    next_character:
        ++index;
        character = static_cast<unsigned short>(*pcString++);
    }
    renderObject->Render();
}

int LoaderFEngFont(bChunk* chunk)
{
    if (chunk->GetID()==FE_KEY_FONT_CHUNK) {
        FEngFont* font=new FEngFont(chunk);
        FEngFonts.AddHead(font);
        return 1;
    }
    return 0;
}

#pragma inline_depth(1)
int UnloaderFEngFont(bChunk* chunk)
{
    if (chunk->GetID() == FE_KEY_FONT_CHUNK) {
        FEngFont* font=FindFont(FEHashUpper(chunk->GetData()));
        if (font)
        {
            font->Remove();
            delete font;
        }
        return 1;
    }
    return 0;
}
#pragma inline_depth()

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
char* GetLanguageName(eLanguages language);
void WideToCharString(char* destination, unsigned int destlen, const short* source);

ExtraFontData* FindExtraFontData(unsigned int font_hash)
{
    for (int i = 0; i < 4; ++i)
        if (ExtraFontDataTable[i].FontHash == font_hash) return &ExtraFontDataTable[i];
    return 0;
}

FEngFont* FindFont(unsigned int font_hash)
{
    for (;;)
    {
        for (FEngFont* font = FEngFonts.GetHead(); font != FEngFonts.EndOfList(); font = font->GetNext())
            if (font->GetHashID() == font_hash)
                return font;
        for (int i = 0; ; i += 2)
        {
            if (i >= 2) return 0;
            const unsigned int fontHash = FontReplacementTable[i];
            const unsigned int fallbackHash = FontReplacementTable[i + 1];
            if (font_hash == fontHash)
            {
                font_hash = fallbackHash;
                break;
            }
        }
    }
}

FEngFont::FEngFont(bChunk* chunk)
: pTextureInfo(0), pFont(0), mfZValue(0.0f), FontHash(0), TextureHash(0),
    pFontName(chunk->GetData()), pTextureName(chunk->GetData() + FE_FONT_NAME_FIELD_BYTES), Height(0.0f)
{
    unsigned int rawHash = FEHashUpper(pFontName);
    for (int i = 0; i < bStrLen(pFontName); ++i)
    {
        for (int language = 0; language < eLANGUAGE_MAX; ++language)
        {
            const char* name = GetLanguageName(static_cast<eLanguages>(language));
            if (bStrICmp(pFontName + i, name) == 0 && i > 0 && pFontName[i - 1] == '_')
            {
                pFontName[i - 1] = 0;
                break;
            }
        }
    }
    pFont = RealFontOld::Font::Create(pTextureName + FE_FONT_NAME_FIELD_BYTES);
    FontHash = FEHashUpper(pFontName);
    TextureHash = FEHashUpper(pTextureName);
    Height = static_cast<float>(pFont->GetHeight());
    pTextureInfo = ::GetTextureInfo(TextureHash, 0, 0);
    ExtraFontData* extra = FindExtraFontData(rawHash);
    if (extra)
    {
        fBaselineOffset = extra->BaselineOffset;
        fLeadingScale = extra->LeadingScale;
    }
    else
    {
        fBaselineOffset = 0.0f;
        fLeadingScale = 1.0f;
    }
}

FEngFont::~FEngFont()
{ RealFontOld::Font::Destroy(pFont); }

void FEngFont::NotifyTextureLoading(TexturePack* texture_pack, bool loading)
{
    TextureInfo* texture = FixupTextureInfoNull(pTextureInfo, TextureHash, texture_pack, loading);
    if (texture != pTextureInfo) pTextureInfo = texture;
}

void FEngFontNotifyTextureLoading(TexturePack* texture_pack, bool loading)
{
    for (bNode* listNode = FEngFonts.HeadNode.Next; listNode != &FEngFonts.HeadNode; listNode = listNode->Next)
        static_cast<FEngFont*>(listNode)->NotifyTextureLoading(texture_pack, loading);
}

bool FEngFont::IsJoyEventTexture(const short* pInputString, unsigned int flags)
{
    bool found = false;
    if (pInputString && !(flags & FE_TEXT_SKIP_JOY_EVENT_TEXTURE) && *pInputString == '$')
    {
        int length = 0;
        for (++pInputString; *pInputString && *pInputString != '$'; ++pInputString)
            ++length;
        found = length != 0 ? true : false;
    }
    return found;
}

const short* FEngFont::SkipJoyEventTexture(const short* pInputString, unsigned int flags)
{
    if (pInputString && !(flags & FE_TEXT_SKIP_JOY_EVENT_TEXTURE) && *pInputString == '$')
    {
        ++pInputString;
        if (*pInputString == '$') return pInputString;
        while (*pInputString && *pInputString != '$') ++pInputString;
        ++pInputString;
    }
    return pInputString;
}

const TextureInfo* FEngFont::GetJoyEventTextureInfo(const short* pInputString)
{
    if (*pInputString == '$')
    {
        short data[64];
        std::memset(data, 0, FE_FONT_TOKEN_CAPACITY);
        const short* input = pInputString + 1;
        unsigned int bytes = 0;
        short* output = data;
        while (*input != '$' && *input && bytes < FE_FONT_TOKEN_CAPACITY)
        {
            *output++ = *input++;
            bytes += 2;
        }
        char buffer[128];
        WideToCharString(buffer, FE_FONT_TOKEN_CAPACITY, data);
        bStrCmp(buffer, "ICON_SPACER");
    }
    return ::GetTextureInfo(0, 1, 0);
}

float FEngFont::GetJoyEventTextureWidth(const short* pInputString)
{
    float Width = 0.0f;
    const TextureInfo* pTextureInfo = GetJoyEventTextureInfo(pInputString);
    if (pTextureInfo) Width = static_cast<float>(pTextureInfo->Width);
    return Width;
}

float FEngFont::GetHeight()
{ return Height; }

unsigned short FEngFont::ConvertCharacter(unsigned short c)
{
    if (c >= FE_SIGN_EXTENDED_BYTE_MIN) c &= 0xFF;
    if (c == FE_CP1252_TRADEMARK) c = FE_UNICODE_TRADEMARK;
    else if (c == FE_CP1252_LOWER_OE) c = FE_UNICODE_LOWER_OE;
    else if (c == FE_UNICODE_NONBREAKING_SPACE) c = FE_UNICODE_SPACE;
    return c;
}

float FEngFont::CalculateXOffset(unsigned int ulJustification, float fLineWidth)
{
    if (ulJustification & 1) return fLineWidth * -0.5f;
    if (ulJustification & 2) return -fLineWidth;
    return 0.0f;
}

float FEngFont::CalculateYOffset(unsigned int ulJustification, float fTextHeight)
{
    if (ulJustification & 4) return fTextHeight * -0.5f;
    if (ulJustification & 8) return -fTextHeight;
    return 0.0f;
}

float FEngFont::GetCharacterWidth(short character, short PrevChar, unsigned int flags)
{
    float width = 0.0f;
    if (!(flags & FE_TEXT_PLAIN) && (character == '\n' || character == '^')) return 0.0f;
    if (character == '\r') return 0.0f;
    unsigned short unicode = ConvertCharacter(static_cast<unsigned short>(character));
    if ((flags & FE_TEXT_NORMALIZE_NONBREAKING_SPACE) && unicode == FE_UNICODE_NONBREAKING_SPACE)
    {
        PrevChar = 0;
        unicode = FE_UNICODE_SPACE;
    }
    const RealFontOld::Glyph* glyph = pFont->GetGlyph(static_cast<wchar_t>(unicode));
    if (!glyph) return 0.0f;
    if (PrevChar != 0) width = static_cast<float>(pFont->GetKern(glyph, static_cast<wchar_t>(PrevChar)));
    width += static_cast<float>(glyph->mAdvanceX);
    return width;
}

float FEngFont::GetNextWordWidth(const short* pcString, unsigned int flags)
{
    float width = 0.0f;
    const short* previous = pcString - 1;
    if (!(flags & FE_TEXT_SKIP_WORD_LOOKAHEAD))
    {
        do
        {
            width = GetCharacterWidth(*pcString, *previous, flags) + width;
            previous = pcString++;
        }
        while (*pcString != ' ' && *pcString != 0 && *pcString != '\n' && *pcString != '^');
    }
    return width;
}

float FEngFont::GetLineWidth(const short* pcString, unsigned int flags, unsigned int maxWidth, bool word_wrap)
{
    if (!pcString) return 0.0f;
    float width = 0.0f;
    float lastSpaceWidth = 0.0f;
    short character = *pcString++;
    unsigned int index = 0;
    while (character)
    {
        if (character == '\n' || character == '^') break;
        if (character == ' ') lastSpaceWidth = width;
        if (index == 0)
            width = GetCharacterWidth(character, 0, flags) + width;
        else
            width = GetCharacterWidth(character, static_cast<short>(reinterpret_cast<std::uintptr_t>(pcString - 1)), flags) + width;
        if (maxWidth && width > static_cast<float>(maxWidth) && word_wrap)
        {
            if (lastSpaceWidth > 0.0f) width = lastSpaceWidth;
            break;
        }
        ++index;
        character = *pcString++;
    }
    return width;
}

float FEngFont::GetTextWidth(const short* pcString, unsigned int flags)
{
    float width = GetLineWidth(pcString, 0, 0, false);
    short character = *pcString++;
    while (character)
    {
        if ((flags & FE_TEXT_PLAIN) || (character != '\n' && character != '^'))
        {
            float nextWidth = GetLineWidth(pcString, 0, 0, false);
            if (nextWidth > width) width = nextWidth;
        }
        character = *pcString++;
    }
    return width;
}

float FEngFont::GetTextHeight(const short* pcString, int ilLeading, unsigned int flags, unsigned int maxWidth, bool word_wrap)
{
    if (!pcString) return 0.0f;
    float height = 0.0f;
    float lineWidth = 0.0f;
    bool lastCharNotReturn = true;
    bool newLine = false;
    short previous = 0;
    short character = *pcString++;
    while (character)
    {
        if (character == '\n' || character == '^')
            newLine = true;
        else if (character != '\r')
        {
            unsigned short unicode = static_cast<unsigned short>(character) & 0xFFu;
            if (pFont->GetGlyph(static_cast<wchar_t>(unicode))) lastCharNotReturn = true;
            if (word_wrap && maxWidth)
            {
                if (character == ' ' && static_cast<float>(maxWidth) < GetNextWordWidth(pcString - 1, flags) + lineWidth)
                    newLine = true;
                lineWidth = GetCharacterWidth(character, previous, flags) + lineWidth;
            }
        }
        if (newLine)
        {
            newLine = false;
            lastCharNotReturn = false;
            lineWidth = 0.0f;
            height = (static_cast<float>(ilLeading) + height) + Height;
        }
        previous = character;
        character = *pcString++;
    }
    if (lastCharNotReturn) height += Height;
    return height;
}
