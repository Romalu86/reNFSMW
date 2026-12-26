#include "../../Identifiers/FrontEnd.hpp"
#include <cstring>
#include "../../../bware/inc/bware.hpp"
#include "../../misc/Timer.hpp"
#include "../../misc/GameFlow.hpp"
#include "../FEPackageData.hpp"
#include "../FEPackageManager.hpp"
#include "FEngInterface.hpp"

class cFEngGameInterface : public FEGameInterface
{
public:
    static cFEngGameInterface* pInstance;
    cFEngGameInterface();
    virtual ~cFEngGameInterface();
    bool LoadResources(FEPackage* pPackage,int Count,FEResourceRequest* pList) ;
    bool UnloadResources(FEPackage* pPackage,int Count,FEResourceRequest* pList) ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
    void NotifySoundMessage(unsigned int message,FEObject* object,unsigned int ControlMask,unsigned int pPackagePtr) ;
    void GenerateRenderContext(unsigned short uContext,FEObject* object) ;
    bool GetContextTransform(unsigned short uContext,FEMatrix4& matrix) ;
    void RenderObject(FEObject* pObject) ;
    void GetViewTransformation(FEMatrix4* pView) ;
    void BeginPackageRendering(FEPackage* pPackage) ;
    void EndPackageRendering(FEPackage* pPackage) ;
    unsigned char* GetPackageData(const char* pPackageName,unsigned char** pBlockStart,bool& bDeleteBlock) ;
    void PackageWasLoaded(FEPackage* pPackage) ;
    bool PackageWillUnload(FEPackage* pPackage) ;
    unsigned int GetJoyPadMask(unsigned char feng_pad_index) ;
    void GetMouseInfo(FEMouseInfo& Info) ;
    bool DoesPointTouchObject(float xPos,float yPos,FEObject* pButton) ;
    void OutputWarning(const char* pString,FEng_WarningLevel WarningLevel) ;
private:
    bool RenderThisPackage;
    int iGameMode;
};

cFEng::cFEng()
{
    bWasPaused=false;
    mFEng=::new ("FEngine", 0) FEngine;
    mFEng->SetInterface(cFEngGameInterface::pInstance);
    mFEng->SetNumJoyPads(1);
    mFEng->SetInitialState();
    mFEng->SetExecution(true);
    mFEng->SetUseMouse(true);
}

#pragma bss_seg(".bss$211")
cFEng* cFEng::mInstance;
#pragma bss_seg()
Timer MessengerCreationTimer;

void cFEng::Init()
{
    if (!mInstance)
    {
        mInstance = ::new ("cFEng", 0) cFEng;
        MessengerCreationTimer.ResetLow();
    }
}

void cFEng::PushNoControlPackage(const char* pPackageName, FE_PACKAGE_PRIORITY pPriority)
{ mFEng->PushPackage(pPackageName, static_cast<unsigned char>(pPriority), 0); }

void cFEng::PopNoControlPackage(const char* pPackageName)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(pPackageName);
    mFEng->UnloadPackage(package);
}

void cFEng::QueueChildPackagePops(const char* name)
{
    FEPackage* parent = FindPackage(name);
    FEPackage* package = mFEng->GetPackageList()->GetFirstPackage();
    while (package != 0)
    {
        FEPackage* next = package->GetNext();
        if (package->GetParentPackage() == parent &&
            bStrCmp(package->GetName(), parent->GetName()) != 0 && package->GetPriority() < 100)
        {
            QueueChildPackagePops(package->GetName());
            cFEng::Get()->QueuePackagePop(1);
        }
        package = next;
    }
}

void cFEng::Service()
{
    unsigned int lock = TheGameFlowManager.IsInGame() && WorldTimeElapsed > 0.0f;
    mFEng->Update(static_cast<int>(static_cast<long long>(static_cast<float>(RealTimeElapsed) * 1200.0f)), lock);
}

void cFEng::ServiceFengOnly()
{ mFEng->Update(0, 0); }

bool cFEng::RecordPackageMarker(const char* pkg_name)
{ return mFEng->RecordPackageMarker(pkg_name); }

int cFEng::GetNumPackageMarkers()
{ return mFEng->GetNumPackageMarkers(); }

const char* cFEng::RecallPackageMarker()
{ return mFEng->RecallPackageMarker(); }

const char* cFEng::PeekPackageMarker()
{
    const char* name = mFEng->RecallPackageMarker();
    mFEng->RecordPackageMarker(name);
    return name;
}

FEPackage* cFEng::FindPackageWithControl()
{
    FEPackageList* list = mFEng->GetPackageList();
    if (list)
        for (FEPackage* package = list->GetLastPackage(); package; package = package->GetPrev())
            if (package->GetControlMask()) return package;
    return 0;
}

