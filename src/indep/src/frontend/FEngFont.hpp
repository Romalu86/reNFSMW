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
    FEngFont(bChunk*);
    ~FEngFont();
    void RenderString(const FEColor&, const short*, FEString*, bMatrix4*, FERenderObject*, FEPackageRenderInfo*);
    TextureInfo* GetTextureInfo();
    void NotifyTextureLoading(TexturePack*, bool);
    unsigned int GetHashID();
    float CalculateXOffset(unsigned int, float);
    float CalculateYOffset(unsigned int, float);
    unsigned short ConvertCharacter(unsigned short);
    float GetNextWordWidth(const short*, unsigned int);
    float GetCharacterWidth(short, short, unsigned int);
    float GetLineWidth(const short*, unsigned int, unsigned int, bool);
    float GetTextHeight(const short*, int, unsigned int, unsigned int, bool);
    float GetTextWidth(const short*, unsigned int);
    float GetHeight();
    static bool IsJoyEventTexture(const short*, unsigned int);
    static const short* SkipJoyEventTexture(const short*, unsigned int);
    float GetJoyEventTextureWidth(const short*);
private:
    const TextureInfo* GetJoyEventTextureInfo(const short*);
    float RenderJoyEventTexture(const short*, float, float, unsigned int*, FERenderObject*, FEPackageRenderInfo*);
    void PrintCharacter(const RealFontOld::Glyph*, float, float, unsigned int*, FERenderObject*, FEPackageRenderInfo*);
    float PrintSpecialCharacter(TextureInfo*, float, float, unsigned int*, FERenderObject*, FEPackageRenderInfo*);
    const short* HandleJoyEventTexture(const short*, float, float, unsigned int*, FERenderObject*, float&, FEPackageRenderInfo*);
    TextureInfo* pTextureInfo;
    RealFontOld::Font* pFont;
    float mfZValue;
    unsigned int FontHash, TextureHash;
    char* pFontName;
    char* pTextureName;
    float Height, fBaselineOffset, fLeadingScale;
};
extern bTList<FEngFont> FEngFonts;
FEngFont* FindFont(unsigned int);
void FEngFontNotifyTextureLoading(TexturePack*, bool);

inline unsigned int FEngFont::GetHashID() { return FontHash; }
inline TextureInfo* FEngFont::GetTextureInfo() { return pTextureInfo; }
