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
bool FEngine::RecordPackageMarker(const char* name)
{
    if (CurrentPackageRecordIndex==16) return false;
    FEngStrCpy(RecordedPackageNames[CurrentPackageRecordIndex++],name);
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
void FEngine::QueuePackageSwitch(const char* name,unsigned int controlMask)
{
    QueuePackageCommand(3,controlMask,name);
}
void FEngine::QueuePackagePop()
{
    QueuePackageCommand(1,0,0);
}

// PC 005B07D0 | PS2 SetExecution__7FEngineb
void FEngine::SetExecution(bool process)
{ bExecuting=process; for(FEPackage* p=PackList.GetFirstPackage();p;p=p->GetNext()) p->SetExecute(bExecuting); }

// PC 005B07F0 | PS2 SetProcessInput__7FEngineP9FEPackageb
void FEngine::SetProcessInput(FEPackage* package,bool process)
{ if(package) package->SetInputEnabled(process); }

// PC 005B0860 | PS2 GetFirstLibrary__C7FEngine
FEPackage* FEngine::GetFirstLibrary() const
{ return static_cast<FEPackage*>(LibraryList.GetHead()); }

// PC 005B0870 | PS2 FindLibraryPackage__C7FEngineUi
#pragma optimize("y", off)
FEPackage* FEngine::FindLibraryPackage(unsigned int NameHash) const
{ for(FEPackage* p=GetFirstLibrary();p;p=p->GetNext()) if(FEHashUpper(p->GetFilename()+2)==NameHash) return p; return 0; }
#pragma optimize("", on)

// PC 005B0BB0 | PS2 SendMessageToGame__7FEngineUiP8FEObjectP9FEPackageUi
void FEngine::SendMessageToGame(unsigned int message,FEObject* from,FEPackage* package,unsigned int control)
{ pInterface->NotificationMessage(message,from,control,reinterpret_cast<unsigned int>(package)); }

// PC 005B0BE0 | PS2 FindPackageWithControl__7FEngine
FEPackage* FEngine::FindPackageWithControl()
{ for(FEPackage* p=PackList.GetLastPackage();p;p=p->GetPrev()) if(p->GetControlMask()) return p; return 0; }

// PC 005B0C30 | PS2 GetNumPackagesBelowPriority__7FEngineUc
int FEngine::GetNumPackagesBelowPriority(unsigned char priority)
{
 int count=0;
 for(FEPackage* p=PackList.GetFirstPackage();p;p=p->GetNext()) if(p->GetPriority()<priority) ++count;
 for(FEPackageCommand* p=static_cast<FEPackageCommand*>(PackageCommands.GetHead());p;p=static_cast<FEPackageCommand*>(p->GetNext()))
 {
  if(count==0&&(p->iCommand&3)) count=1;
  else if(p->iCommand&2) ++count;
  else if(p->iCommand&1) --count;
 }
 return count;
}

// PC 005B74C0 | PS2 AddToIdleList__7FEngineP9FEPackage
void FEngine::AddToIdleList(FEPackage* pPack)
{ IdleList.InsertAfter(IdleList.GetTail(), pPack); }

// PC 005B7580 | PS2 FindIdlePackage__C7FEnginePCc
FEPackage* FEngine::FindIdlePackage(const char* pName) const
{ return static_cast<FEPackage*>(IdleList.FindNode(pName)); }

// PC 005B75A0 | PS2 AddToLibraryList__7FEngineP9FEPackage
void FEngine::AddToLibraryList(FEPackage* pPack)
{ LibraryList.InsertAfter(LibraryList.GetTail(), pPack); }

// PC 005B7600 | PS2 RemoveFromLibraryList__7FEngineP9FEPackage
void FEngine::RemoveFromLibraryList(FEPackage* pPack)
{ LibraryList.Unlink(pPack); }

// PC 005B7740 | PS2 ForAllObjects__7FEngineR16FEObjectCallback
bool FEngine::ForAllObjects(FEObjectCallback& Callback)
{ for(FEPackage* p=PackList.GetFirstPackage();p;p=p->GetNext()) if(!p->ForAllObjects(Callback)) return false; return true; }

// PC 005B7A70 | PS2 ProcessListBoxResponses__7FEngineP8FEObjectP9FEPackageUi
bool FEngine::ProcessListBoxResponses(FEObject* object,FEPackage* package ,unsigned int message)
{
 switch(message)
 {
 case 0xE10814A6: static_cast<FEListBox*>(object)->ScrollSelection(0,1); return true;
 case 0x030471AC: static_cast<FEListBox*>(object)->ScrollSelection(1,0); return true;
 case 0xE10C4AF9: static_cast<FEListBox*>(object)->ScrollSelection(-1,0); return true;
 case 0xFB814F13: static_cast<FEListBox*>(object)->ScrollSelection(0,-1); return true;
 default: return false;
 }
}

// PC 005BBB90 | PS2 ProcessCodeListBoxResponses__7FEngineP8FEObjectP9FEPackageUi
bool FEngine::ProcessCodeListBoxResponses(FEObject* object,FEPackage* package ,unsigned int message)
{
 switch(message)
 {
 case 0xE10814A6: static_cast<FECodeListBox*>(object)->ScrollSelection(0,1); return true;
 case 0x030471AC: static_cast<FECodeListBox*>(object)->ScrollSelection(1,0); return true;
 case 0xE10C4AF9: static_cast<FECodeListBox*>(object)->ScrollSelection(-1,0); return true;
 case 0xFB814F13: static_cast<FECodeListBox*>(object)->ScrollSelection(0,-1); return true;
 default: return false;
 }
}

// PC 005BB7E0 | PS2 UnloadLibraryPackage__7FEngineP9FEPackage
void FEngine::UnloadLibraryPackage(FEPackage* pLibPack)
{
 if(!pInterface->UnloadUnreferencedLibrary(pLibPack)) return;
 RemoveFromLibraryList(pLibPack);
 bool remove=pInterface?pInterface->PackageWillUnload(pLibPack):true;
 pLibPack->Shutdown(pInterface);
 if(remove&&pLibPack) delete pLibPack;
}

// PC 005B7780 | PS2 QueueMessage__7FEngineUiP8FEObjectP9FEPackageT2Ui
void FEngine::QueueMessage(unsigned int message, FEObject* from, FEPackage* package, FEObject* target, unsigned int control)
{
    FEMessageNode* node = new FEMessageNode;
    node->MsgID = message;
    node->pMsgFrom = from;
    node->pFromPackage = package;
    node->pMsgTarget = target;
    node->ControlMask = control;
    if (bDebugMessages)
        pInterface->DebugMessageQueued(message, from, package, target, control);
    MsgQ.InsertAfter(MsgQ.GetTail(), node);
}

// PC 005B7880 | PS2 QueuePackageCommand__7FEngineiUiPCc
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
        node->uControlMask = ControlMask ? ControlMask : (previous ? previous->uControlMask : 0xFF);
    }
    node->iCommand = command;
    node->SetName(pPackageName);
    PackageCommands.AddTail(node);
}

