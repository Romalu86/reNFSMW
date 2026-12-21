#include "FECarViewer.hpp"
#include "../Generated/Messages/MControlPathfinder.h"
#include "../misc/GameFlow.hpp"
#include "FEManager.hpp"
#include "FEJoyInput.hpp"
#include "FEPackageManager.hpp"
#include "menuscreens/loading/FEBootFlowManager.hpp"
#include "movieplayer/MoviePlayer.hpp"
#include "../interfaces/simactivities/INIS.h"
#include "../../bware/inc/bware.hpp"
#include "../../../pc/src/Input/PCMouseInput.hpp"

// Original static members (PS2 FDR12 records 00E4BCB4..00E4BCCC).
// Their PC storage is zero-filled at startup; pause reasons have eight slots.
#pragma bss_seg(push, ".bss$724")
FEManager* FEManager::mInstance;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$725")
int FEManager::mPauseRequest;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$726")
const char* FEManager::mPauseReason[8];
#pragma bss_seg(pop)

// PC 00516D70. One native queue pointer; no PS2 second-port storage.
void FEManager::InitInput()
{
    cFEngJoyInput::mInstance=::new ("cFEngJoyInput", 0) cFEngJoyInput();
}

FEManager* FEManager::Get()
{
    return mInstance;
}

eGarageType FEManager::GetGarageType()
{
    return mGarageType;
}

void FEManager::SetGarageType(eGarageType type)
{
    mPreviousGarageType = mGarageType;
    mGarageType = type;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
const char* FEManager::GetGarageNameFromType()
{
    switch (mGarageType)
    {
    case GARAGETYPE_MAIN_FE: return "FRONTEND\\PLATFORMS\\PLATFORMCRIB.BIN";
    case GARAGETYPE_CAREER_SAFEHOUSE: return "FRONTEND\\PLATFORMS\\CAREER_SAFEHOUSE.BIN";
    case GARAGETYPE_CUSTOMIZATION_SHOP: return "FRONTEND\\PLATFORMS\\CUSTOMIZATION_SHOP.BIN";
    case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM: return "FRONTEND\\PLATFORMS\\CUSTOMIZATION_SHOP_BACKROOM.BIN";
    case GARAGETYPE_CAR_LOT: return "FRONTEND\\PLATFORMS\\CAR_LOT.BIN";
    default: return "";
    }
}
#pragma inline_depth()
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma inline_depth(1)
const char* FEManager::GetGaragePrefixFromType(eGarageType pGarageType)
{
    switch (pGarageType)
    {
    case GARAGETYPE_MAIN_FE: return "QRACE";
    case GARAGETYPE_CAREER_SAFEHOUSE: return "CAREER";
    case GARAGETYPE_CUSTOMIZATION_SHOP:
    case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM: return "CSHOP";
    case GARAGETYPE_CAR_LOT: return "CARLOT";
    default: return "";
    }
}
#pragma inline_depth()
#pragma optimize("", on)

void FEManager::RequestPauseSimulation(const char* reason)
{
    mPauseReason[mPauseRequest++] = reason;
}

void FEManager::RequestUnPauseSimulation(const char* reason )
{
    --mPauseRequest;
}


bool FEManager::ShouldPauseSimulation(bool useControllerErrors)
{
    if (!mInstance->bSuppressControllerError && mInstance->WaitingForControllerError() && useControllerErrors &&
        UTL::Collections::Singleton<INIS>::Get() == 0 && gMoviePlayer == 0) return true;
    return static_cast<bool>(mPauseRequest);
}

#pragma inline_depth(0)
void FEManager::StopFE()
{
    cFEngJoyInput::Get()->JoyDisable(JOYSTICK_PORT_ALL, true);
    FEPackageManager::Get()->CloseAllPackages(0);
    BootFlowManager::Destroy();
    mEATraxDelay = 0;
}
#pragma inline_depth()

FEManager::FEManager()
{
    bSuppressControllerError = false; bAllowControllerError = false;
    mFirstScreen = 0; mFirstScreenArg = 0; firstScreenControlMask_ = 0xFF;
    mGarageType = GARAGETYPE_NONE; mPreviousGarageType = GARAGETYPE_NONE;
    mGarageBackground = 0; mFirstBoot = true; mEATraxDelay = 0; mEATraxFirstButton = false;
    for (int port = 0; port < 8; ++port) bWantControllerError[port] = false;
}

#include "database/FEDatabase.hpp"
#include "../world/CarInfo.hpp"
#include "../eaxsound/EAXSound.hpp"
#include "fenginterfaces/FEngInterface.hpp"
class RideInfo;class GarageMainScreen;



void FEManager::StartFE()
{
    if(mFirstBoot)
    {
        mFirstBoot=false;
        BootFlowManager::Init();
    }
    else
    {
        g_pEAXSound->PlayFEMusic(-1);
        if(!CarViewer::haveLoadedOnce)
        {
            RideInfo ride;
            CarViewer::ShowCarScreen();
            FEDatabase->BuildCurrentRideForPlayer(0,&ride);
            CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_CATCHALL,eCARVIEWER_PLAYER1_CAR);
            CarViewer::haveLoadedOnce=true;
        }
        CarViewer::ShowAllCars();
    }
    bSuppressControllerError=false;bAllowControllerError=false;
    for(int i=0;i<8;++i) bWantControllerError[i]=false;
    mPauseRequest=0;
    cFEng::Get()->QueuePackagePush(mFirstScreen,mFirstScreenArg,firstScreenControlMask_,false);
}

