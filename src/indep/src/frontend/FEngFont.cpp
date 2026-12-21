#include <cstring>
#include <cstdint>
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../ecstasy/Texture.hpp"
#include "../feng/FEString.h"
#include "FEngFont.hpp"
#include "FERenderObject.hpp"
#include "../feng/FETypes.h"

void WideToCharString(char*, unsigned int, const short*);
unsigned int FEngColorToEpolyColor(FEColor);

struct ExtraFontData
{
    unsigned int FontHash;
    float BaselineOffset;
    float LeadingScale;
};
ExtraFontData ExtraFontDataTable[4] =
{
    { 0xDCA5485Au, 18.0f, 2.0f }, { 0x833A8678u, 22.0f, 2.0f },
    { 0xF88A75F9u, 18.0f, 1.0f }, { 0x71C777D7u, 23.0f, 1.0f }
};
unsigned int FontReplacementTable[2] = { 0x9583AA1Au, 0x5B9D88B9u };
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

float FEngFont::PrintSpecialCharacter(TextureInfo* texture, float x, float,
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

float FEngFont::RenderJoyEventTexture(const short* text, float x, float y,
    unsigned int* colors, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo)
{
    TextureInfo* texture = const_cast<TextureInfo*>(GetJoyEventTextureInfo(text));
    return PrintSpecialCharacter(texture, x, y, colors, renderObject, packageInfo);
}

const short* FEngFont::HandleJoyEventTexture(const short* text, float x, float y,
    unsigned int* colors, FERenderObject* renderObject, float& width, FEPackageRenderInfo* packageInfo)
{
    short textureName[64] = {};
    unsigned int bytes = 0;
    while (*text != '$' && *text != 0 && bytes < 128)
    {
        textureName[bytes / 2] = *text++;
        bytes += 2;
    }
    char name[128];
    WideToCharString(name, 128, textureName);
    TextureInfo* texture = ::GetTextureInfo(bStringHashUpper(name), 1, 0);
    width = PrintSpecialCharacter(texture, x, y, colors, renderObject, packageInfo);
    return text + 1;
}

void FEngFont::RenderString(const FEColor& color, const short* text, FEString* string,
    bMatrix4* transform, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo)
{
    int leading = static_cast<int>(string->Leading * fLeadingScale);
    unsigned int flags = string->Flags;
    unsigned int format = string->Format;
    unsigned int maxWidth = string->MaxWidth;
    bool wrap = (format & 0x10) != 0;
    unsigned int packed = FEngColorToEpolyColor(color);
    unsigned int colors[4] = {packed, packed, packed, packed};
    float lineWidth = GetLineWidth(text, flags, maxWidth, wrap);
    float y = CalculateYOffset(format, GetTextHeight(text, leading, flags, maxWidth, wrap));
    float x = CalculateXOffset(format, lineWidth);
    float lineStart = x;
    if (pTextureInfo == 0) return;
    renderObject->SetTransform(transform);
    unsigned int index = 0;
    bool rejectSingleDollar = true;
    unsigned short character = static_cast<unsigned short>(*text++);
    while (character != 0)
    {
        if (character == ' ' && lineStart == x && (string->Format & 0x10) != 0)
            goto next_character;
        if ((flags & 0x20) == 0 && (character == '\n' || character == '^'))
        {
            if (*text == 0) break;
            lineWidth = GetLineWidth(text, flags, maxWidth, wrap);
            x = CalculateXOffset(format, lineWidth);
            lineStart = x;
            y = (static_cast<float>(leading) + Height) + y;
            goto next_character;
        }
        if (maxWidth != 0 && character == ' ' && (string->Format & 0x10) != 0)
        {
            float wordWidth = GetNextWordWidth(text - 1, string->Flags);
            if (static_cast<float>(maxWidth) < wordWidth + (x - lineStart))
            {
                x = CalculateXOffset(format, GetLineWidth(text, flags, maxWidth, wrap));
                lineStart = x;
                y = (static_cast<float>(leading) + Height) + y;
                goto next_character;
            }
        }
        if ((flags & 0x20) == 0 && character == '$')
        {
            if (static_cast<unsigned short>(*text) == character)
            {
                ++text;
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
                short previous = *reinterpret_cast<const volatile short*>(text - 2);
                float kern = 0.0f;
                if (previous != 0 && index != 0)
                    kern = static_cast<float>(pFont->GetKern(glyph, static_cast<wchar_t>(previous)));
                PrintCharacter(glyph, kern + x, y, colors, renderObject, packageInfo);
                x = GetCharacterWidth(static_cast<short>(unicode), index != 0 ? previous : 0, flags) + x;
            }
        }
    next_character:
        ++index;
        character = static_cast<unsigned short>(*text++);
    }
    renderObject->Render();
}

// PC 00591EB0; native plain scalar allocation is 48 bytes.
int LoaderFEngFont(bChunk* chunk)
{
    if (chunk->GetID()==0x00030201u) {
        FEngFont* font=new FEngFont(chunk);
        FEngFonts.AddHead(font);
        return 1;
    }
    return 0;
}

// PC 0059AC10. Matching chunks are handled even if no font remains loaded.
#pragma inline_depth(1)
int UnloaderFEngFont(bChunk* chunk)
{
    if (chunk->GetID() == 0x00030201u) {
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

// Original localization declarations; no synthetic Localize.hpp source path.
enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
char* GetLanguageName(eLanguages);
void WideToCharString(char*, unsigned int, const short*);

// PC 005720D0 | PS2 FindExtraFontData__FUi
ExtraFontData* FindExtraFontData(unsigned int hash)
{
    for (int i = 0; i < 4; ++i)
        if (ExtraFontDataTable[i].FontHash == hash) return &ExtraFontDataTable[i];
    return 0;
}

// PC 00585B50 | PS2 FindFont__FUi
FEngFont* FindFont(unsigned int hash)
{
    bNode* head = FEngFonts.HeadNode.Next;
    for (;;)
    {
        for (bNode* node = head; node != &FEngFonts.HeadNode; node = node->Next)
        {
            FEngFont* font = static_cast<FEngFont*>(node);
            if (font->GetHashID() == hash) return font;
        }
        unsigned int i;
        for (i = 0; i < 2; i += 2)
            if (FontReplacementTable[i] == hash)
            {
                hash = FontReplacementTable[i + 1];
                break;
            }
        if (i == 2) return 0;
    }
}

// PC 00585BA0 | PS2 __8FEngFontP6bChunk
FEngFont::FEngFont(bChunk* chunk)
: pTextureInfo(0), pFont(0), mfZValue(0.0f), FontHash(0), TextureHash(0),
    pFontName(chunk->GetData()), pTextureName(chunk->GetData() + 0x100), Height(0.0f)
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
    pFont = RealFontOld::Font::Create(pTextureName + 0x100);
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

// PC 00585D00 | PS2 _$_8FEngFont
FEngFont::~FEngFont()
{ RealFontOld::Font::Destroy(pFont); }

// PC 00572130 | PS2 NotifyTextureLoading__8FEngFontP11TexturePackb
void FEngFont::NotifyTextureLoading(TexturePack* pack, bool loading)
{
    TextureInfo* texture = FixupTextureInfoNull(pTextureInfo, TextureHash, pack, loading);
    if (texture != pTextureInfo) pTextureInfo = texture;
}

// PC 00585D10 | PS2 FEngFontNotifyTextureLoading__FP11TexturePackb
void FEngFontNotifyTextureLoading(TexturePack* pack, bool loading)
{
    for (bNode* node = FEngFonts.HeadNode.Next; node != &FEngFonts.HeadNode; node = node->Next)
        static_cast<FEngFont*>(node)->NotifyTextureLoading(pack, loading);
}

// PC 00572170 | PS2 IsJoyEventTexture__8FEngFontPCsUi
bool FEngFont::IsJoyEventTexture(const short* text, unsigned int flags)
{
    bool found = false;
    if (text && !(flags & 0x820u) && *text == '$')
    {
        int length = 0;
        for (++text; *text && *text != '$'; ++text)
            ++length;
        found = length != 0 ? true : false;
    }
    return found;
}

// PC 005721C0 | PS2 SkipJoyEventTexture__8FEngFontPCsUi
const short* FEngFont::SkipJoyEventTexture(const short* text, unsigned int flags)
{
    if (text && !(flags & 0x820u) && *text == '$')
    {
        ++text;
        if (*text == '$') return text;
        while (*text && *text != '$') ++text;
        ++text;
    }
    return text;
}

// PC 00572210 | PS2 GetJoyEventTextureInfo__8FEngFontPCs
const TextureInfo* FEngFont::GetJoyEventTextureInfo(const short* text)
{
    if (*text == '$')
    {
        short data[64];
        std::memset(data, 0, 0x80);
        const short* input = text + 1;
        unsigned int bytes = 0;
        short* output = data;
        while (*input != '$' && *input && bytes < 0x80)
        {
            *output++ = *input++;
            bytes += 2;
        }
        char buffer[128];
        WideToCharString(buffer, 0x80, data);
        bStrCmp(buffer, "ICON_SPACER");
    }
    return ::GetTextureInfo(0, 1, 0);
}

// PC 00585F20 | PS2 GetJoyEventTextureWidth__8FEngFontPCs
float FEngFont::GetJoyEventTextureWidth(const short* pInputString)
{
    float Width = 0.0f;
    const TextureInfo* pTextureInfo = GetJoyEventTextureInfo(pInputString);
    if (pTextureInfo) Width = static_cast<float>(pTextureInfo->Width);
    return Width;
}

// PC 005722B0 | PS2 GetHeight__8FEngFont
float FEngFont::GetHeight()
{ return Height; }

// PC 005722C0 | PS2 ConvertCharacter__8FEngFontUs
unsigned short FEngFont::ConvertCharacter(unsigned short c)
{
    if (c >= 0xFF80) c &= 0xFF;
    if (c == 0x99) c = 0x2122;
    else if (c == 0x9C) c = 0x0153;
    else if (c == 0xA0) c = 0x20;
    return c;
}

// PC 00572300 | PS2 CalculateXOffset__8FEngFontUif
float FEngFont::CalculateXOffset(unsigned int format, float size)
{
    if (format & 1) return size * -0.5f;
    if (format & 2) return -size;
    return 0.0f;
}

// PC 00572330 | PS2 CalculateYOffset__8FEngFontUif
float FEngFont::CalculateYOffset(unsigned int format, float size)
{
    if (format & 4) return size * -0.5f;
    if (format & 8) return -size;
    return 0.0f;
}

// PC 00586050 | PS2 GetCharacterWidth__8FEngFontssUi
float FEngFont::GetCharacterWidth(short character, short previous, unsigned int flags)
{
    if (!(flags & 0x20u) && (character == '\n' || character == '^')) return 0.0f;
    if (character == '\r') return 0.0f;
    unsigned short unicode = ConvertCharacter(static_cast<unsigned short>(character));
    if ((flags & 0x80u) && unicode == 0xA0)
    {
        previous = 0;
        unicode = 0x20;
    }
    const RealFontOld::Glyph* glyph = pFont->GetGlyph(static_cast<wchar_t>(unicode));
    if (!glyph) return 0.0f;
    float width = 0.0f;
    if (previous != 0) width = static_cast<float>(pFont->GetKern(glyph, static_cast<wchar_t>(previous)));
    return width + static_cast<float>(glyph->mAdvanceX);
}

// PC 00591F60 | PS2 GetNextWordWidth__8FEngFontPCsUi
float FEngFont::GetNextWordWidth(const short* text, unsigned int flags)
{
    float width = 0.0f;
    const short* previous = text - 1;
    if (!(flags & 0x200u))
    {
        do
        {
            width = GetCharacterWidth(*text, *previous, flags) + width;
            previous = text++;
        }
        while (*text != ' ' && *text != 0 && *text != '\n' && *text != '^');
    }
    return width;
}

// PC 00586130 | PS2 GetLineWidth__8FEngFontPCsUiUib
#pragma optimize("y", off)
float FEngFont::GetLineWidth(const short* text, unsigned int flags, unsigned int maxWidth, bool wrap)
{
    if (!text) return 0.0f;
    float width = 0.0f;
    float lastSpaceWidth = 0.0f;
    unsigned int index = 0;
    short character = *text++;
    while (character)
    {
        if (character == '\n' || character == '^') break;
        if (character == ' ') lastSpaceWidth = width;
        short previous = index ? static_cast<short>(reinterpret_cast<std::uintptr_t>(text - 1)) : 0;
        width = GetCharacterWidth(character, previous, flags) + width;
        if (maxWidth && width > static_cast<float>(maxWidth) && wrap)
        {
            if (lastSpaceWidth > 0.0f) width = lastSpaceWidth;
            break;
        }
        character = *text++;
        ++index;
    }
    return width;
}
#pragma optimize("", on)

// PC 00586210 | PS2 GetTextWidth__8FEngFontPCsUi
float FEngFont::GetTextWidth(const short* text, unsigned int flags)
{
    float width = GetLineWidth(text, 0, 0, false);
    short character = *text++;
    while (character)
    {
        if ((flags & 0x20u) || (character != '\n' && character != '^'))
        {
            float nextWidth = GetLineWidth(text, 0, 0, false);
            if (nextWidth > width) width = nextWidth;
        }
        character = *text++;
    }
    return width;
}

// PC 00591FD0 | PS2 GetTextHeight__8FEngFontPCsiUiUib
float FEngFont::GetTextHeight(const short* text, int leading, unsigned int flags, unsigned int maxWidth, bool wrap)
{
    if (!text) return 0.0f;
    float height = 0.0f;
    float lineWidth = 0.0f;
    bool lastCharNotReturn = true;
    bool newLine = false;
    short previous = 0;
    short character = *text++;
    while (character)
    {
        if (character == '\n' || character == '^')
            newLine = true;
        else if (character != '\r')
        {
            unsigned short unicode = static_cast<unsigned short>(character) & 0xFFu;
            if (pFont->GetGlyph(static_cast<wchar_t>(unicode))) lastCharNotReturn = true;
            if (wrap && maxWidth)
            {
                if (character == ' ' && static_cast<float>(maxWidth) < GetNextWordWidth(text - 1, flags) + lineWidth)
                    newLine = true;
                lineWidth = GetCharacterWidth(character, previous, flags) + lineWidth;
            }
        }
        if (newLine)
        {
            newLine = false;
            lastCharNotReturn = false;
            lineWidth = 0.0f;
            height = (static_cast<float>(leading) + height) + Height;
        }
        previous = character;
        character = *text++;
    }
    if (lastCharNotReturn) height += Height;
    return height;
}
