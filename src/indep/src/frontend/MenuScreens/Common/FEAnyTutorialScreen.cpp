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

// Complete native storage0x20. R20 temporary names identify PC-only fields +0C/+1C; see naming registry.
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

void FEAnyTutorialScreen::SetMovieName(const char* name)
{
    bStrNCpy(MovieFilename,name,64);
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
    if(sendMessage) cFEng::Get()->SendGameNotification(0xC3960EB9,feTutorialReturnPackage_,0xFF);
}

void FEAnyTutorialScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    TutorialSubtitles().Update(message);
    if(message==0x406415E3 || message==0xB5AF2461)
    {
        DismissMovie(true);TutorialSubtitles().Update(0xC3960EB9);
    }
    else if(message==0xC3960EB9) DismissMovie(false);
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

FEAnyTutorialScreen::FEAnyTutorialScreen(ScreenConstructorData* data) : MenuScreen(data), PcTutorialState(0)
{

        DismissChyron();
        FEngSetMovieName(GetPackageName(),0x0348FF9Fu,MovieFilename);
        if(eIsWidescreen())
            cFEng::Get()->SendPackageNotification(0x70D2183Bu,GetPackageName(),0);

        CareerSettings* career=FEDatabase->GetCareerSettings();
        unsigned int caption=0;
        bool alreadySeen=true;
        const char* captionName=0;
        unsigned int flag=0;
        if(!bStrCmp(MovieFilename,"drag_tutorial"))
        { flag=0x40;captionName="TUTORIAL_DRAG"; }
        else if(!bStrCmp(MovieFilename,"speedtrap_tutorial"))
        { flag=0x80;captionName="TUTORIAL_SPEEDTRAPRACE"; }
        else if(!bStrCmp(MovieFilename,"tollbooth_tutorial"))
        { flag=0x100;captionName="TUTORIAL_TOLLBOOTH"; }
        else if(!bStrCmp(MovieFilename,"bounty_tutorial"))
        { flag=0x400;captionName="TUTORIAL_BOUNTY"; }
        else if(!bStrCmp(MovieFilename,"pursuit_tutorial"))
        { flag=0x200;captionName="TUTORIAL_PURSUIT"; }
        if(captionName)
        {
            if(career && !(career->SpecialFlags & flag))
            { career->SpecialFlags|=flag;alreadySeen=false; }
            caption=FEngHashString(captionName);
        }
        if(alreadySeen)
            cFEng::Get()->SendPackageNotification(0x59291F95u,GetPackageName(),0);
        const unsigned int label=bStringHash("_LABEL",static_cast<int>(caption));
        FEngSetLanguageHash(GetPackageName(),0x5A0EE0D9u,label);
        FEngSetLanguageHash(GetPackageName(),0xF414BF3Eu,label);
        FEngSetLanguageHash(GetPackageName(),0x5A0EE0D8u,label);
        FEngSetLanguageHash(GetPackageName(),0x07D2EA5Du,label);
        TutorialSubtitles().BeginningMovie(MovieFilename,GetPackageName());
        new EFadeScreenOff(0x014035FB);
}

MenuScreen* FEAnyTutorialScreen::Create(ScreenConstructorData* data)
{
    return new ("FEAnyTutorialScreen",0) FEAnyTutorialScreen(data);
}
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MenuScreen)==44,"Native tutorial base extent");
static_assert(sizeof(SubTitler)==32,"Native tutorial subtitles extent");
#endif
