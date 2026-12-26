#include "FEngInterface.hpp"
#pragma once
#include "../../feng/FEObject.h"
#include "../../feng/FEGroup.h"
#include "../../feng/FEImage.h"
#include "../../feng/FEMultiImage.h"
#include "../../feng/FETypes.h"
struct bVector2;
struct bVector4;
FEObject* FEngFindObject(const char* pkg_name, unsigned int obj_hash);
FEGroup* FEngFindGroup(const char* pkg_name, unsigned int grp_hash);
void FEngSetInvisible(FEObject* object);
void FEngSetVisible(FEObject* object);
void FEngSetAllObjectsInPackageVisibility(const char* pkg_name, bool visible);
void FEngSetScript(FEObject* object, unsigned int script_hash, bool start_at_beginning);
void FEngSetScript(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash, bool start_at_beginning);
FEScript* FEngGetScript(FEObject* object, unsigned int hash);
FEScript* FEngGetScript(FEObject* object, const char* name);
FEScript* FEngGetScript(const char* name, unsigned int objectHash, const char* scriptName);
FEScript* FEngGetScript(const char* name, unsigned int objectHash, unsigned int scriptHash);
bool FEngIsScriptSet(FEObject* object, unsigned int script_hash);
bool FEngIsScriptSet(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash);
bool FEngIsScriptRunning(FEObject* object, unsigned int script_hash);
bool FEngIsScriptRunning(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash);
bool FEngIsScriptFinished(FEObject* object, unsigned int script_hash);
bool FEngIsScriptFinished(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash);
void FEngSynchronizeScripts(const char* pkg_name, unsigned int obj1_hash, unsigned int obj2_hash);
void FEngSetRotationZ(FEObject* obj, float angle_degrees);
void FEngSetMultiImageRot(FEMultiImage* image, float angle_degrees);
void FEngSetMultiImageTopLeftUVs(FEMultiImage* image, FEVector2& topLeftUVs, int textureNumber);
void FEngSetMultiImageBottomRightUVs(FEMultiImage* image, FEVector2& bottomRightUVs, int textureNumber);
void FEngSetPosition(const char* pkg_name, unsigned int obj_hash, FEVector3& position);
void FEngGetTopLeft(FEObject* object, float& x, float& y);
void FEngSetTopLeft(FEObject* object, float x, float y);
void FEngGetBottomRight(FEObject* object, float& x, float& y);
void FEngSetBottomRight(FEObject* object, float x, float y);
void FEngGetCenter(FEObject* object, float& x, float& y);
void FEngSetCenter(FEObject* object, float x, float y);
float FEngGetScaleX(FEObject* object);
float FEngGetScaleY(FEObject* object);
void FEngSetScaleX(FEObject* object, float x);
void FEngSetScaleY(FEObject* object, float y);
void FEngGetSize(FEObject* object, float& x, float& y);
void FEngSetSize(FEObject* object, float x, float y);
void FEngGetTopLeftUV(FEImage* image, float& u, float& v);
void FEngGetBottomRightUV(FEImage* image, float& u, float& v);
void FEngSetTopLeftUV(FEImage* image, float u, float v);
void FEngSetBottomRightUV(FEImage* image, float u, float v);
void FEngSetColor(FEObject* object, bVector4* color);
void FEngSetColor(FEObject* object, unsigned int color);
void FEngSetColor(FEObject* object, FEColor& color);
FEColor FEngGetObjectColor(FEObject* object);
void FixInvertedRect(FERect& rect);
bool FEngTestForIntersection(float xPos, float yPos, FEObject* obj);
bool FEngTestForIntersection(float x, float y, const bVector2& top_left, const bVector2& size);
bool FEngGet2DExtentsForMouse(FEObject* object, FERect& rect, FEVector2 offset);

inline void FEngSetInvisible(const char* pkg_name, unsigned int obj_hash)
{ FEngSetInvisible(FEngResolvePackageObject(pkg_name, obj_hash)); }

inline void FEngSetVisible(const char* pkg_name, unsigned int obj_hash)
{ FEngSetVisible(FEngResolvePackageObject(pkg_name, obj_hash)); }

inline void FEngSetVisibility(FEObject* object, bool visible)
{
    if (visible) FEngSetVisible(object);
    else FEngSetInvisible(object);
}

inline void FEngSetColor(const char* pkg_name, unsigned int hash, unsigned int color)
{
    FEngSetColor(FEngFindObject(pkg_name, hash), color);
}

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

void PcFEngSetTopLeftY(FEObject* object,float y);

unsigned int PcGetPackedObjectColor(FEObject* object);

void PcSetFEObjectCenterY(FEObject* object, float y);

float PcGetFEObjectLeft(FEObject* object);
void PcSetFEObjectWidth(FEObject* object, float width);
void PcSetFEObjectLeft(FEObject* object, float x);
