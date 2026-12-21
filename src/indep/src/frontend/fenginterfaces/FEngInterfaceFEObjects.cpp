#include "../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../../feng/FEString.h"
#include "../FEngFont.hpp"
#include "../FEObjectCallbacks.hpp"
#include "FEngInterface.hpp"
#include "FEngInterfaceFEObjects.hpp"

// PC 00524850 | PS2 FEngFindObject__FPCcUi
FEObject* FEngFindObject(const char* name, unsigned int hash)
{
    if (name)
    {
        FEPackage* package = cFEng::Get()->FindPackage(name);
        if (package)
        {
            FEObject* object = package->FindObjectByHash(hash);
            if (object) return object;
        }
    }
    return 0;
}

// PC 00524880 | PS2 FEngFindGroup__FPCcUi
FEGroup* FEngFindGroup(const char* name, unsigned int hash)
{
    FEObject* object = FEngFindObject(name, hash);
    if (!object || object->Type != FE_Group) return 0;
    return static_cast<FEGroup*>(object);
}

// PC 00514C70 | PS2 FEngSetInvisible__FP8FEObject
void FEngSetInvisible(FEObject* object)
{
    if (object)
    {
        object->Flags |= 0x02400001u;
        if (object->Type == FE_Group)
        {
            FEGroup* group = static_cast<FEGroup*>(object);
            FEObject* child = group->GetFirstChild();
            int count = static_cast<int>(group->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetInvisible(child);
                child = child->GetNext();
            }
        }
    }
}

// PC 00514CC0 | PS2 FEngSetVisible__FP8FEObject
void FEngSetVisible(FEObject* object)
{
    if (object && !(object->Flags & 0x40u))
    {
        object->Flags = (object->Flags & ~1u) | 0x02400000u;
        if (object->Type == FE_Group)
        {
            FEGroup* group = static_cast<FEGroup*>(object);
            FEObject* child = group->GetFirstChild();
            int count = static_cast<int>(group->GetNumChildren());
            for (int i = 0; i < count; ++i)
            {
                FEngSetVisible(child);
                child = child->GetNext();
            }
        }
    }
}

// PC 005248C0 | PS2 FEngSetAllObjectsInPackageVisibility__FPCcb
void FEngSetAllObjectsInPackageVisibility(const char* name, bool visible)
{
    FEPackage* package = cFEng::Get()->FindPackage(name);
    if (package)
    {
        ObjectVisibilitySetter setter(visible);
        package->ForAllObjects(setter);
    }
}

// PC 00514D10 | PS2 FEngSetScript__FP8FEObjectUib
void FEngSetScript(FEObject* object, unsigned int hash, bool startAtBeginning)
{
    if (object)
    {
        FEScript* script = object->FindScript(hash);
        if (script)
        {
            object->SetScript(script, false);
            if (startAtBeginning) script->CurTime = 0;
        }
    }
}

// PC 00524920 | PS2 FEngSetScript__FPCcUiUib
void FEngSetScript(const char* name, unsigned int objectHash, unsigned int scriptHash, bool startAtBeginning)
{
    FEngSetScript(FEngFindObject(name, objectHash), scriptHash, startAtBeginning);
}

// PC 00514D50 | PS2 FEngGetScript__FP8FEObjectPCc
FEScript* FEngGetScript(FEObject* object, const char* name)
{
    return object ? object->FindScript(FEHashUpper(name)) : 0;
}

// PC 00514D80 | PS2 FEngGetScript__FP8FEObjectUi
FEScript* FEngGetScript(FEObject* object, unsigned int hash)
{
    return object ? object->FindScript(hash) : 0;
}

// PC 00524980 | PS2 FEngGetScript__FPCcUiT0
FEScript* FEngGetScript(const char* name, unsigned int objectHash, const char* scriptName)
{
    FEObject* object = FEngFindObject(name, objectHash);
    unsigned int hash = FEHashUpper(scriptName);
    return FEngGetScript(object, hash);
}

