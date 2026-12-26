#include "../../Identifiers/MenuFlags.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../Identifiers/MenuText.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRaceOverMessage.hpp"

RaceOverMessage::RaceOverMessage(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,4ULL), IRaceOverMessage(owner), bShowMessage(false), bShowTotalledMessage(false) {}

void RaceOverMessage::DismissRaceOverMessage()
{ bShowMessage=false; bShowTotalledMessage=false; }

#include "../../interfaces/simentities/IPlayer.h"
#include "../../camera/CameraMover.hpp"
#include "../../ecstasy/Ecstasy.hpp"
char* GetTranslatedString(int label_hash);
void RaceOverMessage::Update(IPlayer* player)
{
    if (!bShowTotalledMessage) return;
    eView* view = eGetView(player->GetRenderPort(), false);
    if (!view) return;
    CameraMover* mover = view->GetCameraMover();
    if (!mover || mover->GetType() != CM_DRIVE_CUBIC) return;
    bShowTotalledMessage = false;
    IGenericMessage* message;
    player->GetHud()->PcQueryInterface(&message);
    if (message) message->RequestGenericMessage(GetTranslatedString(FE_TEXT_TOTALED), false,
        FE_KEY_ZOOM_IN, 0, 0, GenericMessage_Priority_1);
}

#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Misc/Timer.hpp"
#include "../../../bware/inc/bware.hpp"
void EUnPause_MakeEvent_Callback(const void* staticData);

static const unsigned int RaceOverFinishStrings[] = {
    FE_NO_FINISH_STRING, FE_TEXT_WINNER, FE_TEXT_FINISHED_SECOND, FE_TEXT_FINISHED_THIRD, FE_TEXT_FINISHED_FOURTH,
    FE_TEXT_FINISHED_FIFTH, FE_TEXT_FINISHED_SIXTH, FE_TEXT_FINISHED_SEVENTH, FE_TEXT_WERE_LAST
};

void RaceOverMessage::RequestRaceOverMessage(IPlayer* player)
{
    bShowMessage = true;
    GRacerInfo* racer = GRaceStatus::Get().GetRacerInfo(player->GetSimable());
    float raceTime = racer->GetRaceTime();
    float timeLimit = GRaceStatus::Get().GetRaceParameters()->GetTimeLimit();
    bool pointsRace = GRaceStatus::Get().GetRaceParameters()->GetRankPlayersByPoints();
    IVehicle* vehicle = racer->GetSimable()->PcQueryInterface<IVehicle>();
    bool destroyed = vehicle && vehicle->IsDestroyed();
    GRaceParameters* parameters = GRaceStatus::Exists() ? GRaceStatus::Get().GetRaceParameters() : 0;
    bool challengeComplete = parameters && static_cast<int>(parameters->GetRaceType()) == 8 && racer->GetChallengeComplete();
    struct ShowMessage { static void Apply(IPlayer* player, const char* text, unsigned int script) {
        IGenericMessage* message = player->GetHud()->PcQueryInterface<IGenericMessage>();
        if (message) message->RequestGenericMessage(text, false, script, 0, 0, GenericMessage_Priority_1);
    } };
    if (destroyed)
        bShowTotalledMessage = true;
    else if (racer->GetIsEngineBlown())
    {
        IGenericMessage* message = player->GetHud()->PcQueryInterface<IGenericMessage>();
        if (message) message->RequestGenericMessage(GetTranslatedString(FE_TEXT_BLOWN_ENGINE), false,
            FE_KEY_ZOOM_IN, 0, 0, GenericMessage_Priority_1);
    }
    else if (racer->GetIsTotalled())
    {
        IGenericMessage* message = player->GetHud()->PcQueryInterface<IGenericMessage>();
        if (message) message->RequestGenericMessage(GetTranslatedString(FE_TEXT_TOTALED), false,
            FE_KEY_ZOOM_IN, 0, 0, GenericMessage_Priority_1);
    }
    else if (racer->GetIsKnockedOut())
    {
        const char* result = GetTranslatedString(FE_TEXT_WERE_KNOCKED_OUT);
        const char* title = GetTranslatedString(FE_TEXT_LOST);
        char text[64];
        bSNPrintf(text, 64, "%s\n%s", title, result);
        ShowMessage::Apply(player, text, FE_KEY_ZOOM_IN);
    }
    else if (timeLimit > 0.0f && raceTime > timeLimit && !pointsRace && !challengeComplete)
        ShowMessage::Apply(player, GetTranslatedString(FE_TEXT_TIME_UP), FE_KEY_PURSUIT_SUMMARY_MESSAGE);
    else if (GRaceStatus::IsChallengeRace() && !racer->GetChallengeComplete())
    {
        const char* result = GetTranslatedString(FE_TEXT_CHALLENGE_INCOMPLETE);
        const char* title = GetTranslatedString(FE_TEXT_LOST);
        char text[64];
        bSNPrintf(text, 64, "%s\n%s", title, result);
        ShowMessage::Apply(player, text, FE_KEY_ZOOM_IN);
    }
    else
    {
        char time[16], timeDescription[32], text[64];
        Timer(raceTime).PrintToString(time, 4);
        int racerCount = GRaceStatus::Get().GetRacerCount();
        int rank = racer->GetRanking();
        unsigned int resultHash = rank > 1 && rank == racerCount ? FE_TEXT_WERE_LAST : RaceOverFinishStrings[rank];
        bSNPrintf(timeDescription, 32, GetTranslatedString(FE_TEXT_YOUR_TIME), time);
        bSNPrintf(text, 64, "%s\n%s", GetTranslatedString(resultHash), timeDescription);
        ShowMessage::Apply(player, text, FE_KEY_ZOOM_IN);
    }
    if (cFEng::Get()->IsPackagePushed("Pause_Main.fng")) EUnPause_MakeEvent_Callback(0);
}
