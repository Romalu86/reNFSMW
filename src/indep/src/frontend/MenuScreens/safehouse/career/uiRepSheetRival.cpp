#include "../../../../Identifiers/Events.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../FECarViewer.hpp"
#include "uiRepSheetRival.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../Main/Event.h"
#include "../../../../../bware/inc/bware.hpp"
extern int iCurrentViewBin;
char* GetLocalizedString(unsigned int string_label);
void FEngSetTextureHash(FEImage* image,unsigned int texture_hash);
FEImage* FEngFindImage(const char* pkg_name,int name_hash);
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);virtual ~EFadeScreenOff();virtual const char* GetEventName() const;
private:int fDurationScript;
};

uiRepSheetRival::uiRepSheetRival(ScreenConstructorData* sd) : MenuScreen(sd),bIsInGame(sd->Arg!=0),launch_race(0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    new EFadeScreenOff(FE_REP_SHEET_RIVAL_FADE_OFF);
    bMidRivalFlow=false;bOneOff=false;
    if(bIsInGame) { bMidRivalFlow=sd->Arg==2;bOneOff=sd->Arg==3; }
    Setup();
}

eMenuSoundTriggers uiRepSheetRival::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    return bMidRivalFlow && msg==FE_KEY_PAD_BACK?static_cast<eMenuSoundTriggers>(-1):maybe;
}

void uiRepSheetRival::SetupRace(unsigned int index,GRaceParameters* race)
{
    unsigned int iconHash=FEngHashString("EVENT_ICON_%d",index);
    unsigned int nameHash=FEngHashString("EVENT NAME_%d",index);
    unsigned int dataHash=FEngHashString("DATA_%d",index);
    unsigned int bestHash=FEngHashString("RIVAL_BEST_DATA_%d",index);
    const char* package=GetPackageName();
    unsigned int texture=FEDatabase->GetRaceIconHash(race->GetRaceType());
    FEngAssignTextureHash(FEngResolvePackageImage(package,iconHash),texture);
    FEngSetLanguageHash(GetPackageName(),nameHash,FEDatabase->GetRaceNameHash(race->GetRaceType()));
    FEngSetLanguageHash(GetPackageName(),dataHash,CalcLanguageHash("TRACKNAME_",race));
    Timer time(race->GetRivalBestTime());char buffer[64];time.PrintToString(buffer,0);
    FEPrintf(GetPackageName(),static_cast<int>(bestHash),"%s",buffer);
}

void uiRepSheetRival::RefreshHeader()
{
    GRaceBin* bin=GRaceDatabase::Get().GetBinNumber(iCurrentViewBin);
    unsigned int count=bin->GetBossRaceCount();
    unsigned int message=count>=5?FE_REP_SHEET_FIVE_RACES:count==4?FE_REP_SHEET_FOUR_RACES:count==3?FE_REP_SHEET_THREE_RACES:FE_REP_SHEET_TWO_RACES;
    cFEng::Get()->SendPackageNotification(message,GetPackageName(),0);
    for(unsigned int i=0;i<bin->GetBossRaceCount();++i)
    {
        GRaceParameters* race=GRaceDatabase::Get().GetRaceFromHash(bin->GetBossRaceHash(i));
        if(!launch_race) launch_race=race;
        if(GRaceDatabase::Get().CheckRaceScoreFlags(race->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer))
        {
            char script[64];bSNPrintf(script,64,"CROSSOUT_%d",i+1);
            cFEng::Get()->SendPackageNotification(FEHashUpper(script),GetPackageName(),0);
        }
        SetupRace(i+1,race);
    }
    const char* package=GetPackageName();
    unsigned int bounty=FEDatabase->GetPlayerCarStable(0)->GetTotalBounty();
    FEPrintf(package,static_cast<int>(FE_REP_SHEET_BOUNTY_VALUE),"%s %$d",GetLocalizedString(FE_TEXT_REP_SHEET_BOUNTY_BOUNTY_NATIVE),bounty);
    unsigned int cash=FEDatabase->GetCareerSettings()->CurrentCash;
    package=GetPackageName();
    FEPrintf(package,static_cast<int>(FE_REP_SHEET_CASH_VALUE),"%s %$d",GetLocalizedString(FE_TEXT_CASH_INT),cash);
}

#include "uiRepSheetRivalFlow.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../Gameplay/GManager.h"
#include "../../../../Generated/Messages/MFlowReadyForOutro.h"
#include "../FEPkg_GarageMain.hpp"
#include <cstdint>
class RideInfo;class GarageMainScreen;

