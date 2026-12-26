#include "../../../../Identifiers/Gameplay.hpp"
#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../FECarViewer.hpp"
#include "uiRepSheetMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
static int selection=0;
#pragma bss_seg(".bss$196")
int iCurrentViewBin;
#pragma bss_seg(MW_ZERO_SECTION)
void RepSheetIcon::React(const char* pkg_name ,unsigned int data,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) selection=static_cast<int>(id);
}
#include "../../../database/FEDatabase.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../world/CarInfo.hpp"
#include "../../../../Main/Event.h"
class RideInfo;class GarageMainScreen;
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);virtual ~EFadeScreenOff();virtual const char* GetEventName() const;
private:int fDurationScript;
};

uiRepSheetMain::uiRepSheetMain(ScreenConstructorData* sd) : IconScrollerMenu(sd),bIsInGame(sd->Arg!=0),bBossAvailable(false),bBossBeaten(false),defeatedTextureHash_(0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    if(bIsInGame)
    {
        Options.SetIdleColor(FE_OPTIONS_AMBER_IDLE_COLOR_NATIVE);Options.SetFadeColor(FE_OPTIONS_AMBER_FADE_COLOR_INT);
        new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
    }
    else
    {
        RideInfo ride;UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
        profile->PlayersCarStable.BuildRideForPlayer(profile->GetCareer()->CurrentCar,0,&ride);
        CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
        GarageMainScreen::GetInstance()->CancelCameraPush();
    }
    Setup();
}

eMenuSoundTriggers uiRepSheetMain::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    return bBossBeaten && msg==FE_SOUND_ACCEPT?static_cast<eMenuSoundTriggers>(-1):maybe;
}


#include "../../../FEPackageData.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>
FEImage* FEngFindImage(const char* pkg_name,int name_hash);
void FEngSetTextureHash(FEImage* image,unsigned int texture_hash);
char* GetLocalizedString(unsigned int string_label);
enum eLanguages { eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0, eLANGUAGE_FRENCH = 1, eLANGUAGE_GERMAN = 2, eLANGUAGE_ITALIAN = 3, eLANGUAGE_SPANISH = 4, eLANGUAGE_DUTCH = 5, eLANGUAGE_SWEDISH = 6, eLANGUAGE_DANISH = 7, eLANGUAGE_KOREAN = 8, eLANGUAGE_CHINESE = 9, eLANGUAGE_JAPANESE = 10, eLANGUAGE_THAI = 11, eLANGUAGE_POLISH = 12, eLANGUAGE_FINNISH = 13, eLANGUAGE_LARGEST = 14, eLANGUAGE_LABELS = 15, eLANGUAGE_MAX = 16 };
eLanguages GetCurrentLanguage();
class ERaceSheetOff : public Event
{
public:
    ERaceSheetOff();virtual ~ERaceSheetOff();virtual const char* GetEventName() const;
};

static unsigned int PcGetDefeatedTextureHash()
{
    switch (static_cast<int>(GetCurrentLanguage()))
    {
    case 1:return FE_TEXTURE_DEFEATED_FRENCH;
    case 2:return FE_TEXTURE_DEFEATED_GERMAN;
    case 3:return FE_TEXTURE_DEFEATED_ITALIAN;
    case 4:return FE_TEXTURE_DEFEATED_SPANISH;
    case 5:return FE_TEXTURE_DEFEATED_DUTCH;
    case 6:return FE_TEXTURE_DEFEATED_SWEDISH;
    case 7:return FE_TEXTURE_DEFEATED_DANISH;
    case 8:return FE_TEXTURE_DEFEATED_KOREAN;
    case 9:return FE_TEXTURE_DEFEATED_CHINESE;
    case 10:return FE_TEXTURE_DEFEATED_JAPANESE;
    case 11:return FE_TEXTURE_DEFEATED_THAI;
    case 12:return FE_TEXTURE_DEFEATED_POLISH;
    case 13:return FE_TEXTURE_DEFEATED_FINNISH;
    default:return FE_TEXTURE_DEFEATED_ENGLISH;
    }
}

static void PcRepSheetDefeatedLoaded(unsigned int parameter)
{
    uiRepSheetMain* screen=reinterpret_cast<uiRepSheetMain*>(static_cast<std::uintptr_t>(parameter));
    FEngSetVisible(FEngResolvePackageObject(screen->GetPackageName(),FE_REP_SHEET_RIVAL_PANEL));
}