// PC 005249D0 | PS2 FEngGetScript__FPCcUiUi
FEScript* FEngGetScript(const char* name, unsigned int objectHash, unsigned int scriptHash)
{
    return FEngGetScript(FEngFindObject(name, objectHash), scriptHash);
}

// PC 00514DA0 | PS2 FEngIsScriptSet__FP8FEObjectUi
bool FEngIsScriptSet(FEObject* object, unsigned int hash)
{
    if (object && object->pCurrentScript && object->pCurrentScript->ID == hash) return true;
    return false;
}

// PC 00514DF0 | PS2 FEngIsScriptRunning__FP8FEObjectUi
bool FEngIsScriptRunning(FEObject* object, unsigned int hash)
{
    if (object) {
        FEScript* script = object->pCurrentScript;
        if (script && script->ID == hash && script->CurTime <= script->Length) return true;
    }
    return false;
}

// PC 00514DC0 | PS2 FEngIsScriptFinished__FP8FEObjectUi
bool FEngIsScriptFinished(FEObject* object, unsigned int hash)
{
    if (object)
    {
        FEScript* script = object->FindScript(hash);
        if (script && script->CurTime >= script->Length) return true;
    }
    return false;
}

// PC 00524A10 | PS2 FEngIsScriptSet__FPCcUiUi
bool FEngIsScriptSet(const char* name, unsigned int objectHash, unsigned int scriptHash)
{ return FEngIsScriptSet(FEngFindObject(name, objectHash), scriptHash); }

// PC 00524AA0 | PS2 FEngIsScriptRunning__FPCcUiUi
bool FEngIsScriptRunning(const char* name, unsigned int objectHash, unsigned int scriptHash)
{ return FEngIsScriptRunning(FEngFindObject(name, objectHash), scriptHash); }

// PC 00524A50 | PS2 FEngIsScriptFinished__FPCcUiUi
bool FEngIsScriptFinished(const char* name, unsigned int objectHash, unsigned int scriptHash)
{ return FEngIsScriptFinished(FEngFindObject(name, objectHash), scriptHash); }

// PC 00524AF0 | PS2 FEngSynchronizeScripts__FPCcUiUi
void FEngSynchronizeScripts(const char* name, unsigned int firstHash, unsigned int secondHash)
{
    FEObject* first = FEngFindObject(name, firstHash);
    FEObject* second = FEngFindObject(name, secondHash);
    if (first && second && first->pCurrentScript && second->pCurrentScript
        && first->pCurrentScript->ID == second->pCurrentScript->ID)
    {
        if (first->pCurrentScript->CurTime > second->pCurrentScript->CurTime)
            second->pCurrentScript->CurTime = first->pCurrentScript->CurTime;
        else
            first->pCurrentScript->CurTime = second->pCurrentScript->CurTime;
    }
}

// PC 00514FB0 | PS2 FEngSetMultiImageRot__FP12FEMultiImagef
void FEngSetMultiImageRot(FEMultiImage* image, float angle)
{
    if (image)
    {
        reinterpret_cast<FEMultiImageData*>(image->pData)->PivotRot.z = angle;
        image->Flags |= 0x00400000u;
    }
}

inline FEVector2::FEVector2(float value) { y=value; x=value; }

// PC 00524B80 | PS2 FEngSetMultiImageTopLeftUVs__FP12FEMultiImageR9FEVector2i
void FEngSetMultiImageTopLeftUVs(FEMultiImage* image, FEVector2& uv, int index)
{
    if (image)
    {
        FEVector2 topLeft(0.0f);
        FEVector2 bottomRight(0.0f);
        image->GetUVs(static_cast<unsigned int>(index), topLeft, bottomRight);
        image->SetUVs(static_cast<unsigned int>(index), uv, bottomRight);
        image->Flags |= 0x00400000u;
    }
}

// PC 00524C00 | PS2 FEngSetMultiImageBottomRightUVs__FP12FEMultiImageR9FEVector2i
void FEngSetMultiImageBottomRightUVs(FEMultiImage* image, FEVector2& uv, int index)
{
    if (image)
    {
        FEVector2 topLeft(0.0f);
        FEVector2 bottomRight(0.0f);
        image->GetUVs(static_cast<unsigned int>(index), topLeft, bottomRight);
        image->SetUVs(static_cast<unsigned int>(index), topLeft, uv);
        image->Flags |= 0x00400000u;
    }
}

