#include "../../Identifiers/Events.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
enum eSNDCTLSTATE;
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeCountdown.hpp"
#include "../../world/OnlineManager.hpp"
#include "../../Sim/Simulation.h"
#include "../../EAXSound/EAXSound.hpp"
#include "../../Generated/Messages/MCountdownDone.h"
#include "../../Main/Event.h"

Countdown::Countdown(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_COUNTDOWN), ICountdown(owner), mCountdown(RACE_COUNTDOWN_NUMBER_NONE) {
    pMessageGroup=RegisterGroup(FEHashUpper("321_GO_GROUP"));
    pMessage=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("321_GO")));
    pMessageShadow=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("321_GO_SHADOW")));
}

bool Countdown::IsActive()
{
    if (mCountdown>RACE_COUNTDOWN_NUMBER_GO)
        return true;
    return false;
}

float Countdown::GetSecondsBeforeRaceStart()
{
    if (mCountdown==RACE_COUNTDOWN_NUMBER_4) return 3.0f;
    if (mCountdown>RACE_COUNTDOWN_NUMBER_GO) {
        const float seconds = static_cast<float>(mCountdown);
        return seconds - (WorldTimer-mSecondTimer).GetSeconds();
    }
    return 0.0f;
}

void Countdown::BeginCountdown()
{
    mCountdown=RACE_COUNTDOWN_NUMBER_4;
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(8),const_cast<char*>("Countdown"));
}

void Countdown::Update(IPlayer* player)
{
    if (!pMessageGroup || !pMessage || !pMessageShadow) return;
    if (TheOnlineManager.IsOnlineRace())
    {
        float elapsed = Sim::GetTime() - TheOnlineManager.mSimulationRaceStartTime;
        if (mCountdown > RACE_COUNTDOWN_NUMBER_NONE && elapsed >= 9.0f)
        {
            FEngSetScript(pMessageGroup, FE_KEY_HIDE, true);
            mCountdown = RACE_COUNTDOWN_NUMBER_NONE;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_GO && elapsed >= 3.0f)
        {
            FEngSetScript(pMessageGroup, FE_KEY_GO, true);
            FEngSetLanguageHash(pMessage, FE_KEY_HUD_GO);
            FEngSetLanguageHash(pMessageShadow, FE_KEY_HUD_GO);
            MCountdownDone().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
            SetSoundControlState(false, SNDSTATE_NIS_321, const_cast<char*>("NIS 321"));
            mCountdown = RACE_COUNTDOWN_NUMBER_GO;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_1 && elapsed >= 2.0f)
        {
            FEngSetScript(pMessageGroup, FE_KEY_ONE, true);
            FEPrintf(pMessage, "1");
            FEPrintf(pMessageShadow, "1");
            mCountdown = RACE_COUNTDOWN_NUMBER_1;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_2 && elapsed >= 1.0f)
        {
            FEngSetScript(pMessageGroup, FE_KEY_TWO, true);
            FEPrintf(pMessage, "2");
            FEPrintf(pMessageShadow, "2");
            mCountdown = RACE_COUNTDOWN_NUMBER_2;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_3 && elapsed >= 0.0f)
        {
            FEngSetScript(pMessageGroup, FE_KEY_THREE, true);
            FEPrintf(pMessage, "3");
            FEPrintf(pMessageShadow, "3");
            g_pEAXSound->START_321Countdown();
            mCountdown = RACE_COUNTDOWN_NUMBER_3;
        }
        return;
    }
    if (!WorldTimer.IsSet())
    {
        FEngSetScript(pMessageGroup, FE_KEY_HIDE, true);
        mSecondTimer.UnSet();
        return;
    }
    float elapsed = (WorldTimer - mSecondTimer).GetSeconds();
    if (mCountdown != RACE_COUNTDOWN_NUMBER_4 &&
        !(mCountdown > RACE_COUNTDOWN_NUMBER_GO && elapsed >= 1.0f) &&
        !(mCountdown == RACE_COUNTDOWN_NUMBER_GO && elapsed >= 6.0f)) return;
    mCountdown = static_cast<eRaceCountdownNumber>(static_cast<int>(mCountdown) - 1);
    if (mCountdown == RACE_COUNTDOWN_NUMBER_NONE)
    {
        FEngSetScript(pMessageGroup, FE_KEY_HIDE, true);
        mSecondTimer.UnSet();
        return;
    }
    if (mCountdown == RACE_COUNTDOWN_NUMBER_GO)
    {
        FEngSetScript(pMessageGroup, FE_KEY_GO, true);
        FEngSetLanguageHash(pMessage, FE_KEY_HUD_GO);
        FEngSetLanguageHash(pMessageShadow, FE_KEY_HUD_GO);
        MCountdownDone().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        mSecondTimer = WorldTimer;
        new ENISWorldAnimTrigger("EN_TollBoothArm_01", 0.0f, 0, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_02", 0.0f, 0, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_03", 0.0f, 0, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_04", 0.0f, 0, 0);
        SetSoundControlState(false, SNDSTATE_NIS_321, const_cast<char*>("NIS 321"));
        return;
    }
    if (mCountdown == RACE_COUNTDOWN_NUMBER_3)
    {
        FEngSetScript(pMessageGroup, FE_KEY_THREE, true);
        new ENISWorldAnimTrigger("EN_TollBoothArm_01", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_02", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_03", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_04", 0.0f, 1, 0);
        g_pEAXSound->START_321Countdown();
    }
    else if (mCountdown == RACE_COUNTDOWN_NUMBER_2)
        FEngSetScript(pMessageGroup, FE_KEY_TWO, true);
    else if (mCountdown == RACE_COUNTDOWN_NUMBER_1)
        FEngSetScript(pMessageGroup, FE_KEY_ONE, true);
    FEPrintf(pMessage, "%d", static_cast<int>(mCountdown));
    FEPrintf(pMessageShadow, "%d", static_cast<int>(mCountdown));
    mSecondTimer = WorldTimer;
}
