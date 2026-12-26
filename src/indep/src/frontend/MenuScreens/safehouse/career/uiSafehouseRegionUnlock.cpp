#include "../../../../Identifiers/Menus.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "uiRepSheetRivalFlow.hpp"

class uiSafehouseRegionUnlock : public MenuScreen
{
public:
    uiSafehouseRegionUnlock(ScreenConstructorData* sd);~uiSafehouseRegionUnlock() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();FEImage *pRivalImg,*pTagImg,*pBGImg;uiRepSheetRivalStreamer RivalStreamer;
};

uiSafehouseRegionUnlock::uiSafehouseRegionUnlock(ScreenConstructorData* sd)
:MenuScreen(sd),RivalStreamer(sd->PackageFilename,false)
{ Setup(); }

uiSafehouseRegionUnlock::~uiSafehouseRegionUnlock() {}

void uiSafehouseRegionUnlock::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{ if(msg==FE_MSG_PAD_ACCEPT)uiRepSheetRivalFlow::mInstance->Next(); }

void uiSafehouseRegionUnlock::Setup()
{
    pRivalImg = FEngResolvePackageImage(GetPackageName(), FE_KEY_RIVAL_IMAGE_NATIVE);
    pTagImg = FEngResolvePackageImage(GetPackageName(), FE_KEY_RIVAL_TAG_NATIVE);
    pBGImg = FEngResolvePackageImage(GetPackageName(), FE_KEY_RIVAL_BACKGROUND_INT);
    int cur_stage = FEDatabase->GetCareerSettings()->CurrentBin + 1;
    if (cur_stage == 13)
        FEngSetLanguageHash(GetPackageName(), FE_KEY_MARKER_RIVAL_DESCRIPTION, FE_TEXT_CAMDEN_BEACH_UNLOCKED);
    else if (cur_stage == 9)
        FEngSetLanguageHash(GetPackageName(), FE_KEY_MARKER_RIVAL_DESCRIPTION, FE_TEXT_ROCKPORT_UNLOCKED);
    RivalStreamer.Init(FEDatabase->GetCareerSettings()->CurrentBin + 1, pRivalImg, pTagImg, pBGImg);
}