// PC 00517070; original movie/package guards and synchronous Pathfinder message.
// Definition compiled in pc/src/FrontendAliasDefinitions.cpp with its isolated alias mode.


#include "MemoryCard/MemoryCard.hpp"
#include "menuscreens/common/FEMenuScreen.hpp"
#include "fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FECarLoader.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/IAI.h"
#include "../interfaces/IFengHud.h"
#include "../Sim/Simulation.h"
#include "../Input/IOModule.h"
#include "../Input/InputDevice.h"
#include "../Camera/ICE/ICEManager.hpp"
#include "../misc/Timer.hpp"

class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData*);~FadeScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static bool IsFadeScreenOn();
};

// Original PC uses the existing DirectInput force backend at009203C4.
#include "../../../pc/src/Input/PcInputForceBackend.hpp"
int pcFrontendRenderEnabled = 1;
int pcFrontendPackageInspect;
int pcChyronRequest;
extern unsigned char pcRaceResultsBlockFlag;
void PcRenderFrontendCursor(int,int);
void SummonChyron(char*,char*,char*);
int FEngMapJoyportToJoyParam(int);

void SteeringWheels_StopAllForces()
{
    if(!pcInputForceBackend)return;
    for(int mDeviceIndex=0;mDeviceIndex<2;++mDeviceIndex) {
        if(pcInputForceBackend->HasDevice(mDeviceIndex)) {
            pcInputForceBackend->StopEffectGroupZero(mDeviceIndex);
            pcInputForceBackend->StopEffectGroupThree(mDeviceIndex);
            pcInputForceBackend->StopEffectTypeTwo(mDeviceIndex);
            pcInputForceBackend->ResumeDeferredEffects(mDeviceIndex);
            pcInputForceBackend->RestoreInterruptedEffects(mDeviceIndex);
            pcInputForceBackend->SetSpringForce(mDeviceIndex,0,200,200);
        }
    }
}

void FEManager::Render()
{
    if(pcFrontendRenderEnabled) {
        cFEng::Get()->DrawForeground();
        const int x=pcFrontendMouse.GetXPosition();
        const int y=pcFrontendMouse.GetYPosition();
        PcRenderFrontendCursor(x,y);
    }
}

