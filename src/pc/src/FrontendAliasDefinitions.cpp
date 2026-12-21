#include "../../indep/src/Main/Event.h"
#include "../../indep/src/frontend/FEManager.hpp"
#include "../../indep/src/frontend/fenginterfaces/FEngInterface.hpp"
#include "../../indep/src/frontend/database/FEDatabase.hpp"
#include "../../indep/src/frontend/MenuScreens/Memcard/uiMemcardBase.hpp"
#include "../../indep/src/Generated/Messages/MControlPathfinder.h"
#include "../../indep/src/misc/GameFlow.hpp"
#include "../../indep/src/frontend/movieplayer/MoviePlayer.hpp"
#include "../../indep/src/frontend/MenuScreens/safehouse/Customize/CustomizeManager.hpp"

// These original named definitions use their own /Oa compiler context.
// Other translation units keep their original options and inline contexts.

EQuitToFE::EQuitToFE(eGarageType pGarageType,const char* pFirstScreenName)
    : Event(16),fGarageType(pGarageType),fFirstScreenName(pFirstScreenName)
{
    new (static_cast<int>(sizeof(EFadeScreenOn))) EFadeScreenOn(false);
}

void UIMemcardBase::PopChild()
{
    if(m_pChild && FEngPackageIsPushed(cFEng::Get(), "MC_List.fng")) cFEng::Get()->QueuePackagePop(1);
    m_pChild=0;
}

void FEManager::SetEATraxSecondButton()
{
    if (gMoviePlayer && gMoviePlayer->IsMoviePlaying())
        return;
    if (!FEngPackageIsPushed(cFEng::Get(), "EA_Trax_Jukebox.fng") && TheGameFlowManager.IsInFrontend())
        MControlPathfinder(true, 0xFFFFFFFF, 0, 0).Send(UCrc32("Pathfinder5"));
}

int CarCustomizeManager::GetInstalledPerfPkg(Physics::Upgrades::Type type)
{
    return FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(TuningCar->Customization)->GetInstalledPhysics()->Part[type];
}

void CarCustomizeManager::InstallPart(int slot,CarPart* part)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    unsigned char handle=TuningCar->Customization;
    FECustomizationRecord* record=stable->GetCustomizationRecordByHandle(handle);
    record->SetInstalledPart(slot,part);PreviewPart(slot,part);
}
