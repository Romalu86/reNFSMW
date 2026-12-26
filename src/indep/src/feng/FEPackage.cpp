#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "../Identifiers/Resources.hpp"
#include "FEKeyTrack.h"
#include "FEMovie.h"
#include "FECodeListBox.h"
#include "FEListBox.h"
#include "FEngine.h"
#include "FEPackage.h"
#include "FEGroup.h"
#include "FEObjectCallback.h"
#include <cstring>

FEPackage::FEPackage()
    : bExecuting(false), bUseIdleList(false), bIsLibrary(false),
      bStartEqualsAccept(false), bErrorScreen(false), Priority(0),
      Controllers(FE_MSG_ALL_PLAYERS), OldControllers(FE_MSG_ALL_PLAYERS), bInputEnabled(false),
      pFilename(0), pParentPackage(0), UserParam(0), NumRequests(0),
      pRequests(0), NumMsgTargets(0), pMsgTargets(0), NumLibRefs(0),
      pLibRefs(0), pCurrentButton(0), pResourceNames(0),
      MouseObjectStates(0), NumMouseObjects(0)
{
}

FEPackage::~FEPackage()
{
    delete[] pFilename;
    if (pRequests != 0) delete[] pRequests;
    if (pMsgTargets != 0) delete[] pMsgTargets;
    if (pResourceNames != 0) delete[] pResourceNames;
    if (MouseObjectStates != 0) delete[] MouseObjectStates;
    FEObjectComment* comment = static_cast<FEObjectComment*>(Comments.RemHead());
    while (comment != 0) {
        delete[] comment->pStr;
        delete comment;
        comment = static_cast<FEObjectComment*>(Comments.RemHead());
    }
    if (pLibRefs != 0) delete[] pLibRefs;
}

void FEPackage::SetFilename(const char* packageFilename)
{
    delete[] pFilename;
    pFilename = 0;
    if (packageFilename != 0) {
        pFilename = new char[std::strlen(packageFilename) + 1];
        std::strcpy(pFilename, packageFilename);
    }
}

bool FEPackage::Startup(FEGameInterface* pGameInterface)
{
    bool result = true;
    if (!pGameInterface->LoadResources(this, NumRequests, pRequests))
        result = false;
    ConnectObjectResources();
    BuildMouseObjectStateList();
    return result;
}

FEMessageResponse* FEPackage::FindResponse(unsigned int MsgID)
{
    FEMessageResponse* response = GetFirstResponse();
    while (response != 0 && response->GetMsgID() != MsgID)
        response = response->GetNext();
    return response;
}

bool FEPackage::ForAllChildren(FEGroup* pGroup, FEObjectCallback& callback)
{
    FEObject* feObject = pGroup->GetFirstChild();
    while (feObject != 0) {
        if (!callback.Callback(feObject))
            return false;
        if (feObject->Type == FE_Group && !ForAllChildren(static_cast<FEGroup*>(feObject), callback))
            return false;
        feObject = feObject->GetNext();
    }
    return true;
}

bool FEPackage::ForAllObjects(FEObjectCallback& callback)
{
    FEObject* feObject = GetFirstObject();
    while (feObject != 0) {
        if (!callback.Callback(feObject))
            return false;
        if (feObject->Type == FE_Group && !ForAllChildren(static_cast<FEGroup*>(feObject), callback))
            return false;
        feObject = feObject->GetNext();
    }
    return true;
}

class FEFindByHash : public FEObjectCallback
{
public:
    unsigned int Hash;
    FEObject* pFound;
    virtual bool Callback(FEObject* object)
    {
        if (object->NameHash == Hash) {
            pFound = object;
            return false;
        }
        return true;
    }
};

FEObject* FEPackage::FindObjectByHash(unsigned int NameHash)
{
    FEFindByHash find;
    find.Hash = NameHash;
    find.pFound = 0;
    ForAllObjects(find);
    return find.pFound;
}

