#include "../../Main/Event.h"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/menuscreens/loading/FELoadingTips.hpp"

bool eIsWidescreen();
void SetLoadingScreenPackageName(const char*);
int FEngMapJoyportToJoyParam(int joyport);
extern const char* const LoadingBootName;
extern bool gLoadingScreenActivity;
extern unsigned char frontendLoadingPhaseDone; // Existing registered PC byte0091CF58.
class FadeScreen { public: static bool IsFadeScreenOn(); };

// Original complete12-byte event dependency; its constructor body is pending.
class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

// Original generated declaration, FDR19 01207160/0120716C.
class ELoadingScreenOn : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        LoadingScreen::LoadingScreenTypes fLoadingType;
    };
    ELoadingScreenOn(LoadingScreen::LoadingScreenTypes pLoadingType);
    virtual ~ELoadingScreenOn();
    virtual const char* GetEventName() const;
private:
    LoadingScreen::LoadingScreenTypes fLoadingType;
};

// PC0062D570..0062D6B9. The PC tip table has distinct values27 and28.
#pragma optimize("w", on)
ELoadingScreenOn::ELoadingScreenOn(LoadingScreen::LoadingScreenTypes pLoadingType)
    : Event(16),fLoadingType(pLoadingType)
{
    int screen_arg=static_cast<int>(pLoadingType);
    eGameTips tipID=LoadingTips::WhatTipScreenShouldIUseToday(pLoadingType);
    const char* load_screen;
    if (static_cast<int>(tipID) != 28)
    {
        if (static_cast<int>(tipID) == 27)
            load_screen = eIsWidescreen() ? "WS_Loading_Controller.fng" : "Loading_Controller.fng";
        else
        {
            load_screen = "Loading_Tips.fng";
            frontendLoadingPhaseDone = 0;
            screen_arg = static_cast<int>(tipID);
        }
    }
    else
        load_screen = eIsWidescreen() ? "WS_Loading.fng" : "Loading.fng";
    SetLoadingScreenPackageName(load_screen);
    if(cFEng::Get()->IsPackageInControl(LoadingBootName))
        cFEng::Get()->QueuePackagePop(1);
    int JoyPort=FEDatabase->GetPlayersJoystickPort(0);
    FEManager::Get()->AllowControllerError(false);
    if(!cFEng::Get()->IsPackagePushed(load_screen)) {
        cFEng* pc_loading_queue_receiver=cFEng::Get();
        pc_loading_queue_receiver->QueuePackagePush(load_screen,screen_arg,
            static_cast<unsigned int>(FEngMapJoyportToJoyParam(JoyPort)),false);
    }
    gLoadingScreenActivity=false;
    if(FadeScreen::IsFadeScreenOn()) new (static_cast<int>(sizeof(EFadeScreenOff))) EFadeScreenOff(0x014035FB);
}
#pragma optimize("", on)

// PC00622690..00622697. Ordinary Event base destruction supplies the vptr write.
ELoadingScreenOn::~ELoadingScreenOn()
{
}

// PC006226A0..006226A6; installed event table008A7B00.
const char* ELoadingScreenOn::GetEventName() const
{
    return "ELoadingScreenOn";
}

// PC0062D6F0..0062D740; complete StaticData8 and Event-derived object12.
void ELoadingScreenOn_MakeEvent_Callback(const void* staticData)
{
    new (static_cast<int>(sizeof(ELoadingScreenOn))) ELoadingScreenOn(static_cast<const ELoadingScreenOn::StaticData*>(staticData)->fLoadingType);
}
