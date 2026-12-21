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
    EngageEventDialog(ScreenConstructorData*);
    ~EngageEventDialog() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    const char* GetEventTypeName(GRaceParameters*);
    void NotifyTheGameAcceptEvent();
    void NotifyTheGameDeclineEvent();
    void NotifyTheGameButton3();
    GRuntimeInstance* mpRaceActivity;
    UITrackMapStreamer* MapStreamer;
    FEMultiImage* TrackMap;
};
}

// Original declarations repeated from their existing original consumer CPPs.
// Native complete sizes are108,112 and48, respectively.
class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData*);~Showcase() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};
class uiSafehouseRegionUnlock : public MenuScreen
{
public:
    uiSafehouseRegionUnlock(ScreenConstructorData*);~uiSafehouseRegionUnlock() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup();FEImage *pRivalImg,*pTagImg,*pBGImg;uiRepSheetRivalStreamer RivalStreamer;
};
class ControllerUnplugged : public MenuScreen
{
public:
    ControllerUnplugged(ScreenConstructorData*);~ControllerUnplugged() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup();int port;
};

// Original SubTitle.cpp declaration, identical to the existing movie consumers.
// Native own storage32 includes the retained historical temporary field names.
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

// PC 00585400 | PS2 __13FEPackageDataP6bChunk
FEPackageData::FEPackageData(bChunk* chunk)
{
    IsVisible=1; MyChunk=chunk; pScreen=0; pPackage=0;
    LastKnownControlMask=0; bWasSetupForHotchunk=0; IsPermanent=0;
    CreateData=0; RenderInfo.EpolySlotPool=0;
    RenderInfo.AllowOverflows=false; mArg=0;
    if (MyChunk->GetID()==0x30203u) DataChunk=MyChunk->GetData();
    else if (MyChunk->GetID()==0x30210u) DataChunk=0;
    CreateData=FindScreenCreateData(GetNameHash());
}

// PC 005854E0 | PS2 _$_13FEPackageData
FEPackageData::~FEPackageData()
{
    const unsigned int id=MyChunk->GetID();
    if (id!=0x30203u && id==0x30210u) bFree(DataChunk);
    DataChunk=0;
}

// PC 00571FB0 | PS2 GetDataChunk__13FEPackageData
void* FEPackageData::GetDataChunk()
{
    if (MyChunk->GetID()==0x30203u) return DataChunk;
    if (MyChunk->GetID()==0x30210u)
    {
        unsigned char* compressed=reinterpret_cast<unsigned char*>(MyChunk->GetData())+4;
        LZHeader* header=reinterpret_cast<LZHeader*>(compressed);
        DataChunk=bMalloc(header->UncompressedSize,0);
        LZDecompress(compressed,static_cast<unsigned char*>(DataChunk));
        return DataChunk;
    }
    return 0;
}

// PC 00572000 | PS2 GetNameHash__13FEPackageData
unsigned int FEPackageData::GetNameHash()
{
    if (MyChunk->GetID()==0x30203u)
    {
        FEChunk* chunk=static_cast<FEChunk*>(DataChunk);
        if (chunk->GetID()==0xE76E4546u)
        {
            FEChunk* header=chunk->GetFirstChunk();
            if (header->GetID()==0x64486B50u)
            {
                char* data=header->GetData();
                if (*reinterpret_cast<unsigned int*>(data)>=0x20000u)
                    return FEHashUpper(data+0x18);
            }
        }
        return 0;
    }
    if (MyChunk->GetID()==0x30210u)
        return *reinterpret_cast<unsigned int*>(MyChunk->GetData());
    return 0;
}

// PC 00585520 | PS2 Activate__13FEPackageDataP9FEPackagei
void FEPackageData::Activate(FEPackage* pkg,int arg)
{
    pPackage=pkg;
    pkg->SetUserParam(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)));
    ++mInScreenConstructor;
    pScreen=ScreenFactory(GetNameHash(),pkg,arg);
    LastKnownControlMask=pkg->GetControlMask();
    --mInScreenConstructor;
}

// PC 00585997 | PS2 UnActivate__13FEPackageData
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

// PC 005855B0 | PS2 Close__13FEPackageData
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

// PC 00585670 | PS2 NotifySoundMessage__13FEPackageDataUiP8FEObjectUiUi
void FEPackageData::NotifySoundMessage(unsigned int msg,FEObject* obj,unsigned int control_mask,unsigned int pkg_ptr)
{
    if (pScreen) pScreen->BaseNotifySound(msg,obj,control_mask,pkg_ptr);
}