// PC 005B79B0 | PS2 QueuePackageUserTransfer__7FEngineP9FEPackagebUi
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

// PC 005BB720 | PS2 SetInitialState__7FEngine
void FEngine::SetInitialState()
{
    PackageInitStateCB callback;
    ForAllObjects(callback);
    for (unsigned char index = 0; index < NumJoyPads; ++index)
        pJoyPad[index].Reset();
    if (bMouseActive)
        Mouse.Reset();
}

// PC 005BE6A0 | PS2 UnloadPackage__7FEngineP9FEPackage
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

// PC 005BEAA0 | PS2 ProcessObjectMessage__7FEngineP8FEObjectP9FEPackageUiUi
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

// PC 005BEB10 | PS2 ProcessGlobalMessage__7FEngineP9FEPackageUiUi
void FEngine::ProcessGlobalMessage(FEPackage* pPack, unsigned int MsgID, unsigned int ControlMask)
{
    FEMessageResponse* response = pPack->GetFirstResponse();
    while (response && response->GetMsgID() != MsgID)
        response = response->GetNext();
    FEMessageResponse* pRespList = response;
    if (pRespList)
        ProcessResponses(pRespList, 0, pPack, ControlMask);
}

// PC 005C4D90 | PS2 LoadPackage__7FEnginePCvb
#pragma optimize("s", on)
#pragma auto_inline(off)
FEPackage* FEngine::LoadPackage(const void* pPackageData, bool bLoadAsLibrary)
{
    FEPackageReader reader;
    return reader.Load(pPackageData, pInterface, this, bLoadObjectNames, bLoadScriptNames, bLoadAsLibrary);
}
#pragma auto_inline(on)
#pragma optimize("", on)

