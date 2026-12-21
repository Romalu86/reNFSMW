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
#include "InGameMovieScreen.hpp"
#include "../../../world/CarLoader.hpp"
#include "../../../world/TrackStreamer.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMovieFinished.h"
void MiniMainLoop(); // Original misc/Main.cpp boundary00663C90; declaration only.
extern const char* gLoadinScreenPackageName;

char InGameAnyMovieScreen::MovieFilename[64]="unknown";
class EFadeScreenOff : public Event
{
public:
    // Original nested type record 0x011FF108.
    struct StaticData : public Event::StaticData
    {
        int fDurationScript;
    };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};


#pragma bss_seg(".bss$230")
bool inGameMoviePlaying_;
#pragma bss_seg(MW_ZERO_SECTION)

InGameAnyMovieScreen::InGameAnyMovieScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    allowControllerErrorBeforeMovie_=FEManager::Get()->IsAllowingControllerError();
    FEManager::Get()->AllowControllerError(false);
    while(TheCarLoader.IsLoadingInProgress() || TheTrackStreamer.IsLoadingInProgress() || g_pEAXSound->AreResourceLoadsPending()) MiniMainLoop();
    if(cFEng::Get()->IsPackagePushed("EA_Trax.fng")) cFEng::Get()->PopNoControlPackage("EA_Trax.fng");
    FEngSetMovieName(static_cast<FEMovie*>(FEngFindObject(GetPackageName(),0x0348FF9F)),MovieFilename);
    mSubtitler.BeginningMovie(MovieFilename,GetPackageName());
    new EFadeScreenOff(0x014035FB);
}

void InGameAnyMovieScreen::SetMovieName(const char* name)
{
    bStrNCpy(MovieFilename,name,64);
}

// PC 0058F2C0; complete native80-byte screen, original debugscalar overload.
MenuScreen* InGameAnyMovieScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("InGameAnyMovieScreen", 0) InGameAnyMovieScreen(sd);
}

#pragma optimize("y", off)
void InGameAnyMovieScreen::LaunchMovie(const char* movieName)
{
    bStrNCpy(MovieFilename,movieName,64);inGameMoviePlaying_=true;
    if(cFEng::Get()->IsPackageInControl(gLoadinScreenPackageName))
    {
        const char* package = "InGameAnyMovie.fng";
        if (eIsWidescreen())
            package = "WS_InGameAnyMovie.fng";
        cFEng::Get()->QueuePackageSwitch(package,0,0,false);
    }
    else
    {
        const char* package = "InGameAnyMovie.fng";
        if (eIsWidescreen())
            package = "WS_InGameAnyMovie.fng";
        cFEng::Get()->QueuePackagePush(package,0,0,false);
    }
}
#pragma optimize("", on)

void InGameAnyMovieScreen::DismissMovie()
{
    inGameMoviePlaying_=false;
    MNotifyMovieFinished().Post(UCrc32(0x20D60DBF));
    cFEng::Get()->QueuePackagePop(0);
    new EFadeScreenOn(false);
}

extern unsigned int gMovieStartTick; // Existing native008F3814 binding.
extern int SkipMovies;
bool PcHasMovieMinimumPlaybackElapsed()
{ return bGetTickerDifference(gMovieStartTick) > 5000.0f; }

void InGameAnyMovieScreen::NotificationMessage(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    mSubtitler.Update(message);
    if (message == 0x406415E3u || message == 0xB5AF2461u)
    {
        if (FEDatabase->GetCareerSettings()->CurrentBin > 15 &&
            !SkipMovies && !PcHasMovieMinimumPlaybackElapsed()) return;
        mSubtitler.Update(0xC3960EB9u);
        DismissMovie();
    }
    else if (message == 0xC3960EB9u) DismissMovie();
}