// PC 005A8BDA | PS2 NotificationMessage__13FEPackageDataUiP8FEObjectUiUi
void FEPackageData::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if (pScreen) pScreen->BaseNotify(message,object,param1,param2);
}

struct ScreenButtonDatum {
    unsigned int ScreenHash;
    unsigned char LastButton;
    unsigned int GameMode;
};
// Original static array: PC50 records in zero-initialized storage.
static ScreenButtonDatum ScreenButtonData[50];

// PC 00571E00 | PS2 FindScreenButtonDatum__FUi
static ScreenButtonDatum* FindScreenButtonDatum(unsigned int screen_filename_hash)
{
    for (int i=0;i<50;++i)
        if (ScreenButtonData[i].ScreenHash==screen_filename_hash && FEDatabase->MatchesGameMode(ScreenButtonData[i].GameMode))
            return &ScreenButtonData[i];
    return 0;
}

// PC 00571E50 | PS2 FindAvailableButtonDatum__Fv
ScreenButtonDatum* FindAvailableButtonDatum()
{
    for (int i=0;i<50;++i)
        if (ScreenButtonData[i].ScreenHash==0) return &ScreenButtonData[i];
    return 0;
}

// PC 00571E80 | PS2 FEngGetLastButton__FPCc
unsigned char FEngGetLastButton(const char* pkg_name)
{
    ScreenButtonDatum* data=FindScreenButtonDatum(FEHashUpper(pkg_name));
    if (data) return data->LastButton;
    return 0;
}

