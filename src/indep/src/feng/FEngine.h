#ifndef FENGINE_H_
#define FENGINE_H_
#include "FEJoyPad.h"
#include "FEMouse.h"
#include "FEPackageList.h"
#include "FEObjectSorter.h"
#include "FETypeLib.h"
#include "FEButtonMap.h"
class FEGroup;
class FEGameInterface;
class FEObjectCallback;
class FEObjectMouseState;
class FEMatrix4;
class FEMessageResponse;

#define MsgTarget_All ((FEObject *)0)                 
#define MsgTarget_Game ((FEObject *)-1)               
#define MsgTarget_Global ((FEObject *)-2)             
#define MsgTarget_Package ((FEObject *)-3)            
#define MsgTarget_PackageAndContents ((FEObject *)-4) 
#define MsgTarget_Sound ((FEObject *)-5)              
#define MsgTarget_Input ((FEObject *)-6)              
#define MsgTargetValue_All 0                          
#define MsgTargetValue_Game -1                        
#define MsgTargetValue_Global -2                      
#define MsgTargetValue_Package -3                     
#define MsgTargetValue_PackageAndContents -4          
#define MsgTargetValue_Sound -5                       
#define MsgTargetValue_Input -6                       

enum FE_PACKAGE_PRIORITY {
    FE_PACKAGE_PRIORITY_FIFTH_CLOSEST = 100,
    FE_PACKAGE_PRIORITY_FOURTH_CLOSEST = 101,
    FE_PACKAGE_PRIORITY_THIRD_CLOSEST = 102,
    FE_PACKAGE_PRIORITY_SECOND_CLOSEST = 103,
    FE_PACKAGE_PRIORITY_CLOSEST = 104,
    FE_PACKAGE_PRIORITY_ERROR = 105,
};

struct FEPackageButtonRec {
    unsigned int PackageHash; 
    unsigned int ButtonGUID;  
};

class FEPackageCommand : public FENode {
  public:
    FEPackageCommand() : iCommand(0), uControlMask(0), pPackage(0) {} 

    int iCommand;        
    unsigned int uControlMask;    
    FEPackage *pPackage; 
};

class FEngine {
  private:
    bool bExecuting;       
    bool bMouseActive;     
    bool bLoadObjectNames; 
    bool bLoadScriptNames; 

    FEJoyPad *pJoyPad; 
    FEMouse Mouse;     

    unsigned int FastRep, FastRepCache; 
    unsigned int PadHoldRegistered;     
    unsigned int HoldDecrement[19];     
    FEObject *HeldButtons[19]; 
    FEButtonWrapMode WrapMode; 

    unsigned int NumJoyPads;    
    unsigned short uGroupContext; 

    FEPackageList PackList; 
    FEList IdleList;        

    FEList LibraryList;          
    FEGameInterface *pInterface; 

    FEObjectSorter<1024> Sorter; 
    FEMinList MsgQ;              
    FEList PackageCommands;      

    FETypeLib TypeLib; 

    int CurrentPackageRecordIndex;      
    char RecordedPackageNames[16][256]; 

    int NextButtonRecordIndex;                     
    FEPackageButtonRec RecordedPackageButtons[32]; 

    bool bErrorScreenMode; 

    bool bRenderedRecently; 

    static unsigned int SysGUID; 

    bool bDebugMessages; 
  private:
    void RenderGroup(FEGroup *pGroup, FEMatrix4 &stParent, FEMatrix4 &stView, unsigned short uContext);
    void RenderObject(FEObject *pObj, FEMatrix4 &stView, unsigned short uContext);
    void ProcessPadsForPackage(FEPackage *pPackage);                                      
    void ProcessMouseForPackage(FEPackage *pPackage);                                     
    void UpdateMouseState(FEPackage *pkg, FEObjectMouseState *state, float mx, float my); 
  private:
    void ProcessMessageQueue(); 
  private:
    bool ProcessListBoxResponses(FEObject *pObj, FEPackage *pPack, unsigned int MsgID);

    bool ProcessCodeListBoxResponses(FEObject *pObj, FEPackage *pPack, unsigned int MsgID);

    void ProcessObjectMessage(FEObject *pObj, FEPackage *pPack, unsigned int MsgID, unsigned int ControlMask);

    void ProcessGlobalMessage(FEPackage *pPack, unsigned int MsgID, unsigned int ControlMask);

    void ProcessResponses(FEMessageResponse *pRespList, FEObject *pObj, FEPackage *pPack, unsigned int ControlMask);

  private:
    FEPackage *FindPackageWithControl(); 

    FEPackageCommand *FindQueuedNodeWithControl(); 

