#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTimeExtension.hpp"

TimeExtension::TimeExtension(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,HUD_FEATURE_TIME_EXTENSION), ITimeExtension(owner), mPlayerLapTime(0.0f), mTimeToShow(0.0f), mScriptHash(0) {}

#include "../../interfaces/simentities/IPlayer.h"
void TimeExtension::RequestTimeExtensionMessage(IPlayer* iplayer, float timeToShow)
{
    IGenericMessage* message;
    iplayer->GetHud()->PcQueryInterface<IGenericMessage>(&message);
    if (message && message->IsGenericMessageShowing())
        message->RequestGenericMessageZoomOut(FE_KEY_ZOOMOUT);
    mTimeToShow = timeToShow;
    mScriptHash = 0;
}

#include "../../Gameplay/GRaceStatus.h"
#include "../../../bware/inc/bware.hpp"
char* GetTranslatedString(int label_hash);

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
        bSNPrintf(displayText, 64, "%s\n+%s", GetTranslatedString(FE_KEY_HUD_TIME_BONUS), timeText);
        message->RequestGenericMessage(displayText, false, FE_KEY_ZOOM_IN,
            bStringHash("TIMER_ICON"), FE_KEY_TIME_BONUS, GenericMessage_Priority_3);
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
    if (mPlayerLapTime > 10.0f && (static_cast<unsigned int>(mScriptHash) == FE_KEY_TIME_EXTENSION_START ||
                                 static_cast<unsigned int>(mScriptHash) == FE_KEY_TIME_EXTENSION_END))
    {
        mScriptHash = 0;
        now = WorldTimer;
    }
    if (mPlayerLapTime <= 10.0f)
    {
        Timer time(static_cast<int>(static_cast<long long>(static_cast<float>(mPlayerLapTime) * 4000.0f + 0.5f)));
        time.PrintToString(timeText, 4);
        bSNPrintf(displayText, 64, "%s!\n%s", GetTranslatedString(static_cast<int>(FE_KEY_HUD_HURRY)), timeText);
        if (mPlayerLapTime <= 5.0f)
        {
            if (!mScriptHash || static_cast<unsigned int>(mScriptHash) == FE_KEY_TIME_EXTENSION_START) mScriptHash = FE_KEY_TIME_EXTENSION_END_INT;
        }
        else if (!mScriptHash) mScriptHash = static_cast<int>(FE_KEY_TIME_EXTENSION_START);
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
    mScriptHash = static_cast<int>(FE_KEY_ZOOM_IN);
    Timer time;
    time.SetTime(GRaceStatus::Get().GetRaceTimeRemaining());
    time.PrintToString(timeText, 4);
    bSNPrintf(displayText, 64, "%s\n%s", GetTranslatedString(FE_KEY_HUD_NEXT_TOLLBOOTH), timeText);
    IGenericMessage* message;
    if (player->GetHud()->PcQueryInterface(&message))
        message->RequestGenericMessage(displayText, true, static_cast<unsigned int>(mScriptHash),
            bStringHash("TIMER_ICON"), FE_KEY_TIME_BONUS, GenericMessage_Priority_3);
}