class FEFindByGUID : public FEObjectCallback
{
public:
    unsigned int GUID;
    FEObject* pFound;
    virtual bool Callback(FEObject* object)
    {
        if (object->GUID == GUID) {
            pFound = object;
            return false;
        }
        return true;
    }
};

FEObject* FEPackage::FindObjectByGUID(unsigned int guid)
{
    FEFindByGUID find;
    find.GUID = guid;
    find.pFound = 0;
    ForAllObjects(find);
    return find.pFound;
}

FEObjectMouseState* FEPackage::GetMouseObjectState(FEObject* object)
{
    for (int i = 0; i < NumMouseObjects; ++i)
        if (MouseObjectStates[i].pObject == object)
            return &MouseObjectStates[i];
    return 0;
}

const char* FEPackage::FindComment(unsigned int guid)
{
    FEObjectComment* comment = static_cast<FEObjectComment*>(Comments.GetHead());
    while (comment != 0) {
        if (comment->ObjectGUID == guid)
            return comment->pStr;
        comment = static_cast<FEObjectComment*>(comment->FEMinNode::GetNext());
    }
    return 0;
}

void FEPackage::SetNumLibraryRefs(unsigned int NewCount)
{
    if (NewCount == 0) {
        if (pLibRefs != 0) delete[] pLibRefs;
        pLibRefs = 0;
        return;
    }
    FELibraryRef* refs = new FELibraryRef[NewCount];
    unsigned int copyCount = NewCount;
    if (NewCount > NumLibRefs)
        copyCount = NumLibRefs;
    if (copyCount != 0)
        std::memcpy(refs, pLibRefs, copyCount * sizeof(FELibraryRef));
    if (pLibRefs != 0) delete[] pLibRefs;
    NumLibRefs = NewCount;
    pLibRefs = refs;
}

FELibraryRef* FEPackage::FindLibraryReference(unsigned int guid) const
{
    for (unsigned int i = 0; i < NumLibRefs; ++i)
        if (pLibRefs[i].ObjGUID == guid)
            return &pLibRefs[i];
    return 0;
}

bool FEPackage::RemoveLibraryReference(unsigned int guid)
{
    unsigned int index = 0;
    while (index < NumLibRefs && pLibRefs[index].ObjGUID != guid)
        ++index;
    if (index == NumLibRefs)
        return false;
    if (NumLibRefs == 1) {
        delete[] pLibRefs;
        pLibRefs = 0;
        NumLibRefs = 0;
        return true;
    }
    FELibraryRef* refs = new FELibraryRef[NumLibRefs - 1];
    if (index > 0)
        std::memcpy(refs, pLibRefs, index * sizeof(FELibraryRef));
    if (index < NumLibRefs - 1)
        std::memcpy(&refs[index], &pLibRefs[index + 1], (NumLibRefs - index - 1) * sizeof(FELibraryRef));
    delete[] pLibRefs;
    --NumLibRefs;
    pLibRefs = refs;
    return true;
}

class ResourceConnector : public FEObjectCallback
{
public:
    FEPackage* pPack;
    FEResourceRequest** pReqList;
    void ConnectListBoxResources(FEListBox* pList);
    bool Callback(FEObject* object) ;
};
class MouseStateObjectCounter : public FEObjectCallback
{
public:
    int NumMouseObjects;
    bool Callback(FEObject* object) ;
};
class MouseStateArrayBuilder : public FEObjectCallback
{
public:
    FEPackage* pPack;
    bool Callback(FEObject* object) ;
};
class MouseStateArrayOffsetUpdater : public FEObjectCallback
{
public:
    FEPackage* pPack;
    bool Callback(FEObject* object) ;
};
extern unsigned int eFrameCounter;
unsigned int eFrameCounterOLD = 0;
unsigned int objCount = 0;
unsigned int FEPackage::uHoldDirtyFlags = FE_HOLD_ALL_DIRTY_FLAGS_UINT;
void FEKeyInterp(FEKeyTrack* pTrack, int tTime, void* pOutDataPtr);
void FEKeyInterpFast(FEKeyTrack* pTrack, int tTime, void* pOutDataPtr);

