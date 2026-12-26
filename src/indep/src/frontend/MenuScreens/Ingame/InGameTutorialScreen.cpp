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
#include "InGameTutorialScreen.hpp"
#include "../../../world/CarLoader.hpp"
#include "../../../world/TrackStreamer.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMovieFinished.h"
void MiniMainLoop();
extern const char* gLoadinScreenPackageName;

#pragma data_seg(push, ".data$522")
char InGameAnyTutorialScreen::MovieFilename[64]="unknown";
#pragma data_seg(pop)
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

#pragma data_seg(push, ".data$524")
static const char* InGameTutorialScreenName="InGameAnyTutorial.fng";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$523")
static char inGameTutorialReturnPackage_[64]="unknown";
#pragma data_seg(pop)
static bool inGameTutorialHasReturnPackage_=false;

MenuScreen* InGameAnyTutorialScreen::Create(ScreenConstructorData* sd)
{
    return ::new ("InGameAnyTutorialScreen", 0) InGameAnyTutorialScreen(sd);
}

InGameAnyTutorialScreen::InGameAnyTutorialScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    allowControllerErrorBeforeMovie_=FEManager::Get()->IsAllowingControllerError();
    FEManager::Get()->AllowControllerError(false);
    while(TheCarLoader.IsLoadingInProgress() || TheTrackStreamer.IsLoadingInProgress() || g_pEAXSound->AreResourceLoadsPending()) MiniMainLoop();
    if(cFEng::Get()->IsPackagePushed("EA_Trax.fng")) cFEng::Get()->PopNoControlPackage("EA_Trax.fng");
    FEngSetMovieName(static_cast<FEMovie*>(FEngFindObject(GetPackageName(),FE_KEY_MOVIE_INT)),MovieFilename);
    if(eIsWidescreen()) cFEng::Get()->QueuePackageMessage(FE_MSG_TUTORIAL_PREVIOUS_INT,GetPackageName(),0);
    CareerSettings* career=FEDatabase->GetUserProfile(0)->GetCareer();
    bool canSkip=true;unsigned int titleHash=0;
    if(bStrCmp(MovieFilename,"drag_tutorial")==0)
    {
        if(career && !career->HasDoneDragTutorial()) { canSkip=false;career->SetHasDoneDragTutorial(); }
        titleHash=FEngHashString("TUTORIAL_DRAG");
    }
    else if(bStrCmp(MovieFilename,"speedtrap_tutorial")==0)
    {
        if(career && !career->HasDoneSpeedTrapTutorial()) { canSkip=false;career->SetHasDoneSpeedTrapTutorial(); }
        titleHash=FEngHashString("TUTORIAL_SPEEDTRAPRACE");
    }
    else if(bStrCmp(MovieFilename,"tollbooth_tutorial")==0)
    {
        if(career && !career->HasDoneTollBoothTutorial()) { canSkip=false;career->SetHasDoneTollBoothTutorial(); }
        titleHash=FEngHashString("TUTORIAL_TOLLBOOTH");
    }
    else if(bStrCmp(MovieFilename,"bounty_tutorial")==0)
    {
        if(career && !career->HasDoneBountyTutorial()) { canSkip=false;career->SetHasDoneBountyTutorial(); }
        titleHash=FEngHashString("TUTORIAL_BOUNTY");
    }
    else if(bStrCmp(MovieFilename,"pursuit_tutorial")==0)
    {
        if(career && !career->HasDonePursuitTutorial()) { canSkip=false;career->SetHasDonePursuitTutorial(); }
        titleHash=FEngHashString("TUTORIAL_PURSUIT");
    }
    if(canSkip) cFEng::Get()->QueuePackageMessage(FE_MSG_TUTORIAL_NEXT_INT,GetPackageName(),0);
    unsigned int labelHash=bStringHash("_LABEL",static_cast<int>(titleHash));
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_FIRST_CAPTION_INT,labelHash);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_SECOND_CAPTION_NATIVE,labelHash);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_THIRD_CAPTION_INT,labelHash);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_FOURTH_CAPTION_INT,labelHash);
    tutorialSubtitler_.BeginningMovie(MovieFilename,GetPackageName());
    new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
}

void InGameAnyTutorialScreen::SetMovieName(const char* filename)
{
    bStrNCpy(MovieFilename,filename,64);
}

void InGameAnyTutorialScreen::LaunchMovie(const char* movieName,const char* returnPackage)
{
    inGameMoviePlaying_=true;inGameTutorialHasReturnPackage_=false;
    bStrNCpy(MovieFilename,movieName,64);
    if(returnPackage) { inGameTutorialHasReturnPackage_=true;bStrNCpy(inGameTutorialReturnPackage_,returnPackage,64); }
    if(cFEng::Get()->IsPackageInControl(gLoadinScreenPackageName)) cFEng::Get()->QueuePackageSwitch(InGameTutorialScreenName,0,0,false);
    else cFEng::Get()->QueuePackagePush(InGameTutorialScreenName,0,0,false);
}

void InGameAnyTutorialScreen::DismissMovie()
{
    inGameMoviePlaying_=false;
    MNotifyMovieFinished().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL_INT));
    cFEng::Get()->QueuePackagePop(0);
    cFEng::Get()->QueueGameMessage(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE,inGameTutorialReturnPackage_,FE_MSG_ALL_PLAYERS);
    new EFadeScreenOn(false);
}

void InGameAnyTutorialScreen::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    tutorialSubtitler_.Update(message);
    if(message==FE_MSG_PAD_ACCEPT_INT || message==FE_MSG_PAD_START_NATIVE) { DismissMovie();tutorialSubtitler_.Update(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE); }
    else if(message==FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE) DismissMovie();
}
