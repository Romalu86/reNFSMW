#include "../../Identifiers/Gameplay.hpp"
#include "../../Main/Event.h"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/menuscreens/loading/FELoadingTips.hpp"

bool eIsWidescreen();
void SetLoadingScreenPackageName(const char* name);
int FEngMapJoyportToJoyParam(int joyport);
extern const char* const LoadingBootName;
extern bool gLoadingScreenActivity;
extern unsigned char frontendLoadingPhaseDone;
class FadeScreen { public: static bool IsFadeScreenOn(); };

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
    if(FadeScreen::IsFadeScreenOn()) new (static_cast<int>(sizeof(EFadeScreenOff))) EFadeScreenOff(FADE_SCREEN_SCRIPT_LOADING_TRANSITION);
}
#pragma optimize("", on)

ELoadingScreenOn::~ELoadingScreenOn()
{
}

const char* ELoadingScreenOn::GetEventName() const
{
    return "ELoadingScreenOn";
}

void ELoadingScreenOn_MakeEvent_Callback(const void* staticData)
{
    new (static_cast<int>(sizeof(ELoadingScreenOn))) ELoadingScreenOn(static_cast<const ELoadingScreenOn::StaticData*>(staticData)->fLoadingType);
}
