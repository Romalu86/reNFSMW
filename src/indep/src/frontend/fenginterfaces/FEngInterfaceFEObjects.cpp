#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/MenuFlags.hpp"
#include "../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../../feng/FEString.h"
#include "../FEngFont.hpp"
#include "../FEObjectCallbacks.hpp"
#include "FEngInterface.hpp"
#include "FEngInterfaceFEObjects.hpp"

FEObject* FEngFindObject(const char* pkg_name, unsigned int obj_hash)
{
    if (pkg_name)
    {
        FEPackage* package = cFEng::Get()->FindPackage(pkg_name);
        if (package)
        {
            FEObject* feObject = package->FindObjectByHash(obj_hash);
            if (feObject) return feObject;
        }
    }
    return 0;
}

FEGroup* FEngFindGroup(const char* pkg_name, unsigned int grp_hash)
{
    FEObject* feObject = FEngFindObject(pkg_name, grp_hash);
    if (!feObject || feObject->Type != FE_Group) return 0;
    return static_cast<FEGroup*>(feObject);
}

void FEngSetInvisible(FEObject* object)
{
    if (object)
    {
        object->Flags |= FE_DIRTY_CODE_AND_HIDDEN;
        if (object->Type == FE_Group)
        {
            FEGroup* feGroup = static_cast<FEGroup*>(object);
            FEObject* child = feGroup->GetFirstChild();
            int count = static_cast<int>(feGroup->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetInvisible(child);
                child = child->GetNext();
            }
        }
    }
}

void FEngSetVisible(FEObject* object)
{
    if (object && !(object->Flags & FE_EXCLUDE_ON_PC))
    {
        object->Flags = (object->Flags & ~1u) | FE_DIRTY_AND_CODE;
        if (object->Type == FE_Group)
        {
            FEGroup* feGroup = static_cast<FEGroup*>(object);
            FEObject* child = feGroup->GetFirstChild();
            int count = static_cast<int>(feGroup->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetVisible(child);
                child = child->GetNext();
            }
        }
    }
}

void FEngSetAllObjectsInPackageVisibility(const char* pkg_name, bool visible)
{
    FEPackage* package = cFEng::Get()->FindPackage(pkg_name);
    if (package)
    {
        ObjectVisibilitySetter setter(visible);
        package->ForAllObjects(setter);
    }
}

void FEngSetScript(FEObject* object, unsigned int script_hash, bool start_at_beginning)
{
    if (object)
    {
        FEScript* script = object->FindScript(script_hash);
        if (script)
        {
            object->SetScript(script, false);
            if (start_at_beginning) script->CurTime = 0;
        }
    }
}

void FEngSetScript(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash, bool start_at_beginning)
{
    FEngSetScript(FEngFindObject(pkg_name, obj_hash), script_hash, start_at_beginning);
}

FEScript* FEngGetScript(FEObject* object, const char* name)
{
    return object ? object->FindScript(FEHashUpper(name)) : 0;
}

FEScript* FEngGetScript(FEObject* object, unsigned int hash)
{
    return object ? object->FindScript(hash) : 0;
}

FEScript* FEngGetScript(const char* name, unsigned int objectHash, const char* scriptName)
{
    FEObject* feObject = FEngFindObject(name, objectHash);
    unsigned int hash = FEHashUpper(scriptName);
    return FEngGetScript(feObject, hash);
}

FEScript* FEngGetScript(const char* name, unsigned int objectHash, unsigned int scriptHash)
{
    return FEngGetScript(FEngFindObject(name, objectHash), scriptHash);
}

bool FEngIsScriptSet(FEObject* object, unsigned int script_hash)
{
    if (object && object->pCurrentScript && object->pCurrentScript->ID == script_hash) return true;
    return false;
}

bool FEngIsScriptRunning(FEObject* object, unsigned int script_hash)
{
    if (object) {
        FEScript* script = object->pCurrentScript;
        if (script && script->ID == script_hash && script->CurTime <= script->Length) return true;
    }
    return false;
}

