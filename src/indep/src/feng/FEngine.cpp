#include "../Identifiers/FrontEndFlags.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "FEGroup.h"
#include "FEPackageReader.h"
#include <cstdio>
#include "FEMessageResponse.h"
#include "FEMessageNode.h"
#include "FECodeListBox.h"
#include "FEListBox.h"
#include "FEGameInterface.h"
#include "FEObjectCallback.h"
#include "FEngine.h"
#include "FEngStandard.h"

unsigned int FEngine::SysGUID=1;

FEngine::FEngine()
{
    bExecuting=true;
    bRenderedRecently=false;
    NumJoyPads=0;
    pJoyPad=0;
    FastRepCache=0;
    FastRep=0;
    WrapMode=Wrap_None;
    bMouseActive=false;
    bErrorScreenMode=false;
    bDebugMessages=false;
    bLoadObjectNames=true;
    bLoadScriptNames=true;
    FEngMemSet(HeldButtons,0,sizeof(HeldButtons));
    CurrentPackageRecordIndex=0;
    FEngMemSet(RecordedPackageNames,0,sizeof(RecordedPackageNames));
    NextButtonRecordIndex=0;
    FEngMemSet(RecordedPackageButtons,0,sizeof(RecordedPackageButtons));
    TypeLib.Startup();
}
void FEngine::SetNumJoyPads(unsigned char count)
{
    delete[] pJoyPad;
    if (count) pJoyPad=new FEJoyPad[count];
    NumJoyPads=count;
    FEngMemSet(HoldDecrement,0,sizeof(HoldDecrement));
}
FEPackageCommand* FEngine::FindQueuedNodeWithControl()
{
    FEPackageCommand* node=static_cast<FEPackageCommand*>(PackageCommands.GetTail());
    while (node)
    {
        if (node->iCommand&2) return node;
        node=static_cast<FEPackageCommand*>(node->GetPrev());
    }
    return 0;
}
void FEngine::RecordLastPackageButton(unsigned int packageHash,unsigned int buttonGUID)
{
    for (int i=0;i<32;++i)
        if (RecordedPackageButtons[i].PackageHash==packageHash)
            RecordedPackageButtons[i].PackageHash=0;
    RecordedPackageButtons[NextButtonRecordIndex].PackageHash=packageHash;
    RecordedPackageButtons[NextButtonRecordIndex].ButtonGUID=buttonGUID;
    NextButtonRecordIndex=(NextButtonRecordIndex+1)%32;
}
unsigned int FEngine::RecallLastPackageButton(unsigned int packageHash)
{
    for (int i=0;i<32;++i)
        if (RecordedPackageButtons[i].PackageHash==packageHash)
            return RecordedPackageButtons[i].ButtonGUID;
    return 0;
}
bool FEngine::RecordPackageMarker(const char* pPackageName)
{
    if (CurrentPackageRecordIndex==16) return false;
    FEngStrCpy(RecordedPackageNames[CurrentPackageRecordIndex++],pPackageName);
    return true;
}
const char* FEngine::RecallPackageMarker()
{
    if (CurrentPackageRecordIndex==0) return 0;
    return RecordedPackageNames[--CurrentPackageRecordIndex];
}
void FEngine::ClearPackageMarkers()
{
    for (int i=0;i<16;++i) RecordedPackageNames[i][0]=0;
    CurrentPackageRecordIndex=0;
}
void FEngine::QueuePackageSwitch(const char* pPackageName,unsigned int controlMask)
{
    QueuePackageCommand(3,controlMask,pPackageName);
}
void FEngine::QueuePackagePop()
{
    QueuePackageCommand(1,0,0);
}

void FEngine::SetExecution(bool bProcessEverything)
{ bExecuting=bProcessEverything; for(FEPackage* pPackage=PackList.GetFirstPackage();pPackage;pPackage=pPackage->GetNext()) pPackage->SetExecute(bExecuting); }

void FEngine::SetProcessInput(FEPackage* package,bool bProcess)
{ if(package) package->SetInputEnabled(bProcess); }

FEPackage* FEngine::GetFirstLibrary() const
{ return static_cast<FEPackage*>(LibraryList.GetHead()); }

#pragma optimize("y", off)
FEPackage* FEngine::FindLibraryPackage(unsigned int NameHash) const
{ for(FEPackage* currentPackage=GetFirstLibrary();currentPackage;currentPackage=currentPackage->GetNext()) if(FEHashUpper(currentPackage->GetFilename()+2)==NameHash) return currentPackage; return 0; }
#pragma optimize("", on)

void FEngine::SendMessageToGame(unsigned int MsgID,FEObject* pFrom,FEPackage* pFromPackage,unsigned int uControlMask)
{ pInterface->NotificationMessage(MsgID,pFrom,uControlMask,reinterpret_cast<unsigned int>(pFromPackage)); }

FEPackage* FEngine::FindPackageWithControl()
{ for(FEPackage* package=PackList.GetLastPackage();package;package=package->GetPrev()) if(package->GetControlMask()) return package; return 0; }

int FEngine::GetNumPackagesBelowPriority(unsigned char priority)
{
 int count=0;
 for(FEPackage* package=PackList.GetFirstPackage();package;package=package->GetNext()) if(package->GetPriority()<priority) ++count;
 for(FEPackageCommand* pNode=static_cast<FEPackageCommand*>(PackageCommands.GetHead());pNode;pNode=static_cast<FEPackageCommand*>(pNode->GetNext()))
 {
  if(count==0&&(pNode->iCommand&3)) count=1;
  else if(pNode->iCommand&2) ++count;
  else if(pNode->iCommand&1) --count;
 }
 return count;
}

void FEngine::AddToIdleList(FEPackage* pPack)
{ IdleList.InsertAfter(IdleList.GetTail(), pPack); }

FEPackage* FEngine::FindIdlePackage(const char* pName) const
{
    FENode* first = IdleList.GetHead();
    return static_cast<FEPackage*>(IdleList.FindNode(pName, first));
}

void FEngine::AddToLibraryList(FEPackage* pPack)
{ LibraryList.InsertAfter(LibraryList.GetTail(), pPack); }

void FEngine::RemoveFromLibraryList(FEPackage* pPack)
{ LibraryList.Unlink(pPack); }

