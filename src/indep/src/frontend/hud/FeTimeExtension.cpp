#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTimeExtension.hpp"

// PC 005A0060 | PS2 __13TimeExtensionPQ33UTL3COM6ObjectPCci
TimeExtension::TimeExtension(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x02000000ULL), ITimeExtension(owner), mPlayerLapTime(0.0f), mTimeToShow(0.0f), mScriptHash(0) {}

#include "../../interfaces/simentities/IPlayer.h"
void TimeExtension::RequestTimeExtensionMessage(IPlayer* player, float time)
{
    IGenericMessage* message;
    player->GetHud()->PcQueryInterface<IGenericMessage>(&message);
    if (message && message->IsGenericMessageShowing())
        message->RequestGenericMessageZoomOut(0xE1C034FCu);
    mTimeToShow = time;
    mScriptHash = 0;
}

#include "../../Gameplay/GRaceStatus.h"
#include "../../../bware/inc/bware.hpp"
char* GetTranslatedString(int);

void TimeExtension::Update(IPlayer* player)
{
    GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
    if (!parameters || parameters->GetRaceType() != 4) return;
    char timeText[16], displayText[64];
    if (mTimeToShow > 0.0f)
    {
        IGenericMessage* message;
        player->GetHud()->PcQueryInterface(&message);
        if (!message || message->IsGenericMessageShowing()) return;
        mTimerTimeExtension = WorldTimer;
        Timer time(static_cast<int>(static_cast<long long>(
            (static_cast<float>(GRaceStatus::Get().GetRaceTimeRemaining()) - mTimeToShow) * 4000.0f + 0.5f)));
        time.PrintToString(timeText, 4);
        bSNPrintf(displayText, 64, "%s\n+%s", GetTranslatedString(0x1C074E14), timeText);
        message->RequestGenericMessage(displayText, false, 0x8AB83EDBu,
            bStringHash("TIMER_ICON"), 0x609F6B15u, GenericMessage_Priority_3);
        mTimeToShow = 0.0f;
        return;
    }
    Timer now = WorldTimer;
    if (mTimerTimeExtension.IsSet() &&
        static_cast<float>(static_cast<int>(static_cast<unsigned int>(now.GetPackedTime()) -
            static_cast<unsigned int>(mTimerTimeExtension.GetPackedTime()))) * 0.00025000001187436282634735107421875f >= 2.0f)
    {
        mTimerTimeExtension.ResetLow();
        mTimerNextTollbooth = WorldTimer;
        return;
    }
    if (!(mPlayerLapTime > 0.0f)) return;
    if (mPlayerLapTime > 10.0f && (static_cast<unsigned int>(mScriptHash) == 0x821E6378u ||
                                 static_cast<unsigned int>(mScriptHash) == 0x4F79CBA2u))
    {
        mScriptHash = 0;
        now = WorldTimer;
    }
    if (mPlayerLapTime <= 10.0f)
    {
        Timer time(static_cast<int>(static_cast<long long>(static_cast<float>(mPlayerLapTime) * 4000.0f + 0.5f)));
        time.PrintToString(timeText, 4);
        bSNPrintf(displayText, 64, "%s!\n%s", GetTranslatedString(static_cast<int>(0x862A0519u)), timeText);
        if (mPlayerLapTime <= 5.0f)
        {
            if (!mScriptHash || static_cast<unsigned int>(mScriptHash) == 0x821E6378u) mScriptHash = 0x4F79CBA2;
        }
        else if (!mScriptHash) mScriptHash = static_cast<int>(0x821E6378u);
        IGenericMessage* message;
        if (player->GetHud()->PcQueryInterface(&message))
            message->RequestGenericMessage(displayText, true, static_cast<unsigned int>(mScriptHash),
                0, 0, GenericMessage_Priority_5);
        return;
    }
    if (!mTimerNextTollbooth.IsSet())
    {
        mScriptHash = 0;
        return;
    }
    if (static_cast<float>(static_cast<int>(static_cast<unsigned int>(now.GetPackedTime()) -
            static_cast<unsigned int>(mTimerNextTollbooth.GetPackedTime()))) * 0.00025000001187436282634735107421875f >= 2.0f)
    {
        mTimerNextTollbooth.ResetLow();
        mScriptHash = 0;
        return;
    }
    mScriptHash = static_cast<int>(0x8AB83EDBu);
    Timer time;
    time.SetTime(GRaceStatus::Get().GetRaceTimeRemaining());
    time.PrintToString(timeText, 4);
    bSNPrintf(displayText, 64, "%s\n%s", GetTranslatedString(0x171471B4), timeText);
    IGenericMessage* message;
    if (player->GetHud()->PcQueryInterface(&message))
        message->RequestGenericMessage(displayText, true, static_cast<unsigned int>(mScriptHash),
            bStringHash("TIMER_ICON"), 0x609F6B15u, GenericMessage_Priority_3);
}
