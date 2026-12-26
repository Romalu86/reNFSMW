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
#include <new>
class FEString;

#include "../../SubTitle.hpp"
#include "FEAnyTutorialScreen.hpp"
#pragma data_seg(push, ".data$516")
char FEAnyTutorialScreen::MovieFilename[64]="unknown";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$518")
static const char* FEAnyTutorialScreenName="FEAnyTutorial.fng";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$517")
static char feTutorialReturnPackage_[64]="unknown";
#pragma data_seg(pop)
static bool feTutorialHasReturnPackage_=false;

void FEAnyTutorialScreen::SetMovieName(const char* filename)
{
    bStrNCpy(MovieFilename,filename,64);
}

void FEAnyTutorialScreen::LaunchMovie(const char* movieName,const char* returnPackage)
{
    feTutorialHasReturnPackage_=false;bStrNCpy(MovieFilename,movieName,64);
    if(returnPackage) { feTutorialHasReturnPackage_=true;bStrNCpy(feTutorialReturnPackage_,returnPackage,64); }
    cFEng::Get()->QueuePackagePush(FEAnyTutorialScreenName,0,0,false);
}

void FEAnyTutorialScreen::DismissMovie(bool sendMessage)
{
    cFEng::Get()->QueuePackagePop(1);
    if(sendMessage) cFEng::Get()->SendGameNotification(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE,feTutorialReturnPackage_,FE_MSG_ALL_PLAYERS);
}

void FEAnyTutorialScreen::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    TutorialSubtitles().Update(message);
    if(message==FE_MSG_PAD_ACCEPT_INT || message==FE_MSG_PAD_START_NATIVE)
    {
        DismissMovie(true);TutorialSubtitles().Update(FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE);
    }
    else if(message==FE_KEY_MOVIE_PLAYBACK_FINISHED_NATIVE) DismissMovie(false);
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

FEAnyTutorialScreen::FEAnyTutorialScreen(ScreenConstructorData* data) : MenuScreen(data), PcTutorialState(0)
{

        DismissChyron();
        FEngSetMovieName(GetPackageName(),FE_KEY_MOVIE,MovieFilename);
        if(eIsWidescreen())
            cFEng::Get()->SendPackageNotification(FE_MSG_TUTORIAL_PREVIOUS,GetPackageName(),0);

        CareerSettings* career=FEDatabase->GetCareerSettings();
        unsigned int caption=0;
        bool alreadySeen=true;
        const char* captionName=0;
        unsigned int flag=0;
        if(!bStrCmp(MovieFilename,"drag_tutorial"))
        { flag=FE_TUTORIAL_FLAG_DRAG;captionName="TUTORIAL_DRAG"; }
        else if(!bStrCmp(MovieFilename,"speedtrap_tutorial"))
        { flag=FE_TUTORIAL_FLAG_SPEED_TRAP;captionName="TUTORIAL_SPEEDTRAPRACE"; }
        else if(!bStrCmp(MovieFilename,"tollbooth_tutorial"))
        { flag=FE_TUTORIAL_FLAG_TOLLBOOTH;captionName="TUTORIAL_TOLLBOOTH"; }
        else if(!bStrCmp(MovieFilename,"bounty_tutorial"))
        { flag=FE_TUTORIAL_FLAG_BOUNTY;captionName="TUTORIAL_BOUNTY"; }
        else if(!bStrCmp(MovieFilename,"pursuit_tutorial"))
        { flag=FE_TUTORIAL_FLAG_PURSUIT;captionName="TUTORIAL_PURSUIT"; }
        if(captionName)
        {
            if(career && !(career->SpecialFlags & flag))
            { career->SpecialFlags|=flag;alreadySeen=false; }
            caption=FEngHashString(captionName);
        }
        if(alreadySeen)
            cFEng::Get()->SendPackageNotification(FE_MSG_TUTORIAL_NEXT,GetPackageName(),0);
        const unsigned int label=bStringHash("_LABEL",static_cast<int>(caption));
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_FIRST_CAPTION,label);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_SECOND_CAPTION,label);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_THIRD_CAPTION,label);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TUTORIAL_FOURTH_CAPTION,label);
        TutorialSubtitles().BeginningMovie(MovieFilename,GetPackageName());
        new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
}

MenuScreen* FEAnyTutorialScreen::Create(ScreenConstructorData* data)
{
    return new ("FEAnyTutorialScreen",0) FEAnyTutorialScreen(data);
}