bool FEngine::ForAllObjects(FEObjectCallback& Callback)
{ for(FEPackage* pPack=PackList.GetFirstPackage();pPack;pPack=pPack->GetNext()) if(!pPack->ForAllObjects(Callback)) return false; return true; }

bool FEngine::ProcessListBoxResponses(FEObject* object,FEPackage* package ,unsigned int message)
{
 switch(message)
 {
 case FE_KEY_SCROLL_DOWN: static_cast<FEListBox*>(object)->ScrollSelection(0,1); return true;
 case FE_KEY_SCROLL_RIGHT: static_cast<FEListBox*>(object)->ScrollSelection(1,0); return true;
 case FE_KEY_SCROLL_LEFT: static_cast<FEListBox*>(object)->ScrollSelection(-1,0); return true;
 case FE_KEY_SCROLL_UP: static_cast<FEListBox*>(object)->ScrollSelection(0,-1); return true;
 default: return false;
 }
}

bool FEngine::ProcessCodeListBoxResponses(FEObject* object,FEPackage* package ,unsigned int message)
{
 switch(message)
 {
 case FE_KEY_SCROLL_DOWN: static_cast<FECodeListBox*>(object)->ScrollSelection(0,1); return true;
 case FE_KEY_SCROLL_RIGHT: static_cast<FECodeListBox*>(object)->ScrollSelection(1,0); return true;
 case FE_KEY_SCROLL_LEFT: static_cast<FECodeListBox*>(object)->ScrollSelection(-1,0); return true;
 case FE_KEY_SCROLL_UP: static_cast<FECodeListBox*>(object)->ScrollSelection(0,-1); return true;
 default: return false;
 }
}

void FEngine::UnloadLibraryPackage(FEPackage* pLibPack)
{
 if(!pInterface->UnloadUnreferencedLibrary(pLibPack)) return;
 RemoveFromLibraryList(pLibPack);
 bool remove=pInterface?pInterface->PackageWillUnload(pLibPack):true;
 pLibPack->Shutdown(pInterface);
 if(remove&&pLibPack) delete pLibPack;
}

void FEngine::QueueMessage(unsigned int message, FEObject* pFrom, FEPackage* package, FEObject* pTo, unsigned int control)
{
    FEMessageNode* node = new FEMessageNode;
    node->MsgID = message;
    node->pMsgFrom = pFrom;
    node->pFromPackage = package;
    node->pMsgTarget = pTo;
    node->ControlMask = control;
    if (bDebugMessages)
        pInterface->DebugMessageQueued(message, pFrom, package, pTo, control);
    MsgQ.InsertAfter(MsgQ.GetTail(), node);
}

void FEngine::QueuePackageCommand(int command, unsigned int ControlMask, const char* pPackageName)
{
    FEPackage* package = FindPackageWithControl();
    FEPackageCommand* node = new FEPackageCommand;
    node->iCommand = 0;
    node->uControlMask = 0;
    node->pPackage = package;
    if (package)
    {
        node->uControlMask = ControlMask ? ControlMask : package->GetControlMask();
        package->SetOldControlMask(package->GetControlMask());
        package->SetControlMask(0);
    }
    else
    {
        FEPackageCommand* previous = FindQueuedNodeWithControl();
        node->uControlMask = ControlMask ? ControlMask : (previous ? previous->uControlMask : FE_MSG_ALL_PLAYERS);
    }
    node->iCommand = command;
    node->SetName(pPackageName);
    PackageCommands.AddTail(node);
}

void FEngine::QueuePackageUserTransfer(FEPackage* pFrom, bool bToChild, unsigned int ControlMask)
{
    std::printf("If you get this, come see Gary or Lolley!\n");
    FEPackageCommand* node = new FEPackageCommand;
    node->iCommand = 0;
    node->uControlMask = 0;
    node->pPackage = pFrom;
    node->uControlMask = pFrom->GetControlMask() & ControlMask;
    node->iCommand = bToChild ? 8 : 4;
    PackageCommands.AddTail(node);
}

void FEngine::SetInitialState()
{
    PackageInitStateCB callback;
    ForAllObjects(callback);
    for (unsigned char index = 0; index < NumJoyPads; ++index)
        pJoyPad[index].Reset();
    if (bMouseActive)
        Mouse.Reset();
}

bool FEngine::UnloadPackage(FEPackage* package)
{
    FEPackage* found = PackList.GetFirstPackage();
    while (found && found != package)
        found = found->GetNext();
    if (!found)
        return false;
    const bool remove = pInterface ? pInterface->PackageWillUnload(found) : true;
    PackList.RemovePackage(package);
    FEPackageCommand* command = static_cast<FEPackageCommand*>(PackageCommands.GetHead());
    while (command)
    {
        FEPackageCommand* next = static_cast<FEPackageCommand*>(command->GetNext());
        if (command->pPackage == package)
        {
            PackageCommands.RemNode(command);
            delete command;
        }
        command = next;
    }
    if (found->UsesIdleList())
    {
        AddToIdleList(package);
        return true;
    }
    for (FENode* reference = found->GetLibraryList().GetHead(); reference; reference = reference->GetNext())
    {
        FEPackage* library = FindLibraryPackage(reference->GetNameHash());
        if (library)
        {
            const int priority = library->GetPriority() - 1;
            if (priority <= 0)
                UnloadLibraryPackage(library);
            else
                library->SetPriority(priority);
        }
    }
    found->Shutdown(pInterface);
    if (remove)
        delete found;
    return true;
}

void FEngine::ProcessObjectMessage(FEObject* pObj, FEPackage* pPack, unsigned int MsgID, unsigned int ControlMask)
{
    if (pObj->Type == 4 && ProcessListBoxResponses(pObj, pPack, MsgID))
        return;
    if (pObj->Type == 6 && ProcessCodeListBoxResponses(pObj, pPack, MsgID))
        return;
    FEMessageResponse* response = pObj->GetFirstResponse();
    while (response && response->GetMsgID() != MsgID)
        response = response->GetNext();
    FEMessageResponse* pRespList = response;
    if (pRespList)
        ProcessResponses(pRespList, pObj, pPack, ControlMask);
}

