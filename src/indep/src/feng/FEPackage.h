#pragma once
#include "FEList.h"
#include "FEObjectCallback.h"
#include "FEObject.h"
#include "FEButtonMap.h"
#include "FEGameInterface.h"
#include "FEMsgTargetList.h"
#include "FELibraryRef.h"
#include "FETypes.h"
class FEngine;
class PackageInitStateCB : public FEObjectCallback
{
public:
    bool Callback(FEObject* object) ;
};
class FEGroup;
class FEObjectCallback;
struct FELoadPackageDesc { char* pPackageName; unsigned int Type; };
struct FELoadPackageDescArray { unsigned int Num; FELoadPackageDesc Descs[1]; };
class FEObjectComment : public FEMinNode
{
public:
    unsigned int ObjectGUID;
    char* pStr;
    FEObjectComment();
    FEObjectComment* GetNext();
    FEObjectComment* GetPrev();
};
class FEObjectMouseState
{
public:
    FEObjectMouseState();
    ~FEObjectMouseState();
    FEObject* pObject;
    FEPoint Offset;
    unsigned int Flags;
    bool GetBit(unsigned int bit) { return (Flags & bit) != 0; }
    void SetBit(unsigned int bit, bool state) { if (state) Flags |= bit; else Flags &= ~bit; }
};
class FEPackage : public FENode
{

