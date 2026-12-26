#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "FEKeyTrack.h"
#include "FEObject.h"
#include <cstring>

 static bool Close(float a, float b, float tolerance)
{
    return a + tolerance >= b && a - tolerance <= b;
}

static bool Close(int a, int b, int tolerance)
{
    return static_cast<int>(static_cast<unsigned int>(a) + tolerance) >= b &&
        static_cast<int>(static_cast<unsigned int>(a) - tolerance) <= b;
}

void FEObject::SetName(const char* pNewName)
{
    if (pName)
    {
        delete[] pName;
        pName = 0;
    }
    NameHash = DIALOG_MESSAGE_NOTHING;
    if (pNewName)
    {
        pName = new char[std::strlen(pNewName) + 1];
        std::strcpy(pName, pNewName);
        NameHash = FEHashUpper(pName);
    }
}

FEScript* FEObject::FindScript(unsigned int hash) const
{
    FEScript* script = static_cast<FEScript*>(Scripts.GetHead());
    while (script && script->ID != hash)
        script = script->GetNext();
    return script;
}

FEMessageResponse* FEObject::FindResponse(unsigned int MsgID) const
{
    FEMessageResponse* response = static_cast<FEMessageResponse*>(Responses.GetHead());
    while (response && response->GetMsgID() != MsgID)
        response = response->GetNext();
    return response;
}

unsigned int FEObject::GetDataOffset(FEKeyTrack_Indices track)
{
    switch (track)
    {
        case static_cast<FEKeyTrack_Indices>(0): return 0;
        case FETrack_Pivot: return FE_TRACK_OFFSET_PIVOT;
        case FETrack_Position: return FE_TRACK_OFFSET_POSITION;
        case FETrack_Rotation: return FE_TRACK_OFFSET_ROTATION;
        case FETrack_Size: return FE_TRACK_OFFSET_SIZE;
        case FETrack_UpperLeft: return FE_TRACK_OFFSET_UPPER_LEFT;
        case FETrack_LowerRight: return FE_TRACK_OFFSET_LOWER_RIGHT;
        case FETrack_FrameNumber: return FE_TRACK_OFFSET_FRAME_NUMBER;
        case FETrack_Color2: return FE_TRACK_OFFSET_COLOR2;
        case FETrack_Color3: return FE_TRACK_OFFSET_COLOR3;
        case FETrack_Color4: return FE_TRACK_OFFSET_COLOR4;
        default: return 0;
    }
}

#include "FEngine.h"
#include "FESlotPool.h"
#include "FEngStandard.h"

FEMultiPool ObjDataPool;
FEObjectDestructorCallback* FEObject::pDestructorCallback = 0;

FEObject::FEObject()
    : NameHash(0), pName(0), Flags(0), RenderContext(0), Handle(0),
      UserParam(0), pData(0), DataSize(0), Cached(0)
{
    GUID = FEngine::GetNextGUID();
}
#pragma optimize("s", on)
FEObject::~FEObject()
{
    if (pDestructorCallback) pDestructorCallback->OnDestroy(this);
    ObjDataPool.Free(pData);
    if (pName) delete[] pName;
}
#pragma optimize("", on)
void FEObject::SetDataSize(unsigned int size)
{
    ObjDataPool.Free(pData);
    pData = 0;
    pData = ObjDataPool.Alloc(size);
    DataSize = size;
}
FEObject::FEObject(const FEObject& object, bool bReference)
    : NameHash(0), pName(0), Flags(0), Handle(0), UserParam(0), pData(0)
{
    GUID = FEngine::GetNextGUID();
    SetDataSize(object.DataSize);
    FEngMemSet(pData, 0, DataSize);
    Type = object.Type;
    Flags = object.Flags;
    RenderContext = object.RenderContext;
    ResourceIndex = object.ResourceIndex;
    Handle = object.Handle;
    SetName(object.pName);
    for (FEMessageResponse* source = object.GetFirstResponse(); source; source = source->GetNext())
    {
        FEMessageResponse* response = new FEMessageResponse;
        unsigned int count = source->GetCount();
        response->SetCount(count);
        response->SetMsgID(source->GetMsgID());
        for (unsigned int i = 0; i < count; ++i)
            *response->GetResponse(i) = *source->GetResponse(i);
        Responses.AddTail(response);
    }
    for (FEScript* script = object.GetFirstScript(); script; script = script->GetNext())
        Scripts.AddTail(new FEScript(*script, bReference));
    if (GetFirstScript()) SetCurrentScript(FindScript(object.pCurrentScript->ID));
    else SetCurrentScript(0);
    FEScript* copy = GetFirstScript();
    for (FEScript* source = object.GetFirstScript(); source; source = source->GetNext())
    {
        if (source->pChainTo) copy->pChainTo = FindScript(source->pChainTo->ID);
        copy = copy->GetNext();
    }
}
FEObject* FEObject::Clone(bool bReference) { return new FEObject(*this, bReference); }
void FEObject::SetScript(FEScript* script, bool force)
{
    if (!force && script == pCurrentScript) return;
    SetCurrentScript(script);
    pCurrentScript->CurTime = 0;
}
void FEObject::SetScript(unsigned int id, bool force)
{
    SetScript(FindScript(id), force);
}

