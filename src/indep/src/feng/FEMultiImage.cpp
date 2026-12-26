#include "../Identifiers/MenuFlags.hpp"
#include "FEMultiImage.h"

unsigned int FEMultiImage::GetTexture(unsigned int tex_num)
{ return tex_num < 3 ? hTexture[tex_num] : FE_INVALID_TEXTURE_HASH; }

void FEMultiImage::SetTexture(unsigned int tex_num, unsigned int handle)
{ if (tex_num < 3) hTexture[tex_num] = handle; }

unsigned int FEMultiImage::GetTextureFlags(unsigned int tex_num)
{ return tex_num < 3 ? TextureFlags[tex_num] : FE_INVALID_TEXTURE_FLAGS; }

void FEMultiImage::SetTextureFlag(unsigned int tex_num, unsigned int flag, bool on)
{ if (tex_num < 3) { if (on) TextureFlags[tex_num] |= flag; else TextureFlags[tex_num] &= ~flag; } }

void FEMultiImage::SetUVs(unsigned int tex_num, FEVector2 topLeft, FEVector2 bottomRight)
{
    if (tex_num < 3)
    {
        GetMultiImageData()->TopLeftUV[tex_num].x = topLeft.x;
        GetMultiImageData()->TopLeftUV[tex_num].y = topLeft.y;
        GetMultiImageData()->BottomRightUV[tex_num].x = bottomRight.x;
        GetMultiImageData()->BottomRightUV[tex_num].y = bottomRight.y;
    }
}

void FEMultiImage::GetUVs(unsigned int tex_num, FEVector2& top_left, FEVector2& bottom_right)
{
    if (tex_num < 3)
    {
        top_left.x = GetMultiImageData()->TopLeftUV[tex_num].x;
        top_left.y = GetMultiImageData()->TopLeftUV[tex_num].y;
        bottom_right.x = GetMultiImageData()->BottomRightUV[tex_num].x;
        bottom_right.y = GetMultiImageData()->BottomRightUV[tex_num].y;
    }
}