enum eLanguages { eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0, eLANGUAGE_FRENCH = 1, eLANGUAGE_GERMAN = 2, eLANGUAGE_ITALIAN = 3, eLANGUAGE_SPANISH = 4, eLANGUAGE_DUTCH = 5, eLANGUAGE_SWEDISH = 6, eLANGUAGE_DANISH = 7, eLANGUAGE_KOREAN = 8, eLANGUAGE_CHINESE = 9, eLANGUAGE_JAPANESE = 10, eLANGUAGE_THAI = 11, eLANGUAGE_POLISH = 12, eLANGUAGE_FINNISH = 13, eLANGUAGE_LARGEST = 14, eLANGUAGE_LABELS = 15, eLANGUAGE_MAX = 16 };
eLanguages GetCurrentLanguage();
#include "../../../RaceStarter.hpp"
class ERaceSheetOff : public Event { public: struct StaticData : public Event::StaticData {}; ERaceSheetOff();virtual ~ERaceSheetOff();virtual const char* GetEventName() const; };

class EEnterBin : public Event { public: struct StaticData : public Event::StaticData { int fBinIndex; }; EEnterBin(int pBinIndex);virtual ~EEnterBin();virtual const char* GetEventName() const;private:int fBinIndex; };

unsigned int uiRepSheetRival::PcGetDefeatedTextureHash()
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
    case 12:return FE_TEXTURE_DEFEATED_POLISH;
    case 13:return FE_TEXTURE_DEFEATED_FINNISH;
    default:return FE_TEXTURE_DEFEATED_ENGLISH;
    }
}

void uiRepSheetRival::PcDefeatedLoaded(unsigned int parameter)
{
    uiRepSheetRival* screen=reinterpret_cast<uiRepSheetRival*>(static_cast<std::uintptr_t>(parameter));
    FEngSetVisible(screen->defeatedImage_);
    FEngSetVisible(screen->defeatedBackground_);
}

void uiRepSheetRival::Setup()
{
    pRivalImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_IMAGE);
    defeatedImage_=FEngResolvePackageImage(GetPackageName(),FE_REP_SHEET_RIVAL_PANEL);
    defeatedBackground_=FEngResolvePackageImage(GetPackageName(),FE_REP_SHEET_RIVAL_BACKGROUND);
    pTagImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_TAG);
    pBGImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_BACKGROUND);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,pBGImg);
    FEngSetInvisible(defeatedImage_);
    FEngSetInvisible(defeatedBackground_);
    unsigned int hash=PcGetDefeatedTextureHash();
    FEngSetTextureHash(defeatedImage_,hash);
    FEngSetTextureHash(defeatedBackground_,hash);
    eLoadStreamingTexture(&hash,1,PcDefeatedLoaded,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
    if (bIsInGame && bMidRivalFlow)
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_INTRO,GetPackageName(),0);
    else if (FEDatabase->IsPostRivalMode())
    {
        CarViewer::HideAllCars();
        iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_POST_RACE,GetPackageName(),0);
        cFEng::Get()->SendPackageNotification(FE_KEY_DEFEATED,GetPackageName(),0);
    }
    else cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_DEFAULT,GetPackageName(),0);
    RefreshHeader();
}

void uiRepSheetRival::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if (msg==FE_KEY_PAD_BACK)
    {
        if (bMidRivalFlow) return;
        if (bOneOff) { new EUnPause();return; }
        if (FEDatabase->IsPostRivalMode()) return;
        cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameReputationOverview.fng":"SafeHouseReputationOverview.fng",bIsInGame?1:0,0,false);
        return;
    }
    if (msg!=FE_MSG_PAD_ACCEPT) return;
    if (bMidRivalFlow)
    {
        new ERaceSheetOff();
        MFlowReadyForOutro().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    }
    else if (FEDatabase->IsPostRivalMode())
    {
        new EEnterBin(FEDatabase->GetCareerSettings()->CurrentBin-1);
        uiRepSheetRivalFlow::Get()->StartFlow(1);
    }
    else if (launch_race)
    {
        if (bIsInGame)
        {
            new ERaceSheetOff();
            GManager& manager=GManager::Get();
            unsigned int key=launch_race->GetEventHash();
            manager.StartRaceFromInGame(key);
        }
        else
        {
            GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(launch_race);
            GRaceDatabase::Get().SetStartupRace(race,static_cast<GRace::Context>(2));
            GRaceDatabase::Get().FreeCustomRace(race);
            RaceStarter::StartRace();
        }
    }
}
