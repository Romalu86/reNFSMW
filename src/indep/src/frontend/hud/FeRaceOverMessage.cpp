#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRaceOverMessage.hpp"

// PC 0059E0F0 | PS2 __15RaceOverMessagePQ33UTL3COM6ObjectPCci
RaceOverMessage::RaceOverMessage(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,4ULL), IRaceOverMessage(owner), bShowMessage(false), bShowTotalledMessage(false) {}

// PC 00568320 | PS2 DismissRaceOverMessage__15RaceOverMessage
void RaceOverMessage::DismissRaceOverMessage()
{ bShowMessage=false; bShowTotalledMessage=false; }

#include "../../interfaces/simentities/IPlayer.h"
#include "../../camera/CameraMover.hpp"
#include "../../ecstasy/Ecstasy.hpp"
char* GetTranslatedString(int);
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
    if (message) message->RequestGenericMessage(GetTranslatedString(0x4BA0D22F), false,
        0x8AB83EDBu, 0, 0, GenericMessage_Priority_1);
}

#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Misc/Timer.hpp"
#include "../../../bware/inc/bware.hpp"
void EUnPause_MakeEvent_Callback(const void*);

static const unsigned int RaceOverFinishStrings[] = {
    0x00000000u, 0xE815BC6Du, 0xC9A64EFBu, 0x443FAB5Au, 0xAC122037u,
    0x4342D430u, 0x442E5F4Fu, 0xFFC2867Cu, 0xEAC720D3u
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
        if (message) message->RequestGenericMessage(GetTranslatedString(0x7449D26D), false,
            0x8AB83EDBu, 0, 0, GenericMessage_Priority_1);
    }
    else if (racer->GetIsTotalled())
    {
        IGenericMessage* message = player->GetHud()->PcQueryInterface<IGenericMessage>();
        if (message) message->RequestGenericMessage(GetTranslatedString(0x4BA0D22F), false,
            0x8AB83EDBu, 0, 0, GenericMessage_Priority_1);
    }
    else if (racer->GetIsKnockedOut())
    {
        const char* result = GetTranslatedString(0x1B59940C);
        const char* title = GetTranslatedString(0x82E4DAFD);
        char text[64];
        bSNPrintf(text, 64, "%s\n%s", title, result);
        ShowMessage::Apply(player, text, 0x8AB83EDBu);
    }
    else if (timeLimit > 0.0f && raceTime > timeLimit && !pointsRace && !challengeComplete)
        ShowMessage::Apply(player, GetTranslatedString(0x556ED1B2), 0x9D73BC15u);
    else if (GRaceStatus::IsChallengeRace() && !racer->GetChallengeComplete())
    {
        const char* result = GetTranslatedString(0xF8ED7926);
        const char* title = GetTranslatedString(0x82E4DAFD);
        char text[64];
        bSNPrintf(text, 64, "%s\n%s", title, result);
        ShowMessage::Apply(player, text, 0x8AB83EDBu);
    }
    else
    {
        char time[16], timeDescription[32], text[64];
        Timer(raceTime).PrintToString(time, 4);
        int racerCount = GRaceStatus::Get().GetRacerCount();
        int rank = racer->GetRanking();
        unsigned int resultHash = rank > 1 && rank == racerCount ? 0xEAC720D3u : RaceOverFinishStrings[rank];
        bSNPrintf(timeDescription, 32, GetTranslatedString(0xC2878EBC), time);
        bSNPrintf(text, 64, "%s\n%s", GetTranslatedString(resultHash), timeDescription);
        ShowMessage::Apply(player, text, 0x8AB83EDBu);
    }
    if (cFEng::Get()->IsPackagePushed("Pause_Main.fng")) EUnPause_MakeEvent_Callback(0);
}
