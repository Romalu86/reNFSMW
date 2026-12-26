#pragma once
#include "FEObject.h"
class FEMovie : public FEObject
{
public:
    unsigned int CurTime;
    void Update(unsigned int delta) { CurTime += delta; }
    FEMovie() : FEObject() { CurTime = 0; Type = FE_Movie; }
    FEMovie(const FEMovie& object, bool reference) : FEObject(object, reference) { CurTime = object.CurTime; }
    ~FEMovie()  {}
    FEObject* Clone(bool bReference)  { return new FEMovie(*this, bReference); }
};
