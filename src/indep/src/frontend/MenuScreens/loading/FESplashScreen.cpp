#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "../../FECarViewer.hpp"
#include "FESplashScreen.hpp"
#include "../../../misc/EasterEggs.hpp"
#include "../../../Generated/Messages/MControlPathfinder.h"
#include "../../../Input/ActionQueue.h"
#include "../../../../bware/inc/bware.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../safehouse/FEPkg_GarageMain.hpp"
#include "../../../world/CarInfo.hpp"
#include "../../../world/TrackStreamer.hpp"

bool eIsWidescreen();
void GetGameVersionNumberString(char* buffer,int bufsize);

SplashScreen::SplashScreen(ScreenConstructorData* sd)
    : MenuScreen(sd),bAllowContinue(false),CopyrightNotice(),SplashStartedTimer()
{
    if (eIsWidescreen())
    {
        const char* currentPackageName=GetPackageName();
        cFEng* engine=cFEng::Get();
        engine->QueuePackageMessage(bStringHash("CURRENT_GEN_WIDESCREEN"),currentPackageName,0);
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_PRIMARY_LABEL));
    if (GetVideoMode()==MODE_PAL)
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_SECONDARY_LABEL));
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_PROMPT));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_ALTERNATIVE));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_HIDDEN_LABEL));
    FEObject* pObject=FEngFindObject(GetPackageName(),FE_KEY_SPLASH_HIDDEN_LABEL);
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_SPLASH_CONTROLLER_LABEL));
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SPLASH_PROMPT,FE_TEXT_CLICK_CONTINUE);
    if (pObject)
    {
        if (pObject->Flags&FF_IS_BUTTON) pObject->Flags&=~FF_IS_BUTTON;
        pObject->Flags|=FF_DIRTY_CODE;
    }
    SplashStartedTimer=RealTimer;
    CopyrightNotice=RealTimer;
    UCrc32 eventTarget("Event");
    MControlPathfinder(false,16,0,0).Send(eventTarget);
    gEasterEggs.Activate();
    if (!CarViewer::haveLoadedOnce)
    {
        RideInfo ride;
        FEDatabase->BuildCurrentRideForPlayer(0,&ride);
        CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_CATCHALL,eCARVIEWER_PLAYER1_CAR);
        CarViewer::ShowCarScreen();
        CarViewer::haveLoadedOnce=true;
    }
    char version[32];
    GetGameVersionNumberString(version,32);
    FEPrintf(GetPackageName(),FE_KEY_PC_VERSION,"%s",version);
}

SplashScreen::~SplashScreen()
{ gEasterEggs.UnActivate();MControlPathfinder(false,9,0,0).Send("Event"); }

Timer SplashScreen::CalculateLastJoyEventTime()
{
    Timer lowesttimer;
    for(ActionQueue** iter = ActionQueue::GetList().begin();iter!=ActionQueue::GetList().end();++iter)
    {
        ActionQueue* q=*iter;
        if(q->IsConnected() && q->IsEnabled() && bStrICmp(q->GetName(),"FEng")==0)
            if(!lowesttimer.IsSet() || q->LastActionTime()>lowesttimer)lowesttimer=q->LastActionTime();
    }
    if (SplashStartedTimer>lowesttimer) return SplashStartedTimer;
    return lowesttimer;
}

#include "FEBootFlowManager.hpp"
#include <cstdint>
float SplashScreenMovieTimeout=30.0f;
float SplashScreenTotalTimeout;

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
class DialogInterface
{
public:
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
};

void SplashScreen::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    switch (msg) {
    case FE_KEY_INIT_COMPLETE:
        bAllowContinue=true;
        break;
    case FE_MSG_SPLASH_NOTIFICATION:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_cancel,FE_TEXT_SPECIAL_EVENT_UNLOCKED);
        break;
    case FE_KEY_TEXT_CASTROL_FORD_GT_UNLOCKED:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_cancel,FE_KEY_TEXT_CASTROL_FORD_GT_UNLOCKED);
        break;
    case FE_MSG_SPLASH_ERROR:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_cancel,FE_TEXT_DEMO_COMPLETE);
        break;
    case FE_MSG_PAD_ACCEPT:
    case FE_MSG_PAD_START:
        if (bAllowContinue) BootFlowManager::Get()->ChangeToNextBootFlowScreen(255);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
    {
        Timer lastTimer=CalculateLastJoyEventTime();
        std::uint32_t realPacked=static_cast<std::uint32_t>(RealTimer.GetPackedTime());
        bool timed_out=static_cast<float>(static_cast<std::int32_t>(
            realPacked-static_cast<std::uint32_t>(lastTimer.GetPackedTime())))*
            static_cast<float>(0.00025f)>SplashScreenMovieTimeout;
        if (!timed_out && SplashScreenTotalTimeout!=0.0f)
            timed_out=static_cast<float>(static_cast<std::int32_t>(
                realPacked-static_cast<std::uint32_t>(SplashStartedTimer.GetPackedTime())))*
                static_cast<float>(0.00025f)>SplashScreenTotalTimeout;
        if (!TheTrackStreamer.PermFileLoading && timed_out)
            if (!BootFlowManager::Get()->DoAttract()) SplashStartedTimer.ResetHigh();
        break;
    }
    }
}
