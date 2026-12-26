#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEMovies.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../../bware/inc/bware.hpp"
class FEString;

#include "../../SubTitle.hpp"
#include "../safehouse/FEPkg_GarageMain.hpp"
#include "../safehouse/career/uiRepSheetRivalFlow.hpp"
extern unsigned int gMovieStartTick;
#include "FEAnyMovieScreen.hpp"
char FEAnyMovieScreen::MovieFilename[64]="unknown";
#pragma bss_seg(".bss$183")
char FEAnyMovieScreen::ReturnToPackageName[64];
#pragma bss_seg(MW_ZERO_SECTION)

void FEAnyMovieScreen::SetMovieName(const char* filename)
{
    bStrNCpy(MovieFilename,filename,64);
}

void FEAnyMovieScreen::LaunchMovie(const char* return_to_pkg,const char* filename)
{
    bStrNCpy(ReturnToPackageName,return_to_pkg,64);
    bStrNCpy(MovieFilename,filename,64);
    const char* package=eIsWidescreen()?"WS_FEAnyMovie.fng":"FEAnyMovie.fng";
    cFEng::Get()->QueuePackageSwitch(package,0,0,false);
}

void FEAnyMovieScreen::PlaySafehouseIntroMovie()
{
    bStrNCpy(MovieFilename,"storyfmv_saf25",64);
    bStrNCpy(ReturnToPackageName,"SafeHouseRivalBio.fng",64);
}

void FEAnyMovieScreen::DismissMovie()
{
    if(ReturnToPackageName[0])
    {
        cFEng::Get()->QueuePackageSwitch(ReturnToPackageName,0,0,false);
        ReturnToPackageName[0]=0;return;
    }
    if(FEDatabase->IsPostRivalMode()) uiRepSheetRivalFlow::mInstance->Next();
    else cFEng::Get()->QueuePackagePop(1);
}

#pragma inline_depth(0)
FEAnyMovieScreen::~FEAnyMovieScreen()
{
    if(bHidGarage)
    {
        GarageMainScreen* garage=GarageMainScreen::GetInstance();
        if(garage) garage->NotificationMessage(FE_MSG_SHOW_ALL_CARS_INT,0,0,0);
    }
    FEManager::Get()->SetEATraxSecondButton();
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
}
#pragma inline_depth()

void FEAnyMovieScreen::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    mSubtitler.Update(message);
    if(message==FE_MSG_PAD_ACCEPT_INT || message==FE_MSG_PAD_START_NATIVE)
    {
        if(!FEDatabase->IsDDay() || bGetTickerDifference(gMovieStartTick)>5000.0f)
        {
            mSubtitler.Update(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE);DismissMovie();
        }
    }
    else if(message==FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE) DismissMovie();
}

#include "../../../Main/Event.h"
void DismissChyron();
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);
    ~EFadeScreenOff() ;
    const char* GetEventName() const ;
private:
    int fDurationScript;
};

FEAnyMovieScreen::FEAnyMovieScreen(ScreenConstructorData* sd)
    : MenuScreen(sd),mSubtitler(),bHidGarage(false)
{
    allowControllerErrorBeforeMovie_=FEManager::Get()->IsAllowingControllerError();
    FEManager::Get()->AllowControllerError(false);
    FEngSetMovieName(GetPackageName(),FE_KEY_MOVIE,MovieFilename);
    mSubtitler.BeginningMovie(MovieFilename,GetPackageName());
    DismissChyron();
    new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
    GarageMainScreen* garage=GarageMainScreen::GetInstance();
    if(garage && garage->IsVisable()) {
        garage->NotificationMessage(FE_MSG_HIDE_ALL_CARS,0,0,0);
        bHidGarage=true;
    }
}

MenuScreen* FEAnyMovieScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("FEAnyMovieScreen", 0) FEAnyMovieScreen(sd);
}

const char* PcGetAnyMoviePackage()
{
    return eIsWidescreen()?"WS_FEAnyMovie.fng":"FEAnyMovie.fng";
}