void uiRepSheetMain::Setup()
{
    if (FEDatabase->GetCareerSettings()->CurrentBin==15)
    {
        FEngSetInvisible(GetPackageName(),FE_REP_SHEET_RACE_INDICATOR);
        FEngSetInvisible(GetPackageName(),FE_REP_SHEET_CHALLENGE_INDICATOR);
    }
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(FE_KEY_RACE_EVENTS,FE_TEXT_RACE_EVENTS,0));
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(FE_TEXTURE_MILESTONE_MAIN,FE_TEXT_MILESTONE_EVENTS,1));
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(FE_TEXTURE_MAIN_ICON_BOUNTY,FE_KEY_REP_SHEET_BOUNTY,2));
    AddOption(::new ("RepSheetIcon", 0) RepSheetIcon(FE_TEXTURE_MAIN_ICON_RIVALBIO,FE_KEY_REP_SHEET_BIO,4));
    selection=0;
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    IconScrollerMenu::RefreshHeader();
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,bIsInGame?FE_TEXT_BLACKLIST:FE_KEY_TITLE_BLACKLIST);
    pRivalImg=FEngLookupImage(GetPackageName(),FE_KEY_RIVAL_IMAGE);
    pTagImg=FEngLookupImage(GetPackageName(),FE_KEY_RIVAL_TAG);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,0);
    FEngSetInvisible(GetPackageName(),FE_REP_SHEET_RIVAL_PANEL);
    defeatedTextureHash_=PcGetDefeatedTextureHash();
    FEngSetTextureHash(FEngLookupImage(GetPackageName(),FE_REP_SHEET_RIVAL_PANEL),defeatedTextureHash_);
    unsigned int hash=defeatedTextureHash_;
    eLoadStreamingTexture(&hash,1,PcRepSheetDefeatedLoaded,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
    PcRefreshRival();
}

void uiRepSheetMain::PcRefreshRival()
{
    GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(iCurrentViewBin);
    int wins=bin->GetAwardedRaceWins();
    int required_wins=bin->GetRequiredRaceWins();
    int challenges=bin->GetCompletedChallenges();
    int required_challenges=bin->GetRequiredChallenges();
    unsigned int bounty=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    int required_bounty=bin->GetRequiredBounty();
    FEPrintf(GetPackageName(),FE_KEY_RACE_DATA,"%d",wins);
    FEPrintf(GetPackageName(),static_cast<int>(FE_REP_SHEET_COMPLETED_CHALLENGES),"%d",challenges);
    FEPrintf(GetPackageName(),FE_KEY_BOUNTY_DATA,"%$d",bounty);
    FEPrintf(GetPackageName(),static_cast<int>(FE_REP_SHEET_REQUIRED_WINS),"%d",required_wins);
    FEPrintf(GetPackageName(),FE_REP_SHEET_REQUIRED_CHALLENGES,"%d",required_challenges);
    FEPrintf(GetPackageName(),FE_REP_SHEET_REQUIRED_BOUNTY,"%$d",required_bounty);
    FEngApplyScript(GetPackageName(),FE_REP_SHEET_WINS_CHECK,wins>=required_wins?FE_KEY_CHECKED:FE_KEY_HIDE,true);
    FEngApplyScript(GetPackageName(),FE_REP_SHEET_CHALLENGES_CHECK,challenges>=required_challenges?FE_KEY_CHECKED:FE_KEY_HIDE,true);
    FEngApplyScript(GetPackageName(),FE_REP_SHEET_BOUNTY_CHECK,static_cast<int>(bounty)>=required_bounty?FE_KEY_CHECKED:FE_KEY_HIDE,true);
    char title[32];
    int title_bin=iCurrentViewBin;
    char* title_format=GetLocalizedString(bIsInGame?FE_TEXT_REP_SHEET_MAIN_BLACKLIST:FE_TEXT_BLACKLIST_LOWER);
    FEngSNPrintf(title,32,title_format,title_bin);
    FEPrintf(GetPackageName(),FE_REP_SHEET_RIVAL_TITLE,"%s",title);
    char* aka=GetLocalizedString(FEngHashString("BLACKLIST_RIVAL_%02d_AKA",iCurrentViewBin));
    char* challenge=GetLocalizedString(FEngHashString("BLACKLIST_RIVAL_%02d_CHALLENGE",iCurrentViewBin));
    FEPrintf(GetPackageName(),FE_REP_SHEET_RIVAL_ALIAS,"%s",aka);
    FEPrintf(GetPackageName(),FE_REP_SHEET_RIVAL_CHALLENGE,"%s",challenge);
    unsigned int count=bin->GetBossRaceCount();
    bBossAvailable=false;
    for (unsigned int index=0;index<count;++index)
    {
        GRaceParameters* race=GRaceDatabase::Get().GetRaceFromHash(bin->GetBossRaceHash(index));
        bool available=race->GetIsAvailable(static_cast<GRace::Context>(2));
        bBossAvailable=bBossAvailable | available;
    }
    bBossBeaten=false;
    CareerSettings* career=FEDatabase->GetCareerSettings();
    if ((career->SpecialFlags&CAREER_SPECIAL_FLAG_END_GAME_TRANSITION)!=0 || iCurrentViewBin>career->CurrentBin) bBossBeaten=true;
    FEngSetInvisible(GetPackageName(),FE_REP_SHEET_RIVAL_PRIMARY);
    if (bBossBeaten)
    {
        FEngSetInvisible(GetPackageName(),FE_REP_SHEET_RIVAL_SECONDARY);
        FEngSetVisible(GetPackageName(),FE_REP_SHEET_RIVAL_PRIMARY);
        cFEng::Get()->SendPackageNotification(FE_KEY_DEFEATED,GetPackageName(),0);
    }
    else if (bBossAvailable)
    {
        unsigned int message=FEngHashString("RIVAL_CHALLENGE_ACTIVATED");
        cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
        FEngSetVisible(GetPackageName(),FE_REP_SHEET_RIVAL_SECONDARY);
    }
    else
    {
        unsigned int message=FEngHashString("RIVAL_CHALLENGE_DEACTIVATED");
        cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
        FEngSetInvisible(GetPackageName(),FE_REP_SHEET_RIVAL_SECONDARY);
    }
    const char* package=GetPackageName();
    bounty=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    char* bounty_label=GetLocalizedString(FE_TEXT_REP_SHEET_BOUNTY_BOUNTY);
    FEPrintf(package,static_cast<int>(FE_REP_SHEET_BOUNTY_VALUE),"%s %$d",bounty_label,bounty);
    unsigned int cash=FEDatabase->GetCareerSettings()->CurrentCash;
    package=GetPackageName();
    char* cash_label=GetLocalizedString(FE_TEXT_CASH);
    FEPrintf(package,static_cast<int>(FE_REP_SHEET_CASH_VALUE),"%s %$d",cash_label,cash);
}