// PC 005B0850 | PS2 GetFirstIdle__C7FEngine
FEPackage* FEngine::GetFirstIdle() const
{
    return static_cast<FEPackage*>(IdleList.GetHead());
}

// PC 005B7520 | PS2 RemoveFromIdleList__7FEngineP9FEPackage
void FEngine::RemoveFromIdleList(FEPackage* pPack)
{
    IdleList.Unlink(pPack);
}

// PC 005B7660 | PS2 FindLibraryPackage__C7FEnginePCc
FEPackage* FEngine::FindLibraryPackage(const char* pFilename) const
{
    if (pFilename[1] == ':')
        pFilename += 2;
    return FindLibraryPackage(FEHashUpper(pFilename));
}

// PC 005B08D0 | PS2 FindLibraryPackage__C7FEngineP9FEPackage
FEPackage* FEngine::FindLibraryPackage(FEPackage* pPack) const
{
    for (FEPackage* current = static_cast<FEPackage*>(LibraryList.GetHead()); current; current = current->GetNext())
        if (current == pPack) return current;
    return 0;
}

// PC 005B0B20 | PS2 ProcessMouseForPackage__7FEngineP9FEPackage
void FEngine::ProcessMouseForPackage(FEPackage* package)
{
    unsigned int control = package->GetControlMask();
    if (!control || !(control & 1) || !package->IsInputEnabled())
        return;
    float x = static_cast<float>(Mouse.GetXPos());
    float y = static_cast<float>(Mouse.GetYPos());
    FEObjectMouseState* states = package->GetMouseObjectStates();
    int count = package->GetNumMouseObjects();
    for (int index = 0; index < count; ++index)
        UpdateMouseState(package, &states[index], x, y);
}

// PC 005C53C0 | PS2 Update__7FEngineiUi
void FEngine::Update(const int delta, unsigned int lock )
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
            Mouse.Update(info, delta);
        }
        for (unsigned char index = 0; index < NumJoyPads; ++index)
            pJoyPad[index].Update(pInterface->GetJoyPadMask(index), delta);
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
        FEPackage::uHoldDirtyFlags = bRenderedRecently ? 0 : 0xFFFFFFFF;
        FEPackage* package = PackList.GetFirstPackage();
        while (package)
        {
            FEPackage* next = package->GetNext();
            if (!bErrorScreenMode || package->IsErrorScreen())
                package->Update(this, delta);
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
                package->Update(this, delta);
    if (bDebugMessages)
        pInterface->DebugMessageEndUpdate();
}

// PC 005B7690 | PS2 RenderObject__7FEngineP8FEObjectR9FEMatrix4Us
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

// PC 005BB9C0 | PS2 RenderGroup__7FEngineP7FEGroupR9FEMatrix4T2Us
void FEngine::RenderGroup(FEGroup* pGroup, FEMatrix4& stParent, FEMatrix4& stView, unsigned short uContext)
{
    FEMatrix4 local;
    FEMatrix4 combined;
    FEMatrix4 combinedView;
    FEVector3 offset;
    FEVector3 pivot;
    FEObjData* data = pGroup->GetObjData();
    if (data->Col.a == 0)
        return;
    if (!bExecuting && (pGroup->Flags & 0x80000000u))
        return;
    data->Rot.GetMatrix(&local);
    pivot.x = data->Pivot.x * -1.0f;
    pivot.y = data->Pivot.y * -1.0f;
    pivot.z = data->Pivot.z * -1.0f;
    FEMultMatrix(&offset, &local, &pivot);
    local.m41 = (offset.x + data->Pos.x) + data->Pivot.x;
    local.m42 = (data->Pos.y + data->Pivot.y) + offset.y;
    local.m43 = (data->Pos.z + data->Pivot.z) + offset.z;
    FEMultMatrix(&combined, &local, &stParent);
    FEMultMatrix(&combinedView, &combined, &stView);
    ++uGroupContext;
    unsigned short localContext = uGroupContext;
    pGroup->RenderContext = uContext;
    pInterface->GenerateRenderContext(localContext, pGroup);
    for (FEObject* child = pGroup->GetFirstChild(); child; child = child->GetNext())
    {
        if (child->Type == FE_Group)
            RenderGroup(static_cast<FEGroup*>(child), combined, stView, localContext);
        else
            RenderObject(child, combinedView, localContext);
    }
}