bool FEManager::IsOkayToRequestPauseSimulation(int playerIndex,bool useControllerErrors,bool allowWhileAutoSaving)
{
    if(TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING)return false;
    if(FEngPackageIsPushed(cFEng::Get(),"InGamePhotoMaster.fng"))return false;
    if(MemoryCard::GetInstance()->IsAutoSaving() && !allowWhileAutoSaving)return false;
    if(FadeScreen::IsFadeScreenOn())return false;
    if(cFEng::Get()->IsPackagePushed("FadeScreenNoLoadingBar.fng"))return false;
    if(GRaceStatus::Exists()) {
        ISimable* simable=IPlayer::GetList(PLAYER_LOCAL)[playerIndex]->GetSimable();
        GRacerInfo* racer=simable ? GRaceStatus::Get().GetRacerInfo(simable) : 0;
        if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing) {
            if(GRaceStatus::Get().GetIsTimeLimited() && GRaceStatus::Get().GetRaceTimeRemaining()<=0.0f)return false;
            if(racer) {
                if(racer->GetIsEngineBlown() || racer->GetIsTotalled() || racer->GetIsKnockedOut() || racer->IsFinishedRacing()) {
                    if(Sim::GetUserMode()!=Sim::USER_SPLIT_SCREEN)return false;
                    ISimable* other=IPlayer::GetList(PLAYER_LOCAL)[playerIndex==1 ? 0 : 1]->GetSimable();
                    if(other) {
                        GRacerInfo* otherRacer=GRaceStatus::Get().GetRacerInfo(other);
                        if(otherRacer && (otherRacer->GetIsEngineBlown() || otherRacer->GetIsTotalled() || otherRacer->GetIsKnockedOut() || otherRacer->IsFinishedRacing()))return false;
                    }
                }
                if(FEDatabase->GetGameMode()&(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_LAN)) {
                    IHud* hud=racer->GetSimable()->GetPlayer()->GetHud();
                    if(hud) {
                        ICountdown* countdown;
                        if(hud->PcQueryInterface(&countdown) && countdown->IsActive() && !pcRaceResultsBlockFlag)return false;
                    }
                }
            }
        }
        else if(simable) {
            IVehicle* vehicle;
            if(simable->PcQueryInterface(&vehicle)) {
                IVehicleAI* ai=vehicle->GetAIVehiclePtr();
                if(ai) {
                    IPursuit* pursuit=ai->GetPursuit();
                    if(pursuit && pursuit->IsPerpBusted())return false;
                }
            }
        }
    }
    return !ShouldPauseSimulation(useControllerErrors);
}

void FEManager::Update()
{
    MemoryCard* card=MemoryCard::GetInstance();
    if(card)card->Tick(static_cast<int>(static_cast<long long>(static_cast<float>(RealTimeElapsed)*1000.0f)));
    if(!Sim::Exists() || (Sim::Exists() && Sim::GetState()!=Sim::STATE_ACTIVE) || UTL::Collections::Singleton<INIS>::Get())
        SteeringWheels_StopAllForces();
    if(cFEngJoyInput::Get())cFEngJoyInput::Get()->HandleJoy();
    int port=0;
    for(;port<8;++port)if(bWantControllerError[port])break;
    if(port<8 && ((!UTL::Collections::Singleton<INIS>::Get() && !gMoviePlayer) || bAllowControllerError) && !bSuppressControllerError) {
        const int deviceCount=IOModule::GetIOModule().GetNumDevices();
        for(int index=0;index<deviceCount;++index) {
            InputDevice* device=IOModule::GetIOModule().GetDevice(index);
            if(device)device->HandleControllerErrorPC();
        }
        if(!FEngPackageIsPushed(cFEng::Get(), "ControllerUnplugged.fng")) {
            cFEng* feng=cFEng::Get();
            feng->PushErrorPackage("ControllerUnplugged.fng",port,FEngMapJoyportToJoyParam(port));
        }
    }
    cFEng::Get()->Service();
    if(cFEng::Get()->IsErrorState()) {
        FEPackageManager::Get()->TickErrorPC();
        return;
    }
    FEPackageManager::Get()->Tick();
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)UpdateGarageCarLoaders();
    if(pcFrontendPackageInspect && !TheICEManager.IsEditorOn()) {
        FEPackage* pCurrentPkgWithControl=cFEng::Get()->FindPackageWithControl();
        (void)pCurrentPkgWithControl;
    }
    if(gMoviePlayer)gMoviePlayer->Update();
    if(pcChyronRequest) {
        SummonChyron(0,0,0);
        pcChyronRequest=0;
        return;
    }
    if(mEATraxDelay>=0 && --mEATraxDelay==0)SummonChyron(0,0,0);
}