void FEObject::SetupMoveToTracks()
{
    FEKeyTrack* tracks = pCurrentScript->pTracks;
    const unsigned int count = pCurrentScript->TrackCount;
    for (unsigned int index = 0; index < count; ++index)
    {
        FEKeyTrack& track = tracks[index];
        track.InterpAction &= FE_TRACK_INTERPOLATION_ACTION_MASK;
        if (track.InterpType != 3 && track.InterpType != 4)
            continue;
        unsigned char* pDataPtr = pData + track.LongOffset * 4;
        FEKeyNode* base = track.GetBaseKey();
        FEKeyNode* key = track.GetFirstDeltaKey();
        if (!key)
            continue;
        switch (track.ParamType)
        {
        case 1:
            *reinterpret_cast<int*>(key->Val.Data) = *reinterpret_cast<int*>(pDataPtr) - *reinterpret_cast<int*>(base->Val.Data);
            break;
        case 2:
            *reinterpret_cast<float*>(key->Val.Data) = *reinterpret_cast<float*>(pDataPtr) - *reinterpret_cast<float*>(base->Val.Data);
            break;
        case 3:
            key->Val = *reinterpret_cast<FEVector2*>(pDataPtr) - *reinterpret_cast<FEVector2*>(base->Val.Data);
            break;
        case 4:
            key->Val = *reinterpret_cast<FEVector3*>(pDataPtr) - *reinterpret_cast<FEVector3*>(base->Val.Data);
            break;
        case 5:
        {
            FEQuaternion inverse = *reinterpret_cast<FEQuaternion*>(base->Val.Data);
            inverse.Conjugate();
            key->Val = *reinterpret_cast<FEQuaternion*>(pDataPtr) * inverse;
            break;
        }
        case 6:
            key->Val = *reinterpret_cast<FEColor*>(pDataPtr) - *reinterpret_cast<FEColor*>(base->Val.Data);
            break;
        }
    }
}

void FEObject::SetTrackValue(FEKeyTrack_Indices index, const FEVector3& value, bool relative)
{
    for (FEScript* script = GetFirstScript(); script; script = script->GetNext())
    {
        FEKeyTrack* track = script->FindTrack(index);
        if (track)
        {
            if (relative)
                *reinterpret_cast<FEVector3*>(track->BaseKey.Val.Data) += value;
            else
                track->BaseKey.Val = value;
            track->InterpAction &= FE_TRACK_INTERPOLATION_ACTION_MASK;
        }
    }
    FEVector3* data = reinterpret_cast<FEVector3*>(pData + GetDataOffset(index));
    if (relative)
        *data += value;
    else
        *data = value;
}

