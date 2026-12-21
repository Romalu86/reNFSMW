#include "../common/FEMenuScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEMovies.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../../bware/inc/bware.hpp"
class FEString;

// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
#include "../../SubTitle.hpp"
#include "../safehouse/FEPkg_GarageMain.hpp"
#include "../safehouse/career/uiRepSheetRivalFlow.hpp"
extern unsigned int gMovieStartTick; // R20_FRONTEND_T0002, PC8F3814.
#include "FEAnyMovieScreen.hpp"
char FEAnyMovieScreen::MovieFilename[64]="unknown";
#pragma bss_seg(".bss$183")
char FEAnyMovieScreen::ReturnToPackageName[64];
#pragma bss_seg(MW_ZERO_SECTION)

void FEAnyMovieScreen::SetMovieName(const char* name)
{
    bStrNCpy(MovieFilename,name,64);
}

void FEAnyMovieScreen::LaunchMovie(const char* returnPackage,const char* movieName)
{
    bStrNCpy(ReturnToPackageName,returnPackage,64);
    bStrNCpy(MovieFilename,movieName,64);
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
        if(garage) garage->NotificationMessage(0x18883F75,0,0,0);
    }
    FEManager::Get()->SetEATraxSecondButton();
    FEManager::Get()->AllowControllerError(allowControllerErrorBeforeMovie_);
}
#pragma inline_depth()

void FEAnyMovieScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    mSubtitler.Update(message);
    if(message==0x406415E3 || message==0xB5AF2461)
    {
        if(!FEDatabase->IsDDay() || bGetTickerDifference(gMovieStartTick)>5000.0f)
        {
            mSubtitler.Update(0xC3960EB9);DismissMovie();
        }
    }
    else if(message==0xC3960EB9) DismissMovie();
}

#include "../../../Main/Event.h"
void DismissChyron();
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int);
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
    FEngSetMovieName(GetPackageName(),0x0348FF9Fu,MovieFilename);
    mSubtitler.BeginningMovie(MovieFilename,GetPackageName());
    DismissChyron();
    new EFadeScreenOff(0x014035FB);
    GarageMainScreen* garage=GarageMainScreen::GetInstance();
    if(garage && garage->IsVisable()) {
        garage->NotificationMessage(0x0AD4BBDCu,0,0,0);
        bHidGarage=true;
    }
}

MenuScreen* FEAnyMovieScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("FEAnyMovieScreen", 0) FEAnyMovieScreen(sd);
}
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(FEAnyMovieScreen)==80,"Native constructor and factory extent80");
#endif

const char* PcGetAnyMoviePackage()
{
    return eIsWidescreen()?"WS_FEAnyMovie.fng":"FEAnyMovie.fng";
}