void FEngine::ProcessGlobalMessage(FEPackage* pPack, unsigned int MsgID, unsigned int ControlMask)
{
    FEMessageResponse* response = pPack->GetFirstResponse();
    while (response && response->GetMsgID() != MsgID)
        response = response->GetNext();
    FEMessageResponse* pRespList = response;
    if (pRespList)
        ProcessResponses(pRespList, 0, pPack, ControlMask);
}

#pragma optimize("s", on)
#pragma auto_inline(off)
FEPackage* FEngine::LoadPackage(const void* pPackageData, bool bLoadAsLibrary)
{
    FEPackageReader reader;
    return reader.Load(pPackageData, pInterface, this, bLoadObjectNames, bLoadScriptNames, bLoadAsLibrary);
}
#pragma auto_inline(on)
#pragma optimize("", on)

FEPackage* FEngine::GetFirstIdle() const
{
    return static_cast<FEPackage*>(IdleList.GetHead());
}

void FEngine::RemoveFromIdleList(FEPackage* pPack)
{
    IdleList.Unlink(pPack);
}

FEPackage* FEngine::FindLibraryPackage(const char* pFilename) const
{
    if (pFilename[1] == ':')
        pFilename += 2;
    return FindLibraryPackage(FEHashUpper(pFilename));
}

FEPackage* FEngine::FindLibraryPackage(FEPackage* pPack) const
{
    for (FEPackage* fePackage = static_cast<FEPackage*>(LibraryList.GetHead()); fePackage; fePackage = fePackage->GetNext())
        if (fePackage == pPack) return fePackage;
    return 0;
}

void FEngine::ProcessMouseForPackage(FEPackage* pPackage)
{
    unsigned int control = pPackage->GetControlMask();
    if (!control || !(control & 1) || !pPackage->IsInputEnabled())
        return;
    float x = static_cast<float>(Mouse.GetXPos());
    float y = static_cast<float>(Mouse.GetYPos());
    FEObjectMouseState* states = pPackage->GetMouseObjectStates();
    int count = pPackage->GetNumMouseObjects();
    for (int index = 0; index < count; ++index)
        UpdateMouseState(pPackage, &states[index], x, y);
}

void FEngine::Update(const int tDeltaTicks, unsigned int lock )
{
    if (bDebugMessages)
        pInterface->DebugMessageBeginUpdate();
    if (bExecuting)
    {
        PadHoldRegistered = 0;
        if (bMouseActive)
        {
            FEMouseInfo info;
            pInterface->GetMouseInfo(info);
            Mouse.Update(info, tDeltaTicks);
        }
        for (unsigned char index = 0; index < NumJoyPads; ++index)
            pJoyPad[index].Update(pInterface->GetJoyPadMask(index), tDeltaTicks);
        for (FEPackage* package = PackList.GetFirstPackage(); package; package = package->GetNext())
        {
            if (package->IsInputEnabled() && (!bErrorScreenMode || package->IsErrorScreen()))
            {
                ProcessPadsForPackage(package);
                if (bMouseActive)
                    ProcessMouseForPackage(package);
            }
        }
        unsigned int mask = 1;
        for (unsigned int index = 0; index < 19; ++index)
        {
            if (PadHoldRegistered & mask)
                for (unsigned char pad = 0; pad < NumJoyPads; ++pad)
                    pJoyPad[pad].DecrementHold(mask, HoldDecrement[index]);
            HoldDecrement[index] = 0;
            mask <<= 1;
        }
        FastRep = FastRepCache;
    }
    if (bExecuting)
    {
        FEPackage::uHoldDirtyFlags = bRenderedRecently ? 0 : FE_HOLD_ALL_DIRTY_FLAGS;
        FEPackage* package = PackList.GetFirstPackage();
        while (package)
        {
            FEPackage* next = package->GetNext();
            if (!bErrorScreenMode || package->IsErrorScreen())
                package->Update(this, tDeltaTicks);
            package = next;
        }
        ProcessMessageQueue();
        if (!bErrorScreenMode)
            ProcessPackageCommands();
        if (MsgQ.GetHead())
            ProcessMessageQueue();
        bRenderedRecently = false;
    }
    else
        for (FEPackage* package = PackList.GetFirstPackage(); package; package = package->GetNext())
            if (!bErrorScreenMode || package->IsErrorScreen())
                package->Update(this, tDeltaTicks);
    if (bDebugMessages)
        pInterface->DebugMessageEndUpdate();
}

void FEngine::RenderObject(FEObject* pObj, FEMatrix4& stView, unsigned short uContext)
{
    FEObjData* data = pObj->GetObjData();
    if (data->Col.a == 0)
        return;
    FEVector3 position(data->Pivot.x, data->Pivot.y, data->Pivot.z);
    position += data->Pos;
    FEVector3 transformed;
    FEMultMatrix(&transformed, &stView, &position);
    pObj->RenderContext = uContext;
    if (!(transformed.z <= 0.0f))
        Sorter.AddObject(pObj, transformed.z);
}

void FEngine::RenderGroup(FEGroup* pGroup, FEMatrix4& stParent, FEMatrix4& stView, unsigned short uContext)
{
    FEMatrix4 local;
    FEMatrix4 stContext;
    FEMatrix4 stContextView;
    FEVector3 stOffset;
    FEVector3 pivot;
    FEObjData* pData = pGroup->GetObjData();
    if (pData->Col.a == 0)
        return;
    if (!bExecuting && (pGroup->Flags & FF_HIDE_IN_EDIT))
        return;
    pData->Rot.GetMatrix(&local);
    pivot.x = pData->Pivot.x * -1.0f;
    pivot.y = pData->Pivot.y * -1.0f;
    pivot.z = pData->Pivot.z * -1.0f;
    FEMultMatrix(&stOffset, &local, &pivot);
    local.m41 = (stOffset.x + pData->Pos.x) + pData->Pivot.x;
    local.m42 = (pData->Pos.y + pData->Pivot.y) + stOffset.y;
    local.m43 = (pData->Pos.z + pData->Pivot.z) + stOffset.z;
    FEMultMatrix(&stContext, &local, &stParent);
    FEMultMatrix(&stContextView, &stContext, &stView);
    ++uGroupContext;
    unsigned short localContext = uGroupContext;
    pGroup->RenderContext = uContext;
    pInterface->GenerateRenderContext(localContext, pGroup);
    for (FEObject* child = pGroup->GetFirstChild(); child; child = child->GetNext())
    {
        if (child->Type == FE_Group)
            RenderGroup(static_cast<FEGroup*>(child), stContext, stView, localContext);
        else
            RenderObject(child, stContextView, localContext);
    }
}