bool PackageInitStateCB::Callback(FEObject* pObj)
{
    FEScript* pScript = pObj->GetFirstScript();
    while (pScript && pScript->ID != FE_KEY_INIT)
        pScript = pScript->GetNext();
    pObj->SetCurrentScript(pScript);
    pObj->pCurrentScript->CurTime = 0;
    pObj->Flags |= FE_ALL_DIRTY_FLAGS;
    return true;
}

bool FEPackage::InitializePackage()
{
    PackageInitStateCB callback;
    return ForAllObjects(callback);
}

void FEPackage::SetCurrentButton(FEObject* pNewButton, bool bSendMsgs)
{
    if (bSendMsgs)
    {
        if (pCurrentButton)
        {
            pEnginePtr->QueueMessage(FE_MSG_BUTTON_UNHIGHLIGHT, 0, this, pCurrentButton, 0);
            pEnginePtr->QueueMessage(FE_MSG_BUTTON_UNHIGHLIGHT, pCurrentButton, this, reinterpret_cast<FEObject*>(-5), 0);
        }
        if (pNewButton)
        {
            pEnginePtr->QueueMessage(FE_KEY_BUTTON_HIGHLIGHT_NATIVE, 0, this, pNewButton, 0);
            pEnginePtr->QueueMessage(FE_KEY_BUTTON_HIGHLIGHT_NATIVE, pNewButton, this, reinterpret_cast<FEObject*>(-5), 0);
        }
    }
    pCurrentButton = pNewButton;
}

void ResourceConnector::ConnectListBoxResources(FEListBox* pList)
{
    pList->SetCurrentColumn(0);
    pList->SetCurrentRow(0);
    unsigned int columns = pList->GetNumColumns();
    unsigned int rows = pList->GetNumRows();
    for (unsigned int row = 0; row < rows; ++row)
        for (unsigned int column = 0; column < columns; ++column)
        {
            unsigned int index = pList->GetCurrentCellData()->stResource.ResourceIndex;
            if (index != FE_RESPONSE_NOT_FOUND)
                pList->SetCellResource((*pReqList)[index].Handle, (*pReqList)[index].UserParam, index);
            else
                pList->SetCellResource(0, 0, FE_RECORD_EMPTY_CELL_RESOURCE);
            pList->IncrementCellByColumn();
        }
}

bool ResourceConnector::Callback(FEObject* object)
{
    switch (object->Type)
    {
    case FE_List:
        ConnectListBoxResources(static_cast<FEListBox*>(object));
        break;
    case FE_CodeList: break;
    case FE_Group:
        break;
    default:
        if (object->ResourceIndex != RESOURCE_INDEX_NOT_FOUND)
        {
            object->UserParam = (*pReqList)[object->ResourceIndex].UserParam;
            object->Handle = (*pReqList)[object->ResourceIndex].Handle;
        }
        break;
    }
    return true;
}

void FEPackage::ConnectObjectResources()
{
    ResourceConnector callback;
    callback.pPack = this;
    callback.pReqList = &pRequests;
    ForAllObjects(callback);
}

FEObjectMouseState::FEObjectMouseState()
{
    pObject = 0;
    Offset.v = 0.0f;
    Offset.h = 0.0f;
    Flags = 0;
}

FEObjectMouseState::~FEObjectMouseState()
{}

bool MouseStateObjectCounter::Callback(FEObject* object)
{
    if (object->Flags & FF_MOUSE_OBJECT)
        ++NumMouseObjects;
    return true;
}

bool MouseStateArrayBuilder::Callback(FEObject* object)
{
    if (object->Flags & FF_MOUSE_OBJECT)
        pPack->AddMouseObjectState(object);
    return true;
}

bool MouseStateArrayOffsetUpdater::Callback(FEObject* object)
{
    if (object->Flags & FF_MOUSE_OBJECT)
        pPack->UpdateMouseObjectOffsets(object);
    return true;
}

