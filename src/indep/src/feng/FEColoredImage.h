#pragma once
#include "FEImage.h"

class FEColoredImageData : public FEImageData
{
public:
    FEColor VertexColors[4];
};
class FEColoredImage : public FEImage
{
public:
    FEColoredImage() : FEImage() { Type = FE_ColoredImage; }
    FEColoredImage(const FEColoredImage& object, bool reference) : FEImage(object, reference) { }
    ~FEColoredImage()  {}
    FEObject* Clone(bool bReference)  { return new FEColoredImage(*this, bReference); }
};
