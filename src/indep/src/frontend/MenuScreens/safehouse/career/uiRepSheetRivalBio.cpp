#include "../../../../Identifiers/Menus.hpp"
#include "../../../FECarViewer.hpp"
#include "uiRepSheetRivalBio.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../Main/Event.h"
extern int iCurrentViewBin;
char* GetLocalizedString(unsigned int string_label);
FEImage* FEngFindImage(const char* pkg_name,int name_hash);
class RideInfo;class GarageMainScreen;

class EEnterBin : public Event
{
public:
    struct StaticData : public Event::StaticData { int fBinIndex; };
    EEnterBin(int pBinIndex);virtual ~EEnterBin();virtual const char* GetEventName() const;
private:int fBinIndex;
};

uiRepSheetRivalBio::uiRepSheetRivalBio(ScreenConstructorData* sd) : MenuScreen(sd),bIsInGame(sd->Arg!=0),RivalStreamer(sd->PackageFilename,bIsInGame)
{
    if(FEDatabase->IsPostRivalMode())
    {
        CarViewer::HideAllCars();
        if(FEDatabase->GetCareerSettings()->CurrentBin==16) new EEnterBin(FEDatabase->GetCareerSettings()->CurrentBin-1);
        iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_POST_RACE_INT,GetPackageName(),0);
    }
    else
    {
        cFEng::Get()->SendPackageNotification(FE_REP_SHEET_RIVAL_DEFAULT_NATIVE,GetPackageName(),0);
        if(!bIsInGame) GarageMainScreen::GetInstance()->DisableCarRendering();
    }
    Setup();
}

void uiRepSheetRivalBio::Setup()
{
    pRivalImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_IMAGE_NATIVE);
    pTagImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_TAG_NATIVE);
    pBGImg=FEngResolvePackageImage(GetPackageName(),FE_KEY_RIVAL_BACKGROUND_INT);
    RivalStreamer.Init(static_cast<unsigned int>(iCurrentViewBin),pRivalImg,pTagImg,pBGImg);
    RefreshHeader();
}

#pragma optimize("s", on)
#pragma inline_depth(0)
void uiRepSheetRivalBio::RefreshHeader()
{
    char title[32];
    FEngSNPrintf(title,32,GetLocalizedString(bIsInGame?FE_TEXT_REP_SHEET_MAIN_BLACKLIST_NATIVE:FE_TEXT_BLACKLIST_LOWER_INT),iCurrentViewBin);
    FEPrintf(GetPackageName(),FE_REP_SHEET_RIVAL_TITLE,"%s",title);
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RIVAL_ALIAS,FEngHashString("BLACKLIST_RIVAL_%02d_NAME",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RIVAL_NAME,FEngHashString("BLACKLIST_RIVAL_%02d_AKA",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RIVAL_BIO,FEngHashString("BLACKLIST_RIVAL_%02d_BIO",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RIVAL_CAR,FEngHashString("BLACKLIST_RIVAL_%02d_CAR",iCurrentViewBin));
    FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RIVAL_STRENGTH,FEngHashString("BLACKLIST_RIVAL_%02d_STRENGTH",iCurrentViewBin));
}
#pragma inline_depth()
#pragma optimize("", on)

#include "uiRepSheetRivalFlow.hpp"
#include "../../../../world/CarInfo.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdint>

#include "../../../SubTitle.hpp"
#include "../../common/FEAnyMovieScreen.hpp"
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

void uiRepSheetRivalBio::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    switch (msg)
    {
    case FE_KEY_PAD_BACK:
        if (FEDatabase->IsPostRivalMode()) return;
        if (bIsInGame) cFEng::Get()->QueuePackageSwitch("InGameReputationOverview.fng",1,0,false);
        else
        {
            GarageMainScreen::GetInstance()->EnableCarRendering();
            cFEng::Get()->QueuePackageSwitch("SafeHouseReputationOverview.fng",0,0,false);
        }
        return;
    case FE_MSG_PAD_ACCEPT:
        if (FEDatabase->IsPostRivalMode())
        {
            uiRepSheetRivalFlow* flow=uiRepSheetRivalFlow::mInstance;
            if (flow->GetStage()==-1) flow->StartFlow(5);
            else flow->Next();
        }
        return;
    case FE_MSG_PAD_BUTTON0:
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
    case FE_MSG_PAD_BUTTON4:
        if (!FEDatabase->IsPostRivalMode())
        {
            char movie[64];bSNPrintf(movie,64,"blacklist_%02d",iCurrentViewBin);
            FEAnyMovieScreen::LaunchMovie(GetPackageName(),movie);
        }
        return;
    }
}
