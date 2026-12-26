#include "../../../Identifiers/MenuObjects.hpp"
#include "FELoadingControllerScreen.hpp"
#include <cstdint>
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../ecstasy/Texture.hpp"
#include "../../../../bware/inc/bware.hpp"
extern unsigned int Button_Action_Hashes_PC[17][5];
extern bool gLoadingScreenActivity;
#pragma bss_seg(".bss$229")
void* LoadingControllerScreen::mLoadingControllerScreenPtr;
#pragma bss_seg(MW_ZERO_SECTION)
void FinishLoadingControllerTextureCallbackBridge(unsigned int p);

LoadingControllerScreen::LoadingControllerScreen(ScreenConstructorData* sd) : MenuScreen(sd),LoadingFinished(0)
{
    if (eIsWidescreen())
        cFEng::Get()->QueuePackageMessage(bStringHash("CURRENT_GEN_WIDESCREEN"),GetPackageName(),0);
    GameTipToShow=0;HideControllerConfig();SetupControllerConfig();PrepToShowControllerConfig();
}

LoadingControllerScreen::~LoadingControllerScreen()
{
    ClearLoadedControllerTexture();
}

void LoadingControllerScreen::ShowControllerConfig()
{
    FEngSetScript(GetPackageName(),FE_KEY_CONTROL_DIAGRAM,FE_KEY_SHOW,true);
}

void LoadingControllerScreen::HideControllerConfig()
{
    FEngSetScript(GetPackageName(),FE_KEY_CONTROL_DIAGRAM,FE_KEY_HIDE,true);
    WhichControllerTexture=0;
}

void LoadingControllerScreen::FinishLoadingControllerTextureCallback(unsigned int parameter )
{
    ShowControllerConfig();
}

void FinishLoadingControllerTextureCallbackBridge(unsigned int p)
{
    if (p) reinterpret_cast<LoadingControllerScreen*>(static_cast<std::uintptr_t>(p))->FinishLoadingControllerTextureCallback(0);
}

void LoadingControllerScreen::PrepToShowControllerConfig()
{
    WhichControllerTexture=0;
    FEngSetTextureHash(FEngFindImage(GetPackageName(),static_cast<int>(FE_KEY_CONTROLS_IMAGE)),0);
    unsigned int hash=WhichControllerTexture;
    eLoadStreamingTexture(&hash,1,FinishLoadingControllerTextureCallbackBridge,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

void LoadingControllerScreen::ClearLoadedControllerTexture()
{
    if (WhichControllerTexture) { unsigned int hash=WhichControllerTexture;eUnloadStreamingTexture(&hash,1); }
}

void LoadingControllerScreen::NotifyLoadingFinished()
{
    LoadingFinished=1;gLoadingScreenActivity=true;
}

void LoadingControllerScreen::NotificationMessage(unsigned int msg ,FEObject* obj ,unsigned int p1 ,unsigned int p2 )
{

}

void LoadingControllerScreen::InitLoadingControllerScreen()
{
    mLoadingControllerScreenPtr=bMalloc(56,0);
}

void LoadingControllerScreen::CloseLoadingControllerScreen()
{
    bFree(mLoadingControllerScreenPtr);mLoadingControllerScreenPtr=0;
}

void LoadingControllerScreen::SetupControllerConfig()
{
    if (!FEDatabase->IsCareerMode()) cFEng::Get()->QueuePackageMessage(FE_KEY_QUICKRACE,GetPackageName(),0);
    int config=static_cast<int>(FEDatabase->GetPlayerSettings(0)->Config);
    char buffer[32];
    for (int i=0;i<17;++i) {
        FEngSNPrintf(buffer,32,"CButton_%d",i+1);unsigned int objectHash=FEHashUpper(buffer);
        FEngSNPrintf(buffer,32,"BUTTON_%d",i+1);unsigned int imageHash=FEHashUpper(buffer);
        unsigned int buttonHash=Button_Action_Hashes_PC[i][config];
        FEObject* feObject=FEngFindObject(GetPackageName(),objectHash);
        if (buttonHash) {
            FEngSetVisible(feObject);FEngSetLanguageHash(GetPackageName(),objectHash,buttonHash);
            FEngSetVisible(FEngFindObject(GetPackageName(),imageHash));
        } else {
            FEngSetInvisible(feObject);FEngSetInvisible(FEngFindObject(GetPackageName(),imageHash));
        }
    }
    if (FEDatabase->GetPlayerSettings(0)->DriveWithAnalog)
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_CONTROL_DPAD),FE_KEY_DPAD);
    else FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_KEY_CONTROL_DPAD),FE_KEY_LEFT_ANALOG);
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_CONTROL_SECONDARY_LABEL));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_CONTROL_AUXILIARY_LABEL));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_CONTROL_TERTIARY_LABEL));
}

#include "../../FEPackageManager.hpp"

const char* pcLoadingScreenPackageName="PC_Loading.fng";
#pragma bss_seg(".bss$495")
bool gLoadingScreenActivity;
#pragma bss_seg(MW_ZERO_SECTION)

class PcLoadingScreen : public MenuScreen
{
public:
    int loadingFinished;
};

void PcFinishLoadingScreen()
{
    MenuScreen* screen=FEngFindScreen(pcLoadingScreenPackageName);
    if(screen)
    {
        static_cast<PcLoadingScreen*>(screen)->loadingFinished=1;
        gLoadingScreenActivity=true;
    }
}
