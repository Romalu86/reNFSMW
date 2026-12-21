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
void GetGameVersionNumberString(char*,int);


// PC005A3030. The PC version text is additional to the original PS2 screen.
SplashScreen::SplashScreen(ScreenConstructorData* sd)
    : MenuScreen(sd),bAllowContinue(false),CopyrightNotice(),SplashStartedTimer()
{
    if (eIsWidescreen())
    {
        const char* currentPackageName=GetPackageName();
        cFEng* engine=cFEng::Get();
        engine->QueuePackageMessage(bStringHash("CURRENT_GEN_WIDESCREEN"),currentPackageName,0);
    }
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x534CC377u));
    if (GetVideoMode()==MODE_PAL)
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x43D41F73u));
    FEngSetVisible(FEngFindObject(GetPackageName(),0xC6CC55A4u));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x13CF446Du));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x8C0BD743u));
    FEObject* pObject=FEngFindObject(GetPackageName(),0x8C0BD743u);
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x4B98C4B9u));
    FEngSetLanguageHash(GetPackageName(),0xC6CC55A4u,0x9B580B7Eu);
    if (pObject)
    {
        if (pObject->Flags&0x10000000u) pObject->Flags&=~0x10000000u;
        pObject->Flags|=0x00400000u;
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
    FEPrintf(GetPackageName(),0x69EF31D7u,"%s",version);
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
// Existing TrackStreamer+0xB1 storage is shared with the native boot gate.
static_assert(offsetof(TrackStreamer,PermFileLoading)==0xB1,"Native splash loading gate");
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
class DialogInterface
{
public:
    static int ShowOneButton(const char*,const char*,eDialogTitle,unsigned int,unsigned int,unsigned int,...);
};

void SplashScreen::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    switch (msg) {
    case 0x35F8620Bu:
        bAllowContinue=true;
        break;
    case 0x98257537u:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x1FAB5998u,0x53F13FD1u);
        break;
    case 0x6521E5C2u:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x1FAB5998u,0x6521E5C2u);
        break;
    case 0xA6813B08u:
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x1FAB5998u,0xA1161AAFu);
        break;
    case 0x406415E3u:
    case 0xB5AF2461u:
        if (bAllowContinue) BootFlowManager::Get()->ChangeToNextBootFlowScreen(255);
        break;
    case 0xC98356BAu:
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
