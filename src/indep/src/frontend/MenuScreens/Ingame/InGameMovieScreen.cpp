#include "../../../Identifiers/Events.hpp"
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
#include "InGameMovieScreen.hpp"
#include "../../../world/CarLoader.hpp"
#include "../../../world/TrackStreamer.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMovieFinished.h"
void MiniMainLoop();
extern const char* gLoadinScreenPackageName;

char InGameAnyMovieScreen::MovieFilename[64]="unknown";
class EFadeScreenOff : public Event
{
public:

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
    FEngSetMovieName(static_cast<FEMovie*>(FEngFindObject(GetPackageName(),FE_KEY_MOVIE_INT)),MovieFilename);
    mSubtitler.BeginningMovie(MovieFilename,GetPackageName());
    new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
}

void InGameAnyMovieScreen::SetMovieName(const char* filename)
{
    bStrNCpy(MovieFilename,filename,64);
}

MenuScreen* InGameAnyMovieScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("InGameAnyMovieScreen", 0) InGameAnyMovieScreen(sd);
}

#pragma optimize("y", off)
void InGameAnyMovieScreen::LaunchMovie(const char* filename)
{
    bStrNCpy(MovieFilename,filename,64);inGameMoviePlaying_=true;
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
    MNotifyMovieFinished().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL_INT));
    cFEng::Get()->QueuePackagePop(0);
    new EFadeScreenOn(false);
}

extern unsigned int gMovieStartTick;
extern int SkipMovies;
bool PcHasMovieMinimumPlaybackElapsed()
{ return bGetTickerDifference(gMovieStartTick) > 5000.0f; }

void InGameAnyMovieScreen::NotificationMessage(unsigned int message, FEObject* obj, unsigned int param1, unsigned int param2)
{
    mSubtitler.Update(message);
    if (message == FE_MSG_PAD_ACCEPT || message == FE_MSG_PAD_START)
    {
        if (FEDatabase->GetCareerSettings()->CurrentBin > 15 &&
            !SkipMovies && !PcHasMovieMinimumPlaybackElapsed()) return;
        mSubtitler.Update(FE_KEY_MOVIE_PLAYBACK_FINISHED);
        DismissMovie();
    }
    else if (message == FE_KEY_MOVIE_PLAYBACK_FINISHED) DismissMovie();
}