bool FEngIsScriptFinished(FEObject* object, unsigned int script_hash)
{
    if (object)
    {
        FEScript* script = object->FindScript(script_hash);
        if (script && script->CurTime >= script->Length) return true;
    }
    return false;
}

bool FEngIsScriptSet(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash)
{ return FEngIsScriptSet(FEngFindObject(pkg_name, obj_hash), script_hash); }

bool FEngIsScriptRunning(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash)
{ return FEngIsScriptRunning(FEngFindObject(pkg_name, obj_hash), script_hash); }

bool FEngIsScriptFinished(const char* pkg_name, unsigned int obj_hash, unsigned int script_hash)
{ return FEngIsScriptFinished(FEngFindObject(pkg_name, obj_hash), script_hash); }

void FEngSynchronizeScripts(const char* pkg_name, unsigned int obj1_hash, unsigned int obj2_hash)
{
    FEObject* feObject = FEngFindObject(pkg_name, obj1_hash);
    FEObject* second = FEngFindObject(pkg_name, obj2_hash);
    if (feObject && second && feObject->pCurrentScript && second->pCurrentScript
        && feObject->pCurrentScript->ID == second->pCurrentScript->ID)
    {
        if (feObject->pCurrentScript->CurTime > second->pCurrentScript->CurTime)
            second->pCurrentScript->CurTime = feObject->pCurrentScript->CurTime;
        else
            feObject->pCurrentScript->CurTime = second->pCurrentScript->CurTime;
    }
}

void FEngSetMultiImageRot(FEMultiImage* image, float angle_degrees)
{
    if (image)
    {
        reinterpret_cast<FEMultiImageData*>(image->pData)->PivotRot.z = angle_degrees;
        image->Flags |= FF_DIRTY_CODE;
    }
}

inline FEVector2::FEVector2(float value) { y=value; x=value; }

void FEngSetMultiImageTopLeftUVs(FEMultiImage* image, FEVector2& topLeftUVs, int textureNumber)
{
    if (image)
    {
        FEVector2 topLeft(0.0f);
        FEVector2 bottomRight(0.0f);
        image->GetUVs(static_cast<unsigned int>(textureNumber), topLeft, bottomRight);
        image->SetUVs(static_cast<unsigned int>(textureNumber), topLeftUVs, bottomRight);
        image->Flags |= FF_DIRTY_CODE;
    }
}

void FEngSetMultiImageBottomRightUVs(FEMultiImage* image, FEVector2& bottomRightUVs, int textureNumber)
{
    if (image)
    {
        FEVector2 topLeft(0.0f);
        FEVector2 bottomRight(0.0f);
        image->GetUVs(static_cast<unsigned int>(textureNumber), topLeft, bottomRight);
        image->SetUVs(static_cast<unsigned int>(textureNumber), topLeft, bottomRightUVs);
        image->Flags |= FF_DIRTY_CODE;
    }
}

void FEngSetPosition(const char* pkg_name, unsigned int obj_hash, FEVector3& position)
{
    FEObject* object = FEngFindObject(pkg_name, obj_hash);
    if (object) object->SetPosition(position, false);
}

bool GetLocalizedWideString(short* buffer, int bytes, unsigned int hash);