void FEngine::Render()
{
    FEMatrix4 view;
    FEMatrix4 parent;
    parent.Identify();
    pInterface->GetViewTransformation(&view);
    FEPackage* packages[32];
    int count = 0;
    for (FEPackage* package = PackList.GetFirstPackage(); package; package = package->GetNext())
        packages[count++] = package;
    for (int i = 0; i < count; ++i)
        PackList.RemovePackage(packages[i]);
    for (int i = 0; i < count; ++i)
        PackList.AddPackage(packages[i]);
    uGroupContext = 0;
    for (FEPackage* package = PackList.GetFirstPackage(); package; package = package->GetNext())
    {
        pInterface->BeginPackageRendering(package);
        Sorter.Zero();
        for (FEObject* feObject = package->GetFirstObject(); feObject; feObject = feObject->GetNext())
        {
            if (feObject->Type == FE_Group)
                RenderGroup(static_cast<FEGroup*>(feObject), parent, view, 0);
            else
                RenderObject(feObject, view, 0);
        }
        Sorter.SortObjects();
        pInterface->RenderObjectList(reinterpret_cast<FEObjectListEntry*>(Sorter.GetListPtr()), Sorter.GetNumObjects());
        pInterface->EndPackageRendering(package);
    }
    bRenderedRecently = bExecuting;
}

void FEngGetCenter(FEObject* object, float& x, float& y);

void FEngine::UpdateMouseState(FEPackage* pkg, FEObjectMouseState* state, float mx, float my)
{
    FEObject* feObject = state->pObject;
    if (feObject && (feObject->Flags & FE_IGNORED_BUTTON_FLAGS) == FE_IGNORED_BUTTON_FLAGS)
        return;
    float objectX, objectY;
    FEngGetCenter(feObject, objectX, objectY);
    bool over = pInterface->DoesPointTouchObject(mx - (state->Offset.h - objectX),
                                                my - (state->Offset.v - objectY), feObject);
    bool left = Mouse.IsDown(1);
    bool right = Mouse.IsDown(2);
    bool wasOver = state->GetBit(1);
    bool wasLeft = state->GetBit(2);
    bool wasRight = state->GetBit(4);
    if (over)
        cFEng::Get()->QueuePackageMessage(wasOver ? FE_MSG_MOUSE_OVER : FE_MSG_MOUSE_ENTER, pkg->GetName(), feObject);
    else if (wasOver)
        cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_EXIT, pkg->GetName(), feObject);
    if (left)
    {
        if (wasLeft)
            cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_LEFT_HELD, pkg->GetName(), feObject);
        else if (over)
            cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_LEFT_DOWN, pkg->GetName(), feObject);
    }
    else if (wasLeft && over)
        cFEng::Get()->QueuePackageMessage(FE_KEY_HANDLE_MOUSE_OBJECT, pkg->GetName(), feObject);
    if (right)
    {
        if (wasRight)
            cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_RIGHT_HELD, pkg->GetName(), feObject);
        else if (over)
            cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_RIGHT_DOWN, pkg->GetName(), feObject);
    }
    else if (wasRight && over)
        cFEng::Get()->QueuePackageMessage(FE_MSG_MOUSE_RIGHT_UP, pkg->GetName(), feObject);
    state->SetBit(1, over);
    state->SetBit(2, left);
    state->SetBit(4, right);
}

FEPackage* FEngine::PushPackage(const char* pPackageName, const unsigned char Level, const unsigned int ControlMask)
{
    FEPackage *pPack = FindIdlePackage(pPackageName);
    bool bDeleteBlock;
    unsigned char *pBlockStart;
    if (pPack == 0) {
        signed char length = static_cast<signed char>(FEngStrLen(pPackageName));
        char *s = const_cast<char *>(pPackageName + length - 1);
        while (*s != '/' && *s != '\\' && length > 0) {
            s--;
            length--;
        }
        if (length != 0) {
            s++;
        }
        pPack = FindIdlePackage(s);
    }
    if (pPack != 0) {
        PackageInitStateCB InitCB;
        pPack->SetUseIdleList(true);
        pPack->ForAllObjects(InitCB);
        IdleList.RemNode(pPack);
    } else {
        unsigned char *pData = pInterface->GetPackageData(pPackageName, &pBlockStart, bDeleteBlock);
        if (pData == 0) {
            return 0;
        }
        pPack = LoadPackage(pData, false);
        if (bDeleteBlock) {
            delete[] pBlockStart;
        }
        if (pPack == 0) {
            return 0;
        }
    }
    pPack->SetControlMask(ControlMask);
    pPack->SetPriority(Level);
    pPack->SetExecute(bExecuting);
    if (pInterface != 0) {
        pInterface->PackageWasLoaded(pPack);
    }
    PackList.AddPackage(pPack);
    return pPack;
}

