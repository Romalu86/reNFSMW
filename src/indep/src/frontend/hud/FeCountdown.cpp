enum eSNDCTLSTATE;
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeCountdown.hpp"
#include "../../world/OnlineManager.hpp"
#include "../../Sim/Simulation.h"
#include "../../EAXSound/EAXSound.hpp"
#include "../../Generated/Messages/MCountdownDone.h"
#include "../../Main/Event.h"

// PC 0059DD30 | PS2 __9CountdownPQ33UTL3COM6ObjectPCci
Countdown::Countdown(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x400ULL), ICountdown(owner), mCountdown(RACE_COUNTDOWN_NUMBER_NONE) {
    pMessageGroup=RegisterGroup(FEHashUpper("321_GO_GROUP"));
    pMessage=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("321_GO")));
    pMessageShadow=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("321_GO_SHADOW")));
}

// PC 00567F30 | PS2 IsActive__9Countdown
bool Countdown::IsActive()
{
    if (mCountdown>RACE_COUNTDOWN_NUMBER_GO)
        return true;
    return false;
}

// PC 00567F40 | PS2 GetSecondsBeforeRaceStart__9Countdown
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

void Countdown::Update(IPlayer*)
{
    if (!pMessageGroup || !pMessage || !pMessageShadow) return;
    if (TheOnlineManager.IsOnlineRace())
    {
        float elapsed = Sim::GetTime() - TheOnlineManager.mSimulationRaceStartTime;
        if (mCountdown > RACE_COUNTDOWN_NUMBER_NONE && elapsed >= 9.0f)
        {
            FEngSetScript(pMessageGroup, 0x0016A259u, true);
            mCountdown = RACE_COUNTDOWN_NUMBER_NONE;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_GO && elapsed >= 3.0f)
        {
            FEngSetScript(pMessageGroup, 0x00000535u, true);
            FEngSetLanguageHash(pMessage, 0x61223AB5u);
            FEngSetLanguageHash(pMessageShadow, 0x61223AB5u);
            MCountdownDone().Post(UCrc32(0x20D60DBFu));
            SetSoundControlState(false, SNDSTATE_NIS_321, const_cast<char*>("NIS 321"));
            mCountdown = RACE_COUNTDOWN_NUMBER_GO;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_1 && elapsed >= 2.0f)
        {
            FEngSetScript(pMessageGroup, 0x0000CE01u, true);
            FEPrintf(pMessage, "1");
            FEPrintf(pMessageShadow, "1");
            mCountdown = RACE_COUNTDOWN_NUMBER_1;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_2 && elapsed >= 1.0f)
        {
            FEngSetScript(pMessageGroup, 0x0000E479u, true);
            FEPrintf(pMessage, "2");
            FEPrintf(pMessageShadow, "2");
            mCountdown = RACE_COUNTDOWN_NUMBER_2;
        }
        else if (mCountdown > RACE_COUNTDOWN_NUMBER_3 && elapsed >= 0.0f)
        {
            FEngSetScript(pMessageGroup, 0x03C3C2F7u, true);
            FEPrintf(pMessage, "3");
            FEPrintf(pMessageShadow, "3");
            g_pEAXSound->START_321Countdown();
            mCountdown = RACE_COUNTDOWN_NUMBER_3;
        }
        return;
    }
    if (!WorldTimer.IsSet())
    {
        FEngSetScript(pMessageGroup, 0x0016A259u, true);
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
        FEngSetScript(pMessageGroup, 0x0016A259u, true);
        mSecondTimer.UnSet();
        return;
    }
    if (mCountdown == RACE_COUNTDOWN_NUMBER_GO)
    {
        FEngSetScript(pMessageGroup, 0x00000535u, true);
        FEngSetLanguageHash(pMessage, 0x61223AB5u);
        FEngSetLanguageHash(pMessageShadow, 0x61223AB5u);
        MCountdownDone().Post(UCrc32(0x20D60DBFu));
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
        FEngSetScript(pMessageGroup, 0x03C3C2F7u, true);
        new ENISWorldAnimTrigger("EN_TollBoothArm_01", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_02", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_03", 0.0f, 1, 0);
        new ENISWorldAnimTrigger("EN_TollBoothArm_04", 0.0f, 1, 0);
        g_pEAXSound->START_321Countdown();
    }
    else if (mCountdown == RACE_COUNTDOWN_NUMBER_2)
        FEngSetScript(pMessageGroup, 0x0000E479u, true);
    else if (mCountdown == RACE_COUNTDOWN_NUMBER_1)
        FEngSetScript(pMessageGroup, 0x0000CE01u, true);
    FEPrintf(pMessage, "%d", static_cast<int>(mCountdown));
    FEPrintf(pMessageShadow, "%d", static_cast<int>(mCountdown));
    mSecondTimer = WorldTimer;
}