void FEngGetTopLeft(FEObject *object, float &x, float &y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 &pos = data->Pos;
    FEVector3 &size = data->Size;

    switch (object->Type) {
        case FE_Group:
            break;
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            x = pos.x - size.x * 0.5f;
            y = pos.y - size.y * 0.5f;
            break;
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEString *pStr = static_cast<FEString *>(object);
                int label_hash = pStr->GetLabelHash();
                const short *characters = 0;
                short localized_string_buffer[1024];
                if (!(object->Flags & 2)) {
                    if (GetLocalizedWideString(localized_string_buffer, sizeof(localized_string_buffer), label_hash)) {
                        characters = localized_string_buffer;
                    }
                }
                if (characters == 0) {
                    characters = pStr->GetString();
                }
                float width = size.x * pFont->GetTextWidth(characters, object->Flags);
                float height = size.y * pFont->GetTextHeight(characters, pStr->Leading, object->Flags, pStr->MaxWidth, (pStr->Format >> 4) & 1);
                x = pos.x + pFont->CalculateXOffset(pStr->Format, width);
                y = pos.y + pFont->CalculateYOffset(pStr->Format, height);
            }
            break;
        }
        case FE_Model:
        case FE_List:
        case FE_CodeList:
        default:
            x = pos.x;
            y = pos.y;
            break;
    }
}

void FEngSetTopLeft(FEObject *object, float x, float y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 pos(data->Pos);
    FEVector3 size(data->Size);

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            pos.x = x + size.x * 0.5f;
            pos.y = y + size.y * 0.5f;
            break;
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEString *pStr = static_cast<FEString *>(object);
                float width = size.x * pFont->GetTextWidth(pStr->GetString(), 0);
                float height = size.y * pFont->GetTextHeight(pStr->GetString(), pStr->Leading, 0, 0, false);
                pos.x = x - pFont->CalculateXOffset(pStr->Format, width);
                pos.y = y - pFont->CalculateYOffset(pStr->Format, height);
            }
            break;
        }
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            pos.x = x;
            pos.y = y;
            break;
    }

    object->SetPosition(pos, false);
}

void FEngGetBottomRight(FEObject *object, float &x, float &y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 &pos = data->Pos;
    FEVector3 &size = data->Size;

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            x = size.x * 0.5f + pos.x;
            y = size.y * 0.5f + pos.y;
            break;
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEString *pStr = static_cast<FEString *>(object);
                int label_hash = pStr->GetLabelHash();
                const short *characters = 0;
                short localized_string_buffer[1024];
                if (!(object->Flags & 2)) {
                    if (GetLocalizedWideString(localized_string_buffer, sizeof(localized_string_buffer), label_hash)) {
                        characters = localized_string_buffer;
                    }
                }
                if (characters == 0) {
                    characters = pStr->GetString();
                }
                float width = size.x * pFont->GetTextWidth(characters, 0);
                float height = size.y * pFont->GetTextHeight(characters, pStr->Leading, 0, 0, false);
                x = pos.x + pFont->CalculateXOffset(pStr->Format, width) + width;
                y = pos.y + pFont->CalculateYOffset(pStr->Format, height) + height;
            }
            break;
        }
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            x = pos.x;
            y = pos.y;
            break;
    }
}

void FEngSetBottomRight(FEObject *object, float x, float y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 pos(data->Pos);
    FEVector3 size(data->Size);

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            pos.x = x - size.x * 0.5f;
            pos.y = y - size.y * 0.5f;
            break;
        case FE_String:
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            pos.x = x;
            pos.y = y;
            break;
    }

    object->SetPosition(pos, false);
}

void FEngGetCenter(FEObject *object, float &x, float &y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 &pos = data->Pos;
    FEVector3 size(data->Size);

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            x = pos.x;
            y = pos.y;
            break;
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEString *pStr = static_cast<FEString *>(object);
                int label_hash = pStr->GetLabelHash();
                const short *characters = 0;
                short localized_string_buffer[1024];
                if (!(object->Flags & 2)) {
                    if (GetLocalizedWideString(localized_string_buffer, sizeof(localized_string_buffer), label_hash)) {
                        characters = localized_string_buffer;
                    }
                }
                if (characters == 0) {
                    characters = pStr->GetString();
                }
                float width = size.x * pFont->GetTextWidth(characters, 0);
                float height = size.y * pFont->GetTextHeight(characters, pStr->Leading, 0, 0, false);
                x = (pFont->CalculateXOffset(pStr->Format, width) + width * 0.5f) + pos.x;
                y = (pFont->CalculateYOffset(pStr->Format, height) + height * 0.5f) + pos.y;
            }
            break;
        }
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            x = pos.x;
            y = pos.y;
            break;
    }
}

