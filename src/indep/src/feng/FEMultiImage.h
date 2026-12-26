#pragma once
#include "FEImage.h"
class FEMultiImageData : public FEImageData
{
public:
    FEVector2 TopLeftUV[3];
    FEVector2 BottomRightUV[3];
    FEVector3 PivotRot;
};
class FEMultiImage : public FEImage
{
public:
    FEMultiImageData* GetMultiImageData() { return reinterpret_cast<FEMultiImageData*>(GetObjData()); }
    unsigned int GetTexture(unsigned int tex_num);
    unsigned int GetTextureFlags(unsigned int tex_num);
    void SetTexture(unsigned int tex_num, unsigned int handle);
    void SetTextureFlag(unsigned int tex_num, unsigned int flag, bool on);
    void SetUVs(unsigned int tex_num, FEVector2 topLeft, FEVector2 bottomRight);
    void GetUVs(unsigned int tex_num, FEVector2& top_left, FEVector2& bottom_right);
    unsigned int hTexture[3];
    unsigned int TextureFlags[3];
    FEMultiImage() : FEImage() { Type = FE_MultiImage; for (int index = 0; index < 3; ++index) { hTexture[index] = 0; TextureFlags[index] = 1; } }
    FEMultiImage(const FEMultiImage& object, bool reference) : FEImage(object, reference) { }
    ~FEMultiImage()  {}
    FEObject* Clone(bool bReference)  { return new FEMultiImage(*this, bReference); }
};
