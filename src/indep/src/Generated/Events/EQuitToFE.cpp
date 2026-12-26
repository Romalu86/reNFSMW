#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../../Main/Event.h"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GManager.h"
#include "../../misc/gameflow.hpp"
#include "../../../bware/inc/bware.hpp"
extern int iCurrentViewBin;
const char* PcGetAnyMoviePackage();
extern unsigned int pcEndGameScreenIndex;
void DismissChyron();
#include "../../Main/Event.h"
#include "../../frontend/FEManager.hpp"

const char* EQuitToFE::GetEventName() const { return "EQuitToFE"; }

void EQuitToFE_MakeEvent_Callback(const void* staticData)
{
    const EQuitToFE::StaticData* data=static_cast<const EQuitToFE::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EQuitToFE))) EQuitToFE(data->fGarageType,data->fFirstScreenName);
}

#pragma optimize("w", on)
EQuitToFE::~EQuitToFE()
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING) return;
    const bool lan=FEDatabase->IsLANMode();
    FEManager::Get()->SetGarageType(fGarageType);
    if (fGarageType==GARAGETYPE_CUSTOMIZATION_SHOP) FEDatabase->SetGameMode(eFE_GAME_MODE_CUSTOMIZE);
    switch (static_cast<int>(GRaceStatus::Get().GetRaceContext()))
    {
    case 2:
        FEDatabase->ResetGameMode();
        FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
        if (bStrICmp(fFirstScreenName,"SafeHouseRivalChallenge.fng")==0
            || bStrICmp(fFirstScreenName,PcGetAnyMoviePackage())==0)
            FEDatabase->SetGameMode(eFE_GAME_MODE_POST_RIVAL);
        else if (fGarageType==GARAGETYPE_CAR_LOT)
        {
            FEDatabase->SetGameMode(eFE_GAME_MODE_CAR_LOT);
            FEManager::Get()->SetFirstScreen("Car_Select.fng",0);
        }
        else
        {
            GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
            bool careerManager=false;
            if (parameters)
            {
                if (parameters->GetIsDDayRace()) careerManager=true;
                else if (FEDatabase->IsFinalEpicChase())
                {
                    if (!GRaceDatabase::Get().CheckRaceScoreFlags(parameters->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer))
                        careerManager=true;
                    else
                    {
                        FEDatabase->GetCareerSettings()->SpecialFlags|=CAREER_SPECIAL_FLAG_END_GAME_TRANSITION;
                        FEDatabase->SetGameMode(static_cast<eFEGameModes>(FRONTEND_MODE_KEY_CAREER_END_GAME));
                        FEManager::Get()->SetGarageType(GARAGETYPE_CAREER_SAFEHOUSE);
                        pcEndGameScreenIndex=0;
                        FEManager::Get()->SetFirstScreen("GameWon.fng",0);
                    }
                }
                else
                {
                    iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
                    FEManager::Get()->SetFirstScreen("SafeHouseRaceSheet.fng",0);
                }
            }
            else
            {
                careerManager=FEDatabase->GetCareerSettings()->CurrentBin==16;
                if (!careerManager) FEManager::Get()->SetFirstScreen("MainMenu_Sub.fng",0);
            }
            if (careerManager)
            {
                FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER);
                FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
                FEManager::Get()->SetGarageType(GARAGETYPE_MAIN_FE);
                FEManager::Get()->SetFirstScreen("MainMenu_Sub.fng",0);
            }
        }
        if (fGarageType==GARAGETYPE_CAREER_SAFEHOUSE && !GRaceStatus::Get().GetRaceParameters())
            GManager::Get().useAlternateFreeRoamStartMarker=true;
        break;
    case 1:
        FEDatabase->SetGameMode(lan?eFE_GAME_MODE_LAN:eFE_GAME_MODE_ONLINE);
        FEManager::Get()->ExitOnlineGameplayBasedOnConnection();
        break;
    case 0:
        if (FEDatabase->IsChallengeMode()) FEManager::Get()->SetFirstScreen("MainMenu.fng",0);
        else
        {
            FEDatabase->ResetGameMode();
            FEDatabase->SetGameMode(eFE_GAME_MODE_QUICK_RACE);
            FEManager::Get()->SetFirstScreen("MainMenu_Sub.fng",0);
        }
        break;
    default:
        FEManager::Get()->SetFirstScreen("MainMenu.fng",0);
        break;
    }
    if (fFirstScreenName) FEManager::Get()->SetFirstScreen(fFirstScreenName,0);
    DismissChyron();
    if (cFEng::Get()->IsPackagePushed("FadeScreen.fng")) cFEng::Get()->PopNoControlPackage("FadeScreen.fng");
    if (cFEng::Get()->IsPackagePushed("Pause_Main.fng"))
        FEDatabase->NotifyExitRaceToFrontend(static_cast<eExitRacePlaces>(0));
    TheGameFlowManager.UnloadTrack();
    FEDatabase->SetPlayersJoystickPort(1,-1);
}
#pragma optimize("", on)
