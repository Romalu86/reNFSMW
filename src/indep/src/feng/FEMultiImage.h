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
    unsigned int GetTexture(unsigned int);
    unsigned int GetTextureFlags(unsigned int);
    void SetTexture(unsigned int, unsigned int);
    void SetTextureFlag(unsigned int, unsigned int, bool);
    void SetUVs(unsigned int, FEVector2, FEVector2);
    void GetUVs(unsigned int, FEVector2&, FEVector2&);
    unsigned int hTexture[3];
    unsigned int TextureFlags[3];
    FEMultiImage() : FEImage() { Type = FE_MultiImage; for (int index = 0; index < 3; ++index) { hTexture[index] = 0; TextureFlags[index] = 1; } }
    FEMultiImage(const FEMultiImage& object, bool reference) : FEImage(object, reference) { }
    ~FEMultiImage()  {}
    FEObject* Clone(bool reference)  { return new FEMultiImage(*this, reference); }
};
