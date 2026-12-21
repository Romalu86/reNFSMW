#include "../../../FECarViewer.hpp"
#include "uiRepSheetMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
static int selection=0;
#pragma bss_seg(".bss$196")
int iCurrentViewBin;
#pragma bss_seg(MW_ZERO_SECTION)

void RepSheetIcon::React(const char* pkg_name ,unsigned int data,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if (data==0x0C407210u) selection=static_cast<int>(id);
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
    EFadeScreenOff(int);virtual ~EFadeScreenOff();virtual const char* GetEventName() const;
private:int fDurationScript;
};

uiRepSheetMain::uiRepSheetMain(ScreenConstructorData* sd) : IconScrollerMenu(sd),bIsInGame(sd->Arg!=0),bBossAvailable(false),bBossBeaten(false),defeatedTextureHash_(0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    if(bIsInGame)
    {
        Options.SetIdleColor(0xFFFFAE40);Options.SetFadeColor(0x00FFAE40);
        new EFadeScreenOff(0x014035FB);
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
    return bBossBeaten && msg==0x7B6B89D7u?static_cast<eMenuSoundTriggers>(-1):maybe;
}


#include "../../../FEPackageData.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>
FEImage* FEngFindImage(const char*,int);
void FEngSetTextureHash(FEImage*,unsigned int);
char* GetLocalizedString(unsigned int);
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
    case 1:return 0x087B81CDu;
    case 2:return 0x087B846Eu;
    case 3:return 0x087B8ECEu;
    case 4:return 0x087BB8D4u;
    case 5:return 0x087B79BDu;
    case 6:return 0x087BB9BFu;
    case 7:return 0x087B7723u;
    case 8:return 0x087B96BCu;
    case 9:return 0x087B73C4u;
    case 10:return 0x087B90ABu;
    case 11:return 0x087BBC0Du;
    case 12:return 0x087BABFBu;
    case 13:return 0x087B80ADu;
    default:return 0x087B7D0Au;
    }
}

static void PcRepSheetDefeatedLoaded(unsigned int parameter)
{
    uiRepSheetMain* screen=reinterpret_cast<uiRepSheetMain*>(static_cast<std::uintptr_t>(parameter));
    FEngSetVisible(FEngResolvePackageObject(screen->GetPackageName(),0x7FE4020Fu));
}