    void ProcessPackageCommands(); 

  public:
    void ToggleErrorScreenMode(bool b) { bErrorScreenMode = b; }

    bool IsErrorScreenMode() { return bErrorScreenMode; }

    FEObjectSorter<1024> &GetSorter();

    FEngine(); 
    ~FEngine();
    void ReleaseAll(); 

    FEPackage *LoadPackage(const void *pPackageData, bool bLoadAsLibrary);
    bool UnloadPackage(FEPackage *pPackage);        
    void UnloadLibraryPackage(FEPackage *pLibPack); 

    void SetExecution(bool bProcessEverything);          
    void SetProcessInput(FEPackage *pkg, bool bProcess); 

    void SetInitialState(); 

    void SetNumJoyPads(unsigned char Count);
    FEJoyPad *GetJoyPad(unsigned char Index) ;
    void SetUseMouse(bool bUseMouse) ; 
    FEMouse *GetMouse() ;              

    FETypeLib &GetTypeLib() { return TypeLib; } 

    void SetLoadObjectNames(bool bLoadNames) ; 
    bool GetLoadObjectNames() const ;

    void SetLoadScriptNames(bool bLoadNames) ; 
    bool GetLoadScriptNames() const ;

    void SetWrapMode(FEButtonWrapMode NewMode) ; 
    FEButtonWrapMode GetWrapMode() ;             

    static unsigned int GetNextGUID() { return SysGUID++; }
    static unsigned int GetSysGUID() ;

    static void SetSysGUID(unsigned int NewGUID) ;

    void SetInterface(FEGameInterface *pNewInterface) { pInterface = pNewInterface; }

    void FlushRenderCache(); 

    void ResetState(); 

    void Update(const int tDeltaTicks, unsigned int lock);

    void Render(); 

    FEPackage *GetFirstIdle() const;

    void AddToIdleList(FEPackage *pPack);      
    void RemoveFromIdleList(FEPackage *pPack); 

    FEPackage *FindIdlePackage(const char *pName) const;

    FEPackage *GetFirstLibrary() const;

    void AddToLibraryList(FEPackage *pPack);      
    void RemoveFromLibraryList(FEPackage *pPack); 

    FEPackage *FindLibraryPackage(const char *pFilename) const;

    FEPackage *FindLibraryPackage(unsigned int NameHash) const;

    FEPackage *FindLibraryPackage(FEPackage *pPack) const;

    FEPackage *PushPackage(const char *pPackageName, const unsigned char Level, const unsigned int ControlMask);

  private:
    void QueuePackageCommand(int command, unsigned int ControlMask, const char *pPackageName);
  public:

    void QueuePackageSwitch(const char *pPackageName, unsigned int ControlMask);

    void QueuePackagePush(const char *pPackageName, unsigned int ControlMask);

    void QueuePackagePop(); 

    void QueuePackageUserTransfer(FEPackage *pFrom, bool bToChild, unsigned int ControlMask);

    void QueueMessage(unsigned int MsgID, FEObject *pFrom, FEPackage *pFromPackage, FEObject *pTo, unsigned int ControlMask);

    void SendMessageToGame(unsigned int MsgID, FEObject *pFrom, FEPackage *pFromPackage, unsigned int uControlMask);

    FEObject *FindObject(unsigned int Hash, const char *pPackageName) const;

    FEObject *FindObject(const char *pObjectName, const char *pPackageName) const;

    FEPackageList *GetPackageList() { return &PackList; }

    bool ForAllObjects(FEObjectCallback &Callback); 

    bool IsPackageBeingPopped(const char *pPackageName);

    int GetNumPackagesBelowPriority(unsigned char priority);

    bool PackageHasCommands(const char *pPackageName);

    void RecordLastPackageButton(unsigned int PackageHash, unsigned int ButtonGUID);

    unsigned int RecallLastPackageButton(unsigned int PackageHash);

    void ClearRememberedPackageButtons(); 

    bool RecordPackageMarker(const char *pPackageName);

    int GetNumPackageMarkers() const { return CurrentPackageRecordIndex; }

    const char *GetPackageMarker(unsigned int Index) const ;

    const char *RecallPackageMarker(); 

    void ClearPackageMarkers(); 

    void DebugMessages(bool bDebug) ; 
};

// Original SetUseMouse contract, inlined PC00516944..0051694E.
inline void FEngine::SetUseMouse(bool useMouse) { bMouseActive=useMouse; }

inline void FEngine::QueuePackagePush(const char* name,unsigned int controlMask)
{
    QueuePackageCommand(2,controlMask,name);
}
#endif