void FEPackage::BuildMouseObjectStateList()
{
    if (MouseObjectStates)
    {
        delete[] MouseObjectStates;
        MouseObjectStates = 0;
        NumMouseObjects = 0;
    }
    MouseStateObjectCounter counter;
    counter.NumMouseObjects = 0;
    ForAllObjects(counter);
    if (counter.NumMouseObjects > 0)
    {
        MouseObjectStates = new FEObjectMouseState[counter.NumMouseObjects];
        MouseStateArrayBuilder builder;
        builder.pPack = this;
        ForAllObjects(builder);
    }
}

#pragma optimize("s", on)
#pragma auto_inline(off)
bool OffsetCalculatron(unsigned int mouseable, FEObject* object, FEPoint& offset)
{
    if (mouseable == object->NameHash)
    {
        offset.h += object->GetObjData()->Pos.x;
        offset.v += object->GetObjData()->Pos.y;
        return true;
    }
    if (object->Type == FE_Group)
    {
        FEGroup* feGroup = static_cast<FEGroup*>(object);
        if (feGroup->FindChildRecursive(mouseable))
        {
            offset.h += object->GetObjData()->Pos.x;
            offset.v += object->GetObjData()->Pos.y;
            for (FEObject* child = feGroup->GetFirstChild(); child; child = child->GetNext())
                OffsetCalculatron(mouseable, child, offset);
            return true;
        }
    }
    return false;
}
#pragma auto_inline(on)
#pragma optimize("", on)

void FEPackage::AddMouseObjectState(FEObject* object)
{
    if (!object)
        return;
    unsigned int hash = object->NameHash;
    for (FEObject* parent = GetFirstObject(); parent; parent = parent->GetNext())
    {
        if (parent->Type == FE_Group)
        {
            if (static_cast<FEGroup*>(parent)->FindChildRecursive(hash) || hash == parent->NameHash)
            {
                FEPoint offset;
                if (OffsetCalculatron(hash, parent, offset))
                {
                    MouseObjectStates[NumMouseObjects].Offset = offset;
                    break;
                }
            }
        }
        else if (hash == parent->NameHash)
        {
            FEPoint offset;
            if (OffsetCalculatron(hash, parent, offset))
            {
                MouseObjectStates[NumMouseObjects].Offset = offset;
                break;
            }
        }
    }
    MouseObjectStates[NumMouseObjects].pObject = object;
    ++NumMouseObjects;
}

void FEPackage::UpdateMouseObjectOffsets(FEObject* object)
{
    if (!object)
        return;
    unsigned int hash = object->NameHash;
    for (FEObject* parent = GetFirstObject(); parent; parent = parent->GetNext())
    {
        if (parent->Type == FE_Group)
        {
            if (static_cast<FEGroup*>(parent)->FindChildRecursive(hash) || hash == parent->NameHash)
            {
                FEPoint offset;
                if (OffsetCalculatron(hash, parent, offset))
                {
                    MouseObjectStates[NumMouseObjectsCounter++].Offset = offset;
                    break;
                }
            }
        }
        else if (hash == parent->NameHash)
        {
            FEPoint offset;
            if (OffsetCalculatron(hash, parent, offset))
            {
                MouseObjectStates[NumMouseObjectsCounter++].Offset = offset;
                break;
            }
        }
    }
}

void FEPackage::UpdateGroup(FEGroup* pGroup, int tDeltaTicks)
{
    for (FEObject* child = pGroup->GetFirstChild(); child; child = child->GetNext())
    {
        UpdateObject(child, tDeltaTicks);
        child->Flags |= pGroup->Flags & FE_ALL_DIRTY_FLAGS;
    }
}

void FEPackage::Update(FEngine* pEngine, int tDeltaTicks)
{
    pEnginePtr = pEngine;
    iTickIncrement = tDeltaTicks;
    for (FEObject* feObject = GetFirstObject(); feObject; feObject = feObject->GetNext())
        UpdateObject(feObject, tDeltaTicks);
    if (NumMouseObjects > 0)
    {
        NumMouseObjectsCounter = 0;
        MouseStateArrayOffsetUpdater updater;
        updater.pPack = this;
        ForAllObjects(updater);
    }
}

