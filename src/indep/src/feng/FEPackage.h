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
    // Access declarations inferred from original named reader/engine methods and
    // their direct PC member accesses; supporting upstream hint, not a raw debug fact.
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
    void IssueScriptMessages(FEngine*, FEObject*, FEScript*, int, int);
    void UpdateGroup(FEGroup*, int);
    void UpdateObjectTracks(FEObject*, FEScript*);
    void SetNumLibraryRefs(unsigned int);
public:
    FEPackage();
    virtual ~FEPackage();
    void SetFilename(const char* name);
    char* GetFilename() { return pFilename; }
    unsigned int GetVersion();
    unsigned int GetNumParentObjects();
    void SetExecute(bool);
    void SetUseIdleList(bool value) { bUseIdleList = value; }
    bool UsesIdleList() { return bUseIdleList; }
    bool IsErrorScreen() const { return bErrorScreen; }
    void SetErrorScreen(bool value) { bErrorScreen = value; }
    int GetPriority() const { return Priority; }
    void SetPriority(int value) { Priority = value; }
    bool IsLibrary() const;
    void SetStartEqualsAccept(bool);
    bool StartEqualsAccept() const { return bStartEqualsAccept; }
    unsigned int GetUserParam() const { return UserParam; }
    void SetUserParam(unsigned int value) { UserParam = value; }
    void SetParentPackage(FEPackage* package) { pParentPackage = package; }
    FEPackage* GetParentPackage() { return pParentPackage; }
    void BuildMessageTargetLists();
    void BuildButtonMap();
    void BuildMouseObjectStateList();
    bool Startup(FEGameInterface*);
    void Shutdown(FEGameInterface*);
    bool InitializePackage();
    unsigned int GetControlMask() const { return Controllers; }
    void SetControlMask(unsigned int mask) { Controllers = mask; }
    unsigned int GetOldControlMask() const { return OldControllers; }
    void SetOldControlMask(unsigned int value) { OldControllers = value; }
    bool IsInputEnabled() const { return bInputEnabled; }
    void SetInputEnabled(bool);
    unsigned int GetNumResponses();
    FEMessageResponse* GetFirstResponse() { return static_cast<FEMessageResponse*>(Responses.GetHead()); }
    FEMessageResponse* GetResponse(unsigned int);
    FEMessageResponse* FindResponse(unsigned int);
    void AddResponse(FEMessageResponse* response) { Responses.InsertAfter(Responses.GetTail(), response); }
    void PurgeResponses();
    void RemoveResponse(FEMessageResponse*);
    FEObject* GetCurrentButton() { return pCurrentButton; }
    void SetCurrentButton(FEObject*, bool);
    FEButtonMap* GetButtonMap();
    FEObject* FindObjectByName(const char*);
    FEObject* FindObjectByHash(unsigned int);
    FEObject* FindObjectByGUID(unsigned int);
    void AddObject(FEObject* object) { Objects.AddTail(object); }
    void AddObjectAfter(FEObject*, FEObject*);
    void RemoveObject(FEObject* object) { Objects.RemNode(object); }
    FEObject* GetFirstObject() { return static_cast<FEObject*>(Objects.GetHead()); }
    FEObject* GetLastObject();
    void Update(FEngine*, int);
    bool ForAllChildren(FEGroup*, FEObjectCallback&);
    bool ForAllObjects(FEObjectCallback&);
    FEPackage* GetNext() { return static_cast<FEPackage*>(FEMinNode::GetNext()); }
    FEPackage* GetPrev() { return static_cast<FEPackage*>(FEMinNode::GetPrev()); }
    FEMsgTargetList* GetMessageTargetList(unsigned int) const;
    unsigned int GetNumMessageTargets() const;
    FEMsgTargetList* GetMessageTargets(unsigned int);
    FELoadPackageDescArray* GetLoadPackageDescArray();
    void FreeLoadPackageDescArray(FELoadPackageDescArray*) const;
    const char* FindComment(unsigned int);
    void SetComment(unsigned int, const char*);
    FEMinList& GetCommentList();
    void AddMouseObjectState(FEObject*);
    void UpdateMouseObjectOffsets(FEObject*);
    FEObjectMouseState* GetMouseObjectStates() { return MouseObjectStates; }
    FEObjectMouseState* GetMouseObjectState(FEObject*);
    int GetNumMouseObjects() const { return NumMouseObjects; }
    bool AddLibraryReference(unsigned int, unsigned int, FEPackage*);
    FELibraryRef* FindLibraryReference(unsigned int) const;
    bool RemoveLibraryReference(unsigned int);
    unsigned int NumLibraryReferences() const;
    FELibraryRef* GetLibraryReference(unsigned int index) const { return &pLibRefs[index]; }
    void PurgeUnusedPackageLibraries();
    FEList& GetLibraryList() { return LibrariesUsed; }
    void ConnectObjectScripts(FEObject*, FEGameInterface*);
    void ConnectObjectResources();
    void ConnectTargetLists();
    void ConnectButtonMap();
    void UpdateObject(FEObject*, int);
    void SetTickIncrement(int value) { iTickIncrement = value; }
};

inline void FEPackage::SetExecute(bool execute) { bExecuting=execute; }
inline void FEPackage::SetInputEnabled(bool enabled) { bInputEnabled=enabled; }
inline FEButtonMap* FEPackage::GetButtonMap() { return &ButtonMap; }
inline bool FEPackage::IsLibrary() const { return bIsLibrary; }

inline void FEPackage::Shutdown(FEGameInterface* game)
{
    if (game != 0)
        game->UnloadResources(this, NumRequests, pRequests);
}
