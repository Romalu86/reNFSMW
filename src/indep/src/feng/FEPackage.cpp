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
      Controllers(0xff), OldControllers(0xff), bInputEnabled(false),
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

bool FEPackage::Startup(FEGameInterface* game)
{
    bool result = true;
    if (!game->LoadResources(this, NumRequests, pRequests))
        result = false;
    ConnectObjectResources();
    BuildMouseObjectStateList();
    return result;
}


FEMessageResponse* FEPackage::FindResponse(unsigned int id)
{
    FEMessageResponse* response = GetFirstResponse();
    while (response != 0 && response->GetMsgID() != id)
        response = response->GetNext();
    return response;
}

bool FEPackage::ForAllChildren(FEGroup* group, FEObjectCallback& callback)
{
    FEObject* object = group->GetFirstChild();
    while (object != 0) {
        if (!callback.Callback(object))
            return false;
        if (object->Type == FE_Group && !ForAllChildren(static_cast<FEGroup*>(object), callback))
            return false;
        object = object->GetNext();
    }
    return true;
}

bool FEPackage::ForAllObjects(FEObjectCallback& callback)
{
    FEObject* object = GetFirstObject();
    while (object != 0) {
        if (!callback.Callback(object))
            return false;
        if (object->Type == FE_Group && !ForAllChildren(static_cast<FEGroup*>(object), callback))
            return false;
        object = object->GetNext();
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

FEObject* FEPackage::FindObjectByHash(unsigned int hash)
{
    FEFindByHash find;
    find.Hash = hash;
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

void FEPackage::SetNumLibraryRefs(unsigned int count)
{
    if (count == 0) {
        if (pLibRefs != 0) delete[] pLibRefs;
        pLibRefs = 0;
        return;
    }
    FELibraryRef* refs = new FELibraryRef[count];
    unsigned int copyCount = count;
    if (count > NumLibRefs)
        copyCount = NumLibRefs;
    if (copyCount != 0)
        std::memcpy(refs, pLibRefs, copyCount * sizeof(FELibraryRef));
    if (pLibRefs != 0) delete[] pLibRefs;
    NumLibRefs = count;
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


// Original FEPackage.cpp callback classes, with compiler-generated special members.
class ResourceConnector : public FEObjectCallback
{
public:
    FEPackage* pPack;
    FEResourceRequest** pReqList;
    void ConnectListBoxResources(FEListBox* list);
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
unsigned int FEPackage::uHoldDirtyFlags = 0xFFFFFFFFu;
void FEKeyInterp(FEKeyTrack*, int, void*);
void FEKeyInterpFast(FEKeyTrack*, int, void*);

// PC 005B8470 | PS2 Callback__18PackageInitStateCBP8FEObject
bool PackageInitStateCB::Callback(FEObject* pObj)
{
    FEScript* pScript = pObj->GetFirstScript();
    while (pScript && pScript->ID != 0x001744B3u)
        pScript = pScript->GetNext();
    pObj->SetCurrentScript(pScript);
    pObj->pCurrentScript->CurTime = 0;
    pObj->Flags |= 0x03C00000;
    return true;
}

// PC 005B8510 | PS2 InitializePackage__9FEPackage
bool FEPackage::InitializePackage()
{
    PackageInitStateCB callback;
    return ForAllObjects(callback);
}

// PC 005B8610 | PS2 SetCurrentButton__9FEPackageP8FEObjectb
void FEPackage::SetCurrentButton(FEObject* object, bool sendMessages)
{
    if (sendMessages)
    {
        if (pCurrentButton)
        {
            pEnginePtr->QueueMessage(0x55D1E635, 0, this, pCurrentButton, 0);
            pEnginePtr->QueueMessage(0x55D1E635, pCurrentButton, this, reinterpret_cast<FEObject*>(-5), 0);
        }
        if (object)
        {
            pEnginePtr->QueueMessage(0xABC08912, 0, this, object, 0);
            pEnginePtr->QueueMessage(0xABC08912, object, this, reinterpret_cast<FEObject*>(-5), 0);
        }
    }
    pCurrentButton = object;
}

// PC 005B86E0 | PS2 ConnectListBoxResources__17ResourceConnectorP9FEListBox
void ResourceConnector::ConnectListBoxResources(FEListBox* list)
{
    list->SetCurrentColumn(0);
    list->SetCurrentRow(0);
    unsigned int columns = list->GetNumColumns();
    unsigned int rows = list->GetNumRows();
    for (unsigned int row = 0; row < rows; ++row)
        for (unsigned int column = 0; column < columns; ++column)
        {
            unsigned int index = list->GetCurrentCellData()->stResource.ResourceIndex;
            if (index != 0xFFFFFFFF)
                list->SetCellResource((*pReqList)[index].Handle, (*pReqList)[index].UserParam, index);
            else
                list->SetCellResource(0, 0, 0xFFFFFFFF);
            list->IncrementCellByColumn();
        }
}

// PC 005BC670 | PS2 Callback__17ResourceConnectorP8FEObject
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
        if (object->ResourceIndex != 0xFFFF)
        {
            object->UserParam = (*pReqList)[object->ResourceIndex].UserParam;
            object->Handle = (*pReqList)[object->ResourceIndex].Handle;
        }
        break;
    }
    return true;
}

// PC 005B87E0 | PS2 ConnectObjectResources__9FEPackage
void FEPackage::ConnectObjectResources()
{
    ResourceConnector callback;
    callback.pPack = this;
    callback.pReqList = &pRequests;
    ForAllObjects(callback);
}

// PC 005B1A90 | PS2 __18FEObjectMouseState
FEObjectMouseState::FEObjectMouseState()
{
    pObject = 0;
    Offset.v = 0.0f;
    Offset.h = 0.0f;
    Flags = 0;
}

// PC 005B1AB0 | PS2 _$_18FEObjectMouseState
FEObjectMouseState::~FEObjectMouseState()
{}

// PC 005B1AD0 | PS2 Callback__23MouseStateObjectCounterP8FEObject
bool MouseStateObjectCounter::Callback(FEObject* object)
{
    if (object->Flags & 0x00020000)
        ++NumMouseObjects;
    return true;
}

// PC 005B88D0 | PS2 Callback__22MouseStateArrayBuilderP8FEObject
bool MouseStateArrayBuilder::Callback(FEObject* object)
{
    if (object->Flags & 0x00020000)
        pPack->AddMouseObjectState(object);
    return true;
}

// PC 005B85F0 | PS2 Callback__28MouseStateArrayOffsetUpdaterP8FEObject
bool MouseStateArrayOffsetUpdater::Callback(FEObject* object)
{
    if (object->Flags & 0x00020000)
        pPack->UpdateMouseObjectOffsets(object);
    return true;
}

// PC 005B88F0 | PS2 BuildMouseObjectStateList__9FEPackage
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

// PC 005B1B60 | PS2 OffsetCalculatron__FUiP8FEObjectR7FEPoint
#pragma optimize("s", on)
#pragma auto_inline(off)
bool OffsetCalculatron(unsigned int hash, FEObject* object, FEPoint& offset)
{
    if (hash == object->NameHash)
    {
        offset.h += object->GetObjData()->Pos.x;
        offset.v += object->GetObjData()->Pos.y;
        return true;
    }
    if (object->Type == FE_Group)
    {
        FEGroup* group = static_cast<FEGroup*>(object);
        if (group->FindChildRecursive(hash))
        {
            offset.h += object->GetObjData()->Pos.x;
            offset.v += object->GetObjData()->Pos.y;
            for (FEObject* child = group->GetFirstChild(); child; child = child->GetNext())
                OffsetCalculatron(hash, child, offset);
            return true;
        }
    }
    return false;
}
#pragma auto_inline(on)
#pragma optimize("", on)

// PC 005B1BE0 | PS2 AddMouseObjectState__9FEPackageP8FEObject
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

// PC 005B1CE0 | PS2 UpdateMouseObjectOffsets__9FEPackageP8FEObject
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

// PC 005B1670 | PS2 UpdateGroup__9FEPackageP7FEGroupi
void FEPackage::UpdateGroup(FEGroup* group, int delta)
{
    for (FEObject* child = group->GetFirstChild(); child; child = child->GetNext())
    {
        UpdateObject(child, delta);
        child->Flags |= group->Flags & 0x03C00000;
    }
}

// PC 005C1B30 | PS2 Update__9FEPackageP7FEnginei
void FEPackage::Update(FEngine* engine, int delta)
{
    pEnginePtr = engine;
    iTickIncrement = delta;
    for (FEObject* object = GetFirstObject(); object; object = object->GetNext())
        UpdateObject(object, delta);
    if (NumMouseObjects > 0)
    {
        NumMouseObjectsCounter = 0;
        MouseStateArrayOffsetUpdater updater;
        updater.pPack = this;
        ForAllObjects(updater);
    }
}

// PC 005BC530 | PS2 IssueScriptMessages__9FEPackageP7FEngineP8FEObjectP8FEScriptii
void FEPackage::IssueScriptMessages(FEngine* engine, FEObject* object, FEScript* script, int from, int to)
{
    int count = static_cast<int>(script->Events.GetCount());
    FEEvent* events = &script->Events[0];
    if (to < from)
        return;
    if (to == script->Length)
        ++to;
    int index = 0;
    while (index < count && events[index].tTime < static_cast<unsigned int>(from))
        ++index;
    while (index < count && events[index].tTime < static_cast<unsigned int>(to))
    {
        FEEvent& event = events[index];
        switch (event.Target)
        {
        case 0:
            if (event.EventID == 0x1B3909AA)
                SetCurrentButton(FindObjectByGUID(0), true);
            else
                engine->QueueMessage(event.EventID, object, this, 0, 0);
            break;
        case 0xFFFFFFFF:
            engine->SendMessageToGame(event.EventID, object, this, 0);
            break;
        case 0xFFFFFFFC:
        case 0xFFFFFFFB:
        case 0xFFFFFFFA:
            engine->QueueMessage(event.EventID, object, this, reinterpret_cast<FEObject*>(event.Target), 0);
            break;
        default:
        {
            FEObject* target = FindObjectByGUID(event.Target);
            if (event.EventID == 0x1B3909AA)
                SetCurrentButton(FindObjectByGUID(event.Target), true);
            else if (object)
                engine->QueueMessage(event.EventID, object, this, target, 0);
            break;
        }
        }
        ++index;
    }
}

// PC 005BEC90 | PS2 UpdateObjectTracks__9FEPackageP8FEObjectP8FEScript
void FEPackage::UpdateObjectTracks(FEObject* object, FEScript* script)
{
    int time = script->CurTime;
    FEKeyTrack* track = script->pTracks;
    unsigned char* destination = object->pData;
    if (bExecuting)
    {
        if (track && track->LongOffset == 0)
        {
            if (track->InterpAction & 0x80)
                object->Flags &= uHoldDirtyFlags | 0xFF7FFFFF;
            else
                object->Flags |= 0x00800000;
            FEKeyInterpFast(track, time, destination);
        }
        else
            object->Flags &= uHoldDirtyFlags | 0xFF7FFFFF;
        unsigned int mask = 0x80;
        if (object->GetObjData()->Col.a)
        {
            unsigned char count = static_cast<unsigned char>(script->TrackCount);
            for (unsigned char index = 0; index < count; ++index, ++track)
            {
                mask &= track->InterpAction;
                FEKeyInterpFast(track, time, destination + track->LongOffset * 4);
            }
        }
        if (mask)
            object->Flags &= uHoldDirtyFlags | 0xFEFFFFFF;
        else
            object->Flags |= 0x01000000;
    }
    else
    {
        if (track && track->LongOffset == 0)
            FEKeyInterp(track, time, destination);
        if (object->GetObjData()->Col.a)
        {
            unsigned char count = static_cast<unsigned char>(script->TrackCount);
            for (unsigned char index = 0; index < count; ++index, ++track)
                FEKeyInterp(track, time, destination + track->LongOffset * 4);
        }
    }
    if (object->Flags & 0x01C00000)
        object->Flags |= 0x02000000;
}

// PC 005C17E0 | PS2 UpdateObject__9FEPackageP8FEObjecti
void FEPackage::UpdateObject(FEObject* object, int delta)
{
    if (eFrameCounterOLD == eFrameCounter)
        ++objCount;
    else
    {
        objCount = 0;
        eFrameCounterOLD = eFrameCounter;
    }
    if (object->Flags & 0x01C00000)
        object->Flags |= 0x02000000;
    else
        object->Flags &= uHoldDirtyFlags | 0xFDFFFFFF;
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
    if (!(bExecuting && previous == script->CurTime && previous == script->Length + 1 && !(object->Flags & 0x00400000)))
        UpdateObjectTracks(object, script);
    switch (static_cast<int>(object->Type))
    {
    case FE_Group:
        UpdateGroup(static_cast<FEGroup*>(object), delta);
        break;
    case FE_List:
        static_cast<FEListBox*>(object)->Update(static_cast<float>(delta));
        break;
    case FE_CodeList:
        static_cast<FECodeListBox*>(object)->Update(static_cast<float>(delta));
        break;
    case FE_Movie:
        if (bExecuting)
            static_cast<FEMovie*>(object)->Update(delta);
        break;
    }
    if (bExecuting == true && previous == script->CurTime && previous == script->Length + 1 && !(object->Flags & 0x00400000))
        object->Flags &= uHoldDirtyFlags | 0xFE7FFFFF;
    object->Flags &= uHoldDirtyFlags | 0xFFBFFFFF;
    if (object->Flags & 0x01C00000)
        object->Flags |= 0x02000000;
}
