#pragma once
#include "FEObject.h"
class FESimpleImage : public FEObject
{
public:
    FESimpleImage() : FEObject() { Type = FE_SimpleImage; }
    FESimpleImage(const FESimpleImage& object, bool reference) : FEObject(object, reference) { }
    ~FESimpleImage()  {}
    FEObject* Clone(bool bReference)  { return new FESimpleImage(*this, bReference); }
};