void FEngine::ProcessMessageQueue()
{
    FEMessageNode *pNode = static_cast<FEMessageNode *>(MsgQ.RemHead());
    FEPackage *pPack;
    while (pNode != 0) {
        if (bDebugMessages) {
            pInterface->DebugMessageProcessed(pNode->MsgID, pNode->pMsgTarget, pNode->pMsgFrom, pNode->pFromPackage, pNode->ControlMask);
        }
        switch (reinterpret_cast<unsigned int>(pNode->pMsgTarget)) {
            case 0: {
                pPack = PackList.GetFirstPackage();
                while (pPack != 0) {
                    ProcessGlobalMessage(pPack, pNode->MsgID, pNode->ControlMask);
                    FEMsgTargetList *pTargList = pPack->GetMessageTargets(pNode->MsgID);
                    if (pTargList != 0) {
                        unsigned int i = 0;
                        unsigned int MsgID = pNode->MsgID;
                        unsigned int Count = pTargList->GetCount();
                        while (i < Count) {
                            ProcessObjectMessage(pTargList->GetTarget(i), pPack, MsgID, pNode->ControlMask);
                            i++;
                        }
                    }
                    pPack = pPack->GetNext();
                }
                break;
            }
            case DIALOG_MESSAGE_NOTHING_NATIVE:
                pInterface->NotificationMessage(pNode->MsgID, pNode->pMsgFrom, pNode->ControlMask, reinterpret_cast<unsigned int>(pNode->pFromPackage));
                break;
            case FE_TARGET_ALL_PACKAGES:
                pPack = PackList.GetFirstPackage();
                while (pPack != 0) {
                    ProcessGlobalMessage(pPack, pNode->MsgID, pNode->ControlMask);
                    pPack = pPack->GetNext();
                }
                break;
            case FE_TARGET_CURRENT_PACKAGE:
                ProcessGlobalMessage(pNode->pFromPackage, pNode->MsgID, pNode->ControlMask);
                break;
            case FE_TARGET_CURRENT_AND_OBJECTS_NATIVE: {
                pPack = PackList.GetFirstPackage();
                while ((pPack != 0) && pPack != pNode->pFromPackage) {
                    pPack = pPack->GetNext();
                }
                if (pPack != 0) {
                    ProcessGlobalMessage(pPack, pNode->MsgID, pNode->ControlMask);
                    FEMsgTargetList *pTargList = pPack->GetMessageTargets(pNode->MsgID);
                    if (pTargList != 0) {
                        unsigned int i = 0;
                        unsigned int MsgID = pNode->MsgID;
                        unsigned int Count = pTargList->GetCount();
                        while (i < Count) {
                            ProcessObjectMessage(pTargList->GetTarget(i), pPack, MsgID, pNode->ControlMask);
                            i++;
                        }
                    }
                }
                break;
            }
            case FE_TARGET_AUDIO:
                pInterface->NotifySoundMessage(pNode->MsgID, pNode->pMsgFrom, pNode->ControlMask, reinterpret_cast<unsigned int>(pNode->pFromPackage));
                break;
            case FE_TARGET_INPUT: {
                switch (pNode->MsgID) {
                    case FE_MSG_SUSPEND_INPUT:
                        SetProcessInput(pNode->pFromPackage, false);
                        break;
                    case FE_MSG_RESUME_INPUT:
                        SetProcessInput(pNode->pFromPackage, true);
                        break;
                }
                break;
            }
            default:
                ProcessObjectMessage(pNode->pMsgTarget, pNode->pFromPackage, pNode->MsgID, pNode->ControlMask);
                break;
        }
        delete pNode;
        pNode = static_cast<FEMessageNode *>(MsgQ.RemHead());
    }
}

void FEngine::ProcessResponses(FEMessageResponse* pRespList, FEObject* pObj, FEPackage* pPack, unsigned int ControlMask)
{
    unsigned int i = 0;
    unsigned int Count = pRespList->GetCount();
    FEResponse *pResp;
    for (i = 0; i < Count; i++) {
        pResp = pRespList->GetResponse(i);
        switch (pResp->ResponseID) {
            case MR_SetScript:
                if (pObj != 0) {
                    FEScript *pScript = pObj->FindScript(pResp->ResponseParam);
                    if (pScript != 0) {
                        pObj->SetCurrentScript(pScript);
                        pScript->CurTime = 0;
                    }
                }
                break;
            case MR_PostMessageToFEng: {
                FEObject *pTo = reinterpret_cast<FEObject *>(pResp->ResponseTarget);
                if (reinterpret_cast<unsigned int>(pTo) != FE_TARGET_CURRENT_AND_OBJECTS_NATIVE && reinterpret_cast<unsigned int>(pTo) != DIALOG_MESSAGE_NOTHING_NATIVE) {
                    pTo = pPack->FindObjectByGUID(pResp->ResponseTarget);
                }
                QueueMessage(pResp->ResponseParam, pObj, pPack, pTo, ControlMask);
                break;
            }
            case MR_PostMessageToGame:
                QueueMessage(pResp->ResponseParam, pObj, pPack, reinterpret_cast<FEObject *>(DIALOG_MESSAGE_NOTHING_NATIVE), ControlMask);
                break;
            case MR_PostMessageToSound:
                QueueMessage(pResp->ResponseParam, pObj, pPack, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), ControlMask);
                break;
            case MR_SetActiveButton: {
                FEObject *pButton;
                if (pResp->ResponseParam != 0) {
                    pButton = pPack->FindObjectByGUID(pResp->ResponseParam);
                } else {
                    pButton = 0;
                }
                if ((pButton == 0) && pResp->ResponseParam != 0) {
                    break;
                }
                pPack->SetCurrentButton(pButton, pButton != 0);
                break;
            }
            case MR_SetInputProcessing:
                SetProcessInput(pPack, pResp->ResponseParam == 1);
                break;
            case MR_RecordCurrentButton:
                if (pPack->GetCurrentButton() != 0) {
                    RecordLastPackageButton(pPack->GetNameHash(), pPack->GetCurrentButton()->GUID);
                } else {
                    RecordLastPackageButton(pPack->GetNameHash(), 0);
                }
                break;
            case MR_RecallRecordedButton: {
                FEObject *pButton = 0;
                unsigned int recalled = RecallLastPackageButton(pPack->GetNameHash());
                if (recalled != 0) {
                    pButton = pPack->FindObjectByGUID(recalled);
                }
                if (pButton == 0) {
                    if (pResp->ResponseParam != 0) {
                        pButton = pPack->FindObjectByGUID(pResp->ResponseParam);
                    }
                    if ((pButton == 0) && pResp->ResponseParam != 0) {
                        break;
                    }
                }
                pPack->SetCurrentButton(pButton, pButton != 0);
                break;
            }
            case MR_PassControlToChildCurrent:
                QueuePackageUserTransfer(pPack, true, ControlMask);
                break;
            case MR_PassControlToChildGlobal:
                QueuePackageUserTransfer(pPack, true, FE_MSG_ALL_PLAYERS);
                break;
            case MR_PassControlToParentCurrent:
                QueuePackageUserTransfer(pPack, false, ControlMask);
                break;
            case MR_PassControlToParentGlobal:
                QueuePackageUserTransfer(pPack, false, FE_MSG_ALL_PLAYERS);
                break;
            case MR_SwitchToPackage:
                QueuePackageSwitch(reinterpret_cast<const char *>(pResp->ResponseParam), pPack->GetControlMask());
                break;
            case MR_PushPackageGlobal:
                QueuePackagePush(reinterpret_cast<const char *>(pResp->ResponseParam), pPack->GetControlMask());
                break;
            case MR_PushPackageCurrent: {
                unsigned int pad = 0;
                do {
                    if (ControlMask & (1 << pad)) {
                        QueuePackagePush(reinterpret_cast<const char *>(pResp->ResponseParam), 1U << pad);
                    }
                    pad++;
                } while (pad < 8);
                break;
            }
            case MR_PushPackageNone:
                QueuePackagePush(reinterpret_cast<const char *>(pResp->ResponseParam), 0);
                break;
            case MR_PopPackage:
                QueuePackagePop();
                break;
            case MR_RecordPackageMarker:
                RecordPackageMarker(pPack->GetName());
                break;
            case MR_SwitchToPackageMarker: {
                const char *pMarker = RecallPackageMarker();
                if (pMarker != 0) {
                    QueuePackageSwitch(pMarker, pPack->GetControlMask());
                }
                break;
            }
            case MR_ClearPackageMarkers:
                ClearPackageMarkers();
                break;
            case MR_IfScriptEquals:
                if (pObj->pCurrentScript->ID != pResp->ResponseParam) {
                    i = pRespList->FindConditionBranchTarget(i);
                }
                break;
            case MR_IfScriptNotEquals:
                if (pObj->pCurrentScript->ID == pResp->ResponseParam) {
                    i = pRespList->FindConditionBranchTarget(i);
                }
                break;
            case MR_Else:
                i = pRespList->FindConditionBranchTarget(i);
                break;
        }
    }
}