void FEPackage::IssueScriptMessages(FEngine* pEngine, FEObject* pObjPtr, FEScript* pScript, int tFrom, int tTo)
{
    int count = static_cast<int>(pScript->Events.GetCount());
    FEEvent* events = &pScript->Events[0];
    if (tTo < tFrom)
        return;
    if (tTo == pScript->Length)
        ++tTo;
    int index = 0;
    while (index < count && events[index].tTime < static_cast<unsigned int>(tFrom))
        ++index;
    while (index < count && events[index].tTime < static_cast<unsigned int>(tTo))
    {
        FEEvent& event = events[index];
        switch (event.Target)
        {
        case 0:
            if (event.EventID == FE_MSG_FOCUS_DEFAULT_BUTTON)
                SetCurrentButton(FindObjectByGUID(0), true);
            else
                pEngine->QueueMessage(event.EventID, pObjPtr, this, 0, 0);
            break;
        case DIALOG_MESSAGE_NOTHING_NATIVE:
            pEngine->SendMessageToGame(event.EventID, pObjPtr, this, 0);
            break;
        case FE_TARGET_CURRENT_AND_OBJECTS_NATIVE:
        case FE_TARGET_AUDIO:
        case FE_TARGET_INPUT:
            pEngine->QueueMessage(event.EventID, pObjPtr, this, reinterpret_cast<FEObject*>(event.Target), 0);
            break;
        default:
        {
            FEObject* feObject = FindObjectByGUID(event.Target);
            if (event.EventID == FE_MSG_FOCUS_DEFAULT_BUTTON)
                SetCurrentButton(FindObjectByGUID(event.Target), true);
            else if (pObjPtr)
                pEngine->QueueMessage(event.EventID, pObjPtr, this, feObject, 0);
            break;
        }
        }
        ++index;
    }
}

void FEPackage::UpdateObjectTracks(FEObject* object, FEScript* pScript)
{
    int time = pScript->CurTime;
    FEKeyTrack* track = pScript->pTracks;
    unsigned char* destination = object->pData;
    if (bExecuting)
    {
        if (track && track->LongOffset == 0)
        {
            if (track->InterpAction & FE_TRACK_INTERPOLATION_DONE)
                object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY_COLOR;
            else
                object->Flags |= FF_DIRTY_COLOR;
            FEKeyInterpFast(track, time, destination);
        }
        else
            object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY_COLOR;
        unsigned int mask = FE_TRACK_INTERPOLATION_DONE;
        if (object->GetObjData()->Col.a)
        {
            unsigned char count = static_cast<unsigned char>(pScript->TrackCount);
            for (unsigned char index = 0; index < count; ++index, ++track)
            {
                mask &= track->InterpAction;
                FEKeyInterpFast(track, time, destination + track->LongOffset * 4);
            }
        }
        if (mask)
            object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY_TRANSFORM;
        else
            object->Flags |= FF_DIRTY_TRANSFORM;
    }
    else
    {
        if (track && track->LongOffset == 0)
            FEKeyInterp(track, time, destination);
        if (object->GetObjData()->Col.a)
        {
            unsigned char count = static_cast<unsigned char>(pScript->TrackCount);
            for (unsigned char index = 0; index < count; ++index, ++track)
                FEKeyInterp(track, time, destination + track->LongOffset * 4);
        }
    }
    if (object->Flags & FE_DIRTY_INPUT_FLAGS)
        object->Flags |= FF_DIRTY;
}

