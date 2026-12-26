#include "../Identifiers/InterfaceLimits.hpp"
#include "../Identifiers/MenuFlags.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "database/FEDatabase.hpp"
#include <cstdint>
#include "FEObjectCallbacks.hpp"
#include "FEPackageManager.hpp"
#include "fenginterfaces/FEngInterface.hpp"
#include "menuscreens/common/FEMenuScreen.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../feng/FEList.h"
#include "../feng/FEChunk.h"
#include "../feng/FEPackage.h"
#include "FEPackageData.hpp"
#include "menuscreens/safehouse/quickrace/uiQRTrackSelect.hpp"
#include "menuscreens/safehouse/quickrace/uiQRCarSelect.hpp"
#include "menuscreens/safehouse/quickrace/uiQRBrief.hpp"
#include "menuscreens/safehouse/quickrace/uiQRTrackOptions.hpp"
#include "menuscreens/safehouse/career/uiRapSheetLogin.hpp"
#include "menuscreens/safehouse/career/uiRapSheetMain.hpp"
#include "menuscreens/safehouse/career/uiRapSheetRS.hpp"
#include "menuscreens/safehouse/career/uiRapSheetTEP.hpp"
#include "menuscreens/safehouse/career/uiRapSheetPD.hpp"
#include "menuscreens/safehouse/career/uiRapSheetRankings.hpp"
#include "menuscreens/safehouse/career/uiRapSheetRankingsDetail.hpp"
#include "menuscreens/safehouse/career/uiRepSheetRival.hpp"
#include "menuscreens/safehouse/career/uiRepSheetRivalBio.hpp"
#include "menuscreens/safehouse/career/uiRepSheetRaceEvents.hpp"
#include "menuscreens/safehouse/career/uiRepSheetMilestones.hpp"
#include "menuscreens/safehouse/career/uiRepSheetBounty.hpp"
#include "menuscreens/ingame/uiSixDaysLater.hpp"
#include "menuscreens/ingame/FEPkg_PostRace.hpp"
#include "menuscreens/loading/FELoadingTips.hpp"
#include "menuscreens/safehouse/options/uiCredits.hpp"
#include "menuscreens/common/feUIWidgetMenu.hpp"
#include "menuscreens/common/FEAnyMovieScreen.hpp"
#include "menuscreens/common/FEAnyTutorialScreen.hpp"
#include "menuscreens/ingame/InGameMovieScreen.hpp"
#include "menuscreens/ingame/InGameTutorialScreen.hpp"
#include "menuscreens/ingame/PhotoFinish.hpp"
#include "menuscreens/safehouse/career/uiInfractions.hpp"
#include "menuscreens/safehouse/options/uiOptionsMain.hpp"
class GRuntimeInstance;
class GRaceParameters;
class UITrackMapStreamer;
class FEMultiImage;
namespace nsEngageEventDialog
{
class EngageEventDialog : public MenuScreen
{
public:
    EngageEventDialog(ScreenConstructorData* sd);
    ~EngageEventDialog() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    const char* GetEventTypeName(GRaceParameters* gRaceParameters);
    void NotifyTheGameAcceptEvent();
    void NotifyTheGameDeclineEvent();
    void NotifyTheGameButton3();
    GRuntimeInstance* mpRaceActivity;
    UITrackMapStreamer* MapStreamer;
    FEMultiImage* TrackMap;
};
}


class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData* sd);~Showcase() ;
    void NotificationMessage(unsigned int message,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};
class uiSafehouseRegionUnlock : public MenuScreen
{
public:
    uiSafehouseRegionUnlock(ScreenConstructorData* sd);~uiSafehouseRegionUnlock() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();FEImage *pRivalImg,*pTagImg,*pBGImg;uiRepSheetRivalStreamer RivalStreamer;
};
class ControllerUnplugged : public MenuScreen
{
public:
    ControllerUnplugged(ScreenConstructorData* sd);~ControllerUnplugged() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private: void Setup();int port;
};



#include "SubTitle.hpp"
#include "menuscreens/loading/FEMovieScreen.hpp"

int FEPackageData::mInScreenConstructor = 0;

MenuScreen* CreateOptionsScreen(ScreenConstructorData* sd)
{
    return ::new ("UIOptionsScreen", 0) UIOptionsScreen(sd);
}

MenuScreen* CreateCreditsScreen(ScreenConstructorData* sd)
{
    return ::new ("uiCredits", 0) uiCredits(sd);
}

MenuScreen* CreateEngageEventDialog(ScreenConstructorData* sd)
{
    return ::new ("EngageEventDialog", 0) nsEngageEventDialog::EngageEventDialog(sd);
}

struct LZHeader {
    unsigned int ID;
    unsigned char Version;
    unsigned char HeaderSize;
    unsigned short Flags;
    unsigned int UncompressedSize;
    unsigned int CompressedSize;
};
unsigned int LZDecompress(unsigned char* source,unsigned char* destination);
static ScreenFactoryDatum* FindScreenCreateData(unsigned int screen_filename_hash);
static MenuScreen* ScreenFactory(unsigned int screen_filename_hash,FEPackage* package,int arg);
void HackClearCache(FEPackage* package);


FEPackageData::FEPackageData(bChunk* chunk)
{
    IsVisible=1; MyChunk=chunk; pScreen=0; pPackage=0;
    LastKnownControlMask=0; bWasSetupForHotchunk=0; IsPermanent=0;
    CreateData=0; RenderInfo.EpolySlotPool=0;
    RenderInfo.AllowOverflows=false; mArg=0;
    if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA) DataChunk=MyChunk->GetData();
    else if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA_END) DataChunk=0;
    CreateData=FindScreenCreateData(GetNameHash());
}


FEPackageData::~FEPackageData()
{
    const unsigned int id=MyChunk->GetID();
    if (id!=FE_CHUNK_TAG_PACKAGE_DATA && id==FE_CHUNK_TAG_PACKAGE_DATA_END) bFree(DataChunk);
    DataChunk=0;
}