// PC 00571EB0 | PS2 FEngSetLastButton__FPCcUc
void FEngSetLastButton(const char* name,unsigned char button)
{
    ScreenButtonDatum* data=FindScreenButtonDatum(FEHashUpper(name));
    if (data)
    {
        data->LastButton=button;
        return;
    }
    data=FindAvailableButtonDatum();
    if (data)
    {
        data->ScreenHash=FEHashUpper(name);
        data->LastButton=button;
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

// PC 00570B40; original debug scalar allocation is inlined to new char[size].
MenuScreen* CreateQRTrackSelect(ScreenConstructorData* sd)
{
    return ::new ("UIQRTrackSelect", 0) UIQRTrackSelect(sd);
}

// PC 00570C00; complete native UIQRCarSelect size is 0x1B4.
MenuScreen* CreateQRCarSelect(ScreenConstructorData* sd)
{
    return ::new ("UIQRCarSelect", 0) UIQRCarSelect(sd);
}

// PC 00570AE0; complete native UIQRBrief size300.
MenuScreen* CreateQRBrief(ScreenConstructorData* sd)
{
    return ::new ("UIQRBrief", 0) UIQRBrief(sd);
}

// PC 00570BA0; complete native UIWidgetMenu292 plus the named32-byte tail.
MenuScreen* CreateQRTrackOptions(ScreenConstructorData* sd)
{
    return ::new ("UIQRTrackOptions", 0) UIQRTrackOptions(sd);
}

// PC 00570F60; MenuScreen44 plus int and byte/alignment gives52.
MenuScreen* CreateUIRapSheetLogin(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetLogin", 0) uiRapSheetLogin(sd);
}

// PC 00570FC0; UIWidgetMenu292 plus two words gives300.
MenuScreen* CreateUIRapSheetMain(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetMain", 0) uiRapSheetMain(sd);
}

// PC 00571020; the original derived class adds no fields to MenuScreen44.
MenuScreen* CreateUIRapSheetRS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetRS", 0) uiRapSheetRS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetCTS.hpp"
// PC 00571140; complete native ArrayScrollerMenu224, no added data.
MenuScreen* CreateUIRapSheetCTS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetCTS", 0) uiRapSheetCTS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetUS.hpp"
// PC 00571080; complete224-byte base, one flag and natural alignment =228.
MenuScreen* CreateUIRapSheetUS(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetUS", 0) uiRapSheetUS(sd);
}

#include "menuscreens/safehouse/career/uiRapSheetVD.hpp"
// PC 005710E0; complete224-byte base and no derived data.
MenuScreen* CreateUIRapSheetVD(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetVD", 0) uiRapSheetVD(sd);
}

// PC 005711A0; UIWidgetMenu292 plus three words gives304.
MenuScreen* CreateUIRapSheetTEP(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetTEP", 0) uiRapSheetTEP(sd);
}

// PC 00571200; MenuScreen44 plus pursuit_number gives48.
MenuScreen* CreateUIRapSheetPD(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetPD", 0) uiRapSheetPD(sd);
}

// PC 00571260; MenuScreen44 plus three words gives56.
MenuScreen* CreateUIRapSheetRankings(ScreenConstructorData* sd)
{
    return ::new ("uiRapSheetRankings", 0) uiRapSheetRankings(sd);
}

// PC 00571380; native complete RivalStreamer56 ends the128-byte screen.
MenuScreen* CreateUISafeHouseRivalChallenge(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetRival", 0) uiRepSheetRival(sd);
}

// PC 005713E0; native complete RivalStreamer56 ends the116-byte screen.
MenuScreen* CreateUISafeHouseRivalBio(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetRivalBio", 0) uiRepSheetRivalBio(sd);
}

// PC 00570F00; full native size444 including observed DWORD+1B8.
MenuScreen* CreateUISafeHouseRaceSheet(ScreenConstructorData* sd)
{
    return ::new ("UISafehouseRaceSheet", 0) UISafehouseRaceSheet(sd);
}

// PC 00571440; native streamer is a pointer:224+bool/alignment4+two pointers8.
MenuScreen* CreateUISafeHouseMilestones(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetMilestones", 0) uiRepSheetMilestones(sd);
}

// PC 00571500; full native size368, including128-byte order and PC movie flag.
MenuScreen* CreateUISafeHouseBounty(ScreenConstructorData* sd)
{
    return ::new ("uiRepSheetBounty", 0) uiRepSheetBounty(sd);
}

// PC 00591BB0; MenuScreen44, byte/alignment4 and SubTitler32 give80.
MenuScreen* CreateMovieScreen(ScreenConstructorData* sd)
{
    return ::new ("MovieScreen", 0) MovieScreen(sd);
}

// PC 00591C10; MenuScreen44 plus pointer and int gives52.
MenuScreen* CreateSixDaysLaterScreen(ScreenConstructorData* sd)
{
    return ::new ("SixDaysLater", 0) SixDaysLater(sd);
}

// PC 00570D20; MenuScreen44 plus two pointers8 and RivalStreamer56 gives108.
MenuScreen* CreateShowcase(ScreenConstructorData* sd)
{
    return ::new ("Showcase", 0) Showcase(sd);
}

// PC 005714A0; MenuScreen44 plus three pointers12 and RivalStreamer56 gives112.
MenuScreen* CreateUISafeHouseRegionUnlock(ScreenConstructorData* sd)
{
    return ::new ("uiSafehouseRegionUnlock", 0) uiSafehouseRegionUnlock(sd);
}

// PC 00570EA0; MenuScreen44 plus port4 gives48.
MenuScreen* CreateControllerUnplugged(ScreenConstructorData* sd)
{
    return ::new ("ControllerUnplugged", 0) ControllerUnplugged(sd);
}

// PC 005A8A90; full original StatsPanel24 array and native named tail give512.
MenuScreen* CreatePostRaceResultsScreen(ScreenConstructorData* sd)
{
    return ::new ("PostRaceResultsScreen", 0) PostRaceResultsScreen(sd);
}

// PC 00591CD0; MenuScreen44 plus the original20-byte tail gives64.
MenuScreen* CreatePostRaceMilestonesScreen(ScreenConstructorData* sd)
{
    return ::new ("PostRaceMilestonesScreen", 0) PostRaceMilestonesScreen(sd);
}

// PC 005A4770. Original class-specific message overload returns reserved storage.
// The erased original msg expression is unavailable; this unused null argument
// is semantically equivalent, not a claim about the original source literal.
static MenuScreen* CreateLoadingTipsScreen(ScreenConstructorData* sd)
{
    return new (static_cast<char*>(0)) LoadingTips(sd);
}

#include "menuscreens/safehouse/customize/DebugCarCustomize.hpp"

// PC00571620. Original factory global debug scalar new, complete128-byte object.
MenuScreen* CreateDebugCarCustomize(ScreenConstructorData* sd)
{
    return ::new ("DebugCarCustomizeScreen", 0) DebugCarCustomizeScreen(sd);
}

#include "menuscreens/safehouse/customize/MyCarsManager.hpp"

// PC00571680, original global debug scalar allocator, native440-byte screen.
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
// Native MSVC layout does not reuse MenuScreen tail padding for the derived bool.
static_assert(sizeof(SplashScreen)==56,"Native allocating splash screen geometry");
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
MenuScreen* CreateBustedOverlayScreen(ScreenConstructorData*);
MenuScreen* CreateChyronScreen(ScreenConstructorData*);
static MenuScreen* CreateCommonPauseMenu(ScreenConstructorData*);
MenuScreen* CreateControllerUnplugged(ScreenConstructorData*);
MenuScreen* CreateCreditsScreen(ScreenConstructorData*);
MenuScreen* CreateCustomHUDColorScreen(ScreenConstructorData*);
MenuScreen* CreateCustomTuningScreen(ScreenConstructorData*);
MenuScreen* CreateCustomizeMainScreen(ScreenConstructorData*);
MenuScreen* CreateCustomizePartsScreen(ScreenConstructorData*);
MenuScreen* CreateCustomizePerformanceScreen(ScreenConstructorData*);
MenuScreen* CreateCustomizeShoppingCartScreen(ScreenConstructorData*);
MenuScreen* CreateCustomizeSubScreen(ScreenConstructorData*);
MenuScreen* CreateDebugCarCustomize(ScreenConstructorData*);
MenuScreen* CreateDecalsScreen(ScreenConstructorData*);
MenuScreen* CreateEngageEventDialog(ScreenConstructorData*);
MenuScreen* CreateFEKeyboard(ScreenConstructorData*);
static MenuScreen* CreateFadeScreen(ScreenConstructorData*);
MenuScreen* CreateGameRoomCarSelectScreen(ScreenConstructorData*);
MenuScreen* CreateLanguageSelectScreen(ScreenConstructorData*);
static MenuScreen* CreateLoadingTipsScreen(ScreenConstructorData*);
MenuScreen* CreateMainMenu(ScreenConstructorData*);
MenuScreen* CreateMemCardBootScreen(ScreenConstructorData*);
MenuScreen* CreateMemcardListFiles(ScreenConstructorData*);
MenuScreen* CreateMemcardMainMenu(ScreenConstructorData*);
MenuScreen* CreateMovieScreen(ScreenConstructorData*);
MenuScreen* CreateMyCarsManager(ScreenConstructorData*);
MenuScreen* CreateNumbersScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineDisconnectBG(ScreenConstructorData*);
MenuScreen* CreateOnlineEA_Messenger(ScreenConstructorData*);
MenuScreen* CreateOnlineFilters(ScreenConstructorData*);
static MenuScreen* CreateOnlineMenu(ScreenConstructorData*);
MenuScreen* CreateOnlineQuickJoin(ScreenConstructorData*);
MenuScreen* CreateOnlineViewTrack(ScreenConstructorData*);
MenuScreen* CreateOptionsScreen(ScreenConstructorData*);
MenuScreen* CreatePaintScreen(ScreenConstructorData*);
MenuScreen* CreatePostRaceMilestonesScreen(ScreenConstructorData*);
MenuScreen* CreatePostRacePursuitScreen(ScreenConstructorData*);
MenuScreen* CreatePostRaceResultsScreen(ScreenConstructorData*);
MenuScreen* CreateQRBrief(ScreenConstructorData*);
MenuScreen* CreateQRCarSelect(ScreenConstructorData*);
MenuScreen* CreateQRChallengeSeries(ScreenConstructorData*);
MenuScreen* CreateQRPressStart(ScreenConstructorData*);
MenuScreen* CreateQRTrackOptions(ScreenConstructorData*);
MenuScreen* CreateQRTrackSelect(ScreenConstructorData*);
MenuScreen* CreateRimmingScreen(ScreenConstructorData*);
MenuScreen* CreateSMS(ScreenConstructorData*);
MenuScreen* CreateSMSMessage(ScreenConstructorData*);
MenuScreen* CreateShowcase(ScreenConstructorData*);
MenuScreen* CreateSixDaysLaterScreen(ScreenConstructorData*);
MenuScreen* CreateSplashScreen(ScreenConstructorData*);
MenuScreen* CreateSpoilersScreen(ScreenConstructorData*);
static MenuScreen* CreateSubMenu(ScreenConstructorData*);
MenuScreen* CreateUIDateMenu(ScreenConstructorData*);
MenuScreen* CreateUIDeleteProfile(ScreenConstructorData*);
MenuScreen* CreateUIEATraxScreen(ScreenConstructorData*);
MenuScreen* CreateUIGetUserEmailAddress(ScreenConstructorData*);
MenuScreen* CreateUIOLAgeVerf(ScreenConstructorData*);
MenuScreen* CreateUIOLCreateUserCountry(ScreenConstructorData*);
MenuScreen* CreateUIOLCreateUserScreenPart1(ScreenConstructorData*);
MenuScreen* CreateUIOLCreateUserScreenPart2(ScreenConstructorData*);
MenuScreen* CreateUIOLEALoginScreen(ScreenConstructorData*);
MenuScreen* CreateUIOLEATermsScreen(ScreenConstructorData*);
MenuScreen* CreateUIOLSelectPersonaScreen(ScreenConstructorData*);
MenuScreen* CreateUIOLUseExistingScreen(ScreenConstructorData*);
MenuScreen* CreateUIOnlineChatDialog(ScreenConstructorData*);
MenuScreen* CreateUIOnlineEAM_Feedback(ScreenConstructorData*);
MenuScreen* CreateUIOnlineEAM_Options(ScreenConstructorData*);
MenuScreen* CreateUIOnlineSearchResult(ScreenConstructorData*);
MenuScreen* CreateUIProfileManager(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetCTS(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetLogin(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetMain(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetPD(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetRS(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetRankings(ScreenConstructorData*);
static MenuScreen* CreateUIRapSheetRankingsDetail(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetTEP(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetUS(ScreenConstructorData*);
MenuScreen* CreateUIRapSheetVD(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseBounty(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseMarkers(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseMilestones(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseRaceSheet(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseRegionUnlock(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseRepSheetMain(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseRivalBio(ScreenConstructorData*);
MenuScreen* CreateUISafeHouseRivalChallenge(ScreenConstructorData*);
MenuScreen* CreateWorldMap(ScreenConstructorData*);
MenuScreen* CreateuiOnlineChallengeInvite(ScreenConstructorData*);
MenuScreen* CreatePcControllerOptionsScreen(ScreenConstructorData*);
MenuScreen* CreateGameCompletionScreen(ScreenConstructorData*);
MenuScreen* CreateGarageMainScreen(ScreenConstructorData*);
static MenuScreen* CreateNewsAndTerms(ScreenConstructorData*);
MenuScreen* CreateOnlineLobbyRoomScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineGameRoomScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineGameRoomPlayerDetailsScreen(ScreenConstructorData*);
MenuScreen* CreateEditGameDetailsScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineIspConnectScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineFindSessionScreen(ScreenConstructorData*);
MenuScreen* CreateLanServerSelectScreen(ScreenConstructorData*);
MenuScreen* CreateLanMenuScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineRegistrationScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineRankingsScreen(ScreenConstructorData*);
MenuScreen* CreateOnlinePersonalRankingsScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineLeaderboardScreen(ScreenConstructorData*);
MenuScreen* CreateOnlineSearchScreen(ScreenConstructorData*);
MenuScreen* CreatePcDiscErrorScreen(ScreenConstructorData*);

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
    static_assert(sizeof(GarageMainScreen)==140,"Garage screen allocation fields");
    void* memory=::operator new[](sizeof(GarageMainScreen));
    if(!memory) return 0;
    try { return ::new (memory) GarageMainScreen(data,1,&TopOrFullScreenRide,0); }
    catch(...) { ::operator delete[](memory);throw; }
}

MenuScreen* CreateOnlineGameSessionSearch(ScreenConstructorData*,const eOnlineConnectingType&);

MenuScreen* CreateOnlineFindSessionScreen(ScreenConstructorData* data)
{
    static_assert(offsetof(cFrontendDatabase,OnlineSettings)==0x134,"Frontend online settings member");
    static_assert(offsetof(cOnlineSettings,SelectedConnectingScreen)==0x4C,"Online selected connecting screen member");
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

void FEngSetCreateCallback(const char* name,MenuScreen* (*callback)(ScreenConstructorData*))
{
    for (int i=0;i<178;++i)
    {
        ScreenFactoryDatum* datum = &ScreenFactoryData[i];
        if (bStrICmp(name,datum->FEngPackageFilename)==0) datum->ConstructorFunction=callback;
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
static_assert(sizeof(ScreenFactoryDatum)==8,"Native factory registry stride");
static_assert(sizeof(UIMain)==332 && sizeof(UIOptionsMain)==332 && sizeof(PauseMenu)==332,"Native332-byte menu allocations");
static_assert(sizeof(UIOptionsTrailers)==328 && sizeof(uiCareerCrib)==328 && sizeof(uiCareerManager)==328 && sizeof(UIQRModeSelect)==328 && sizeof(UIQRMainMenu)==328,"Native328-byte menu allocations");
#endif

// R26: complete factory allocation geometry, native PC fields and base classes.
#include "menuscreens/Ingame/uiWorldMap.hpp"
#include "menuscreens/ingame/uiSMS.hpp"
#include "menuscreens/loading/FELanguageSelect.hpp"
#include "menuscreens/safehouse/Customize/CarCustomize.hpp"
#include "menuscreens/safehouse/career/uiRepSheetMain.hpp"

// Identical original declarations from uiSMSMessage.cpp / FeFadeScreen.cpp.
class SMSMessage;
class uiSMSMessage : public MenuScreen
{
public:
    uiSMSMessage(ScreenConstructorData*);~uiSMSMessage() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup();void RefreshHeader();
    CTextScroller m_TextScroller;FEScrollBar messageScrollBar_;SMSMessage* the_msg;
};
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData*);~FadeScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
static_assert(sizeof(WorldMap) == 376, "WorldMap native allocation geometry");
// GNU may reuse ArrayScrollerMenu tail alignment bytes; its analysis ABI is not the native MSVC ABI.
#if defined(_MSC_VER)
static_assert(sizeof(uiSMS) == 236, "uiSMS native allocation geometry");
#endif
static_assert(sizeof(uiSMSMessage) == 224, "uiSMSMessage native allocation geometry");
static_assert(sizeof(uiRepSheetMain) == 400, "uiRepSheetMain native allocation geometry");
static_assert(sizeof(LanguageSelectScreen) == 332, "LanguageSelectScreen native allocation geometry");
static_assert(sizeof(CustomizeMain) == 432, "CustomizeMain native allocation geometry");
static_assert(sizeof(CustomizeSub) == 436, "CustomizeSub native allocation geometry");
static_assert(sizeof(CustomizeShoppingCart) == 372, "CustomizeShoppingCart native allocation geometry");
static_assert(sizeof(CustomizeParts) == 460, "CustomizeParts native allocation geometry");
static_assert(sizeof(CustomizeHUDColor) == 464, "CustomizeHUDColor native allocation geometry");
static_assert(sizeof(CustomizeDecals) == 448, "CustomizeDecals native allocation geometry");
static_assert(sizeof(CustomizeNumbers) == 180, "CustomizeNumbers native allocation geometry");
static_assert(sizeof(CustomizePaint) == 740, "CustomizePaint native allocation geometry");
static_assert(sizeof(CustomizeRims) == 456, "CustomizeRims native allocation geometry");
static_assert(sizeof(CustomizeSpoiler) == 464, "CustomizeSpoiler native allocation geometry");
static_assert(sizeof(CustomizePerformance) == 672, "CustomizePerformance native allocation geometry");
static_assert(sizeof(FadeScreen) == 44, "FadeScreen native allocation geometry");
#endif

#include "menuscreens/safehouse/options/uiEATraxJukebox.hpp"
MenuScreen* CreateUIEATraxScreen(ScreenConstructorData* sd)
{
    return ::new ("UIEATraxScreen", 0) UIEATraxScreen(sd);
}
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(UIEATraxScreen)==268,"Jukebox factory native geometry");
#endif

class uiQRPressStart : public MenuScreen
{
public:
    uiQRPressStart(ScreenConstructorData*);~uiQRPressStart() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
static_assert(sizeof(uiQRPressStart)==52,"PressStart factory allocation");
static_assert(sizeof(FEMarkerSelection)==188,"Marker factory allocation");
#endif

#include "menuscreens/ingame/CustomTuning.hpp"

MenuScreen* CreateCustomTuningScreen(ScreenConstructorData* sd)
{ return ::new ("CustomTuningScreen", 0) CustomTuningScreen(sd); }

#include "menuscreens/ingame/FeBustedOverlay.hpp"
MenuScreen* CreateBustedOverlayScreen(ScreenConstructorData* sd)
{ return ::new ("BustedOverlayScreen", 0) BustedOverlayScreen(sd); }
