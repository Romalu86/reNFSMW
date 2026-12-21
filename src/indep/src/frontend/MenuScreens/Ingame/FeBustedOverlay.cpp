#include "FeBustedOverlay.hpp"


BustedOverlayScreen::~BustedOverlayScreen() {}

#include "FEPkg_PostRace.hpp"
#include "../../../interfaces/simactivities/INIS.h"
#include "../../../Gameplay/GInfractionManager.h"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../misc/Timer.hpp"
char* GetLocalizedString(unsigned int);

BustedOverlayScreen::BustedOverlayScreen(ScreenConstructorData* sd) : MenuScreen(sd)
{
    INIS* nis = INIS::Get();
    if (!nis) return;
    if (nis->GetType() == CAnimChooser::Arrest)
    {
        PursuitData& pursuit = PostRacePursuitScreen::GetPursuitData();
        unsigned int languageHashToUse = 0x626AC043u;
        if (pursuit.mNumRoadblocksDodged > 1)
            languageHashToUse = pursuit.mNumSpikeStripsDodged <= 1 ? 0x626AC042u : 0x626AC045u;
        else if (pursuit.mNumCopsDestroyed > 1) languageHashToUse = 0x626AC044u;
        else if (pursuit.mCostToStateAchieved > 10000) languageHashToUse = 0x626AC046u;
        char finishTimerString[32];
        Timer finishTimer(pursuit.mPursuitLength);
        finishTimer.PrintToString(finishTimerString, 0);
        if (languageHashToUse == 0x626AC042u)
        {
            FEPrintf(GetPackageName(), 0xF1ED545A, GetLocalizedString(languageHashToUse),
                pursuit.mNumCopsDamaged, pursuit.mNumCopsDestroyed, pursuit.mNumRoadblocksDodged,
                pursuit.mCostToStateAchieved, finishTimerString);
        }
        else
        {
            unsigned int infractions = GInfractionManager::Get().GetNumInfractions();
            const char* format = GetLocalizedString(languageHashToUse);
            switch (languageHashToUse)
            {
                case 0x626AC043u:
                    FEPrintf(GetPackageName(), 0xF1ED545A, format, finishTimerString, infractions); break;
                case 0x626AC044u:
                    FEPrintf(GetPackageName(), 0xF1ED545A, format, finishTimerString,
                        pursuit.mNumCopsDamaged, pursuit.mNumCopsDestroyed, infractions); break;
                case 0x626AC045u:
                    FEPrintf(GetPackageName(), 0xF1ED545A, format, finishTimerString,
                        pursuit.mNumSpikeStripsDodged, pursuit.mNumRoadblocksDodged, infractions); break;
                case 0x626AC046u:
                    FEPrintf(GetPackageName(), 0xF1ED545A, format, finishTimerString,
                        pursuit.mCostToStateAchieved, infractions); break;
            }
        }
    }
    else if (INIS::Get()->GetType() == CAnimChooser::Intro)
        FEngSetLanguageHash(GetPackageName(), 0xF1ED545Au, 0x626AC047u);
}