#include "../feng/FEGameInterface.h"
#include "../feng/FEMouse.h"
#include "../feng/FEngStandard.h"
#include "FEngRender.hpp"
#include "hud/FeMinimapStreamer.hpp"
#include "menuscreens/loading/FELoadingScreen.hpp"
#include "menuscreens/loading/FELoadingTips.hpp"
#include "menuscreens/loading/FELoadingControllerScreen.hpp"
#include "menuscreens/safehouse/career/uiRepSheetRivalFlow.hpp"
void InitChyron();
void InitMemoryCard();

// Same complete original CPP-local class declaration as FEGameInterface.cpp.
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
static_assert(sizeof(FEManager)==48,"FEManager native allocation");
static_assert(sizeof(cFEngGameInterface)==12,"FEng game interface native allocation");
static_assert(sizeof(cFEngRender)==0x7BD0,"FEng renderer native allocation");

void FEManager::Init()
{
    if (!mInstance) mInstance=::new (__FILE__,__LINE__) FEManager;
    InitFEngMemoryPool();
    LoadingScreen::InitLoadingScreen();
    LoadingTips::InitLoadingTipsScreen();
    LoadingControllerScreen::InitLoadingControllerScreen();
    InitChyron();
    cFEngGameInterface::pInstance=::new (__FILE__,__LINE__) cFEngGameInterface;
    ChoppedMiniMapManager::Init();
    cFEng::Init();
    cFEngRender::mInstance=::new ("cFEngRender", 0) cFEngRender;
    InitMemoryCard();
    mInstance->SetGarageType(GARAGETYPE_MAIN_FE);
    uiRepSheetRivalFlow::Init();
}

// Complete PC0054ECE0..0054ED93. The online countdown suppresses this request.
void FEManager::WantControllerError(int port)
{
    if(port==-1) return;
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING &&
       (FEDatabase->GetGameMode()&(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_LAN)))
    {
        const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
        IPlayer* primaryPlayer=players.empty() ? 0 : players[0];
        ISimable* simable=primaryPlayer->GetSimable();
        if(simable)
        {
            GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(simable);
            if(racer)
            {
                IPlayer* player=racer->GetSimable()->GetPlayer();
                if(player->GetHud())
                {
                    ICountdown* countdown;
                    if(player->GetHud()->PcQueryInterface(&countdown) && countdown->IsActive()) return;
                }
            }
        }
    }
    bWantControllerError[port]=true;
}

#include "../online/NetworkCore.hpp"
#include "../World/OnlineManager.hpp"
#include "database/FEDatabase.hpp"
extern const char* const g_GameRoomName;
extern unsigned int pcRaceResultsBlockState,pcMainMenuOnlineState;
extern unsigned char pcMainMenuOnlineFlagA,pcMainMenuOnlineFlagB;
void ResetLobbySubsystems();

void FEManager::ExitOnlineGameplayBasedOnConnection()
{
    NetworkCore& network=NetworkCore::Instance();
    const int status=network.GetConnectionStatusPC();
    if (!network.IsInitialized() ||
        FEDatabase->GetOnlineSettings()->GetState()<=cOnlineSettings::OLS_CONNECTED_TO_ISP ||
        !network.IsOnline() || status==1 || status==3 || TheOnlineManager.IsRaceTimeupRequested())
    {
        ResetLobbySubsystems();
        FEManager::Get()->SetFirstScreen("MainMenu.fng",0);
        return;
    }

    pcRaceResultsBlockState=0;
    pcMainMenuOnlineFlagA=0;
    pcMainMenuOnlineState=0;
    pcMainMenuOnlineFlagB=0;
    FEDatabase->SetGameMode(FEDatabase->IsLANMode()?eFE_GAME_MODE_LAN:eFE_GAME_MODE_ONLINE);
    const int controls=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    const char* pPackageName=FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN?
        g_GameRoomName:"OL_MAIN.FNG";
    FEManager* manager=FEManager::Get();
    manager->mFirstScreenArg=0;
    manager->mFirstScreen=pPackageName;
    manager->firstScreenControlMask_=static_cast<unsigned int>(controls);
}