void FEngSetCenter(FEObject *object, float x, float y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 pos(data->Pos);

    switch (object->Type) {
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEVector3 &size = data->Size;
                FEString *pStr = static_cast<FEString *>(object);
                float width = size.x * pFont->GetTextWidth(pStr->GetString(), 0);
                float height = size.y * pFont->GetTextHeight(pStr->GetString(), pStr->Leading, 0, 0, false);
                pos.x = x - (pFont->CalculateXOffset(pStr->Format, width) + width * 0.5f);
                pos.y = y - (pFont->CalculateYOffset(pStr->Format, height) + height * 0.5f);
            }
            break;
        }
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            pos.x = x;
            pos.y = y;
            break;
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            pos.x = x;
            pos.y = y;
            break;
    }

    object->SetPosition(pos, false);
}

void FEngGetSize(FEObject *object, float &x, float &y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            x = data->Size.x;
            y = data->Size.y;
            return;
        case FE_String: {
            FEngFont *pFont = FindFont(object->Handle);
            if (pFont != 0) {
                FEVector3 &size = data->Size;
                FEString *pStr = static_cast<FEString *>(object);
                x = size.x * pFont->GetTextWidth(pStr->GetString(), 0);
                y = size.y * pFont->GetTextHeight(pStr->GetString(), pStr->Leading, 0, 0, false);
            }
            break;
        }
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            x = 0.0f;
            y = 0.0f;
            break;
    }
}

void FEngSetSize(FEObject *object, float x, float y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            data->Size.x = x;
            data->Size.y = y;
            break;
        case FE_String:
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            break;
    }

    data->Size.x = x;
    data->Size.y = y;
    object->Flags |= FF_DIRTY_CODE;
}

float FEngGetScaleX(FEObject *object)
{
    FEObjData *data = object->GetObjData();

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage: {
            TextureInfo *pTex = GetTextureInfo(object->Handle, 1, 0);
            return data->Size.x / pTex->Width;
        }
        case FE_String:
            return data->Size.x;
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            return 1.0f;
    }
}

float FEngGetScaleY(FEObject *object)
{
    FEObjData *data = object->GetObjData();

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage: {
            TextureInfo *pTex = GetTextureInfo(object->Handle, 1, 0);
            return data->Size.y / pTex->Height;
        }
        case FE_String:
            return data->Size.y;
        case FE_Model:
        case FE_List:
        case FE_Group:
        case FE_CodeList:
        default:
            return 1.0f;
    }
}

void FEngSetScaleX(FEObject *object, float x)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    float scale = x;
    float size = data->Size.x;

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage: {
            TextureInfo *pTex = GetTextureInfo(object->Handle, 1, 0);
            scale *= pTex->Width;
        }

        case FE_String:
        case FE_Group:
            data->Size.x = scale;
            break;
        case FE_Model:
        case FE_List:
        case FE_CodeList:
        default:
            break;
    }

    const float SizeEpsilon = 0.000001f;
    if (scale + SizeEpsilon < size || scale - SizeEpsilon > size) {
        object->Flags |= FF_DIRTY_CODE;
    }
}

void FEngSetScaleY(FEObject *object, float y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    float scale = y;
    float size = data->Size.y;

    switch (object->Type) {
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage: {
            TextureInfo *pTex = GetTextureInfo(object->Handle, 1, 0);
            scale *= pTex->Height;
        }

        case FE_String:
        case FE_Group:
            data->Size.y = scale;
            break;
        case FE_Model:
        case FE_List:
        case FE_CodeList:
        default:
            break;
    }

    const float SizeEpsilon = 0.000001f;
    if (scale + SizeEpsilon < size || scale - SizeEpsilon > size) {
        object->Flags |= FF_DIRTY_CODE;
    }
}

