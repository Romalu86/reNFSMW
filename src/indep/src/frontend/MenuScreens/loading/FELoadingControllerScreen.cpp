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
extern bool gLoadingScreenActivity; // Same registered native byte988E1D.
#pragma bss_seg(".bss$229")
void* LoadingControllerScreen::mLoadingControllerScreenPtr;
#pragma bss_seg(MW_ZERO_SECTION)
void FinishLoadingControllerTextureCallbackBridge(unsigned int);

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
    FEngSetScript(GetPackageName(),0x3248E720u,0x001CA7C0u,true);
}

void LoadingControllerScreen::HideControllerConfig()
{
    FEngSetScript(GetPackageName(),0x3248E720u,0x0016A259u,true);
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
    FEngSetTextureHash(FEngFindImage(GetPackageName(),static_cast<int>(0x922A39C4u)),0);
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
    if (!FEDatabase->IsCareerMode()) cFEng::Get()->QueuePackageMessage(0xDE511657u,GetPackageName(),0);
    int config=static_cast<int>(FEDatabase->GetPlayerSettings(0)->Config);
    char buffer[32];
    for (int i=0;i<17;++i) {
        FEngSNPrintf(buffer,32,"CButton_%d",i+1);unsigned int objectHash=FEHashUpper(buffer);
        FEngSNPrintf(buffer,32,"BUTTON_%d",i+1);unsigned int imageHash=FEHashUpper(buffer);
        unsigned int buttonHash=Button_Action_Hashes_PC[i][config];
        FEObject* object=FEngFindObject(GetPackageName(),objectHash);
        if (buttonHash) {
            FEngSetVisible(object);FEngSetLanguageHash(GetPackageName(),objectHash,buttonHash);
            FEngSetVisible(FEngFindObject(GetPackageName(),imageHash));
        } else {
            FEngSetInvisible(object);FEngSetInvisible(FEngFindObject(GetPackageName(),imageHash));
        }
    }
    if (FEDatabase->GetPlayerSettings(0)->DriveWithAnalog)
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0x4592229Cu),0x00148E38u);
    else FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x4592229Cu),0x0B30961Bu);
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x0F274B86u));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x673D77BCu));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x351AE442u));
}

#include "../../FEPackageManager.hpp"

// The PC loading package name is a distinct global from LoadingBootName.
const char* pcLoadingScreenPackageName="PC_Loading.fng"; //008F7EEC.
#pragma bss_seg(".bss$495")
bool gLoadingScreenActivity; // Existing shared binding00988E1D.
#pragma bss_seg(MW_ZERO_SECTION)

// Only the observed MenuScreen prefix and native DWORD+2C are described.
// This provisional PC screen is never allocated or copied here; unknown tail,
// exact original class name and lifecycle remain open.
class PcLoadingScreen : public MenuScreen
{
public:
    int loadingFinished;
};

// Native00597D80..00597DAB, actually called by the inactivity routine.
void PcFinishLoadingScreen()
{
    MenuScreen* screen=FEngFindScreen(pcLoadingScreenPackageName);
    if(screen)
    {
        static_cast<PcLoadingScreen*>(screen)->loadingFinished=1;
        gLoadingScreenActivity=true;
    }
}
