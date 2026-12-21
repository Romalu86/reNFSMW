#include "../../FECarViewer.hpp"
#include "FEBootFlowManager.hpp"
#include "../../../misc/bFile.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../../bware/inc/bware.hpp"

class RideInfo;class GarageMainScreen;
BootFlowManager* BootFlowManager::mInstance; // Original static singleton, native BSS0091CF48.


// PC 0056AD30.
void BootFlowManager::Destroy()
{
    if(mInstance) {
        delete mInstance;
        mInstance=0;
        CarViewer::ShowAllCars();
    }
    g_pEAXSound->PlayFEMusic(-1);
}


// PC 0057DA30.
BootFlowScreen* BootFlowManager::FindScreen(const char* name)
{
    for(BootFlowScreen* screen=BootFlowScreens.GetHead();screen!=BootFlowScreens.EndOfList();screen=screen->GetNext()) {
        if(bStrICmp(screen->Name,name)==0) return screen;
    }
    return 0;
}

// PC 0057DA90.
BootFlowScreen* BootFlowManager::FindScreenSubStr(const char* name)
{
    for(BootFlowScreen* screen=BootFlowScreens.GetHead();screen!=BootFlowScreens.EndOfList();screen=screen->GetNext()) {
        if(bStrStr(screen->Name,name)!=0) return screen;
    }
    return 0;
}

// PC 0057DAF0.
bool BootFlowManager::JumpToScreen(const char* name)
{
    BootFlowScreen* screen=FindScreen(name);
    if(!screen) return false;
    CurrentScreen=screen;
    cFEng::Get()->QueuePackagePop(0);
    cFEng::Get()->QueuePackagePush(CurrentScreen->Name,0,0,false);
    if(static_cast<BootFlowScreen*>(BootFlowScreens.HeadNode.Prev)==CurrentScreen) Destroy();
    return true;
}

// PC 0057DB80.
bool BootFlowManager::DoAttract()
{
    BootFlowScreen* screen=FindScreenSubStr("AttractFMV");
    if(!screen) return false;
    return JumpToScreen(screen->Name);
}

// PC 0057DBB0.
void BootFlowManager::ChangeToNextBootFlowScreen(int parameter)
{
    CurrentScreen=CurrentScreen->GetNext();
    cFEng::Get()->QueuePackageSwitch(CurrentScreen->Name,0,static_cast<unsigned int>(parameter),false);
    if(static_cast<BootFlowScreen*>(BootFlowScreens.HeadNode.Prev)==CurrentScreen) Destroy();
}

// PC 0058EC50.
void BootFlowManager::JumpToHead()
{
    CurrentScreen=BootFlowScreens.GetHead();
    JumpToScreen(CurrentScreen->Name);
}



#include "../../FEManager.hpp"
#include "../../../misc/BuildRegion.hpp"
extern bool eIsWidescreen();
extern bool PcCheckBootDisc();

static const char* const pcBootStandardScreens[7]={
    "MC_Bootup.fng","LS_EAlogo.fng","LS_PSA.fng","MW_LS_AttractFMV.fng",
    "MW_LS_Splash.fng","MC_Main.fng","MainMenu.fng"};
static const char* const pcBootPalScreens[8]={
    "DiscErrorPC.fng","MC_Bootup.fng","LS_EAlogo.fng","LS_PSA.fng",
    "MW_LS_AttractFMV.fng","MW_LS_Splash.fng","MC_Main.fng","MainMenu.fng"};
static const char* const pcBootWideScreens[7]={
    "DiscErrorPC.fng","MC_Bootup.fng","LS_EAlogo.fng","LS_PSA.fng",
    "MW_LS_Splash.fng","MC_Main.fng","MainMenu.fng"};
static const char* const pcBootPalWideScreens[8]={
    "DiscErrorPC.fng","MC_Bootup.fng","LS_EAlogo.fng","LS_PSA.fng",
    "MW_LS_AttractFMV.fng","MW_LS_Splash.fng","MC_Main.fng","MainMenu.fng"};

BootFlowManager::BootFlowManager()
{
    if (!BuildRegion::IsPal())
    {
        if (eIsWidescreen())
        {
            for (int index=0;index<7;++index)
            {
                bStrICmp(pcBootWideScreens[index],"WS_LS_EA_hidef.fng");
                if (pcBootWideScreens[index][0])
                    BootFlowScreens.bList::AddTail(::new (__FILE__,__LINE__) BootFlowScreen(pcBootWideScreens[index]));
            }
        }
        else
        {
            for (int index=0;index<7;++index)
                if (pcBootStandardScreens[index][0])
                    BootFlowScreens.bList::AddTail(::new (__FILE__,__LINE__) BootFlowScreen(pcBootStandardScreens[index]));
        }
    }
    else
    {
        if (eIsWidescreen())
        {
            for (int index=0;index<8;++index)
            {
                if (bStrICmp(pcBootPalWideScreens[index],"LS_LangSelect.fng")==0 && !BuildRegion::ShowLanguageSelect()) continue;
                if (pcBootPalWideScreens[index][0])
                    BootFlowScreens.bList::AddTail(::new (__FILE__,__LINE__) BootFlowScreen(pcBootPalWideScreens[index]));
            }
        }
        else
        {
            for (int index=0;index<8;++index)
            {
                if (bStrICmp(pcBootPalScreens[index],"LS_LangSelect.fng")==0 && !BuildRegion::ShowLanguageSelect()) continue;
                if (pcBootPalScreens[index][0])
                    BootFlowScreens.bList::AddTail(::new (__FILE__,__LINE__) BootFlowScreen(pcBootPalScreens[index]));
            }
        }
    }
    CurrentScreen=BootFlowScreens.GetHead();
    if (bStrICmp("DiscErrorPC.fng",CurrentScreen->Name)==0)
    {
        bool need_disc=!PcCheckBootDisc();
        if (bFileExists("foobar") || !need_disc) CurrentScreen=CurrentScreen->GetNext();
    }
    FEManager::Get()->SetFirstScreen(CurrentScreen->Name,0);
}

void BootFlowManager::Init()
{
    if (!mInstance) mInstance=::new ("BootFlowManager", 0) BootFlowManager;
}
