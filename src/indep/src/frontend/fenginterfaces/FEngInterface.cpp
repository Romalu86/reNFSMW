#include <cstring>
#include "../../../bware/inc/bware.hpp"
#include "../../misc/Timer.hpp"
#include "../../misc/GameFlow.hpp"
#include "../FEPackageData.hpp"
#include "../FEPackageManager.hpp"
#include "FEngInterface.hpp"


// Same complete class declaration used by FEGameInterface.cpp and FEManager.cpp.
class cFEngGameInterface : public FEGameInterface
{
public:
    static cFEngGameInterface* pInstance;
    cFEngGameInterface();
    virtual ~cFEngGameInterface();
    bool LoadResources(FEPackage*,int,FEResourceRequest*) ;
    bool UnloadResources(FEPackage*,int,FEResourceRequest*) ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void NotifySoundMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void GenerateRenderContext(unsigned short,FEObject*) ;
    bool GetContextTransform(unsigned short,FEMatrix4&) ;
    void RenderObject(FEObject*) ;
    void GetViewTransformation(FEMatrix4*) ;
    void BeginPackageRendering(FEPackage*) ;
    void EndPackageRendering(FEPackage*) ;
    unsigned char* GetPackageData(const char*,unsigned char**,bool&) ;
    void PackageWasLoaded(FEPackage*) ;
    bool PackageWillUnload(FEPackage*) ;
    unsigned int GetJoyPadMask(unsigned char) ;
    void GetMouseInfo(FEMouseInfo&) ;
    bool DoesPointTouchObject(float,float,FEObject*) ;
    void OutputWarning(const char*,FEng_WarningLevel) ;
private:
    bool RenderThisPackage;
    int iGameMode;
};

// Complete PC005168D0..0051695C; own original procedure00E480D8.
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
static_assert(sizeof(FEngine)==0x5250,"Native FEngine allocation extent");

#pragma bss_seg(".bss$211")
cFEng* cFEng::mInstance;
#pragma bss_seg()
Timer MessengerCreationTimer;

// PC 005256D0; the timer is reset only when the singleton is first allocated.
void cFEng::Init()
{
    if (!mInstance)
    {
        mInstance = ::new ("cFEng", 0) cFEng;
        MessengerCreationTimer.ResetLow();
    }
}

// PC 00516990 | PS2 PushNoControlPackage__5cFEngPCc19FE_PACKAGE_PRIORITY
void cFEng::PushNoControlPackage(const char* name, FE_PACKAGE_PRIORITY priority)
{ mFEng->PushPackage(name, static_cast<unsigned char>(priority), 0); }

