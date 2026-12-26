#include "../../../Identifiers/MenuObjects.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "FELoadingScreen.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../misc/BuildRegion.hpp"
#include "../../../Main/Event.h"
#include "../../../../bware/inc/bware.hpp"

class ESndGameState : public Event
{
public:
    struct StaticData : public Event::StaticData { int fState; bool fTurningOn; };
    ESndGameState(int pState,bool pTurningOn); virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState; bool fTurningOn;
};
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);
extern bool gLoadingScreenActivity;
#pragma bss_seg(".bss$227")
void* LoadingScreen::mLoadingScreenPtr;
#pragma bss_seg(MW_ZERO_SECTION)

LoadingScreen::LoadingScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    if (FEManager::Get()->IsFirstBoot() && BuildRegion::ShowLanguageSelect())
        FEngSetScript(GetPackageName(),FE_KEY_LOADING_PANEL,FE_KEY_LOADING_ANIMATION,true);
    gLoadingScreenActivity=true;
    FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_LOADING_INDICATOR));
    if (eIsWidescreen())
        cFEng::Get()->QueuePackageMessage(bStringHash("CURRENT_GEN_WIDESCREEN"),GetPackageName(),0);
    new ESndGameState(10,true);
    SetSoundControlState(true,SNDSTATE_OFF,const_cast<char*>("FELoad"));
}

LoadingScreen::~LoadingScreen()
{
    if (cFEng::Get()->IsPackageInControl("Loading_Tips.fng")) cFEng::Get()->QueuePackagePop(1);
    new ESndGameState(10,false);
    SetSoundControlState(false,SNDSTATE_OFF,const_cast<char*>("FELoad"));
}

void LoadingScreen::InitLoadingScreen()
{
    mLoadingScreenPtr=bMalloc(44,0);
}

void LoadingScreen::CloseLoadingScreen()
{
    bFree(mLoadingScreenPtr);mLoadingScreenPtr=0;
}