FEPackage* cFEng::FindPackageAtBase()
{
    FEPackageList* list = mFEng->GetPackageList();
    return list ? list->GetFirstPackage() : 0;
}

FEPackage* cFEng::FindPackageActive(const char* pPackageName)
{ return mFEng->GetPackageList()->FindPackage(pPackageName); }

FEPackage* cFEng::FindPackageIdle(const char* pPackageName)
{ return mFEng->FindIdlePackage(pPackageName); }

FEPackage* cFEng::FindPackage(const char* pPackageName)
{
    if (pPackageName && std::strlen(pPackageName) != 0)
    {
        if (FEPackageData::IsInScreenConstructor())
            return FEPackageManager::Get()->FindPackage(pPackageName);
        FEPackage* package = FindPackageActive(pPackageName);
        if (package) return package;
        return FindPackageIdle(pPackageName);
    }
    return 0;
}

bool cFEng::IsPackagePushed(const char* pPackageName)
{
    if (FEPackageData::IsInScreenConstructor())
        return (FEPackageManager::Get()->FindPackage(pPackageName) != 0) ? true : false;
    return (FindPackageActive(pPackageName) != 0) ? true : false;
}

bool cFEng::IsPackageInControl(const char* pPackageName)
{
    FEPackage* package = FindPackageWithControl();
    if (!package) return false;
    return bStrCmp(pPackageName, package->GetName()) == 0;
}

void cFEng::QueueMessage(unsigned int pMessage, const char* pPackageName, FEObject* target, unsigned int controlMask)
{
    if (pPackageName)
    {
        FEPackage* package = FindPackage(pPackageName);
        if (package) mFEng->QueueMessage(pMessage, 0, package, target, controlMask);
    }
    else
    {
        FEPackageList* list = mFEng->GetPackageList();
        if (list)
            for (FEPackage* package = list->GetFirstPackage(); package; package = package->GetNext())
                mFEng->QueueMessage(pMessage, 0, package, target, 0);
    }
}

void cFEng::QueueGameMessage(unsigned int pMessage, const char* pPackageName, unsigned int controlMask)
{ QueueMessage(pMessage, pPackageName, MsgTarget_Game, controlMask); }

void cFEng::QueuePackageMessage(unsigned int pMessage, const char* pPackageName, FEObject* object)
{
    if (object)
        QueueMessage(pMessage, pPackageName, object, FE_MSG_ALL_PLAYERS);
    else
        QueueMessage(pMessage, pPackageName, MsgTarget_PackageAndContents, FE_MSG_ALL_PLAYERS);
}

void cFEng::QueueSoundMessage(unsigned int pMessage, const char* pPackageName)
{
    FEPackage* package = FindPackage(pPackageName);
    if (package) mFEng->QueueMessage(pMessage, 0, package, MsgTarget_Sound, 0);
}

#include "../FEManager.hpp"
#include "../FEJoyInput.hpp"
#include "../../Input/ActionQueue.h"
#include "../FEObjectCallbacks.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../eaxsound/EAXSound.hpp"
void HideEverySingleHud();
void SoundPause(bool bpause,eSNDPAUSE_REASON esndpause);void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);

void cFEng::PauseAllSystems()
{
    INIS* nis=UTL::Collections::Singleton<INIS>::Get();
    if(nis) nis->Pause();
    SoundPause(true,static_cast<eSNDPAUSE_REASON>(-1));
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(16),const_cast<char*>("PauseAllSystems"));
}

void cFEng::ResumeAllSystems(bool flushActions)
{
    SoundPause(false,static_cast<eSNDPAUSE_REASON>(-1));
    SetSoundControlState(false,static_cast<eSNDCTLSTATE>(16),const_cast<char*>("PauseAllSystems"));
    INIS* nis=UTL::Collections::Singleton<INIS>::Get();
    if(nis) nis->UnPause();
    if(flushActions) cFEngJoyInput::Get()->FlushActions();
}

#pragma inline_depth(0)
static inline void QueueScreenPackage(FEngine* engine, const char* name, unsigned int mask, bool replace)
{
    if (replace) engine->QueuePackageSwitch(name,mask);
    else engine->QueuePackagePush(name,mask);
}