void* FEPackageData::GetDataChunk()
{
    if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA) return DataChunk;
    if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA_END)
    {
        unsigned char* compressed=reinterpret_cast<unsigned char*>(MyChunk->GetData())+4;
        LZHeader* header=reinterpret_cast<LZHeader*>(compressed);
        DataChunk=bMalloc(header->UncompressedSize,0);
        LZDecompress(compressed,static_cast<unsigned char*>(DataChunk));
        return DataChunk;
    }
    return 0;
}


unsigned int FEPackageData::GetNameHash()
{
    if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA)
    {
        FEChunk* chunk=static_cast<FEChunk*>(DataChunk);
        if (chunk->GetID()==FE_CHUNK_TAG_FRONT_END)
        {
            FEChunk* header=chunk->GetFirstChunk();
            if (header->GetID()==FE_CHUNK_TAG_PACKAGE_HEADER)
            {
                char* data=header->GetData();
                if (*reinterpret_cast<unsigned int*>(data)>=FE_PACKAGE_MIN_VERSION)
                    return FEHashUpper(data+FE_PACKAGE_NAME_OFFSET);
            }
        }
        return 0;
    }
    if (MyChunk->GetID()==FE_CHUNK_TAG_PACKAGE_DATA_END)
        return *reinterpret_cast<unsigned int*>(MyChunk->GetData());
    return 0;
}


void FEPackageData::Activate(FEPackage* pkg,int arg)
{
    pPackage=pkg;
    pkg->SetUserParam(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)));
    ++mInScreenConstructor;
    pScreen=ScreenFactory(GetNameHash(),pkg,arg);
    LastKnownControlMask=pkg->GetControlMask();
    --mInScreenConstructor;
}


void FEPackageData::UnActivate()
{
    delete pScreen;
    pScreen=0;
    if (pPackage) pPackage->SetUserParam(0);
    pPackage=0;
    if (IsCompressedChunk())
    {
        bFree(DataChunk);
        DataChunk=0;
    }
}


void FEPackageData::Close()
{
    if (pPackage)
    {
        HackClearCache(pPackage);
        RenderObjectDisconnect callback;
        callback.PkgRenderInfo=HACK_FEPkgMgr_GetPackageRenderInfo(pPackage);
        pPackage->ForAllObjects(callback);
        cFEng::Get()->UnloadPackage(pPackage);
        UnActivate();
    }
}


void FEPackageData::NotifySoundMessage(unsigned int msg,FEObject* obj,unsigned int control_mask,unsigned int pkg_ptr)
{
    if (pScreen) pScreen->BaseNotifySound(msg,obj,control_mask,pkg_ptr);
}


void FEPackageData::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if (pScreen) pScreen->BaseNotify(message,object,param1,param2);
}

struct ScreenButtonDatum {
    unsigned int ScreenHash;
    unsigned char LastButton;
    unsigned int GameMode;
};

static ScreenButtonDatum ScreenButtonData[50];


static ScreenButtonDatum* FindScreenButtonDatum(unsigned int screen_filename_hash)
{
    for (int i=0;i<50;++i)
        if (ScreenButtonData[i].ScreenHash==screen_filename_hash && FEDatabase->MatchesGameMode(ScreenButtonData[i].GameMode))
            return &ScreenButtonData[i];
    return 0;
}


ScreenButtonDatum* FindAvailableButtonDatum()
{
    for (int i=0;i<50;++i)
        if (ScreenButtonData[i].ScreenHash==0) return &ScreenButtonData[i];
    return 0;
}


unsigned char FEngGetLastButton(const char* pkg_name)
{
    ScreenButtonDatum* data=FindScreenButtonDatum(FEHashUpper(pkg_name));
    if (data) return data->LastButton;
    return 0;
}


void FEngSetLastButton(const char* pkg_name,unsigned char button_hash)
{
    ScreenButtonDatum* data=FindScreenButtonDatum(FEHashUpper(pkg_name));
    if (data)
    {
        data->LastButton=button_hash;
        return;
    }
    data=FindAvailableButtonDatum();
    if (data)
    {
        data->ScreenHash=FEHashUpper(pkg_name);
        data->LastButton=button_hash;
        data->GameMode=FEDatabase->GetGameMode();
    }
}

#include "../ecstasy/Ecstasy.hpp"
#pragma data_seg(push, ".data$7X$1")
const char* gLoadinScreenPackageName="";
#pragma data_seg(pop)


void SetLoadingScreenPackageName(const char* name){gLoadinScreenPackageName=name;}


const char* GetLoadingScreenPackageName(){return gLoadinScreenPackageName;}


const char* GetSplashScreenPackageName(){return eIsWidescreen()?"WS_MW_LS_Splash.fng":"MW_LS_Splash.fng";}


MenuScreen* CreateQRTrackSelect(ScreenConstructorData* sd)
{
    return ::new ("UIQRTrackSelect", 0) UIQRTrackSelect(sd);
}


MenuScreen* CreateQRCarSelect(ScreenConstructorData* sd)
{
    return ::new ("UIQRCarSelect", 0) UIQRCarSelect(sd);
}


MenuScreen* CreateQRBrief(ScreenConstructorData* sd)
{
    return ::new ("UIQRBrief", 0) UIQRBrief(sd);
}


MenuScreen* CreateQRTrackOptions(ScreenConstructorData* sd)
{
    return ::new ("UIQRTrackOptions", 0) UIQRTrackOptions(sd);
}


MenuScreen* CreateUIRapSheetLogin(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetLogin", 0) uiRapSheetLogin(sd);
}


MenuScreen* CreateUIRapSheetMain(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetMain", 0) uiRapSheetMain(sd);
}


MenuScreen* CreateUIRapSheetRS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetRS", 0) uiRapSheetRS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetCTS.hpp"

