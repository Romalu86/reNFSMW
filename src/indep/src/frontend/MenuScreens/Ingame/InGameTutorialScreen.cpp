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
#include "InGameTutorialScreen.hpp"
#include "../../../world/CarLoader.hpp"
#include "../../../world/TrackStreamer.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMovieFinished.h"
void MiniMainLoop(); // Original misc/Main.cpp boundary00663C90; declaration only.
extern const char* gLoadinScreenPackageName;

#pragma data_seg(push, ".data$522")
char InGameAnyTutorialScreen::MovieFilename[64]="unknown";
#pragma data_seg(pop)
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


#pragma data_seg(push, ".data$524")
static const char* InGameTutorialScreenName="InGameAnyTutorial.fng";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$523")
static char inGameTutorialReturnPackage_[64]="unknown";
#pragma data_seg(pop)
static bool inGameTutorialHasReturnPackage_=false;

// PC 0058F610; complete native80-byte screen, original debugscalar overload.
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
    FEngSetMovieName(static_cast<FEMovie*>(FEngFindObject(GetPackageName(),0x0348FF9F)),MovieFilename);
    if(eIsWidescreen()) cFEng::Get()->QueuePackageMessage(0x70D2183B,GetPackageName(),0);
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
    if(canSkip) cFEng::Get()->QueuePackageMessage(0x59291F95,GetPackageName(),0);
    unsigned int labelHash=bStringHash("_LABEL",static_cast<int>(titleHash));
    FEngSetLanguageHash(GetPackageName(),0x5A0EE0D9,labelHash);
    FEngSetLanguageHash(GetPackageName(),0xF414BF3E,labelHash);
    FEngSetLanguageHash(GetPackageName(),0x5A0EE0D8,labelHash);
    FEngSetLanguageHash(GetPackageName(),0x07D2EA5D,labelHash);
    tutorialSubtitler_.BeginningMovie(MovieFilename,GetPackageName());
    new EFadeScreenOff(0x014035FB);
}

void InGameAnyTutorialScreen::SetMovieName(const char* name)
{
    bStrNCpy(MovieFilename,name,64);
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
    MNotifyMovieFinished().Post(UCrc32(0x20D60DBF));
    cFEng::Get()->QueuePackagePop(0);
    cFEng::Get()->QueueGameMessage(0xC3960EB9,inGameTutorialReturnPackage_,0xFF);
    new EFadeScreenOn(false);
}

void InGameAnyTutorialScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    tutorialSubtitler_.Update(message);
    if(message==0x406415E3 || message==0xB5AF2461) { DismissMovie();tutorialSubtitler_.Update(0xC3960EB9); }
    else if(message==0xC3960EB9) DismissMovie();
}