// PC 00524C80 | PS2 FEngSetPosition__FPCcUiR9FEVector3
void FEngSetPosition(const char* name, unsigned int hash, FEVector3& position)
{
    FEObject* object = FEngFindObject(name, hash);
    if (object) object->SetPosition(position, false);
}

bool GetLocalizedWideString(short* buffer, int bytes, unsigned int hash);

// PC 00514FD0 | PS2 FEngGetTopLeft__FP8FEObjectRfT1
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

// PC 00524CC0 | PS2 FEngSetTopLeft__FP8FEObjectff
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

// PC 00515140 | PS2 FEngGetBottomRight__FP8FEObjectRfT1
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

// PC 00524E20 | PS2 FEngSetBottomRight__FP8FEObjectff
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

// PC 00524EE0 | PS2 FEngGetCenter__FP8FEObjectRfT1
void FEngGetCenter(FEObject *object, float &x, float &y)
{
    if (object == 0) {
        return;
    }

    FEObjData *data = object->GetObjData();
    FEVector3 &pos = data->Pos;
    FEVector3 size(data->Size);

    switch (object->Type) {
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
        case FE_Image:
        case FE_Movie:
        case FE_ColoredImage:
        case FE_MultiImage:
            x = pos.x;
            y = pos.y;
            break;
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

// PC 00525050 | PS2 FEngSetCenter__FP8FEObjectff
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

// PC 00515520 | PS2 FEngGetSize__FP8FEObjectRfT1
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

// PC 005155E0 | PS2 FEngSetSize__FP8FEObjectff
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
    object->Flags |= 0x00400000u;
}

// PC 005152A0 | PS2 FEngGetScaleX__FP8FEObject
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

// PC 00515310 | PS2 FEngGetScaleY__FP8FEObject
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

// PC 00515380 | PS2 FEngSetScaleX__FP8FEObjectf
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
        object->Flags |= 0x00400000u;
    }
}

// PC 00515450 | PS2 FEngSetScaleY__FP8FEObjectf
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
        object->Flags |= 0x00400000u;
    }
}

// PC 00515640 | PS2 FEngGetTopLeftUV__FP7FEImageRfT1
void FEngGetTopLeftUV(FEImage* image, float& u, float& v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        u = static_cast<float>(texture->Width) * image->GetImageData()->UpperLeft.x;
        v = static_cast<float>(texture->Height) * image->GetImageData()->UpperLeft.y;
    }
}

// PC 005156E0 | PS2 FEngSetTopLeftUV__FP7FEImageff
void FEngSetTopLeftUV(FEImage* image, float u, float v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        image->GetImageData()->UpperLeft.x = u / static_cast<float>(texture->Width);
        image->GetImageData()->UpperLeft.y = v / static_cast<float>(texture->Height);
        image->Flags |= 0x00400000u;
    }
}

// PC 00515690 | PS2 FEngGetBottomRightUV__FP7FEImageRfT1
void FEngGetBottomRightUV(FEImage* image, float& u, float& v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        u = static_cast<float>(texture->Width) * image->GetImageData()->LowerRight.x;
        v = static_cast<float>(texture->Height) * image->GetImageData()->LowerRight.y;
    }
}

// PC 00515730 | PS2 FEngSetBottomRightUV__FP7FEImageff
void FEngSetBottomRightUV(FEImage* image, float u, float v)
{
    if (image)
    {
        TextureInfo* texture = GetTextureInfo(image->Handle, 1, 0);
        image->GetImageData()->LowerRight.x = u / static_cast<float>(texture->Width);
        image->GetImageData()->LowerRight.y = v / static_cast<float>(texture->Height);
        image->Flags |= 0x00400000u;
    }
}

// PC 00515780 | PS2 FEngSetColor__FP8FEObjectP8bVector4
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

