#include "../../../FECarViewer.hpp"
#include "uiRepSheetRival.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../Main/Event.h"
#include "../../../../../bware/inc/bware.hpp"
extern int iCurrentViewBin;
char* GetLocalizedString(unsigned int);
void FEngSetTextureHash(FEImage*,unsigned int);
FEImage* FEngFindImage(const char*,int);
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int);virtual ~EFadeScreenOff();virtual const char* GetEventName() const;
private:int fDurationScript;
};

uiRepSheetRival::uiRepSheetRival(ScreenConstructorData* sd) : MenuScreen(sd),bIsInGame(sd->Arg!=0),launch_race(0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    new EFadeScreenOff(0x0161A918);
    bMidRivalFlow=false;bOneOff=false;
    if(bIsInGame) { bMidRivalFlow=sd->Arg==2;bOneOff=sd->Arg==3; }
    Setup();
}

eMenuSoundTriggers uiRepSheetRival::NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe)
{
    return bMidRivalFlow && msg==0x911AB364u?static_cast<eMenuSoundTriggers>(-1):maybe;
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
    unsigned int message=count>=5?0xE7177701:count==4?0x9A1D3A40:count==3?0x4D22FD7F:0x0028C0BE;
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
    FEPrintf(package,static_cast<int>(0xB514E2D8u),"%s %$d",GetLocalizedString(0xCE6B99B1),bounty);
    unsigned int cash=FEDatabase->GetCareerSettings()->CurrentCash;
    package=GetPackageName();
    FEPrintf(package,static_cast<int>(0xF91A59F6u),"%s %$d",GetLocalizedString(0x073B79E0),cash);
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

class EEnterBin : public Event { public: struct StaticData : public Event::StaticData { int fBinIndex; }; EEnterBin(int);virtual ~EEnterBin();virtual const char* GetEventName() const;private:int fBinIndex; };

unsigned int uiRepSheetRival::PcGetDefeatedTextureHash()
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
    case 12:return 0x087BABFBu;
    case 13:return 0x087B80ADu;
    default:return 0x087B7D0Au;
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
    pRivalImg=FEngResolvePackageImage(GetPackageName(),0xC1F62308u);
    defeatedImage_=FEngResolvePackageImage(GetPackageName(),0x7FE4020Fu);
    defeatedBackground_=FEngResolvePackageImage(GetPackageName(),0x26869897u);
    pTagImg=FEngResolvePackageImage(GetPackageName(),0xF5A2A087u);
    pBGImg=FEngResolvePackageImage(GetPackageName(),0x2CBE1DD0u);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,pBGImg);
    FEngSetInvisible(defeatedImage_);
    FEngSetInvisible(defeatedBackground_);
    unsigned int hash=PcGetDefeatedTextureHash();
    FEngSetTextureHash(defeatedImage_,hash);
    FEngSetTextureHash(defeatedBackground_,hash);
    eLoadStreamingTexture(&hash,1,PcDefeatedLoaded,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
    if (bIsInGame && bMidRivalFlow)
        cFEng::Get()->SendPackageNotification(0x34297CB0u,GetPackageName(),0);
    else if (FEDatabase->IsPostRivalMode())
    {
        CarViewer::HideAllCars();
        iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
        cFEng::Get()->SendPackageNotification(0x0B21A45Fu,GetPackageName(),0);
        cFEng::Get()->SendPackageNotification(0xB4C144B1u,GetPackageName(),0);
    }
    else cFEng::Get()->SendPackageNotification(0xAF922178u,GetPackageName(),0);
    RefreshHeader();
}

void uiRepSheetRival::NotificationMessage(unsigned int msg,FEObject*,unsigned int,unsigned int)
{
    if (msg==0x911AB364u)
    {
        if (bMidRivalFlow) return;
        if (bOneOff) { new EUnPause();return; }
        if (FEDatabase->IsPostRivalMode()) return;
        cFEng::Get()->QueuePackageSwitch(bIsInGame?"InGameReputationOverview.fng":"SafeHouseReputationOverview.fng",bIsInGame?1:0,0,false);
        return;
    }
    if (msg!=0x406415E3u) return;
    if (bMidRivalFlow)
    {
        new ERaceSheetOff();
        MFlowReadyForOutro().Post(UCrc32(0x20D60DBFu));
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
