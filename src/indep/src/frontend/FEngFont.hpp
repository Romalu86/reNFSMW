#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../libs/realgraph/6.09.01/include/common/realgraph/fontold.h"
class bChunk;
struct TextureInfo;
class TexturePack;
class FEColor;
class FEString;
struct bMatrix4;
class FERenderObject;
struct FEPackageRenderInfo;
class FEngFont : public bTNode<FEngFont>
{
public:
    FEngFont(bChunk* chunk);
    ~FEngFont();
    void RenderString(const FEColor& Color, const short* pcString, FEString* obj, bMatrix4* matrix, FERenderObject* cached, FEPackageRenderInfo* pkg_render_info);
    TextureInfo* GetTextureInfo();
    void NotifyTextureLoading(TexturePack* texture_pack, bool loading);
    unsigned int GetHashID();
    float CalculateXOffset(unsigned int ulJustification, float fLineWidth);
    float CalculateYOffset(unsigned int ulJustification, float fTextHeight);
    unsigned short ConvertCharacter(unsigned short c);
    float GetNextWordWidth(const short* pcString, unsigned int flags);
    float GetCharacterWidth(short character, short PrevChar, unsigned int flags);
    float GetLineWidth(const short* pcString, unsigned int flags, unsigned int maxWidth, bool word_wrap);
    float GetTextHeight(const short* pcString, int ilLeading, unsigned int flags, unsigned int maxWidth, bool word_wrap);
    float GetTextWidth(const short* pcString, unsigned int flags);
    float GetHeight();
    static bool IsJoyEventTexture(const short* pInputString, unsigned int flags);
    static const short* SkipJoyEventTexture(const short* pInputString, unsigned int flags);
    float GetJoyEventTextureWidth(const short* pInputString);
private:
    const TextureInfo* GetJoyEventTextureInfo(const short* pInputString);
    float RenderJoyEventTexture(const short* input, float x, float y, unsigned int* render_colors, FERenderObject* renderObject, FEPackageRenderInfo* pkg_render_info);
    void PrintCharacter(const RealFontOld::Glyph* glyph, float x, float y, unsigned int* colors, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo);
    float PrintSpecialCharacter(TextureInfo* texture, float x, float y, unsigned int* colors, FERenderObject* renderObject, FEPackageRenderInfo* packageInfo);
    const short* HandleJoyEventTexture(const short* input, float x, float y, unsigned int* render_colors, FERenderObject* renderObject, float& advance, FEPackageRenderInfo* pkg_render_info);
    TextureInfo* pTextureInfo;
    RealFontOld::Font* pFont;
    float mfZValue;
    unsigned int FontHash, TextureHash;
    char* pFontName;
    char* pTextureName;
    float Height, fBaselineOffset, fLeadingScale;
};
extern bTList<FEngFont> FEngFonts;
FEngFont* FindFont(unsigned int font_hash);
void FEngFontNotifyTextureLoading(TexturePack* texture_pack, bool loading);

inline unsigned int FEngFont::GetHashID() { return FontHash; }
inline TextureInfo* FEngFont::GetTextureInfo() { return pTextureInfo; }
