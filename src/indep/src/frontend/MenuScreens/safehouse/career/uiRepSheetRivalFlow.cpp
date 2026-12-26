#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/Events.hpp"
#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../FECarViewer.hpp"
#include "uiRepSheetRivalFlow.hpp"
#pragma bss_seg(".bss$199")
uiRepSheetRivalFlow* uiRepSheetRivalFlow::mInstance;
#pragma bss_seg(MW_ZERO_SECTION)
uiRepSheetRivalFlow::uiRepSheetRivalFlow() : mStage(-1)
{
}
void uiRepSheetRivalFlow::Destroy()
{
    delete mInstance;mInstance=0;
}

uiRepSheetRivalFlow* uiRepSheetRivalFlow::Get()
{
    return mInstance;
}


#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../MemoryCard/MemoryCard.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../../Generated/Messages/MFlowReadyForOutro.h"
#include "../../../../Main/Event.h"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../../bware/inc/bware.hpp"
class RideInfo;class GarageMainScreen;


#include "../../../SubTitle.hpp"
#include "../../common/FEAnyMovieScreen.hpp"
#include "../../../../ecstasy/Ecstasy.hpp"

const char* PcGetAnyMoviePackage();
#include "../../../RaceStarter.hpp"

static const char* const pcRepSheetFlowPackages[8]={"SafeHouseRivalChallenge.fng","SafeHouseMarkers.fng","SafeHouseRegionUnlock.fng","MC_Main.fng","SafeHouseRivalBio.fng","","","SafeHouseReputationOverview.fng"};

void uiRepSheetRivalFlow::Init()
{
    mInstance=::new (__FILE__,__LINE__) uiRepSheetRivalFlow();
}

void uiRepSheetRivalFlow::Next()
{
    mStage=static_cast<int>(static_cast<unsigned int>(mStage)+1u);
    if (mStage==5)
    {
        char movie[64];
        bSNPrintf(movie,64,"blacklist_%02d",FEDatabase->GetCareerSettings()->CurrentBin);
        bStrNCpy(FEAnyMovieScreen::MovieFilename, movie, 64);
        const char* package = eIsWidescreen() ? "WS_FEAnyMovie.fng" : "FEAnyMovie.fng";
        cFEng::Get()->QueuePackageSwitch(package,0,0,false);
        return;
    }
    if (mStage==6)
    {
        CareerSettings* career=FEDatabase->GetCareerSettings();
        if (career->CurrentBin==15)
        {
            FEDatabase->ClearGameMode(eFE_GAME_MODE_POST_RIVAL);
            FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
            CarViewer::ShowAllCars();
            FEDatabase->GetCareerSettings()->SetHasDoneCareerIntro();
            cFEng::Get()->QueuePackagePop(-1);
            cFEng::Get()->QueuePackagePush("SafeHouseReputationOverview.fng",0,0,false);
            mStage=-1;
            return;
        }
        if ((career->SpecialFlags&CS_HAS_RAP_SHEET_UINT)==0 && career->CurrentBin==13)
        {
            mStage=5;
            FEDatabase->GetCareerSettings()->SpecialFlags|=CS_HAS_RAP_SHEET_UINT;
            FEAnyMovieScreen::SetMovieName("storyfmv_rap30");
            cFEng* feng=cFEng::Get();
            const char* package=PcGetAnyMoviePackage();
            feng->QueuePackageSwitch(package,0,0,false);
        }
        else RaceStarter::StartCareerFreeRoam();
        return;
    }
    if (mStage==7)
    {
        MFlowReadyForOutro().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        new ERaceSheetOn(0);
        FEDatabase->ClearGameMode(eFE_GAME_MODE_POST_RIVAL);
        mStage=-1;
        return;
    }
    if (mStage==2)
    {
        int next_bin=FEDatabase->GetCareerSettings()->CurrentBin+1;
        if (next_bin!=9 && next_bin!=13) { Next();return; }
        cFEng::Get()->QueuePackageSwitch(pcRepSheetFlowPackages[2],0,0,false);
        return;
    }
    if (mStage==3)
    {
        if (!MemoryCard::GetInstance()->ShouldDoAutoSave(false)) { Next();return; }
        MemcardEnter(0,pcRepSheetFlowPackages[mStage+1],FE_CARD_OPERATION_AUTO_SAVE_RIVAL,0,0,0,0);
        return;
    }
    cFEng::Get()->QueuePackageSwitch(pcRepSheetFlowPackages[mStage],0,0,false);
}