MenuScreen* CreateUIRapSheetCTS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetCTS", 0) uiRapSheetCTS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetUS.hpp"

MenuScreen* CreateUIRapSheetUS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetUS", 0) uiRapSheetUS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetVD.hpp"

MenuScreen* CreateUIRapSheetVD(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetVD", 0) uiRapSheetVD(sd);
}


MenuScreen* CreateUIRapSheetTEP(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetTEP", 0) uiRapSheetTEP(sd);
}


MenuScreen* CreateUIRapSheetPD(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetPD", 0) uiRapSheetPD(sd);
}


MenuScreen* CreateUIRapSheetRankings(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetRankings", 0) uiRapSheetRankings(sd);
}


MenuScreen* CreateUISafeHouseRivalChallenge(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetRival", 0) uiRepSheetRival(sd);
}


MenuScreen* CreateUISafeHouseRivalBio(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetRivalBio", 0) uiRepSheetRivalBio(sd);
}


MenuScreen* CreateUISafeHouseRaceSheet(ScreenConstructorData* sd)
{
    return ::new ("UISafehouseRaceSheet", 0) UISafehouseRaceSheet(sd);
}


MenuScreen* CreateUISafeHouseMilestones(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetMilestones", 0) uiRepSheetMilestones(sd);
}


MenuScreen* CreateUISafeHouseBounty(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetBounty", 0) uiRepSheetBounty(sd);
}


MenuScreen* CreateMovieScreen(ScreenConstructorData* sd)
{
    return ::new ("MovieScreen", 0) MovieScreen(sd);
}


MenuScreen* CreateSixDaysLaterScreen(ScreenConstructorData* sd)
{
    return ::new ("SixDaysLater", 0) SixDaysLater(sd);
}


MenuScreen* CreateShowcase(ScreenConstructorData* sd)
{
    return ::new ("Showcase", 0) Showcase(sd);
}


MenuScreen* CreateUISafeHouseRegionUnlock(ScreenConstructorData* sd)
{
    return ::new ("uiSafehouseRegionUnlock", 0) uiSafehouseRegionUnlock(sd);
}


MenuScreen* CreateControllerUnplugged(ScreenConstructorData* sd)
{
    return ::new ("ControllerUnplugged", 0) ControllerUnplugged(sd);
}


MenuScreen* CreatePostRaceResultsScreen(ScreenConstructorData* sd)
{
    return ::new ("PostRaceResultsScreen", 0) PostRaceResultsScreen(sd);
}


MenuScreen* CreatePostRaceMilestonesScreen(ScreenConstructorData* sd)
{
    return ::new ("PostRaceMilestonesScreen", 0) PostRaceMilestonesScreen(sd);
}




static MenuScreen* CreateLoadingTipsScreen(ScreenConstructorData* sd)
{
    return new (static_cast<char*>(0)) LoadingTips(sd);
}

#include "menuscreens/safehouse/customize/DebugCarCustomize.hpp"


MenuScreen* CreateDebugCarCustomize(ScreenConstructorData* sd)
{
    return ::new ("DebugCarCustomizeScreen", 0) DebugCarCustomizeScreen(sd);
}

#include "menuscreens/safehouse/customize/MyCarsManager.hpp"


MenuScreen* CreateMyCarsManager(ScreenConstructorData* sd)
{
    return ::new ("MyCarsManager", 0) MyCarsManager(sd);
}

#include "menuscreens/safehouse/quickrace/uiQRChallengeSeries.hpp"

MenuScreen* CreateQRChallengeSeries(ScreenConstructorData* sd)
{
    return ::new ("UIQRChallengeSeries", 0) UIQRChallengeSeries(sd);
}

#include "menuscreens/loading/FESplashScreen.hpp"
#if defined(_MSC_VER) && defined(_M_IX86)


#endif
MenuScreen* CreateSplashScreen(ScreenConstructorData* sd)
{
    return ::new ("SplashScreen", 0) SplashScreen(sd);
}

MenuScreen* CreatePostRacePursuitScreen(ScreenConstructorData* sd)
{
    return ::new ("PostRacePursuitScreen", 0) PostRacePursuitScreen(sd);
}


#include "menuscreens/safehouse/uiMain.hpp"
#include "menuscreens/safehouse/options/uiOptionsTrailers.hpp"
#include "menuscreens/safehouse/career/uiCareerMain.hpp"
#include "menuscreens/safehouse/career/uiCareerManager.hpp"
#include "menuscreens/safehouse/quickrace/uiQRModeSelect.hpp"
#include "menuscreens/safehouse/quickrace/uiQRMainMenu.hpp"
#include "menuscreens/ingame/uiPause.hpp"
#include "menuscreens/safehouse/Online/OnlineMenuScreens.hpp"

static MenuScreen* CreateOnlineMenu(ScreenConstructorData* data)
{
    if(EnterRankingsMenu) return AllocateOnlineMenuScreen<StatsMainMenu>(data);
    const unsigned int mode=FEDatabase->GetGameMode();
    if(mode&eFE_GAME_MODE_OPTIONS) return AllocateOnlineMenuScreen<UIOptionsMain>(data);
    if(mode&eFE_GAME_MODE_MODE_SELECT) return AllocateOnlineMenuScreen<UIQRModeSelect>(data);
    return AllocateOnlineMenuScreen<UIOnlineMainMenu>(data);
}

static MenuScreen* CreateUIRapSheetRankingsDetail(ScreenConstructorData* data)
{
    return AllocateOnlineMenuScreen<uiRapSheetRankingsDetail>(data);
}