void FEObject::SetTrackValue(FEKeyTrack_Indices index, const FEVector2& value, bool relative)
{
    for (FEScript* script = GetFirstScript(); script; script = script->GetNext())
    {
        FEKeyTrack* track = script->FindTrack(index);
        if (track)
        {
            if (relative)
                *reinterpret_cast<FEVector2*>(track->BaseKey.Val.Data) += value;
            else
                track->BaseKey.Val = value;
            track->InterpAction &= FE_TRACK_INTERPOLATION_ACTION_MASK;
        }
    }
    FEVector2* data = reinterpret_cast<FEVector2*>(pData + GetDataOffset(index));
    if (relative)
        *data += value;
    else
        *data = value;
}

void FEObject::SetTrackValue(FEKeyTrack_Indices index, const FEColor& value, bool relative)
{
    for (FEScript* script = GetFirstScript(); script; script = script->GetNext())
    {
        FEKeyTrack* track = script->FindTrack(index);
        if (track)
        {
            if (relative)
                *reinterpret_cast<FEColor*>(track->BaseKey.Val.Data) += value;
            else
                track->BaseKey.Val = value;
            track->InterpAction &= FE_TRACK_INTERPOLATION_ACTION_MASK;
        }
    }
    FEColor* data = reinterpret_cast<FEColor*>(pData + GetDataOffset(index));
    if (relative)
        *data += value;
    else
        *data = value;
}

void FEObject::SetRotation(const FEQuaternion& rotation, bool bRelative)
{
    if (static_cast<int>(Type) >= FE_UserMin)
        return;
    Flags |= FF_DIRTY_CODE_INT;
    for (FEScript* pScript = GetFirstScript(); pScript; pScript = pScript->GetNext())
    {
        FEKeyTrack* pTrack = 0;
        for (unsigned int i = 0; i < pScript->TrackCount; ++i)
        {
            if (pScript->pTracks[i].LongOffset == offsetof(FEObjData, Rot) / sizeof(float))
            {
                pTrack = &pScript->pTracks[i];
                break;
            }
        }
        if (pTrack)
        {
            if (bRelative)
                *reinterpret_cast<FEQuaternion*>(pTrack->BaseKey.Val.Data) *= rotation;
            else
                pTrack->BaseKey.Val = rotation;
            pTrack->InterpAction &= FE_TRACK_INTERPOLATION_ACTION_MASK;
        }
    }
    if (bRelative)
        GetObjData()->Rot *= rotation;
    else
        GetObjData()->Rot = rotation;
}

static bool PcPositionVectorsClose(const FEVector3& value, const FEVector3& previous)
{
    const long double tolerance = 0.0000009999999974752427078783512115478515625f;
    return static_cast<float>(value.x) + tolerance >= previous.x &&
           static_cast<float>(value.x) - tolerance <= previous.x &&
           static_cast<float>(value.y) + tolerance >= previous.y &&
           static_cast<float>(value.y) - tolerance <= previous.y &&
           static_cast<float>(value.z) + tolerance >= previous.z &&
           static_cast<float>(value.z) - tolerance <= previous.z;
}

static bool PcColorsClose(const FEColor& value, const FEColor& previous)
{
    return Close(value.r, previous.r, 1) && Close(value.g, previous.g, 1) &&
           Close(value.b, previous.b, 1) && Close(value.a, previous.a, 1);
}

void FEObject::SetPosition(const FEVector3& position, bool bRelative)
{
    if (Type >= FE_UserMin) return;
    const FEVector3 zero(0.0f, 0.0f, 0.0f);
    if (!PcPositionVectorsClose(position, bRelative ? zero : GetObjData()->Pos))
        Flags |= FF_DIRTY_CODE;
    SetTrackValue(static_cast<FEKeyTrack_Indices>(2), position, bRelative);
}

void FEObject::SetColor(const FEColor& color, bool bRelative)
{
    if (Type >= FE_UserMin) return;
    const FEColor zero(0);
    if (!PcColorsClose(color, bRelative ? zero : GetObjData()->Col))
        Flags |= FF_DIRTY_CODE;
    SetTrackValue(static_cast<FEKeyTrack_Indices>(0), color, bRelative);
}