void FEPackage::UpdateObject(FEObject* object, int tDeltaTicks)
{
    if (eFrameCounterOLD == eFrameCounter)
        ++objCount;
    else
    {
        objCount = 0;
        eFrameCounterOLD = eFrameCounter;
    }
    if (object->Flags & FE_DIRTY_INPUT_FLAGS)
        object->Flags |= FF_DIRTY;
    else
        object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY;
    FEScript* script = object->pCurrentScript;
    int previous = script->CurTime;
    int length = script->Length;
    script->CurTime += iTickIncrement;
    if (script->CurTime < 0)
        script->CurTime = 0;
    if (script->CurTime >= length)
    {
        if (bExecuting)
        {
            if (script->pChainTo)
            {
                UpdateObjectTracks(object, script);
                int overtime = script->CurTime - length;
                script->CurTime = 0;
                if (script->Events.GetCount())
                    IssueScriptMessages(pEnginePtr, object, script, previous, length);
                script = script->pChainTo;
                object->SetCurrentScript(script);
                script->CurTime = overtime;
                if (script->Events.GetCount())
                    IssueScriptMessages(pEnginePtr, object, script, 0, script->CurTime);
            }
            else
                switch (script->Flags & 3)
                {
                case 0:
                    if (script->Events.GetCount())
                        IssueScriptMessages(pEnginePtr, object, script, previous, length);
                    script->CurTime = script->Length + 1;
                    break;
                case 1:
                    if (length > 0)
                    {
                        if (script->Events.GetCount())
                            IssueScriptMessages(pEnginePtr, object, script, previous, length);
                        script->CurTime %= script->Length;
                        if (script->Events.GetCount())
                            IssueScriptMessages(pEnginePtr, object, script, 0, script->CurTime);
                        object->SetupMoveToTracks();
                    }
                    else
                        script->CurTime = 0;
                    break;
                case 2:
                    if (length > 0)
                        script->CurTime %= length * 2;
                    else
                        script->CurTime = 0;
                    break;
                }
        }
    }
    else if (bExecuting && script->Events.GetCount())
    {
        switch (script->Flags & 3)
        {
        case 0:
            IssueScriptMessages(pEnginePtr, object, script, previous, script->CurTime);
            break;
        case 1:
            if (script->CurTime < previous)
            {
                IssueScriptMessages(pEnginePtr, object, script, previous, length);
                IssueScriptMessages(pEnginePtr, object, script, 0, script->CurTime);
            }
            else
                IssueScriptMessages(pEnginePtr, object, script, previous, script->CurTime);
            break;
        case 2:
            if (previous < length)
            {
                if (script->CurTime < length)
                    IssueScriptMessages(pEnginePtr, object, script, previous, script->CurTime);
                else
                {
                    IssueScriptMessages(pEnginePtr, object, script, previous, length);
                    IssueScriptMessages(pEnginePtr, object, script, length, script->CurTime - length);
                }
            }
            else if (script->CurTime >= length)
                IssueScriptMessages(pEnginePtr, object, script, previous - length, script->CurTime - length);
            else
            {
                IssueScriptMessages(pEnginePtr, object, script, previous - length, 0);
                IssueScriptMessages(pEnginePtr, object, script, 0, script->CurTime);
            }
            break;
        }
    }
    if (!(bExecuting && previous == script->CurTime && previous == script->Length + 1 && !(object->Flags & FF_DIRTY_CODE_INT)))
        UpdateObjectTracks(object, script);
    switch (static_cast<int>(object->Type))
    {
    case FE_Group:
        UpdateGroup(static_cast<FEGroup*>(object), tDeltaTicks);
        break;
    case FE_List:
        static_cast<FEListBox*>(object)->Update(static_cast<float>(tDeltaTicks));
        break;
    case FE_CodeList:
        static_cast<FECodeListBox*>(object)->Update(static_cast<float>(tDeltaTicks));
        break;
    case FE_Movie:
        if (bExecuting)
            static_cast<FEMovie*>(object)->Update(tDeltaTicks);
        break;
    }
    if (bExecuting == true && previous == script->CurTime && previous == script->Length + 1 && !(object->Flags & FF_DIRTY_CODE_INT))
        object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY_TRANSFORM_AND_COLOR;
    object->Flags &= uHoldDirtyFlags | FE_KEEP_EXCEPT_DIRTY_CODE;
    if (object->Flags & FE_DIRTY_INPUT_FLAGS)
        object->Flags |= FF_DIRTY;
}
