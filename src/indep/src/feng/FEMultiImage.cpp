#include "FEMultiImage.h"

// PC 005B35A0 | PS2 GetTexture__12FEMultiImageUi
unsigned int FEMultiImage::GetTexture(unsigned int index)
{ return index < 3 ? hTexture[index] : 0xFFFFFFFF; }

// PC 005B35C0 | PS2 SetTexture__12FEMultiImageUiUi
void FEMultiImage::SetTexture(unsigned int index, unsigned int handle)
{ if (index < 3) hTexture[index] = handle; }

// PC 005B35E0 | PS2 GetTextureFlags__12FEMultiImageUi
unsigned int FEMultiImage::GetTextureFlags(unsigned int index)
{ return index < 3 ? TextureFlags[index] : 0xFFFFFFFF; }

// PC 005B3600 | PS2 SetTextureFlag__12FEMultiImageUiUib
void FEMultiImage::SetTextureFlag(unsigned int index, unsigned int flag, bool on)
{ if (index < 3) { if (on) TextureFlags[index] |= flag; else TextureFlags[index] &= ~flag; } }

// PC 005B3630 | PS2 SetUVs__12FEMultiImageUiG9FEVector2T2
void FEMultiImage::SetUVs(unsigned int index, FEVector2 topLeft, FEVector2 bottomRight)
{
    if (index < 3)
    {
        GetMultiImageData()->TopLeftUV[index].x = topLeft.x;
        GetMultiImageData()->TopLeftUV[index].y = topLeft.y;
        GetMultiImageData()->BottomRightUV[index].x = bottomRight.x;
        GetMultiImageData()->BottomRightUV[index].y = bottomRight.y;
    }
}

// PC 005B3670 | PS2 GetUVs__12FEMultiImageUiR9FEVector2T2
void FEMultiImage::GetUVs(unsigned int index, FEVector2& topLeft, FEVector2& bottomRight)
{
    if (index < 3)
    {
        topLeft.x = GetMultiImageData()->TopLeftUV[index].x;
        topLeft.y = GetMultiImageData()->TopLeftUV[index].y;
        bottomRight.x = GetMultiImageData()->BottomRightUV[index].x;
        bottomRight.y = GetMultiImageData()->BottomRightUV[index].y;
    }
}
