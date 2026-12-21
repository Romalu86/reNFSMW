#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "uiRepSheetRivalFlow.hpp"
// Original CPP-local type. Native0x70: MenuScreen2C, three image pointers, streamer38.
class uiSafehouseRegionUnlock : public MenuScreen
{
public:
    uiSafehouseRegionUnlock(ScreenConstructorData*);~uiSafehouseRegionUnlock() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup();FEImage *pRivalImg,*pTagImg,*pBGImg;uiRepSheetRivalStreamer RivalStreamer;
};


uiSafehouseRegionUnlock::uiSafehouseRegionUnlock(ScreenConstructorData* sd)
:MenuScreen(sd),RivalStreamer(sd->PackageFilename,false)
{ Setup(); }


uiSafehouseRegionUnlock::~uiSafehouseRegionUnlock() {}


void uiSafehouseRegionUnlock::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{ if(msg==0x406415E3u)uiRepSheetRivalFlow::mInstance->Next(); }

// PC 005484B0; exact image hashes, two language cases and repeated bin read.
void uiSafehouseRegionUnlock::Setup()
{
    pRivalImg = FEngResolvePackageImage(GetPackageName(), 0xC1F62308);
    pTagImg = FEngResolvePackageImage(GetPackageName(), 0xF5A2A087);
    pBGImg = FEngResolvePackageImage(GetPackageName(), 0x2CBE1DD0);
    int cur_stage = FEDatabase->GetCareerSettings()->CurrentBin + 1;
    if (cur_stage == 13)
        FEngSetLanguageHash(GetPackageName(), 0xD6C0E097, 0x29E4B193);
    else if (cur_stage == 9)
        FEngSetLanguageHash(GetPackageName(), 0xD6C0E097, 0x2B0BCA2D);
    RivalStreamer.Init(FEDatabase->GetCareerSettings()->CurrentBin + 1, pRivalImg, pTagImg, pBGImg);
}