void FEngGetTopLeftUV(FEImage* image, float& u, float& v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        u = static_cast<float>(texture->Width) * image->GetImageData()->UpperLeft.x;
        v = static_cast<float>(texture->Height) * image->GetImageData()->UpperLeft.y;
    }
}

void FEngSetTopLeftUV(FEImage* image, float u, float v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        image->GetImageData()->UpperLeft.x = u / static_cast<float>(texture->Width);
        image->GetImageData()->UpperLeft.y = v / static_cast<float>(texture->Height);
        image->Flags |= FF_DIRTY_CODE;
    }
}

void FEngGetBottomRightUV(FEImage* image, float& u, float& v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        u = static_cast<float>(texture->Width) * image->GetImageData()->LowerRight.x;
        v = static_cast<float>(texture->Height) * image->GetImageData()->LowerRight.y;
    }
}

void FEngSetBottomRightUV(FEImage* image, float u, float v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        image->GetImageData()->LowerRight.x = u / static_cast<float>(texture->Width);
        image->GetImageData()->LowerRight.y = v / static_cast<float>(texture->Height);
        image->Flags |= FF_DIRTY_CODE;
    }
}

void FEngSetColor(FEObject* object, bVector4* color)
{
    if (object)
    {
        FEColor value;
        value.r = static_cast<int>(color->x);
        value.g = static_cast<int>(color->y);
        value.b = static_cast<int>(color->z);
        value.a = static_cast<int>(color->w);
        object->SetColor(value, false);
    }
}

void FEngSetColor(FEObject* object, unsigned int color)
{
    if (object) object->SetColor(FEColor(color), false);
}

void FEngSetColor(FEObject* object, FEColor& color)
{
    if (object) object->SetColor(color, false);
}

FEColor FEngGetObjectColor(FEObject* object)
{
    if (object) return object->GetObjData()->Col;
    return FEColor(0u);
}

void FixInvertedRect(FERect &rect)
{
    if (rect.left > rect.right) {
        float originalLeft = rect.left;
        rect.left = rect.right;
        rect.right = originalLeft;
    }
    if (rect.top > rect.bottom) {
        float originalTop = rect.top;
        rect.top = rect.bottom;
        rect.bottom = originalTop;
    }
}

bool FEngTestForIntersection(float x, float y, const bVector2& top_left, const bVector2& size)
{
    FERect rect(top_left.x, top_left.y, top_left.x + size.x, size.y + top_left.y);
    FixInvertedRect(rect);
    if (x >= rect.left && x <= rect.right && y >= rect.top && y <= rect.bottom) return true;
    return false;
}

bool FEngTestForIntersection(float xPos, float yPos, FEObject* obj)
{
    if (!obj) return false;
    FERect Rect(40000.0f, 40000.0f, -40000.0f, -40000.0f);
    FEngGet2DExtentsForMouse(obj, Rect, FEVector2(0.0f));
    FixInvertedRect(Rect);
    if (xPos >= Rect.left && xPos <= Rect.right && yPos >= Rect.top && yPos <= Rect.bottom) return true;
    return false;
}

