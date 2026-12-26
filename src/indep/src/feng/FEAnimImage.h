#pragma once
#include "FEImage.h"
class FEAnimImage : public FEImage
{
public:
    FEAnimImage() : FEImage() { Type = FE_AnimImage; }
    FEAnimImage(const FEAnimImage& object, bool reference) : FEImage(object, reference) { }
    ~FEAnimImage()  {}
    FEObject* Clone(bool bReference)  { return new FEAnimImage(*this, bReference); }
};