void uiRepSheetMain::Setup()
{
    if (FEDatabase->GetCareerSettings()->CurrentBin==15)
    {
        FEngSetInvisible(GetPackageName(),0x47B22FCAu);
        FEngSetInvisible(GetPackageName(),0x72AD598Cu);
    }
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(0xEFC9662Eu,0x84E4A54Cu,0));
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(0xD807E9B3u,0x216F1B81u,1));
    AddOption(::new (__FILE__,__LINE__) RepSheetIcon(0x021A4B0Cu,0xE451941Eu,2));
    AddOption(::new ("RepSheetIcon", 0) RepSheetIcon(0xE97E4E83u,0x2D159737u,4));
    selection=0;
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    IconScrollerMenu::RefreshHeader();
    FEngSetLanguageHash(GetPackageName(),0xB71B576Du,bIsInGame?0x2E3919E9u:0xCACE5999u);
    pRivalImg=FEngLookupImage(GetPackageName(),0xC1F62308u);
    pTagImg=FEngLookupImage(GetPackageName(),0xF5A2A087u);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,0);
    FEngSetInvisible(GetPackageName(),0x7FE4020Fu);
    defeatedTextureHash_=PcGetDefeatedTextureHash();
    FEngSetTextureHash(FEngLookupImage(GetPackageName(),0x7FE4020Fu),defeatedTextureHash_);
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
    FEPrintf(GetPackageName(),0x15D80973,"%d",wins);
    FEPrintf(GetPackageName(),static_cast<int>(0xD802FBA8u),"%d",challenges);
    FEPrintf(GetPackageName(),0x322B18F9,"%$d",bounty);
    FEPrintf(GetPackageName(),static_cast<int>(0xDE7AD199u),"%d",required_wins);
    FEPrintf(GetPackageName(),0x7242962E,"%d",required_challenges);
    FEPrintf(GetPackageName(),0x055C6E5F,"%$d",required_bounty);
    FEngApplyScript(GetPackageName(),0x4C3B1536u,wins>=required_wins?0xE6361F46u:0x0016A259u,true);
    FEngApplyScript(GetPackageName(),0x4C3B1537u,challenges>=required_challenges?0xE6361F46u:0x0016A259u,true);
    FEngApplyScript(GetPackageName(),0x4C3B1538u,static_cast<int>(bounty)>=required_bounty?0xE6361F46u:0x0016A259u,true);
    char title[32];
    int title_bin=iCurrentViewBin;
    char* title_format=GetLocalizedString(bIsInGame?0x96CA2471u:0x3A64DE21u);
    FEngSNPrintf(title,32,title_format,title_bin);
    FEPrintf(GetPackageName(),0x242657CE,"%s",title);
    char* aka=GetLocalizedString(FEngHashString("BLACKLIST_RIVAL_%02d_AKA",iCurrentViewBin));
    char* challenge=GetLocalizedString(FEngHashString("BLACKLIST_RIVAL_%02d_CHALLENGE",iCurrentViewBin));
    FEPrintf(GetPackageName(),0x7AC3D0C9,"%s",aka);
    FEPrintf(GetPackageName(),0x79CF0442,"%s",challenge);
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
    if ((career->SpecialFlags&0x4000u)!=0 || iCurrentViewBin>career->CurrentBin) bBossBeaten=true;
    FEngSetInvisible(GetPackageName(),0x34D4433Bu);
    if (bBossBeaten)
    {
        FEngSetInvisible(GetPackageName(),0x55F6AA1Au);
        FEngSetVisible(GetPackageName(),0x34D4433Bu);
        cFEng::Get()->SendPackageNotification(0xB4C144B1u,GetPackageName(),0);
    }
    else if (bBossAvailable)
    {
        unsigned int message=FEngHashString("RIVAL_CHALLENGE_ACTIVATED");
        cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
        FEngSetVisible(GetPackageName(),0x55F6AA1Au);
    }
    else
    {
        unsigned int message=FEngHashString("RIVAL_CHALLENGE_DEACTIVATED");
        cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
        FEngSetInvisible(GetPackageName(),0x55F6AA1Au);
    }
    const char* package=GetPackageName();
    bounty=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    char* bounty_label=GetLocalizedString(0xCE6B99B1u);
    FEPrintf(package,static_cast<int>(0xB514E2D8u),"%s %$d",bounty_label,bounty);
    unsigned int cash=FEDatabase->GetCareerSettings()->CurrentCash;
    package=GetPackageName();
    char* cash_label=GetLocalizedString(0x073B79E0u);
    FEPrintf(package,static_cast<int>(0xF91A59F6u),"%s %$d",cash_label,cash);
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
    FEngSetScript(GetPackageName(),0xC1F62308u,dir==eSD_NEXT?0xAF9D73F2u:0x9E5E6B5Fu,true);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,0);
    PcRefreshRival();
}

void uiRepSheetMain::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case 0x911C0A4Bu:ScrollRival(eSD_NEXT);return;
    case 0x72619778u:ScrollRival(eSD_PREV);return;
    case 0xC519BFC3u:
        if (!bBossBeaten && bBossAvailable)
            cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameRivalChallenge.fng":"SafeHouseRivalChallenge.fng",bIsInGame?1:0,0,false);
        return;
    case 0xE1FDE1D1u:
        if (PrevButtonMessage==0x911AB364u)
        {
            if (bIsInGame) new ERaceSheetOff();
            else cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
        }
        else if (PrevButtonMessage==0x0C407210u)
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
static_assert(sizeof(RepSheetIcon)==80,"RepSheet icon native allocation");
static_assert(sizeof(ERaceSheetOff)==8,"Race sheet event native allocation");
#endif