void FEngine::ProcessPackageCommands()
{
    FEPackageCommand *pNode;
    int Level;
    FEPackage *pFixParentLink = 0;
    FEPackage *pNewParentLink = 0;

    while (true) {
        pNode = static_cast<FEPackageCommand *>(PackageCommands.RemHead());
        if (pNode == 0) {
            return;
        }

        if (pNode->pPackage != 0) {
            Level = pNode->pPackage->GetPriority();
        } else {
            pNode->pPackage = FindPackageWithControl();
            if (pNode->pPackage != 0) {
                Level = pNode->pPackage->GetPriority();
                pNode->pPackage->SetOldControlMask(pNode->pPackage->GetControlMask());
                pNode->pPackage->SetControlMask(0);
            } else {
                Level = -1;
            }
        }

        if (pNode->iCommand & 1) {
            if (Level >= 0) {
                if (!(pNode->iCommand & 2)) {
                    PackList.ReplaceParentLinks(pNode->pPackage, pNode->pPackage->pParentPackage);
                } else {
                    pFixParentLink = pNode->pPackage;
                    pNewParentLink = pNode->pPackage->pParentPackage;
                }
                if (pNode->pPackage->GetParentPackage() != 0) {
                    pNode->pPackage->GetParentPackage()->SetControlMask(pNode->pPackage->GetParentPackage()->GetOldControlMask());
                }
                UnloadPackage(pNode->pPackage);
                Level--;
            }
        }

        if (pNode->iCommand & 2) {
            FEPackage *pPushed = PushPackage(pNode->GetName(), static_cast<unsigned char>(Level + 1), pNode->uControlMask);
            if ((pPushed != 0) && (pNode->iCommand & 1) == 0 && Level >= 0) {
                pPushed->SetParentPackage(pNode->pPackage);
            } else if (pNode->iCommand & 1) {
                pPushed->SetParentPackage(pNewParentLink);
                PackList.ReplaceParentLinks(pFixParentLink, pPushed);
            }
        }

        if (pNode->iCommand & 4) {
            FEPackage *pParent = pNode->pPackage->GetParentPackage();
            if (pParent != 0) {
                unsigned int PassedMask = pNode->pPackage->GetControlMask() & pNode->uControlMask;
                pNode->pPackage->SetControlMask(pNode->pPackage->GetControlMask() & ~PassedMask);
                pParent->SetControlMask(pParent->GetControlMask() | PassedMask);
                QueueMessage(FE_MSG_RETURN_CONTROL_TO_PARENT, 0, pParent, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_AND_OBJECTS_NATIVE), pNode->uControlMask);
            }
        }

        if (pNode->iCommand & 8) {
            FEPackage *pChild = PackList.GetFirstPackage();
            while (true) {
                if (pChild == 0) {
                    break;
                }
                if (pChild->GetParentPackage() == pNode->pPackage)
                    break;
                pChild = pChild->GetNext();
            }
            if (pChild != 0) {
                unsigned int PassedMask = pNode->pPackage->GetControlMask() & pNode->uControlMask;
                pNode->pPackage->SetControlMask(pNode->pPackage->GetControlMask() & ~PassedMask);
                pChild->SetControlMask(pChild->GetControlMask() | PassedMask);
                QueueMessage(FE_MSG_RETURN_CONTROL_TO_PARENT, 0, pChild, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_AND_OBJECTS), pNode->uControlMask);
            }
        }

        delete pNode;
    }
}

typedef struct { unsigned char Index1, Index2; unsigned short Dir; } PadDirImpulse;
static PadDirImpulse ImpulseDir[8] = {
    {0, 2, 7},
    {0, 3, 1},
    {1, 2, 5},
    {1, 3, 3},
    {0, 255, 0},
    {2, 255, 6},
    {1, 255, 4},
    {3, 255, 2}
};
static unsigned int PadButtonHash[19] = {
    FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_MSG_PAD_ACCEPT, FE_KEY_PAD_BACK, FE_MSG_PAD_START, FE_KEY_PAD_LTRIGGER, FE_KEY_PAD_RTRIGGER, FE_MSG_PAD_BUTTON0, FE_MSG_PAD_BUTTON1, FE_MSG_PAD_BUTTON2, FE_MSG_PAD_BUTTON3, FE_MSG_PAD_BUTTON4, FE_MSG_PAD_BUTTON5, FE_MSG_PAD_BUTTON6, FE_MSG_PAD_BUTTON7, FE_MSG_PAD_BUTTON8, FE_MSG_PAD_BUTTON9
};
static unsigned int PadButtonHeldHash[2] = {
    FE_MSG_PAD_LEFT_TRIGGER_HELD, FE_MSG_PAD_RIGHT_TRIGGER_HELD
};
static unsigned int PadReleasedHash[19] = {
    FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_PAD_NO_BUTTON_MESSAGE, FE_MSG_PAD_ACCEPT_RELEASED, FE_MSG_PAD_BACK_RELEASED, FE_MSG_PAD_START_RELEASED, FE_MSG_PAD_LEFT_TRIGGER_RELEASED, FE_MSG_PAD_RIGHT_TRIGGER_RELEASED, FE_MSG_PAD_BUTTON0_RELEASED, FE_MSG_PAD_BUTTON1_RELEASED, FE_MSG_PAD_BUTTON2_RELEASED, FE_MSG_PAD_BUTTON3_RELEASED, FE_MSG_PAD_BUTTON4_RELEASED, FE_MSG_PAD_BUTTON5_RELEASED, FE_MSG_PAD_BUTTON6_RELEASED, FE_MSG_PAD_BUTTON7_RELEASED, FE_MSG_PAD_BUTTON8_RELEASED, FE_MSG_PAD_BUTTON9_RELEASED
};