#pragma inline_depth(1)
void cFEng::QueuePackagePush(const char* pPackageName,int pArg,unsigned int ControlMask,bool pSuppressSimPause)
{
    if(TheGameFlowManager.IsInGame() && !pSuppressSimPause && !FEManager::IsPaused())
    {
        FEManager::mPauseReason[FEManager::mPauseRequest++] = pPackageName;
        HideEverySingleHud();
        if(!IsPackagePushed("InGameBackground.fng")) QueueScreenPackage(mFEng,"InGameBackground.fng",0,false);
    }
    FEPackageManager::Get()->SetPackageDataArg(pPackageName,pArg);
    QueueScreenPackage(mFEng,pPackageName,ControlMask,false);
    cFEngJoyInput* input=cFEngJoyInput::Get();
    for (int port=0;port<1;++port)
        if (!input->mActionQ[port]->IsEnabled()) {
            input=cFEngJoyInput::Get();
            if (!input->mActionQ[0]->IsEnabled()) {
                input->mActionQ[0]->Enable(true);
                input->mActionQ[0]->Flush();
            }
            break;
        }
}

void cFEng::QueuePackageSwitch(const char* pPackageName,int pArg,unsigned int ControlMask,bool pSuppressSimPause)
{
    if(TheGameFlowManager.IsInGame() && !pSuppressSimPause && !FEManager::IsPaused())
    {
        FEManager::mPauseReason[FEManager::mPauseRequest++] = pPackageName;
        HideEverySingleHud();
        if(!IsPackagePushed("InGameBackground.fng")) QueueScreenPackage(mFEng,"InGameBackground.fng",0,false);
    }
    FEPackageManager::Get()->SetPackageDataArg(pPackageName,pArg);
    QueueScreenPackage(mFEng,pPackageName,ControlMask,true);
    if (!cFEngJoyInput::Get()) return;
    cFEngJoyInput* input=cFEngJoyInput::Get();
    for (int port=0;port<1;++port)
        if (!input->mActionQ[port]->IsEnabled()) {
            input=cFEngJoyInput::Get();
            if (!input->mActionQ[0]->IsEnabled()) {
                input->mActionQ[0]->Enable(true);
                input->mActionQ[0]->Flush();
            }
            break;
        }
}

#pragma inline_depth()
void cFEng::QueuePackagePop(int numPackagesToPop)
{
    int count=mFEng->GetNumPackagesBelowPriority(100);
    if(numPackagesToPop<=0 || numPackagesToPop>count) numPackagesToPop=count;
    for(int i=0;i<numPackagesToPop;++i) mFEng->QueuePackagePop();
    if(mFEng->GetNumPackagesBelowPriority(100)<=0)
    {
        if(TheGameFlowManager.IsInGame() && FEManager::IsPaused()) --FEManager::mPauseRequest;
        cFEngJoyInput* input=cFEngJoyInput::Get();
        for (int port=0;port<1;++port)
            if (!input->mActionQ[port]->IsEnabled()) return;
        input=cFEngJoyInput::Get();
        input->mActionQ[0]->Enable(false);
        input->mActionQ[0]->Flush();
    }
}

void cFEng::MakeLoadedPackagesDirty()
{
    FEPackageList* list=mFEng->GetPackageList();
    if(list)
    {
        ObjectDirtySetter setter;
        for(FEPackage* package=list->GetFirstPackage();package;package=package->GetNext())
        {
            setter.pRenderInfo=HACK_FEPkgMgr_GetPackageRenderInfo(package);
            package->ForAllObjects(setter);
        }
    }
}

void cFEng::PushErrorPackage(const char* pPackageName,int pArg,unsigned int ControlMask)
{
    FEPackageManager::Get()->SetPackageDataArg(pPackageName,pArg);
    mFEng->PushPackage(pPackageName,105,ControlMask)->SetErrorScreen(true);
    mFEng->ToggleErrorScreenMode(true);
    if(FEManager::IsPaused() && !bWasPaused) { bWasPaused=false;return; }
    bWasPaused=true;
    FEManager::RequestPauseSimulation(pPackageName);
    PauseAllSystems();
}

#pragma optimize("s", on)
void cFEng::PopErrorPackage()
{
    mFEng->QueuePackagePop();
    mFEng->ToggleErrorScreenMode(false);
    if(bWasPaused)
    {
        ResumeAllSystems(true);
        if(FEManager::IsPaused()) FEManager::RequestUnPauseSimulation(0);
    }
}
#pragma optimize("", on)

void cFEng::PopErrorPackage(int port)
{
    mFEng->QueuePackagePop();
    mFEng->ToggleErrorScreenMode(false);
    FEManager* frontendManager=FEManager::Get();
    frontendManager->ClearControllerError(port);
    if(bWasPaused)
    {
        if(!frontendManager->WaitingForControllerError()) ResumeAllSystems(true);
        FEManager::RequestUnPauseSimulation(0);
    }
}