// PC 005BE800 | PS2 Render__7FEngine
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
        for (FEObject* object = package->GetFirstObject(); object; object = object->GetNext())
        {
            if (object->Type == FE_Group)
                RenderGroup(static_cast<FEGroup*>(object), parent, view, 0);
            else
                RenderObject(object, view, 0);
        }
        Sorter.SortObjects();
        pInterface->RenderObjectList(reinterpret_cast<FEObjectListEntry*>(Sorter.GetListPtr()), Sorter.GetNumObjects());
        pInterface->EndPackageRendering(package);
    }
    bRenderedRecently = bExecuting;
}

void FEngGetCenter(FEObject*, float&, float&);

// PC 005B0940 | PS2 UpdateMouseState__7FEngineP9FEPackageP18FEObjectMouseStateff
void FEngine::UpdateMouseState(FEPackage* pkg, FEObjectMouseState* state, float mx, float my)
{
    FEObject* object = state->pObject;
    if (object && (object->Flags & 0x14000000u) == 0x14000000u)
        return;
    float objectX, objectY;
    FEngGetCenter(object, objectX, objectY);
    bool over = pInterface->DoesPointTouchObject(mx - (state->Offset.h - objectX),
                                                my - (state->Offset.v - objectY), object);
    bool left = Mouse.IsDown(1);
    bool right = Mouse.IsDown(2);
    bool wasOver = state->GetBit(1);
    bool wasLeft = state->GetBit(2);
    bool wasRight = state->GetBit(4);
    if (over)
        cFEng::Get()->QueuePackageMessage(wasOver ? 0xB30D0683u : 0x13F4BD45u, pkg->GetName(), object);
    else if (wasOver)
        cFEng::Get()->QueuePackageMessage(0xB30793C1u, pkg->GetName(), object);
    if (left)
    {
        if (wasLeft)
            cFEng::Get()->QueuePackageMessage(0x1E646B2Eu, pkg->GetName(), object);
        else if (over)
            cFEng::Get()->QueuePackageMessage(0xF459B307u, pkg->GetName(), object);
    }
    else if (wasLeft && over)
        cFEng::Get()->QueuePackageMessage(0x7EABCA56u, pkg->GetName(), object);
    if (right)
    {
        if (wasRight)
            cFEng::Get()->QueuePackageMessage(0x0DA2F4E1u, pkg->GetName(), object);
        else if (over)
            cFEng::Get()->QueuePackageMessage(0xCE59C3DAu, pkg->GetName(), object);
    }
    else if (wasRight && over)
        cFEng::Get()->QueuePackageMessage(0x98ADF589u, pkg->GetName(), object);
    state->SetBit(1, over);
    state->SetBit(2, left);
    state->SetBit(4, right);
}

// PC 005C4DF0 | PS2 PushPackage__7FEnginePCcUcUi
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

