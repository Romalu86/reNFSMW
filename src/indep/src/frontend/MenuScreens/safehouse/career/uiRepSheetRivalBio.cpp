#include "../../../FECarViewer.hpp"
#include "uiRepSheetRivalBio.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../Main/Event.h"
extern int iCurrentViewBin;
char* GetLocalizedString(unsigned int);
FEImage* FEngFindImage(const char*,int);
class RideInfo;class GarageMainScreen;

class EEnterBin : public Event
{
public:
    struct StaticData : public Event::StaticData { int fBinIndex; };
    EEnterBin(int);virtual ~EEnterBin();virtual const char* GetEventName() const;
private:int fBinIndex;
};

uiRepSheetRivalBio::uiRepSheetRivalBio(ScreenConstructorData* sd) : MenuScreen(sd),bIsInGame(sd->Arg!=0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    if(FEDatabase->IsPostRivalMode())
    {
        CarViewer::HideAllCars();
        if(FEDatabase->GetCareerSettings()->CurrentBin==16) new EEnterBin(FEDatabase->GetCareerSettings()->CurrentBin-1);
        iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
        cFEng::Get()->SendPackageNotification(0x0B21A45F,GetPackageName(),0);
    }
    else
    {
        cFEng::Get()->SendPackageNotification(0xAF922178,GetPackageName(),0);
        if(!bIsInGame) GarageMainScreen::GetInstance()->DisableCarRendering();
    }
    Setup();
}

void uiRepSheetRivalBio::Setup()
{
    pRivalImg=FEngResolvePackageImage(GetPackageName(),0xC1F62308);
    pTagImg=FEngResolvePackageImage(GetPackageName(),0xF5A2A087);
    pBGImg=FEngResolvePackageImage(GetPackageName(),0x2CBE1DD0);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,pBGImg);
    RefreshHeader();
}

#pragma optimize("s", on)
#pragma inline_depth(0)
void uiRepSheetRivalBio::RefreshHeader()
{
    char title[32];
    FEngSNPrintf(title,32,GetLocalizedString(bIsInGame?0x96CA2471:0x3A64DE21),iCurrentViewBin);
    FEPrintf(GetPackageName(),0x242657CE,"%s",title);
    FEngSetLanguageHash(GetPackageName(),0x7AC3D0C9,FEngHashString("BLACKLIST_RIVAL_%02d_NAME",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),0xB1F2748D,FEngHashString("BLACKLIST_RIVAL_%02d_AKA",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),0x27E1D6D8,FEngHashString("BLACKLIST_RIVAL_%02d_BIO",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),0xCB5BF41A,FEngHashString("BLACKLIST_RIVAL_%02d_CAR",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),0xA6F07BF3,FEngHashString("BLACKLIST_RIVAL_%02d_STRENGTH",iCurrentViewBin));
}
#pragma inline_depth()
#pragma optimize("", on)

#include "uiRepSheetRivalFlow.hpp"
#include "../../../../world/CarInfo.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>
// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../../SubTitle.hpp"
#include "../../common/FEAnyMovieScreen.hpp"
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


void uiRepSheetRivalBio::NotificationMessage(unsigned int msg,FEObject*,unsigned int,unsigned int)
{
    switch (msg)
    {
    case 0x911AB364u:
        if (FEDatabase->IsPostRivalMode()) return;
        if (bIsInGame) cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
        {
            GarageMainScreen::GetInstance()->EnableCarRendering();
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        }
        return;
    case 0x406415E3u:
        if (FEDatabase->IsPostRivalMode())
        {
            uiRepSheetRivalFlow* flow=uiRepSheetRivalFlow::mInstance;
            if (flow->GetStage()==-1) flow->StartFlow(5);
            else flow->Next();
        }
        return;
    case 0xC519BFBFu:
        if (!FEDatabase->IsPostRivalMode())
        {
            char preset[64];
            if (iCurrentViewBin==1) bSNPrintf(preset,64,"E3_DEMO_BMW");
            else bSNPrintf(preset,64,"BL%d",iCurrentViewBin);
            FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
            FECarRecord* car=cars->CreateNewPresetCar(preset);
            if (car)
            {
                RideInfo ride;
                cars->BuildRideForPlayer(car->Handle,0,&ride);
                CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);
                unsigned int bin=static_cast<unsigned int>(iCurrentViewBin);
                Showcase::FromArgs=0;
                Showcase::FromPackage=GetPackageName();
                Showcase::BlackListNumber=bin;
                cFEng::Get()->QueuePackageSwitch("Showcase.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(car)),0,false);
            }
        }
        return;
    case 0xC519BFC3u:
        if (!FEDatabase->IsPostRivalMode())
        {
            char movie[64];bSNPrintf(movie,64,"blacklist_%02d",iCurrentViewBin);
            FEAnyMovieScreen::LaunchMovie(GetPackageName(),movie);
        }
        return;
    }
}
