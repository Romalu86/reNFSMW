#include "../../../Identifiers/Events.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "uiSixDaysLater.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../feng/FEString.h"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMessageDone.h"
unsigned int FEngHashString(const char* fmt,...);
SixDaysLater::~SixDaysLater() {}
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

SixDaysLater::SixDaysLater(ScreenConstructorData* sd):MenuScreen(sd)
{
    mStringMode=sd->Arg;
    mpDataMainString=FEngFindString(GetPackageName(),FE_KEY_SIX_DAYS_LATER_TEXT);
    FEngSetLanguageHash(mpDataMainString,FEngHashString("DDAY_TIMELAPSE_%d",mStringMode+1));
    new EFadeScreenOff(FE_KEY_HUD_FADE_SCREEN_OFF);
}

void SixDaysLater::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg!=FE_KEY_INPUT_NOTIFICATION)return;
    if(FEngIsScriptSet(mpDataMainString,FE_KEY_APPEAR) && !FEngIsScriptSet(GetPackageName(),FE_KEY_SIX_DAYS_LATER_ANIMATION,FE_KEY_APPEAR))
        FEngSetScript(GetPackageName(),FE_KEY_SIX_DAYS_LATER_ANIMATION,FE_KEY_APPEAR,true);
    if(FEngIsScriptSet(mpDataMainString,FE_KEY_ANIMATE) && !FEngIsScriptRunning(mpDataMainString,FE_KEY_ANIMATE))
    {
        cFEng::Get()->QueuePackagePop(0);
        MNotifyMessageDone().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    }
}
