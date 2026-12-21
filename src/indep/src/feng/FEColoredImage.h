#pragma once
#include "FEImage.h"
// Original FDR13 type28871; native vertexcolors at54,64,74,84.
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
    FEObject* Clone(bool reference)  { return new FEColoredImage(*this, reference); }
};