#include "menuscreens/safehouse/FEPkg_GarageMain.hpp"
#include "../online/WebOfferUG2.hpp"
#include "menuscreens/safehouse/Online/uiOnlineQuickJoin.hpp"
#include <cstddef>
#include <new>
extern RideInfo TopOrFullScreenRide;
MenuScreen* CreateBustedOverlayScreen(ScreenConstructorData* sd);
MenuScreen* CreateChyronScreen(ScreenConstructorData* sd);
static MenuScreen* CreateCommonPauseMenu(ScreenConstructorData* sd);
MenuScreen* CreateControllerUnplugged(ScreenConstructorData* sd);
MenuScreen* CreateCreditsScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomHUDColorScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomTuningScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomizeMainScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomizePartsScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomizePerformanceScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomizeShoppingCartScreen(ScreenConstructorData* sd);
MenuScreen* CreateCustomizeSubScreen(ScreenConstructorData* sd);
MenuScreen* CreateDebugCarCustomize(ScreenConstructorData* sd);
MenuScreen* CreateDecalsScreen(ScreenConstructorData* sd);
MenuScreen* CreateEngageEventDialog(ScreenConstructorData* sd);
MenuScreen* CreateFEKeyboard(ScreenConstructorData* data);
static MenuScreen* CreateFadeScreen(ScreenConstructorData* sd);
MenuScreen* CreateGameRoomCarSelectScreen(ScreenConstructorData* sd);
MenuScreen* CreateLanguageSelectScreen(ScreenConstructorData* sd);
static MenuScreen* CreateLoadingTipsScreen(ScreenConstructorData* sd);
MenuScreen* CreateMainMenu(ScreenConstructorData* sd);
MenuScreen* CreateMemCardBootScreen(ScreenConstructorData* data);
MenuScreen* CreateMemcardListFiles(ScreenConstructorData* data);
MenuScreen* CreateMemcardMainMenu(ScreenConstructorData* data);
MenuScreen* CreateMovieScreen(ScreenConstructorData* sd);
MenuScreen* CreateMyCarsManager(ScreenConstructorData* sd);
MenuScreen* CreateNumbersScreen(ScreenConstructorData* sd);
MenuScreen* CreateOnlineDisconnectBG(ScreenConstructorData* sd);
MenuScreen* CreateOnlineEA_Messenger(ScreenConstructorData* sd);
MenuScreen* CreateOnlineFilters(ScreenConstructorData* sd);
static MenuScreen* CreateOnlineMenu(ScreenConstructorData* sd);
MenuScreen* CreateOnlineQuickJoin(ScreenConstructorData* data);
MenuScreen* CreateOnlineViewTrack(ScreenConstructorData* sd);
MenuScreen* CreateOptionsScreen(ScreenConstructorData* sd);
MenuScreen* CreatePaintScreen(ScreenConstructorData* sd);
MenuScreen* CreatePostRaceMilestonesScreen(ScreenConstructorData* sd);
MenuScreen* CreatePostRacePursuitScreen(ScreenConstructorData* sd);
MenuScreen* CreatePostRaceResultsScreen(ScreenConstructorData* sd);
MenuScreen* CreateQRBrief(ScreenConstructorData* sd);
MenuScreen* CreateQRCarSelect(ScreenConstructorData* sd);
MenuScreen* CreateQRChallengeSeries(ScreenConstructorData* sd);
MenuScreen* CreateQRPressStart(ScreenConstructorData* sd);
MenuScreen* CreateQRTrackOptions(ScreenConstructorData* sd);
MenuScreen* CreateQRTrackSelect(ScreenConstructorData* sd);
MenuScreen* CreateRimmingScreen(ScreenConstructorData* sd);
MenuScreen* CreateSMS(ScreenConstructorData* sd);
MenuScreen* CreateSMSMessage(ScreenConstructorData* sd);
MenuScreen* CreateShowcase(ScreenConstructorData* sd);
MenuScreen* CreateSixDaysLaterScreen(ScreenConstructorData* sd);
MenuScreen* CreateSplashScreen(ScreenConstructorData* sd);
MenuScreen* CreateSpoilersScreen(ScreenConstructorData* sd);
static MenuScreen* CreateSubMenu(ScreenConstructorData* sd);
MenuScreen* CreateUIDateMenu(ScreenConstructorData* data);
MenuScreen* CreateUIDeleteProfile(ScreenConstructorData* sd);
MenuScreen* CreateUIEATraxScreen(ScreenConstructorData* sd);
MenuScreen* CreateUIGetUserEmailAddress(ScreenConstructorData* sd);
MenuScreen* CreateUIOLAgeVerf(ScreenConstructorData* sd);
MenuScreen* CreateUIOLCreateUserCountry(ScreenConstructorData* data);
MenuScreen* CreateUIOLCreateUserScreenPart1(ScreenConstructorData* data);
MenuScreen* CreateUIOLCreateUserScreenPart2(ScreenConstructorData* sd);
MenuScreen* CreateUIOLEALoginScreen(ScreenConstructorData* data);
MenuScreen* CreateUIOLEATermsScreen(ScreenConstructorData* data);
MenuScreen* CreateUIOLSelectPersonaScreen(ScreenConstructorData* data);
MenuScreen* CreateUIOLUseExistingScreen(ScreenConstructorData* sd);
MenuScreen* CreateUIOnlineChatDialog(ScreenConstructorData* sd);
MenuScreen* CreateUIOnlineEAM_Feedback(ScreenConstructorData* sd);
MenuScreen* CreateUIOnlineEAM_Options(ScreenConstructorData* sd);
MenuScreen* CreateUIOnlineSearchResult(ScreenConstructorData* sd);
MenuScreen* CreateUIProfileManager(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetCTS(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetLogin(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetMain(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetPD(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetRS(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetRankings(ScreenConstructorData* sd);
static MenuScreen* CreateUIRapSheetRankingsDetail(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetTEP(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetUS(ScreenConstructorData* sd);
MenuScreen* CreateUIRapSheetVD(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseBounty(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseMarkers(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseMilestones(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseRaceSheet(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseRegionUnlock(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseRepSheetMain(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseRivalBio(ScreenConstructorData* sd);
MenuScreen* CreateUISafeHouseRivalChallenge(ScreenConstructorData* sd);
MenuScreen* CreateWorldMap(ScreenConstructorData* sd);
MenuScreen* CreateuiOnlineChallengeInvite(ScreenConstructorData* sd);
MenuScreen* CreatePcControllerOptionsScreen(ScreenConstructorData* screenData);
MenuScreen* CreateGameCompletionScreen(ScreenConstructorData* screenData);
MenuScreen* CreateGarageMainScreen(ScreenConstructorData* data);
static MenuScreen* CreateNewsAndTerms(ScreenConstructorData* sd);
MenuScreen* CreateOnlineLobbyRoomScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineGameRoomScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineGameRoomPlayerDetailsScreen(ScreenConstructorData* data);
MenuScreen* CreateEditGameDetailsScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineIspConnectScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineFindSessionScreen(ScreenConstructorData* data);
MenuScreen* CreateLanServerSelectScreen(ScreenConstructorData* screenData);
MenuScreen* CreateLanMenuScreen(ScreenConstructorData* screenData);
MenuScreen* CreateOnlineRegistrationScreen(ScreenConstructorData* screenData);
MenuScreen* CreateOnlineRankingsScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlinePersonalRankingsScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineLeaderboardScreen(ScreenConstructorData* data);
MenuScreen* CreateOnlineSearchScreen(ScreenConstructorData* screenData);
MenuScreen* CreatePcDiscErrorScreen(ScreenConstructorData* screenData);

#pragma data_seg(push, ".data$W61")
ScreenFactoryDatum ScreenFactoryData[178]={
    {"MainMenu.fng",CreateMainMenu},
    {"MainMenu_Sub.fng",CreateSubMenu},
    {"Options.fng",CreateOptionsScreen},
    {"OptionsPCDisplay.fng",CreateOptionsScreen},
    {"Quick_Race_Brief.fng",CreateQRBrief},
    {"Track_Select.fng",CreateQRTrackSelect},
    {"Track_Options.fng",CreateQRTrackOptions},
    {"Car_Select.fng",CreateQRCarSelect},
    {"PressStart.fng",CreateQRPressStart},
    {"ChallengeSeries.fng",CreateQRChallengeSeries},
    {"Showcase.fng",CreateShowcase},
    {"Pause_Main.fng",CreateCommonPauseMenu},
    {"Pause_Performance_Tuning.fng",CreateCustomTuningScreen},
    {"FadeScreen.fng",CreateFadeScreen},
    {"WorldMapMain.fng",CreateWorldMap},
    {"Pause_Options.fng",CreateOptionsScreen},
    {"HUD_SingleRace.fng",0},
    {"HUD_Drag.fng",0},
    {"InGameAnyMovie.fng",InGameAnyMovieScreen::Create},
    {"WS_InGameAnyMovie.fng",InGameAnyMovieScreen::Create},
    {"InGameAnyTutorial.fng",InGameAnyTutorialScreen::Create},
    {"Pause_PCDisplayOptions.fng",CreateOptionsScreen},
    {"Pause_PC_Controller.fng",CreatePcControllerOptionsScreen},
    {"EngageEventDialog.fng",CreateEngageEventDialog},
    {"SafehouseRaceSheet.fng",CreateUISafeHouseRaceSheet},
    {"OPM_SafehouseRaceSheet.fng",CreateUISafeHouseRaceSheet},
    {"SafehouseReputationOverview.fng",CreateUISafeHouseRepSheetMain},
    {"RapSheetLogin.fng",CreateUIRapSheetLogin},
    {"RapSheetLogin2.fng",CreateUIRapSheetLogin},
    {"RapSheetMain.fng",CreateUIRapSheetMain},
    {"RapSheetRS.fng",CreateUIRapSheetRS},
    {"RapSheetUS.fng",CreateUIRapSheetUS},
    {"RapSheetVD.fng",CreateUIRapSheetVD},
    {"RapSheetCTS.fng",CreateUIRapSheetCTS},
    {"RapSheetTEP.fng",CreateUIRapSheetTEP},
    {"RapSheetPD.fng",CreateUIRapSheetPD},
    {"RapSheetRankings.fng",CreateUIRapSheetRankings},
    {"RapSheetRankingsDetail.fng",CreateUIRapSheetRankingsDetail},
    {"SafehouseRivalChallenge.fng",CreateUISafeHouseRivalChallenge},
    {"SafehouseRivalBio.fng",CreateUISafeHouseRivalBio},
    {"SafehouseMilestones.fng",CreateUISafeHouseMilestones},
    {"SafehouseRegionUnlock.fng",CreateUISafeHouseRegionUnlock},
    {"SafehouseBounty.fng",CreateUISafeHouseBounty},
    {"SafehouseMarkers.fng",CreateUISafeHouseMarkers},
    {"SixDaysLater.fng",CreateSixDaysLaterScreen},
    {"InGameRaceSheet.fng",CreateUISafeHouseRaceSheet},
    {"InGameReputationOverview.fng",CreateUISafeHouseRepSheetMain},
    {"InGameMilestones.fng",CreateUISafeHouseMilestones},
    {"InGameRivalChallenge.fng",CreateUISafeHouseRivalChallenge},
    {"InGameRivalBio.fng",CreateUISafeHouseRivalBio},
    {"InGameBounty.fng",CreateUISafeHouseBounty},
    {"SMS_Mailboxes.fng",CreateSMS},
    {"SMS_Message.fng",CreateSMSMessage},
    {"GameWon.fng",CreateGameCompletionScreen},
    {"RapSheetLogin_ENDGAME.fng",CreateGameCompletionScreen},
    {"RapSheetLogin2_ENDGAME.fng",CreateGameCompletionScreen},
    {"RapSheetMain_ENDGAME.fng",CreateGameCompletionScreen},
    {"ControllerUnplugged.fng",CreateControllerUnplugged},
    {"UI_DebugCarCustomize.fng",CreateDebugCarCustomize},
    {"MyCarsManager.fng",CreateMyCarsManager},
    {"CustomizeMain.fng",CreateCustomizeMainScreen},
    {"CustomizeCategory.fng",CreateCustomizeSubScreen},
    {"CustomizeCategory_BACKROOM.fng",CreateCustomizeSubScreen},
    {"CustomizeGenericTop.fng",CreateCustomizeSubScreen},
    {"CustomizeGenericTop_BACKROOM.fng",CreateCustomizeSubScreen},
    {"ShoppingCart.fng",CreateCustomizeShoppingCartScreen},
    {"ShoppingCart_QR.fng",CreateCustomizeShoppingCartScreen},
    {"ShoppingCart_BACKROOM.fng",CreateCustomizeShoppingCartScreen},
    {"CustomizeParts.fng",CreateCustomizePartsScreen},
    {"CustomizeParts_BACKROOM.fng",CreateCustomizePartsScreen},
    {"CustomHUD.fng",CreateCustomizePartsScreen},
    {"CustomHUD_BACKROOM.fng",CreateCustomizePartsScreen},
    {"CustomHUDColor.fng",CreateCustomHUDColorScreen},
    {"CustomHUDColor_BACKROOM.fng",CreateCustomHUDColorScreen},
    {"Decals.fng",CreateDecalsScreen},
    {"Decals_BACKROOM.fng",CreateDecalsScreen},
    {"Numbers.fng",CreateNumbersScreen},
    {"Paint.fng",CreatePaintScreen},
    {"Paint_BACKROOM.fng",CreatePaintScreen},
    {"Rims.fng",CreateRimmingScreen},
    {"Rims_BACKROOM.fng",CreateRimmingScreen},
    {"Spoilers.fng",CreateSpoilersScreen},
    {"Spoilers_BACKROOM.fng",CreateSpoilersScreen},
    {"CustomizePerformance.fng",CreateCustomizePerformanceScreen},
    {"CustomizePerformance_BACKROOM.fng",CreateCustomizePerformanceScreen},
    {"GarageMain.fng",CreateGarageMainScreen},
    {"DiscError.fng",0},
    {"Dialog.fng",0},
    {"GenericDialog_ThreeButton.fng",0},
    {"GameOver.fng",0},
    {"EA_Trax_Jukebox.fng",CreateUIEATraxScreen},
    {"EA_Trax.fng",CreateChyronScreen},
    {"Chyron_IG.fng",CreateChyronScreen},
    {"InGameDialog.fng",0},
    {"Keyboard.fng",CreateFEKeyboard},
    {"Keyboard_GC.fng",CreateFEKeyboard},
    {"ScreenPrintf.fng",0},
    {"Credits.fng",CreateCreditsScreen},
    {"FEAnyMovie.fng",FEAnyMovieScreen::Create},
    {"WS_FEAnyMovie.fng",FEAnyMovieScreen::Create},
    {"FEAnyTutorial.fng",FEAnyTutorialScreen::Create},
    {"LS_EALogo.fng",CreateMovieScreen},
    {"LS_EA_hidef.fng",CreateMovieScreen},
    {"LS_PSA.fng",CreateMovieScreen},
    {"LS_THXMovie.fng",CreateMovieScreen},
    {"MW_LS_IntroFMV.fng",CreateMovieScreen},
    {"MW_LS_AttractFMV.fng",CreateMovieScreen},
    {"MW_LS_Splash.fng",CreateSplashScreen},
    {"WS_LS_EALogo.fng",CreateMovieScreen},
    {"WS_LS_EA_hidef.fng",CreateMovieScreen},
    {"WS_LS_PSA.fng",CreateMovieScreen},
    {"WS_LS_IntroFMV.fng",CreateMovieScreen},
    {"WS_MW_LS_AttractFMV.fng",CreateMovieScreen},
    {"WS_MW_LS_Splash.fng",CreateSplashScreen},
    {"Loading_Tips.fng",CreateLoadingTipsScreen},
    {"loading_boot.fng",0},
    {"LS_LangSelect.fng",CreateLanguageSelectScreen},
    {"Options_PC_Controller.fng",CreatePcControllerOptionsScreen},
    {"PostRace_Results.fng",CreatePostRaceResultsScreen},
    {"BUSTED_OVERLAY.fng",CreateBustedOverlayScreen},
    {"PostBusted.fng",CreatePostRacePursuitScreen},
    {"Infractions.fng",PostPursuitInfractionsScreen::Create},
    {"InGamePhotoMaster.fng",PhotoFinishScreen::Create},
    {"PostRace_Pursuit.fng",CreatePostRacePursuitScreen},
    {"PostRace_MilestoneRewards.fng",CreatePostRaceMilestonesScreen},
    {"UI_OL_Disconnect_BG.fng",CreateOnlineDisconnectBG},
    {"UI_OL_WebOffer2.fng",CreateUIOLEATermsScreen},
    {"OL_News_and_Terms.fng",CreateNewsAndTerms},
    {"OL_LobbyRoom.fng",CreateOnlineLobbyRoomScreen},
    {"OL_GameRoom.fng",CreateOnlineGameRoomScreen},
    {"OL_GameRoom_Player_Details.fng",CreateOnlineGameRoomPlayerDetailsScreen},
    {"OL_GameRoom_Edit_Race.fng",CreateEditGameDetailsScreen},
    {"OL_GameRoom_Car_Select.fng",CreateGameRoomCarSelectScreen},
    {"UI_OLViewTrack.fng",CreateOnlineViewTrack},
    {"OL_MAIN.fng",CreateOnlineMenu},
    {"OL_Quickrace_Main.fng",CreateOnlineQuickJoin},
    {"UI_DateEntry.fng",CreateUIDateMenu},
    {"OL_Dialog.fng",0},
    {"OL_Dialog_Stacked_Buttons.fng",0},
    {"UI_OLISPConnect.fng",CreateOnlineIspConnectScreen},
    {"OL_Find_Session.fng",CreateOnlineFindSessionScreen},
    {"UI_OLFilters.fng",CreateOnlineFilters},
    {"UI_PC_LAN_ServerSelect.fng",CreateLanServerSelectScreen},
    {"UI_PC_LAN.fng",CreateLanMenuScreen},
    {"OL_PC_REGISTRATION.fng",CreateOnlineRegistrationScreen},
    {"UI_OLX_OptiMatch_Available.fng",CreateOnlineLobbyRoomScreen},
    {"UI_OLX_OptiMatch_Filters.fng",CreateOnlineFilters},
    {"OLX_Connecting2XBL.fng",CreateOnlineIspConnectScreen},
    {"OL_Rankings.fng",CreateOnlineRankingsScreen},
    {"OL_Rankings_Personal.fng",CreateOnlinePersonalRankingsScreen},
    {"OL_Rankings_Personal_Overlay.fng",CreateOnlinePersonalRankingsScreen},
    {"OL_Rankings_Leaderboard.fng",CreateOnlineLeaderboardScreen},
    {"OL_EAMessenger.fng",CreateOnlineEA_Messenger},
    {"PC_OL_SEARCH.fng",CreateOnlineSearchScreen},
    {"OL_FriendDialogue.fng",CreateUIOnlineEAM_Options},
    {"OLX_Message.fng",CreateUIOnlineChatDialog},
    {"OLX_FindResults.fng",CreateUIOnlineSearchResult},
    {"OL_Feedback.fng",CreateUIOnlineEAM_Feedback},
    {"OL_Challenge.fng",CreateuiOnlineChallengeInvite},
    {"UI_OLISPConnect.fng",CreateOnlineIspConnectScreen},
    {"OL_SelectPersona.fng",CreateUIOLSelectPersonaScreen},
    {"OL_Create_Account.fng",CreateUIOLCreateUserScreenPart1},
    {"UI_OLX_Info_Sharing.fng",CreateUIOLCreateUserScreenPart2},
    {"OL_Create_Account_Country.fng",CreateUIOLCreateUserCountry},
    {"UI_OLAgeVerif.fng",CreateUIOLAgeVerf},
    {"OL_UseExisting.fng",CreateUIOLUseExistingScreen},
    {"OL_ForgotAccountName.fng",CreateUIGetUserEmailAddress},
    {"OLEALogin.fng",CreateUIOLEALoginScreen},
    {"DiscErrorPC.fng",CreatePcDiscErrorScreen},
    {"MC_ProfileManager.fng",CreateUIProfileManager},
    {"MC_Deleteprofile.fng",CreateUIDeleteProfile},
    {"MC_Bootup.fng",CreateMemCardBootScreen},
    {"MC_Bootup_GC.fng",CreateMemCardBootScreen},
    {"MC_List.fng",CreateMemcardListFiles},
    {"InGame_MC_Main.fng",CreateMemcardMainMenu},
    {"InGame_MC_Main_GC.fng",CreateMemcardMainMenu},
    {"MC_Main.fng",CreateMemcardMainMenu},
    {"MC_Main_GC.fng",CreateMemcardMainMenu},
};
#pragma data_seg(pop)

MenuScreen* CreateGarageMainScreen(ScreenConstructorData* data)
{

    void* memory=::operator new[](sizeof(GarageMainScreen));
    if(!memory) return 0;
    try { return ::new (memory) GarageMainScreen(data,1,&TopOrFullScreenRide,0); }
    catch(...) { ::operator delete[](memory);throw; }
}

MenuScreen* CreateOnlineGameSessionSearch(ScreenConstructorData* sd,const eOnlineConnectingType& eSearchSection);

MenuScreen* CreateOnlineFindSessionScreen(ScreenConstructorData* data)
{


    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    const int selected=online->SelectedConnectingScreen;
    if(selected!=2 && selected!=3) return 0;
    online->SelectedConnectingScreen=0;
    const eOnlineConnectingType kind=static_cast<eOnlineConnectingType>(selected);
    return CreateOnlineGameSessionSearch(data,kind);
}

static MenuScreen* CreateNewsAndTerms(ScreenConstructorData* data)
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if(online->ShowForeignReg)
    {
        online->ShowForeignReg=false;
        return AllocateOnlineMenuScreen<CUIWebOfferForeignReg>(data);
    }
    return AllocateOnlineMenuScreen<CUIWebOfferNews>(data);
}


static MenuScreen* ScreenFactory(unsigned int screen_filename_hash,FEPackage* pkg,int arg)
{
    int i=0;
    for (;i<178;++i)
        if (FEHashUpper(ScreenFactoryData[i].FEngPackageFilename)==screen_filename_hash &&
            ScreenFactoryData[i].ConstructorFunction) break;
    if (i==178) return 0;
    ScreenConstructorData sd={ScreenFactoryData[i].FEngPackageFilename,pkg,arg};
    return ScreenFactoryData[i].ConstructorFunction(&sd);
}

static ScreenFactoryDatum* FindScreenCreateData(unsigned int screen_filename_hash)
{
    for (int i=0;i<178;++i)
        if (screen_filename_hash==FEHashUpper(ScreenFactoryData[i].FEngPackageFilename))
            return &ScreenFactoryData[i];
    return 0;
}

void FEngSetCreateCallback(const char* abstract_pkg_name,MenuScreen* (*function)(ScreenConstructorData*))
{
    for (int i=0;i<178;++i)
    {
        ScreenFactoryDatum* datum = &ScreenFactoryData[i];
        if (bStrICmp(abstract_pkg_name,datum->FEngPackageFilename)==0) datum->ConstructorFunction=function;
    }
}

MenuScreen* CreateMainMenu(ScreenConstructorData* sd)
{
    return ::new ("UIMain", 0) UIMain(sd);
}

static MenuScreen* CreateSubMenu(ScreenConstructorData* sd)
{
    const unsigned int mode=FEDatabase->GetGameMode();
    if (mode&eFE_GAME_MODE_OPTIONS) {
        if (FEDatabase->GetOptionsSettings()->CurrentCategory==OC_TRAILERS)
            return ::new (__FILE__,__LINE__) UIOptionsTrailers(sd);
        return ::new (__FILE__,__LINE__) UIOptionsMain(sd);
    }
    if (FEDatabase->GetGameMode()&eFE_GAME_MODE_CAREER)
        return ::new (__FILE__,__LINE__) uiCareerCrib(sd);
    if (mode&eFE_GAME_MODE_CAREER_MANAGER)
        return ::new (__FILE__,__LINE__) uiCareerManager(sd);
    if (mode&eFE_GAME_MODE_MODE_SELECT)
        return ::new (__FILE__,__LINE__) UIQRModeSelect(sd);
    if (mode&eFE_GAME_MODE_QUICK_RACE)
        return ::new (__FILE__,__LINE__) UIQRMainMenu(sd);
    return ::new ("UIOptionsMain", 0) UIOptionsMain(sd);
}

static MenuScreen* CreateCommonPauseMenu(ScreenConstructorData* sd)
{
    if (FEDatabase->IsOptionsMode()) return ::new (__FILE__,__LINE__) UIOptionsMain(sd);
    return ::new ("PauseMenu", 0) PauseMenu(sd);
}

#if defined(_M_IX86) || defined(__i386__)



#endif


#include "menuscreens/Ingame/uiWorldMap.hpp"
#include "menuscreens/ingame/uiSMS.hpp"
#include "menuscreens/loading/FELanguageSelect.hpp"
#include "menuscreens/safehouse/Customize/CarCustomize.hpp"
#include "menuscreens/safehouse/career/uiRepSheetMain.hpp"


class SMSMessage;
class uiSMSMessage : public MenuScreen
{
public:
    uiSMSMessage(ScreenConstructorData* sd);~uiSMSMessage() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();void RefreshHeader();
    CTextScroller m_TextScroller;FEScrollBar messageScrollBar_;SMSMessage* the_msg;
};
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData* sd);~FadeScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static bool IsFadeScreenOn();
};

MenuScreen* CreateWorldMap(ScreenConstructorData* sd)
{
    return ::new ("WorldMap", 0) WorldMap(sd);
}

MenuScreen* CreateSMS(ScreenConstructorData* sd)
{
    return ::new ("uiSMS", 0) uiSMS(sd);
}

MenuScreen* CreateSMSMessage(ScreenConstructorData* sd)
{
    return ::new ("uiSMSMessage", 0) uiSMSMessage(sd);
}

MenuScreen* CreateUISafeHouseRepSheetMain(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetMain", 0) uiRepSheetMain(sd);
}

MenuScreen* CreateLanguageSelectScreen(ScreenConstructorData* sd)
{
    return ::new ("LanguageSelectScreen", 0) LanguageSelectScreen(sd);
}

MenuScreen* CreateCustomizeMainScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeMain", 0) CustomizeMain(sd);
}

MenuScreen* CreateCustomizeSubScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeSub", 0) CustomizeSub(sd);
}

MenuScreen* CreateCustomizeShoppingCartScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeShoppingCart", 0) CustomizeShoppingCart(sd);
}

MenuScreen* CreateCustomizePartsScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeParts", 0) CustomizeParts(sd);
}

MenuScreen* CreateCustomHUDColorScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeHUDColor", 0) CustomizeHUDColor(sd);
}

MenuScreen* CreateDecalsScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeDecals", 0) CustomizeDecals(sd);
}

MenuScreen* CreateNumbersScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeNumbers", 0) CustomizeNumbers(sd);
}

MenuScreen* CreatePaintScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizePaint", 0) CustomizePaint(sd);
}

MenuScreen* CreateRimmingScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeRims", 0) CustomizeRims(sd);
}

MenuScreen* CreateSpoilersScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizeSpoiler", 0) CustomizeSpoiler(sd);
}

MenuScreen* CreateCustomizePerformanceScreen(ScreenConstructorData* sd)
{
    return ::new ("CustomizePerformance", 0) CustomizePerformance(sd);
}

static MenuScreen* CreateFadeScreen(ScreenConstructorData* sd)
{
    return ::new ("FadeScreen", 0) FadeScreen(sd);
}

#if UINTPTR_MAX == 0xffffffffu


#if defined(_MSC_VER)

#endif















#endif

#include "menuscreens/safehouse/options/uiEATraxJukebox.hpp"
MenuScreen* CreateUIEATraxScreen(ScreenConstructorData* sd)
{
    return ::new ("UIEATraxScreen", 0) UIEATraxScreen(sd);
}
#if UINTPTR_MAX == 0xffffffffu

#endif

class uiQRPressStart : public MenuScreen
{
public:
    uiQRPressStart(ScreenConstructorData* sd);~uiQRPressStart() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();
    int iPlayerNum,param;
};

MenuScreen* CreateQRPressStart(ScreenConstructorData* sd)
{
    return ::new ("uiQRPressStart", 0) uiQRPressStart(sd);
}
#include "menuscreens/safehouse/career/uiMarkerSelect.hpp"
MenuScreen* CreateUISafeHouseMarkers(ScreenConstructorData* sd)
{
    return ::new ("FEMarkerSelection", 0) FEMarkerSelection(sd);
}
#if UINTPTR_MAX == 0xffffffffu


#endif

#include "menuscreens/ingame/CustomTuning.hpp"

MenuScreen* CreateCustomTuningScreen(ScreenConstructorData* sd)
{ return ::new ("CustomTuningScreen", 0) CustomTuningScreen(sd); }

#include "menuscreens/ingame/FeBustedOverlay.hpp"
MenuScreen* CreateBustedOverlayScreen(ScreenConstructorData* sd)
{ return ::new ("BustedOverlayScreen", 0) BustedOverlayScreen(sd); }