void uiRepSheetMain::ScrollRival(eScrollDir dir)
{
    if (FEDatabase->GetCareerSettings()->CurrentBin==15) return;
    int previous=iCurrentViewBin;
    if (dir==eSD_NEXT)
    {
        iCurrentViewBin=static_cast<int>(static_cast<unsigned int>(iCurrentViewBin)-1u);
        if (iCurrentViewBin<0 || iCurrentViewBin<FEDatabase->GetCareerSettings()->CurrentBin) iCurrentViewBin=15;
    }
    else if (dir==eSD_PREV)
    {
        iCurrentViewBin=static_cast<int>(static_cast<unsigned int>(iCurrentViewBin)+1u);
        if (iCurrentViewBin>15) iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
    }
    else return;
    if (previous==iCurrentViewBin) return;
    FEngSetScript(GetPackageName(),FE_KEY_RIVAL_IMAGE,dir==eSD_NEXT?FE_REP_SHEET_RIVAL_NEXT:FE_REP_SHEET_RIVAL_PREVIOUS,true);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,0);
    PcRefreshRival();
}

void uiRepSheetMain::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case FE_KEY_PAD_DOWN:ScrollRival(eSD_NEXT);return;
    case FE_KEY_PAD_UP:ScrollRival(eSD_PREV);return;
    case FE_MSG_PAD_BUTTON4:
        if (!bBossBeaten && bBossAvailable)
            cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameRivalChallenge.fng":"SafeHouseRivalChallenge.fng",bIsInGame?1:0,0,false);
        return;
    case FE_KEY_EXIT_COMPLETE:
        if (PrevButtonMessage==FE_KEY_PAD_BACK)
        {
            if (bIsInGame) new ERaceSheetOff();
            else cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
        }
        else if (PrevButtonMessage==FE_KEY_BUTTON_PRESSED)
        {
            switch (selection)
            {
            case 0:cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameRaceSheet.fng":"SafeHouseRaceSheet.fng",bIsInGame?1:0,0,false);break;
            case 1:cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameMilestones.fng":"SafeHouseMilestones.fng",bIsInGame?1:0,0,false);break;
            case 2:cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameBounty.fng":"SafeHouseBounty.fng",bIsInGame?1:0,0,false);break;
            case 4:cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameRivalBio.fng":"SafeHouseRivalBio.fng",bIsInGame?1:0,0,false);break;
            }
        }
        return;
    }
}

#if UINTPTR_MAX == 0xffffffffu


#endif
