#pragma once
#include "../Identifiers/FrontEndFlags.hpp"
#include "FEObject.h"
class FEImageData : public FEObjData
{
public:
    FEVector2 UpperLeft;
    FEVector2 LowerRight;
};
class FEImage : public FEObject
{
public:
    unsigned int ImageFlags;
    FEImageData* GetImageData() { return static_cast<FEImageData*>(GetObjData()); }
    void SetTopLeft(const FEVector2& value, bool relative) { SetTrackValue(FETrack_UpperLeft, value, relative); Flags |= FF_DIRTY_CODE_INT; }
    void SetBottomRight(const FEVector2& value, bool relative) { SetTrackValue(FETrack_LowerRight, value, relative); Flags |= FF_DIRTY_CODE_INT; }
    FEImage() : FEObject() { Type = FE_Image; ImageFlags = 0; }
    FEImage(const FEImage& object, bool reference) : FEObject(object, reference), ImageFlags(object.ImageFlags) { }
    ~FEImage()  {}
    FEObject* Clone(bool bReference)  { return new FEImage(*this, bReference); }
};
