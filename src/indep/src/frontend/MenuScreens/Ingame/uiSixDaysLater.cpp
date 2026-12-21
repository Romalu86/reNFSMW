#include "uiSixDaysLater.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../feng/FEString.h"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyMessageDone.h"
unsigned int FEngHashString(const char*,...);
SixDaysLater::~SixDaysLater() {}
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


SixDaysLater::SixDaysLater(ScreenConstructorData* sd):MenuScreen(sd)
{
    mStringMode=sd->Arg;
    mpDataMainString=FEngFindString(GetPackageName(),0xB769701Eu);
    FEngSetLanguageHash(mpDataMainString,FEngHashString("DDAY_TIMELAPSE_%d",mStringMode+1));
    new EFadeScreenOff(0x014035FB);
}


void SixDaysLater::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg!=0xC98356BAu)return;
    if(FEngIsScriptSet(mpDataMainString,0x5079C8F8u) && !FEngIsScriptSet(GetPackageName(),0x53D9EB7Eu,0x5079C8F8u))
        FEngSetScript(GetPackageName(),0x53D9EB7Eu,0x5079C8F8u,true);
    if(FEngIsScriptSet(mpDataMainString,0x5A8E4EBEu) && !FEngIsScriptRunning(mpDataMainString,0x5A8E4EBEu))
    {
        cFEng::Get()->QueuePackagePop(0);
        MNotifyMessageDone().Post(UCrc32(0x20D60DBFu));
    }
}