bool FEngGet2DExtentsForMouse(FEObject* object, FERect& rect, FEVector2 offset)
{
    if (!object) return false;
    switch (object->Type)
    {
    case FE_Group:
        for (FEObject* child = static_cast<FEGroup*>(object)->GetFirstChild(); child; child = child->GetNext())
        {
            FERect childRect(40000.0f, 40000.0f, -40000.0f, -40000.0f);
            float cy, unusedX;
            FEngGetCenter(object, unusedX, cy);
            float cx, unusedY;
            FEngGetCenter(object, cx, unusedY);
            FEVector2 childOffset(cx + offset.x, cy + offset.y);
            if (FEngGet2DExtentsForMouse(child, childRect, childOffset))
            {
                if (childRect.left < rect.left) rect.left = childRect.left;
                if (childRect.right > rect.right) rect.right = childRect.right;
                if (childRect.top < rect.top) rect.top = childRect.top;
                if (childRect.bottom > rect.bottom) rect.bottom = childRect.bottom;
            }
        }
        break;
    case FE_Image: case FE_String: case FE_Movie: case FE_ColoredImage:
    case FE_AnimImage: case FE_SimpleImage: case FE_MultiImage:
    case FE_Model: case FE_List: case FE_CodeList:
        FEngGetTopLeft(object, rect.left, rect.top);
        FEngGetBottomRight(object, rect.right, rect.bottom);
        rect.left = offset.x + rect.left;
        rect.right = offset.x + rect.right;
        rect.top = offset.y + rect.top;
        rect.bottom = offset.y + rect.bottom;
        break;
    default:
        return false;
    }
    return true;
}

void FEngSetRotationZ(FEObject *obj, float angle_degrees)
{
    if (obj != 0) {
        float rad_angle = angle_degrees * 0.01745329238474369f;
        __declspec(align(16)) bMatrix4 b;
        b.v0.x = 1.0f; b.v0.y = 0.0f; b.v0.z = 0.0f; b.v0.w = 0.0f;
        b.v1.x = 0.0f; b.v1.y = 1.0f; b.v1.z = 0.0f; b.v1.w = 0.0f;
        b.v2.x = 0.0f; b.v2.y = 0.0f; b.v2.z = 1.0f; b.v2.w = 0.0f;
        b.v3.x = 0.0f; b.v3.y = 0.0f; b.v3.z = 0.0f; b.v3.w = 1.0f;
        b.v0.x = b.v1.y = bSin(rad_angle + 1.5707963705062866f);
        b.v0.y = bSin(rad_angle);
        b.v1.x = -b.v0.y;
        bQuaternion q;
        bMatrixToQuaternion(q, b);
        FEQuaternion feq;
        feq.x = q.x;
        feq.y = q.y;
        feq.z = q.z;
        feq.w = q.w;
        obj->SetRotation(feq, false);
    }
}

void FEngGetMousePositionPC(float& x,float& y)
{
    x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
    y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
}

void FEngGetMouseWheelPC(float& delta)
{ delta=static_cast<float>(pcFrontendMouse.GetWheelDelta()); }

bool FEngIsPrimaryHeldOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsPrimaryHeldOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

bool FEngIsPrimaryPressedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsPrimaryPressedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

bool FEngIsPrimaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsPrimaryReleasedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

bool FEngIsSecondaryHeldOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsSecondaryHeldOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetSecondaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

bool FEngIsSecondaryPressedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsSecondaryPressedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetSecondaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

bool FEngIsSecondaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

bool FEngIsSecondaryReleasedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetSecondaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

void PcFEngSetTopLeftY(FEObject* object,float y)
{
    float oldX,oldY;
    FEngGetTopLeft(object,oldX,oldY);
    FEngSetTopLeft(object,oldX,y);
}

unsigned int PcGetPackedObjectColor(FEObject* object)
{
    FEColor color=FEngGetObjectColor(object);
    return static_cast<unsigned int>(color);
}

void PcSetFEObjectCenterY(FEObject* object, float y)
{
    float previousX, previousY;
    FEngGetCenter(object, previousX, previousY);
    FEngSetCenter(object, previousX, y);
}

float PcGetFEObjectLeft(FEObject* object)
{
    float x, y;
    FEngGetTopLeft(object, x, y);
    return x;
}
void PcSetFEObjectWidth(FEObject* object, float width)
{
    float previousWidth, height;
    FEngGetSize(object, previousWidth, height);
    FEngSetSize(object, width, height);
}
void PcSetFEObjectLeft(FEObject* object, float x)
{
    float previousX, y;
    FEngGetTopLeft(object, previousX, y);
    FEngSetTopLeft(object, x, y);
}