// PC 005157E0 | PS2 FEngSetColor__FP8FEObjectUi
void FEngSetColor(FEObject* object, unsigned int color)
{
    if (object) object->SetColor(FEColor(color), false);
}

// PC 00515810 | PS2 FEngSetColor__FP8FEObjectR7FEColor
void FEngSetColor(FEObject* object, FEColor& color)
{
    if (object) object->SetColor(color, false);
}

// PC 00515830 | PS2 FEngGetObjectColor__FP8FEObject
FEColor FEngGetObjectColor(FEObject* object)
{
    if (object) return object->GetObjData()->Col;
    return FEColor(0u);
}

// PC 00515870 | PS2 FixInvertedRect__FR6FERect
void FixInvertedRect(FERect &rect)
{
    if (rect.left > rect.right) {
        float tmp = rect.left;
        rect.left = rect.right;
        rect.right = tmp;
    }
    if (rect.top > rect.bottom) {
        float tmp = rect.top;
        rect.top = rect.bottom;
        rect.bottom = tmp;
    }
}

// PC 005158B0 | PS2 FEngTestForIntersection__FffRC8bVector2T2
bool FEngTestForIntersection(float x, float y, const bVector2& topLeft, const bVector2& size)
{
    FERect rect(topLeft.x, topLeft.y, topLeft.x + size.x, size.y + topLeft.y);
    FixInvertedRect(rect);
    if (x >= rect.left && x <= rect.right && y >= rect.top && y <= rect.bottom) return true;
    return false;
}

// PC 0054E760 | PS2 FEngTestForIntersection__FffP8FEObject
bool FEngTestForIntersection(float xPos, float yPos, FEObject* obj)
{
    if (!obj) return false;
    FERect Rect(40000.0f, 40000.0f, -40000.0f, -40000.0f);
    FEngGet2DExtentsForMouse(obj, Rect, FEVector2(0.0f));
    FixInvertedRect(Rect);
    if (xPos >= Rect.left && xPos <= Rect.right && yPos >= Rect.top && yPos <= Rect.bottom) return true;
    return false;
}

// PC 00542360 | PS2 FEngGet2DExtentsForMouse__FP8FEObjectR6FERectG9FEVector2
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

// PC 00514E20 | PS2 FEngSetRotationZ__FP8FEObjectf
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

// R25 provisional PC names: each function is a real complete native boundary.
// PC00515960. Convert the integer before subtracting, then store one float.
void FEngGetMousePositionPC(float& x,float& y)
{
    x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
    y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
}

// PC00515990.
void FEngGetMouseWheelPC(float& delta)
{ delta=static_cast<float>(pcFrontendMouse.GetWheelDelta()); }

// PC005159A0. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryHeldOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E840. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryHeldOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

// PC005159F0. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryPressedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E890. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryPressedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

// PC00515A40. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetPrimaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E8E0. The Y read precedes X, as in the original x87 body.
bool FEngIsPrimaryReleasedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetPrimaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

// PC00515A90. The Y read precedes X, as in the original x87 body.
bool FEngIsSecondaryHeldOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E930. The Y read precedes X, as in the original x87 body.
bool FEngIsSecondaryHeldOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetSecondaryButton()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

// PC00515AE0. The Y read precedes X, as in the original x87 body.
bool FEngIsSecondaryPressedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E980. The Y read precedes X, as in the original x87 body.
bool FEngIsSecondaryPressedOverObjectPC(FEObject* object)
{
    if (pcFrontendMouse.GetSecondaryPressed()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,object)) return true;
    }
    return false;
}

// PC00515B30. The Y read precedes X, as in the original x87 body.
bool FEngIsSecondaryReleasedOverRectPC(const bVector2& top_left,const bVector2& size)
{
    if (pcFrontendMouse.GetSecondaryReleased()) {
        float y=static_cast<float>(static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f);
        float x=static_cast<float>(static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f);
        if (FEngTestForIntersection(x,y,top_left,size)) return true;
    }
    return false;
}

// PC0054E9D0. The Y read precedes X, as in the original x87 body.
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