void FEngine::ProcessPadsForPackage(FEPackage* pPackage)
{
    unsigned int Pressed;
    unsigned int Released;
    unsigned int Held;
    unsigned int Mask;
    unsigned int HeldFor[19];
    unsigned char FromPadHeld[19];
    unsigned char FromPadPressed[19];
    unsigned char FromPadReleased[19];
    unsigned char PadIndex;
    unsigned int i;
    unsigned int JoyMask;
    bool bSomethingActive;

    JoyMask = pPackage->GetControlMask();
    if (JoyMask == 0) {
        return;
    }

    bSomethingActive = false;
    for (PadIndex = 0; PadIndex < NumJoyPads; PadIndex++) {
        if ((JoyMask & (1 << PadIndex)) != 0) {
            bSomethingActive = bSomethingActive | pJoyPad[PadIndex].WasActive();
        }
    }
    if (!bSomethingActive) {
        return;
    }

    FEngMemSet(HeldFor, 0, sizeof(HeldFor));
    FEngMemSet(FromPadHeld, 0, 19);
    FEngMemSet(FromPadPressed, 0, 19);
    FEngMemSet(FromPadReleased, 0, 19);

    i = 4;
    while (i < 19 && pPackage->IsInputEnabled()) {
        FEObject *pCurButton;
        JoyMask = pPackage->GetControlMask();
        Mask = 1 << i;
        Pressed = 0;
        Released = 0;
        Held = 0;

        {
            for (unsigned char controllerIndex = 0; controllerIndex < NumJoyPads; controllerIndex++) {
                if ((JoyMask & (1 << controllerIndex)) != 0) {
                    if (pJoyPad[controllerIndex].WasPressed(Mask)) {
                        Pressed = Pressed | Mask;
                        FromPadPressed[i] = FromPadPressed[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasReleased(Mask)) {
                        Released = Released | Mask;
                        FromPadReleased[i] = FromPadReleased[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasHeld(Mask)) {
                        Held = Held | Mask;
                        HeldFor[i] = HeldFor[i] > pJoyPad[controllerIndex].HeldFor(Mask) ? HeldFor[i] : pJoyPad[controllerIndex].HeldFor(Mask);
                        FromPadHeld[i] = FromPadHeld[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                }
            }
        }

        if (i == 4 && pPackage->StartEqualsAccept()) {
            for (unsigned char controllerIndex = 0; controllerIndex < NumJoyPads; controllerIndex++) {
                if ((JoyMask & (1 << controllerIndex)) != 0) {
                    if (pJoyPad[controllerIndex].WasPressed(FE_PAD_START)) {
                        Pressed = Pressed | Mask;
                        FromPadPressed[i] = FromPadPressed[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasReleased(FE_PAD_START)) {
                        Released = Released | Mask;
                        FromPadReleased[i] = FromPadReleased[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasHeld(FE_PAD_START)) {
                        Held = Held | Mask;
                        HeldFor[i] = HeldFor[i] > pJoyPad[controllerIndex].HeldFor(FE_PAD_START) ? HeldFor[i] : pJoyPad[controllerIndex].HeldFor(FE_PAD_START);
                        FromPadHeld[i] = FromPadHeld[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                }
            }
        }

        if ((Held | Released | Pressed) != 0) {
            pCurButton = pPackage->GetCurrentButton();

            if (i > 8)
                goto outer_range;
            if (i >= 7)
                goto held_handler;
            if (i == 4)
                goto accept_handler;
            if (i < 4)
                goto check_released;
            goto default_press;

        outer_range:
            if (i > 18)
                goto check_released;
            goto default_press;

        accept_handler:
            if ((Pressed & FE_PAD_ACCEPT) == 0)
                goto check_released;
            HeldButtons[4] = pCurButton;
            if ((pCurButton != 0) && pCurButton->FindResponse(FE_KEY_BUTTON_PRESSED) != 0) {
                QueueMessage(FE_KEY_BUTTON_PRESSED, 0, pPackage, pPackage->GetCurrentButton(), FromPadPressed[4]);
                QueueMessage(FE_KEY_BUTTON_PRESSED, pPackage->GetCurrentButton(), pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), FromPadPressed[4]);
            } else if (pPackage->FindResponse(FE_MSG_PAD_ACCEPT) != 0) {
                QueueMessage(FE_MSG_PAD_ACCEPT, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), FromPadPressed[4]);
                QueueMessage(FE_MSG_PAD_ACCEPT, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), FromPadPressed[4]);
            }
            goto check_released;

        held_handler:
            if ((Held & Mask) != 0) {
                unsigned int PadMask = FromPadPressed[i];
                unsigned int MsgID = PadButtonHeldHash[i - 7];
                if ((pCurButton != 0) && pCurButton->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                    QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                } else if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                }
            }

        default_press:
            if ((Pressed & Mask) != 0) {
                unsigned int PadMask = FromPadPressed[i];
                HeldButtons[i] = pCurButton;
                unsigned int MsgID = PadButtonHash[i];
                if ((pCurButton != 0) && pCurButton->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                    QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                } else if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                }
            }

        check_released:
            if ((Released & Mask) != 0) {
                unsigned int PadMask = FromPadReleased[i];
                unsigned int MsgID = PadReleasedHash[i];
                if (HeldButtons[i] == pCurButton && pCurButton != 0) {
                    HeldButtons[i] = 0;
                    if (i == 4) {
                        MsgID = FE_KEY_BUTTON_RELEASED;
                    }
                    if (pCurButton->FindResponse(MsgID) != 0) {
                        QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                        QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                    }
                }
                PadMask = FromPadReleased[i];
                if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
                }
            }

            if (MsgQ.GetNumElements() != 0) {
                ProcessMessageQueue();
            }
        }
        i = i + 1;
    }

    JoyMask = pPackage->GetControlMask();
    Pressed = 0;
    i = 0;
    while (i < 4 && pPackage->IsInputEnabled()) {
        Mask = 1 << i;
        {
            for (unsigned char controllerIndex = 0; controllerIndex < NumJoyPads; controllerIndex++) {
                if ((JoyMask & (1 << controllerIndex)) != 0) {
                    if (pJoyPad[controllerIndex].WasPressed(Mask)) {
                        Pressed = Pressed | Mask;
                        FromPadPressed[i] = FromPadPressed[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasHeld(Mask)) {
                        HeldFor[i] = HeldFor[i] > pJoyPad[controllerIndex].HeldFor(Mask) ? HeldFor[i] : pJoyPad[controllerIndex].HeldFor(Mask);
                        FromPadHeld[i] = FromPadHeld[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                }
            }
        }
        i = i + 1;
    }

    i = 0;
    {
        unsigned int Result;
        unsigned int Compare;
        unsigned int JustPressed;
        unsigned int PadMask;
        FEObject *pCurButton;
        while (true) {
            if (i > 7) {
                return;
            }
            if (!pPackage->IsInputEnabled()) {
                return;
            }

            pCurButton = pPackage->GetCurrentButton();
            if (ImpulseDir[i].Index2 != FE_PAD_NO_SECOND_DIRECTION) {
                Result = HeldFor[ImpulseDir[i].Index2];
                if (HeldFor[ImpulseDir[i].Index1] < HeldFor[ImpulseDir[i].Index2]) {
                    Result = HeldFor[ImpulseDir[i].Index1];
                }
                JustPressed = (Pressed >> ImpulseDir[i].Index1) & (Pressed >> ImpulseDir[i].Index2);
                PadMask = (FromPadPressed[ImpulseDir[i].Index1] & FromPadPressed[ImpulseDir[i].Index2]) |
                          (FromPadHeld[ImpulseDir[i].Index1] & FromPadHeld[ImpulseDir[i].Index2]);
            } else {
                JustPressed = Pressed >> ImpulseDir[i].Index1;
                Result = HeldFor[ImpulseDir[i].Index1];
                PadMask = FromPadPressed[ImpulseDir[i].Index1] | FromPadHeld[ImpulseDir[i].Index1];
            }

            Compare = 320u;
            if ((FastRep & (1 << i)) != 0) {
                Compare = FE_PAD_FAST_REPEAT_INTERVAL;
            }
            if (Compare <= Result) {
                break;
            }
            if ((JustPressed & 1) == 0) {
                if (Result == 0) {
                    FastRepCache = FastRepCache & ~(1 << i);
                }
            } else if (Result == 0) {
                break;
            }
            if (MsgQ.GetNumElements() != 0) {
                ProcessMessageQueue();
            }
            i = i + 1;
        }

        if (Result != 0) {
            FastRepCache = FastRepCache | (1 << i);
        }
        HoldDecrement[ImpulseDir[i].Index1] = Compare;
        if (ImpulseDir[i].Index2 != FE_PAD_NO_SECOND_DIRECTION) {
            HoldDecrement[ImpulseDir[i].Index2] = Compare;
            HeldFor[ImpulseDir[i].Index1] = 0;
            HeldFor[ImpulseDir[i].Index2] = 0;
            PadHoldRegistered = PadHoldRegistered | (1 << ImpulseDir[i].Index1) | (1 << ImpulseDir[i].Index2);
            goto fire_direction;
        }
        {
            HeldFor[ImpulseDir[i].Index1] = 0;
            PadHoldRegistered = PadHoldRegistered | (1 << ImpulseDir[i].Index1);
        }

    fire_direction:
        if (pCurButton) {
            FEObject *pNewButton = 0;
            unsigned int MsgID = FEDirection_Message[ImpulseDir[i].Dir];
            FEMessageResponse *pResponse = pCurButton->FindResponse(MsgID);
            if (pResponse) {
                QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                if ((pCurButton->Flags & FF_DONT_NAVIGATE) == 0) {
                    if (pResponse->FindResponse(FE_RESPONSE_PACKAGE_RESPONSE) == static_cast<unsigned int>(-1)) {
                        pNewButton = pPackage->GetButtonMap()->GetButtonFrom(pCurButton, ImpulseDir[i].Dir, pInterface, WrapMode);
                    }
                }
            } else {
                if ((pCurButton->Flags & FF_DONT_NAVIGATE) == 0) {
                    pNewButton = pPackage->GetButtonMap()->GetButtonFrom(pCurButton, ImpulseDir[i].Dir, pInterface, WrapMode);
                }
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), PadMask);
            }
            QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
            if (pNewButton != 0) {
                for (unsigned int j = 4; j < 19; j++) {
                    if (HeldButtons[j] != 0 && pCurButton != 0) {
                        unsigned int controllerMask;
                        unsigned int controllerMessage;
                        HeldButtons[j] = 0;
                        controllerMask = FromPadReleased[j];
                        controllerMessage = PadReleasedHash[j];
                        if (j == 4) {
                            controllerMessage = FE_KEY_BUTTON_RELEASED;
                        }
                        if (pCurButton->FindResponse(controllerMessage) != 0) {
                            QueueMessage(controllerMessage, 0, pPackage, pCurButton, controllerMask);
                            QueueMessage(controllerMessage, pCurButton, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), controllerMask);
                        }
                    }
                }
                pPackage->SetCurrentButton(pNewButton, true);
            }
        } else {
            unsigned int MsgID = FEDirection_Message[ImpulseDir[i].Dir];
            if (pPackage->FindResponse(MsgID) != 0) {
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_CURRENT_PACKAGE), PadMask);
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(FE_TARGET_AUDIO), PadMask);
            }
        }
    }
}