    friend class FEPackageReader;
    friend class FEngine;
    bool bExecuting;
    bool bUseIdleList;
    bool bIsLibrary;
    bool bStartEqualsAccept;
    bool bErrorScreen;
    int Priority;
    unsigned int Controllers;
    unsigned int OldControllers;
    bool bInputEnabled;
    unsigned int VersionNumber;
    FEngine* pEnginePtr;
    int iTickIncrement;
    char* pFilename;
    FEPackage* pParentPackage;
    unsigned int UserParam;
    FEMinList Objects;
    FEMinList Responses;
    unsigned int NumRequests;
    FEResourceRequest* pRequests;
    unsigned int NumMsgTargets;
    FEMsgTargetList* pMsgTargets;
    FEList LibrariesUsed;
    unsigned int NumLibRefs;
    FELibraryRef* pLibRefs;
    FEObject* pCurrentButton;
    FEButtonMap ButtonMap;
    char* pResourceNames;
    FEMinList Comments;
    static unsigned int uHoldDirtyFlags;
    FEObjectMouseState* MouseObjectStates;
    int NumMouseObjects;
    int NumMouseObjectsCounter;
    void IssueScriptMessages(FEngine* pEngine, FEObject* pObjPtr, FEScript* pScript, int tFrom, int tTo);
    void UpdateGroup(FEGroup* pGroup, int tDeltaTicks);
    void UpdateObjectTracks(FEObject* pObject, FEScript* pScript);
    void SetNumLibraryRefs(unsigned int NewCount);
public:
    FEPackage();
    virtual ~FEPackage();
    void SetFilename(const char* name);
    char* GetFilename() { return pFilename; }
    unsigned int GetVersion();
    unsigned int GetNumParentObjects();
    void SetExecute(bool bExec);
    void SetUseIdleList(bool bUseIdle) { bUseIdleList = bUseIdle; }
    bool UsesIdleList() { return bUseIdleList; }
    bool IsErrorScreen() const { return bErrorScreen; }
    void SetErrorScreen(bool value) { bErrorScreen = value; }
    int GetPriority() const { return Priority; }
    void SetPriority(int NewPri) { Priority = NewPri; }
    bool IsLibrary() const;
    void SetStartEqualsAccept(bool bVal);
    bool StartEqualsAccept() const { return bStartEqualsAccept; }
    unsigned int GetUserParam() const { return UserParam; }
    void SetUserParam(unsigned int NewParam) { UserParam = NewParam; }
    void SetParentPackage(FEPackage* pPack) { pParentPackage = pPack; }
    FEPackage* GetParentPackage() { return pParentPackage; }
    void BuildMessageTargetLists();
    void BuildButtonMap();
    void BuildMouseObjectStateList();
    bool Startup(FEGameInterface* pGameInterface);
    void Shutdown(FEGameInterface* pGameInterface);
    bool InitializePackage();
    unsigned int GetControlMask() const { return Controllers; }
    void SetControlMask(unsigned int ControlMask) { Controllers = ControlMask; }
    unsigned int GetOldControlMask() const { return OldControllers; }
    void SetOldControlMask(unsigned int ControlMask) { OldControllers = ControlMask; }
    bool IsInputEnabled() const { return bInputEnabled; }
    void SetInputEnabled(bool b);
    unsigned int GetNumResponses();
    FEMessageResponse* GetFirstResponse() { return static_cast<FEMessageResponse*>(Responses.GetHead()); }
    FEMessageResponse* GetResponse(unsigned int Index);
    FEMessageResponse* FindResponse(unsigned int MsgID);
    void AddResponse(FEMessageResponse* response) { Responses.InsertAfter(Responses.GetTail(), response); }
    void PurgeResponses();
    void RemoveResponse(FEMessageResponse* pResp);
    FEObject* GetCurrentButton() { return pCurrentButton; }
    void SetCurrentButton(FEObject* pNewButton, bool bSendMsgs);
    FEButtonMap* GetButtonMap();
    FEObject* FindObjectByName(const char* pName);
    FEObject* FindObjectByHash(unsigned int NameHash);
    FEObject* FindObjectByGUID(unsigned int GUID);
    void AddObject(FEObject* object) { Objects.AddTail(object); }
    void AddObjectAfter(FEObject* pObject, FEObject* pAddAfter);
    void RemoveObject(FEObject* object) { Objects.RemNode(object); }
    FEObject* GetFirstObject() { return static_cast<FEObject*>(Objects.GetHead()); }
    FEObject* GetLastObject();
    void Update(FEngine* pEngine, int tDeltaTicks);
    bool ForAllChildren(FEGroup* pGroup, FEObjectCallback& Callback);
    bool ForAllObjects(FEObjectCallback& Callback);
    FEPackage* GetNext() { return static_cast<FEPackage*>(FEMinNode::GetNext()); }
    FEPackage* GetPrev() { return static_cast<FEPackage*>(FEMinNode::GetPrev()); }
    FEMsgTargetList* GetMessageTargetList(unsigned int Index) const;
    unsigned int GetNumMessageTargets() const;
    FEMsgTargetList* GetMessageTargets(unsigned int MsgID);
    FELoadPackageDescArray* GetLoadPackageDescArray();
    void FreeLoadPackageDescArray(FELoadPackageDescArray* pDescArray) const;
    const char* FindComment(unsigned int ObjectGUID);
    void SetComment(unsigned int ObjectGUID, const char* pString);
    FEMinList& GetCommentList();
    void AddMouseObjectState(FEObject* obj);
    void UpdateMouseObjectOffsets(FEObject* obj);
    FEObjectMouseState* GetMouseObjectStates() { return MouseObjectStates; }
    FEObjectMouseState* GetMouseObjectState(FEObject* obj);
    int GetNumMouseObjects() const { return NumMouseObjects; }
    bool AddLibraryReference(unsigned int ObjGUID, unsigned int LibGUID, FEPackage* pLibPackage);
    FELibraryRef* FindLibraryReference(unsigned int ObjGUID) const;
    bool RemoveLibraryReference(unsigned int ObjGUID);
    unsigned int NumLibraryReferences() const;
    FELibraryRef* GetLibraryReference(unsigned int index) const { return &pLibRefs[index]; }
    void PurgeUnusedPackageLibraries();
    FEList& GetLibraryList() { return LibrariesUsed; }
    void ConnectObjectScripts(FEObject* feObject, FEGameInterface* feGameInterface);
    void ConnectObjectResources();
    void ConnectTargetLists();
    void ConnectButtonMap();
    void UpdateObject(FEObject* pObject, int tDeltaTicks);
    void SetTickIncrement(int tDeltaTicks) { iTickIncrement = tDeltaTicks; }
};

inline void FEPackage::SetExecute(bool bExec) { bExecuting=bExec; }
inline void FEPackage::SetInputEnabled(bool enabled) { bInputEnabled=enabled; }
inline FEButtonMap* FEPackage::GetButtonMap() { return &ButtonMap; }
inline bool FEPackage::IsLibrary() const { return bIsLibrary; }

inline void FEPackage::Shutdown(FEGameInterface* game)
{
    if (game != 0)
        game->UnloadResources(this, NumRequests, pRequests);
}