// PC 005C1460 | PS2 ProcessMessageQueue__7FEngine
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
            case 0xFFFFFFFF:
                pInterface->NotificationMessage(pNode->MsgID, pNode->pMsgFrom, pNode->ControlMask, reinterpret_cast<unsigned int>(pNode->pFromPackage));
                break;
            case 0xFFFFFFFE:
                pPack = PackList.GetFirstPackage();
                while (pPack != 0) {
                    ProcessGlobalMessage(pPack, pNode->MsgID, pNode->ControlMask);
                    pPack = pPack->GetNext();
                }
                break;
            case 0xFFFFFFFD:
                ProcessGlobalMessage(pNode->pFromPackage, pNode->MsgID, pNode->ControlMask);
                break;
            case 0xFFFFFFFC: {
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
            case 0xFFFFFFFB:
                pInterface->NotifySoundMessage(pNode->MsgID, pNode->pMsgFrom, pNode->ControlMask, reinterpret_cast<unsigned int>(pNode->pFromPackage));
                break;
            case 0xFFFFFFFA: {
                switch (pNode->MsgID) {
                    case 0x5D4CE32Du:
                        SetProcessInput(pNode->pFromPackage, false);
                        break;
                    case 0x59BED120u:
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

// PC 005BBC00 | PS2 ProcessResponses__7FEngineP17FEMessageResponseP8FEObjectP9FEPackageUi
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
                if (reinterpret_cast<unsigned int>(pTo) != 0xFFFFFFFC && reinterpret_cast<unsigned int>(pTo) != 0xFFFFFFFF) {
                    pTo = pPack->FindObjectByGUID(pResp->ResponseTarget);
                }
                QueueMessage(pResp->ResponseParam, pObj, pPack, pTo, ControlMask);
                break;
            }
            case MR_PostMessageToGame:
                QueueMessage(pResp->ResponseParam, pObj, pPack, reinterpret_cast<FEObject *>(0xFFFFFFFF), ControlMask);
                break;
            case MR_PostMessageToSound:
                QueueMessage(pResp->ResponseParam, pObj, pPack, reinterpret_cast<FEObject *>(0xFFFFFFFB), ControlMask);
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
                QueuePackageUserTransfer(pPack, true, 0xFF);
                break;
            case MR_PassControlToParentCurrent:
                QueuePackageUserTransfer(pPack, false, ControlMask);
                break;
            case MR_PassControlToParentGlobal:
                QueuePackageUserTransfer(pPack, false, 0xFF);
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

// PC 005C4F60 | PS2 ProcessPackageCommands__7FEngine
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
                QueueMessage(0x334c5493, 0, pParent, reinterpret_cast<FEObject *>(0xFFFFFFFC), pNode->uControlMask);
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
                QueueMessage(0x334c5493, 0, pChild, reinterpret_cast<FEObject *>(0xFFFFFFFCu), pNode->uControlMask);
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
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x406415E3u, 0x911AB364u, 0xB5AF2461u, 0x5073EF13u, 0xD9FEEC59u, 0xC519BFBFu, 0xC519BFC0u, 0xC519BFC1u, 0xC519BFC2u, 0xC519BFC3u, 0xC519BFC4u, 0xC519BFC5u, 0xC519BFC6u, 0xC519BFC7u, 0xC519BFC8u
};
static unsigned int PadButtonHeldHash[2] = {
    0x447315AFu, 0x20AD4EB5u
};
static unsigned int PadReleasedHash[19] = {
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0xC12E9E27u, 0xC2F8FCC8u, 0xEBFCDA65u, 0x091DCD57u, 0x7A39195Du, 0xD4671F83u, 0xD871B0A4u, 0xDC7C41C5u, 0xE086D2E6u, 0xE4916407u, 0xE89BF528u, 0xECA68649u, 0xF0B1176Au, 0xF4BBA88Bu, 0xF8C639ACu
};

// PC 005C20A0 | PS2 ProcessPadsForPackage__7FEngineP9FEPackage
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
                    if (pJoyPad[controllerIndex].WasPressed(0x40)) {
                        Pressed = Pressed | Mask;
                        FromPadPressed[i] = FromPadPressed[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasReleased(0x40)) {
                        Released = Released | Mask;
                        FromPadReleased[i] = FromPadReleased[i] | static_cast<unsigned char>(1 << controllerIndex);
                    }
                    if (pJoyPad[controllerIndex].WasHeld(0x40)) {
                        Held = Held | Mask;
                        HeldFor[i] = HeldFor[i] > pJoyPad[controllerIndex].HeldFor(0x40) ? HeldFor[i] : pJoyPad[controllerIndex].HeldFor(0x40);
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
            if ((Pressed & 0x10) == 0)
                goto check_released;
            HeldButtons[4] = pCurButton;
            if ((pCurButton != 0) && pCurButton->FindResponse(0x0C407210u) != 0) {
                QueueMessage(0x0C407210u, 0, pPackage, pPackage->GetCurrentButton(), FromPadPressed[4]);
                QueueMessage(0x0C407210u, pPackage->GetCurrentButton(), pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), FromPadPressed[4]);
            } else if (pPackage->FindResponse(0x406415E3u) != 0) {
                QueueMessage(0x406415E3u, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), FromPadPressed[4]);
                QueueMessage(0x406415E3u, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), FromPadPressed[4]);
            }
            goto check_released;

        held_handler:
            if ((Held & Mask) != 0) {
                unsigned int PadMask = FromPadPressed[i];
                unsigned int MsgID = PadButtonHeldHash[i - 7];
                if ((pCurButton != 0) && pCurButton->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                    QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                } else if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                }
            }

        default_press:
            if ((Pressed & Mask) != 0) {
                unsigned int PadMask = FromPadPressed[i];
                HeldButtons[i] = pCurButton;
                unsigned int MsgID = PadButtonHash[i];
                if ((pCurButton != 0) && pCurButton->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                    QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                } else if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                }
            }

        check_released:
            if ((Released & Mask) != 0) {
                unsigned int PadMask = FromPadReleased[i];
                unsigned int MsgID = PadReleasedHash[i];
                if (HeldButtons[i] == pCurButton && pCurButton != 0) {
                    HeldButtons[i] = 0;
                    if (i == 4) {
                        MsgID = 0x936A6A7Fu;
                    }
                    if (pCurButton->FindResponse(MsgID) != 0) {
                        QueueMessage(MsgID, 0, pPackage, pCurButton, PadMask);
                        QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                    }
                }
                PadMask = FromPadReleased[i];
                if (pPackage->FindResponse(MsgID) != 0) {
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), PadMask);
                    QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
                }
            }

            if (MsgQ.GetNumElements() != 0) {
                ProcessMessageQueue();
            }
        }
        i = i + 1;
    }

    // Direction pad processing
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
            if (ImpulseDir[i].Index2 != 0xFF) {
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
                Compare = 0x78;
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
        if (ImpulseDir[i].Index2 != 0xFF) {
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
                if ((pCurButton->Flags & 0x00080000u) == 0) {
                    if (pResponse->FindResponse(0x104) == static_cast<unsigned int>(-1)) {
                        pNewButton = pPackage->GetButtonMap()->GetButtonFrom(pCurButton, ImpulseDir[i].Dir, pInterface, WrapMode);
                    }
                }
            } else {
                if ((pCurButton->Flags & 0x00080000u) == 0) {
                    pNewButton = pPackage->GetButtonMap()->GetButtonFrom(pCurButton, ImpulseDir[i].Dir, pInterface, WrapMode);
                }
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), PadMask);
            }
            QueueMessage(MsgID, pCurButton, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
            if (pNewButton != 0) {
                for (unsigned int j = 4; j < 19; j++) {
                    if (HeldButtons[j] != 0 && pCurButton != 0) {
                        unsigned int controllerMask;
                        unsigned int controllerMessage;
                        HeldButtons[j] = 0;
                        controllerMask = FromPadReleased[j];
                        controllerMessage = PadReleasedHash[j];
                        if (j == 4) {
                            controllerMessage = 0x936A6A7Fu;
                        }
                        if (pCurButton->FindResponse(controllerMessage) != 0) {
                            QueueMessage(controllerMessage, 0, pPackage, pCurButton, controllerMask);
                            QueueMessage(controllerMessage, pCurButton, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), controllerMask);
                        }
                    }
                }
                pPackage->SetCurrentButton(pNewButton, true);
            }
        } else {
            unsigned int MsgID = FEDirection_Message[ImpulseDir[i].Dir];
            if (pPackage->FindResponse(MsgID) != 0) {
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFD), PadMask);
                QueueMessage(MsgID, 0, pPackage, reinterpret_cast<FEObject *>(0xFFFFFFFB), PadMask);
            }
        }
    }
}
