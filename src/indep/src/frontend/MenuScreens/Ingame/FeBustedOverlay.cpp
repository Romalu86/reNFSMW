#include "../../../Identifiers/MenuObjects.hpp"
#include "../../../Identifiers/MenuText.hpp"
#include "FeBustedOverlay.hpp"

BustedOverlayScreen::~BustedOverlayScreen() {}

#include "FEPkg_PostRace.hpp"
#include "../../../interfaces/simactivities/INIS.h"
#include "../../../Gameplay/GInfractionManager.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../misc/Timer.hpp"
char* GetLocalizedString(unsigned int string_label);

BustedOverlayScreen::BustedOverlayScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    INIS* nis = INIS::Get();
    if (!nis) return;
    if (nis->GetType() == CAnimChooser::Arrest)
    {
        PursuitData& pursuit = PostRacePursuitScreen::GetPursuitData();
        unsigned int languageHashToUse = FE_TEXT_EXCESSIVE_SPEEDING_REPORT;
        if (pursuit.mNumRoadblocksDodged > 1)
            languageHashToUse = pursuit.mNumSpikeStripsDodged <= 1 ? FE_TEXT_SPEEDING_REPORT : FE_TEXT_SPIKE_STRIP_REPORT;
        else if (pursuit.mNumCopsDestroyed > 1) languageHashToUse = FE_TEXT_DANGEROUS_DRIVING_REPORT;
        else if (pursuit.mCostToStateAchieved > 10000) languageHashToUse = FE_TEXT_RECKLESS_DRIVING_REPORT;
        char finishTimerString[32];
        Timer finishTimer(pursuit.mPursuitLength);
        finishTimer.PrintToString(finishTimerString, 0);
        if (languageHashToUse == FE_TEXT_SPEEDING_REPORT)
        {
            FEPrintf(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT, GetLocalizedString(languageHashToUse),
                pursuit.mNumCopsDamaged, pursuit.mNumCopsDestroyed, pursuit.mNumRoadblocksDodged,
                pursuit.mCostToStateAchieved, finishTimerString);
        }
        else
        {
            unsigned int infractions = GInfractionManager::Get().GetNumInfractions();
            const char* format = GetLocalizedString(languageHashToUse);
            switch (languageHashToUse)
            {
                case FE_TEXT_EXCESSIVE_SPEEDING_REPORT:
                    FEPrintf(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT, format, finishTimerString, infractions); break;
                case FE_TEXT_DANGEROUS_DRIVING_REPORT:
                    FEPrintf(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT, format, finishTimerString,
                        pursuit.mNumCopsDamaged, pursuit.mNumCopsDestroyed, infractions); break;
                case FE_TEXT_SPIKE_STRIP_REPORT:
                    FEPrintf(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT, format, finishTimerString,
                        pursuit.mNumSpikeStripsDodged, pursuit.mNumRoadblocksDodged, infractions); break;
                case FE_TEXT_RECKLESS_DRIVING_REPORT:
                    FEPrintf(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT, format, finishTimerString,
                        pursuit.mCostToStateAchieved, infractions); break;
            }
        }
    }
    else if (INIS::Get()->GetType() == CAnimChooser::Intro)
        FEngSetLanguageHash(GetPackageName(), FE_KEY_BUSTED_OVERLAY_TEXT_UINT, FE_TEXT_ROCKPORT_PURSUIT_REPORT);
}
