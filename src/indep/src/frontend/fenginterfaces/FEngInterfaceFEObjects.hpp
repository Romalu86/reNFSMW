#include "FEngInterface.hpp"
#pragma once
#include "../../feng/FEObject.h"
#include "../../feng/FEGroup.h"
#include "../../feng/FEImage.h"
#include "../../feng/FEMultiImage.h"
#include "../../feng/FETypes.h"
struct bVector2;
struct bVector4;
FEObject* FEngFindObject(const char*, unsigned int);
FEGroup* FEngFindGroup(const char*, unsigned int);
void FEngSetInvisible(FEObject*);
void FEngSetVisible(FEObject*);
void FEngSetAllObjectsInPackageVisibility(const char*, bool);
void FEngSetScript(FEObject*, unsigned int, bool);
void FEngSetScript(const char*, unsigned int, unsigned int, bool);
FEScript* FEngGetScript(FEObject*, unsigned int);
FEScript* FEngGetScript(FEObject*, const char*);
FEScript* FEngGetScript(const char*, unsigned int, const char*);
FEScript* FEngGetScript(const char*, unsigned int, unsigned int);
bool FEngIsScriptSet(FEObject*, unsigned int);
bool FEngIsScriptSet(const char*, unsigned int, unsigned int);
bool FEngIsScriptRunning(FEObject*, unsigned int);
bool FEngIsScriptRunning(const char*, unsigned int, unsigned int);
bool FEngIsScriptFinished(FEObject*, unsigned int);
bool FEngIsScriptFinished(const char*, unsigned int, unsigned int);
void FEngSynchronizeScripts(const char*, unsigned int, unsigned int);
void FEngSetRotationZ(FEObject*, float);
void FEngSetMultiImageRot(FEMultiImage*, float);
void FEngSetMultiImageTopLeftUVs(FEMultiImage*, FEVector2&, int);
void FEngSetMultiImageBottomRightUVs(FEMultiImage*, FEVector2&, int);
void FEngSetPosition(const char*, unsigned int, FEVector3&);
void FEngGetTopLeft(FEObject*, float&, float&);
void FEngSetTopLeft(FEObject*, float, float);
void FEngGetBottomRight(FEObject*, float&, float&);
void FEngSetBottomRight(FEObject*, float, float);
void FEngGetCenter(FEObject*, float&, float&);
void FEngSetCenter(FEObject*, float, float);
float FEngGetScaleX(FEObject*);
float FEngGetScaleY(FEObject*);
void FEngSetScaleX(FEObject*, float);
void FEngSetScaleY(FEObject*, float);
void FEngGetSize(FEObject*, float&, float&);
void FEngSetSize(FEObject*, float, float);
void FEngGetTopLeftUV(FEImage*, float&, float&);
void FEngGetBottomRightUV(FEImage*, float&, float&);
void FEngSetTopLeftUV(FEImage*, float, float);
void FEngSetBottomRightUV(FEImage*, float, float);
void FEngSetColor(FEObject*, bVector4*);
void FEngSetColor(FEObject*, unsigned int);
void FEngSetColor(FEObject*, FEColor&);
FEColor FEngGetObjectColor(FEObject*);
void FixInvertedRect(FERect&);
bool FEngTestForIntersection(float, float, FEObject*);
bool FEngTestForIntersection(float, float, const bVector2&, const bVector2&);
bool FEngGet2DExtentsForMouse(FEObject*, FERect&, FEVector2);

// PC 00527DB0 | PS2 FEngSetInvisible__FPCcUi
inline void FEngSetInvisible(const char* name, unsigned int hash)
{ FEngSetInvisible(FEngResolvePackageObject(name, hash)); }

// PC 00527DF0 | PS2 FEngSetVisible__FPCcUi
inline void FEngSetVisible(const char* name, unsigned int hash)
{ FEngSetVisible(FEngResolvePackageObject(name, hash)); }


// PC 0051A0C0 | PS2 FEngSetVisibility__FP8FEObjectb
inline void FEngSetVisibility(FEObject* object, bool visible)
{
    if (visible) FEngSetVisible(object);
    else FEngSetInvisible(object);
}

// PC 00564C90 | PS2 FEngSetColor__FPCcUiUi
inline void FEngSetColor(const char* package, unsigned int hash, unsigned int color)
{
    FEngSetColor(FEngFindObject(package, hash), color);
}

// R25: complete PC mouse boundaries. Names are provisional, journaled in R25.
#include "../../../../pc/src/Input/PCMouseInput.hpp"
void FEngGetMousePositionPC(float& x,float& y);
void FEngGetMouseWheelPC(float& delta);
bool FEngIsPrimaryHeldOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsPrimaryHeldOverObjectPC(FEObject* object);
bool FEngIsPrimaryPressedOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsPrimaryPressedOverObjectPC(FEObject* object);
bool FEngIsPrimaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsPrimaryReleasedOverObjectPC(FEObject* object);
bool FEngIsSecondaryHeldOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsSecondaryHeldOverObjectPC(FEObject* object);
bool FEngIsSecondaryPressedOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsSecondaryPressedOverObjectPC(FEObject* object);
bool FEngIsSecondaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size);
bool FEngIsSecondaryReleasedOverObjectPC(FEObject* object);

void PcFEngSetTopLeftY(FEObject*,float);

unsigned int PcGetPackedObjectColor(FEObject* object);

void PcSetFEObjectCenterY(FEObject* object, float y);

float PcGetFEObjectLeft(FEObject*);
void PcSetFEObjectWidth(FEObject*, float);
void PcSetFEObjectLeft(FEObject*, float);