// PC 005169B0 | PS2 PopNoControlPackage__5cFEngPCc
void cFEng::PopNoControlPackage(const char* name)
{
    FEPackage* package = FEPackageManager::Get()->FindPackage(name);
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

// PC 005169D0 | PS2 Service__5cFEng
void cFEng::Service()
{
    unsigned int lock = TheGameFlowManager.IsInGame() && WorldTimeElapsed > 0.0f;
    mFEng->Update(static_cast<int>(static_cast<long long>(static_cast<float>(RealTimeElapsed) * 1200.0f)), lock);
}

// PC 00516A20 | PS2 ServiceFengOnly__5cFEng
void cFEng::ServiceFengOnly()
{ mFEng->Update(0, 0); }


// PC 00516A40 | PS2 RecordPackageMarker__5cFEngPCc
bool cFEng::RecordPackageMarker(const char* name)
{ return mFEng->RecordPackageMarker(name); }

// PC 00516A50 | PS2 GetNumPackageMarkers__5cFEng
int cFEng::GetNumPackageMarkers()
{ return mFEng->GetNumPackageMarkers(); }

// PC 00516A60 | PS2 RecallPackageMarker__5cFEng
const char* cFEng::RecallPackageMarker()
{ return mFEng->RecallPackageMarker(); }

// PC 00516A70 | PS2 PeekPackageMarker__5cFEng
const char* cFEng::PeekPackageMarker()
{
    const char* name = mFEng->RecallPackageMarker();
    mFEng->RecordPackageMarker(name);
    return name;
}

// PC 00516A90 | PS2 FindPackageWithControl__5cFEng
FEPackage* cFEng::FindPackageWithControl()
{
    FEPackageList* list = mFEng->GetPackageList();
    if (list)
        for (FEPackage* package = list->GetLastPackage(); package; package = package->GetPrev())
            if (package->GetControlMask()) return package;
    return 0;
}

// PC 00516AC0 | PS2 FindPackageAtBase__5cFEng
FEPackage* cFEng::FindPackageAtBase()
{
    FEPackageList* list = mFEng->GetPackageList();
    return list ? list->GetFirstPackage() : 0;
}

// PC 00516AD0 | PS2 FindPackageActive__5cFEngPCc
FEPackage* cFEng::FindPackageActive(const char* name)
{ return mFEng->GetPackageList()->FindPackage(name); }

// PC 00516AE0 | PS2 FindPackageIdle__5cFEngPCc
FEPackage* cFEng::FindPackageIdle(const char* name)
{ return mFEng->FindIdlePackage(name); }

// PC 00516AF0 | PS2 FindPackage__5cFEngPCc
FEPackage* cFEng::FindPackage(const char* name)
{
    if (name && std::strlen(name) != 0)
    {
        if (FEPackageData::IsInScreenConstructor())
            return FEPackageManager::Get()->FindPackage(name);
        FEPackage* package = FindPackageActive(name);
        if (package) return package;
        return FindPackageIdle(name);
    }
    return 0;
}

// PC 00516B50 | PS2 IsPackagePushed__5cFEngPCc
bool cFEng::IsPackagePushed(const char* name)
{
    if (FEPackageData::IsInScreenConstructor())
        return (FEPackageManager::Get()->FindPackage(name) != 0) ? true : false;
    return (FindPackageActive(name) != 0) ? true : false;
}

// PC 00516B90 | PS2 IsPackageInControl__5cFEngPCc
bool cFEng::IsPackageInControl(const char* name)
{
    FEPackage* package = FindPackageWithControl();
    if (!package) return false;
    return bStrCmp(name, package->GetName()) == 0;
}

// PC 00516BE0 | PS2 QueueMessage__5cFEngUiPCcP8FEObjectUi
void cFEng::QueueMessage(unsigned int message, const char* name, FEObject* target, unsigned int control)
{
    if (name)
    {
        FEPackage* package = FindPackage(name);
        if (package) mFEng->QueueMessage(message, 0, package, target, control);
    }
    else
    {
        FEPackageList* list = mFEng->GetPackageList();
        if (list)
            for (FEPackage* package = list->GetFirstPackage(); package; package = package->GetNext())
                mFEng->QueueMessage(message, 0, package, target, 0);
    }
}

// PC 00516C50 | PS2 QueueGameMessage__5cFEngUiPCcUi
void cFEng::QueueGameMessage(unsigned int message, const char* name, unsigned int control)
{ QueueMessage(message, name, MsgTarget_Game, control); }


// PC 00516C90 | PS2 QueuePackageMessage__5cFEngUiPCcP8FEObject
void cFEng::QueuePackageMessage(unsigned int message, const char* name, FEObject* object)
{
    if (object)
        QueueMessage(message, name, object, 0xFF);
    else
        QueueMessage(message, name, MsgTarget_PackageAndContents, 0xFF);
}

// PC 00516CC0 | PS2 QueueSoundMessage__5cFEngUiPCc
void cFEng::QueueSoundMessage(unsigned int message, const char* name)
{
    FEPackage* package = FindPackage(name);
    if (package) mFEng->QueueMessage(message, 0, package, MsgTarget_Sound, 0);
}

#include "../FEManager.hpp"
#include "../FEJoyInput.hpp"
#include "../FEObjectCallbacks.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../eaxsound/EAXSound.hpp"
void HideEverySingleHud();
void SoundPause(bool,eSNDPAUSE_REASON);void SetSoundControlState(bool,eSNDCTLSTATE,char*);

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

void cFEng::QueuePackagePush(const char* pPackageName,int pArg,unsigned int ControlMask,bool pSuppressSimPause)
{
    if(TheGameFlowManager.IsInGame() && !pSuppressSimPause && !FEManager::IsPaused())
    {
        FEManager::RequestPauseSimulation(pPackageName);
        HideEverySingleHud();
        if(!IsPackagePushed("InGameBackground.fng")) mFEng->QueuePackagePush("InGameBackground.fng",0);
    }
    FEPackageManager::Get()->SetPackageDataArg(pPackageName,pArg);
    mFEng->QueuePackagePush(pPackageName,ControlMask);
    if(!cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL)) cFEngJoyInput::Get()->JoyEnable(JOYSTICK_PORT_ALL,true);
}

void cFEng::QueuePackageSwitch(const char* pPackageName,int pArg,unsigned int ControlMask,bool pSuppressSimPause)
{
    if(TheGameFlowManager.IsInGame() && !pSuppressSimPause && !FEManager::IsPaused())
    {
        FEManager::RequestPauseSimulation(pPackageName);
        HideEverySingleHud();
        if(!IsPackagePushed("InGameBackground.fng")) mFEng->QueuePackagePush("InGameBackground.fng",0);
    }
    FEPackageManager::Get()->SetPackageDataArg(pPackageName,pArg);
    mFEng->QueuePackageSwitch(pPackageName,ControlMask);
    if(cFEngJoyInput::Get() && !cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL)) cFEngJoyInput::Get()->JoyEnable(JOYSTICK_PORT_ALL,true);
}

#pragma inline_depth(0)
void cFEng::QueuePackagePop(int numPackagesToPop)
{
    int count=mFEng->GetNumPackagesBelowPriority(100);
    if(numPackagesToPop<=0 || numPackagesToPop>count) numPackagesToPop=count;
    for(int i=0;i<numPackagesToPop;++i) mFEng->QueuePackagePop();
    if(mFEng->GetNumPackagesBelowPriority(100)<=0)
    {
        if(TheGameFlowManager.IsInGame() && FEManager::IsPaused()) FEManager::RequestUnPauseSimulation(0);
        if(cFEngJoyInput::Get()->IsJoyEnabled(JOYSTICK_PORT_ALL)) cFEngJoyInput::Get()->JoyDisable(JOYSTICK_PORT_ALL,true);
    }
}
#pragma inline_depth()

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
    FEManager* manager=FEManager::Get();
    manager->ClearControllerError(port);
    if(bWasPaused)
    {
        if(!manager->WaitingForControllerError()) ResumeAllSystems(true);
        FEManager::RequestUnPauseSimulation(0);
    }
}
