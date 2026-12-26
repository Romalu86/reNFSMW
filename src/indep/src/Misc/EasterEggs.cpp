#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "EasterEggs.hpp"
#include "../Input/ActionQueue.h"
#include "../../bware/inc/bware.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "../frontend/careers/UnlockSystem.hpp"
#include "../eaxsound/EAXSound.hpp"
extern bool UnlockAllThings;
extern bool SkipDDayRaces;
extern bool SkipCareerIntro;
extern int MikeMannBuild;

EasterEggs::EasterEggs()
{

    static EasterEggsData StaticEasterEggsTable[2] =
    {
        {"burgerking", 3, 0, 0, 0, false, true, true},
        {"castrol", 4, 0, 0, 0, false, true, true}
    };
    ButtonsEnabled = false;
    HaveUnlockMessage = false;
    UnlockMessage = 0;
    NumberOfCurrentButtons = 0;
    CurrentStartButton = 0;
    EasterEggsTable = StaticEasterEggsTable;
    NumberOfEasterEggs = 2;
}

EasterEggs::~EasterEggs()
{
}

void EasterEggs::Activate()
{
    for (int i = 0; i < 1; ++i)
    {
        EasterEggActionQ[i] = new ActionQueue(i, ATTR_COLLECTION_FRONT_END, "movie q", false);
        EasterEggActionQ[i]->Enable(true);
    }
    HaveUnlockMessage = false;
    UnlockMessage = 0;
    ClearButtons();
    ButtonsEnabled = true;
}

void EasterEggs::UnActivate()
{
    for (int i = 0; i < 1; ++i)
        delete EasterEggActionQ[i];
    ButtonsEnabled = false;
    HaveUnlockMessage = false;
    UnlockMessage = 0;
    ClearButtons();
}

void EasterEggs::ClearNonPersistent()
{
    for (unsigned int egg = 0; egg < NumberOfEasterEggs; ++egg)
        if (!EasterEggsTable[egg].persistent)
            EasterEggsTable[egg].unlocked = false;
}

void EasterEggs::ClearButtons()
{
    NumberOfCurrentButtons = 0;
}

bool EasterEggs::IsEasterEggUnlocked(unsigned int type, unsigned int item)
{
    for (unsigned int egg = 0; egg < NumberOfEasterEggs; ++egg)
        if (EasterEggsTable[egg].type == type && EasterEggsTable[egg].item == item)
            return EasterEggsTable[egg].unlocked;
    return false;
}

bool EasterEggs::IsEasterEggUnlocked(EasterEggsSpecial egg)
{
    return IsEasterEggUnlocked(static_cast<unsigned int>(egg), 0);
}

void EasterEggs::ClearGroup(unsigned int group)
{
    if (group)
        for (unsigned int egg = 0; egg < NumberOfEasterEggs; ++egg)
            if (EasterEggsTable[egg].group == group)
                EasterEggsTable[egg].unlocked = false;
}

__forceinline void EasterEggs::TriggerSpecial(unsigned int special)
{
    if (special == EASTER_EGG_UNLOCK_ALL_THINGS) UnlockAllThings = true;
    else if (special == EASTER_EGG_SKIP_DDAY)
    {
        SkipDDayRaces = true;
        SkipCareerIntro = true;
    }
    else if (special == EASTER_EGG_DISABLE_MIKE_MANN_BUILD) MikeMannBuild = 0;
    else if (special == EASTER_EGG_BURGER_KING) cFEng::Get()->QueueGameMessage(FE_KEY_BURGER_KING_UNLOCKED, 0, FE_MSG_ALL_PLAYERS_UINT);
    else if (special == EASTER_EGG_CASTROL)
    {
        cFEng::Get()->QueueGameMessage(FE_KEY_TEXT_CASTROL_FORD_GT_UNLOCKED, 0, FE_MSG_ALL_PLAYERS_UINT);
        FEDatabase->GetPlayerCarStable(0)->AwardBonusCars();
    }
    else if (special == EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE)
    {
        cFEng::Get()->QueueGameMessage(FE_KEY_ENGINE_MARKER_AWARDED, 0, FE_MSG_ALL_PLAYERS_UINT);
        FEDatabase->GetCareerSettings()->PcAwardEngineMarker();
    }
}

void EasterEggs::ActivateEasterEgg(int egg)
{
    if (!EasterEggsTable[egg].enabled) return;
    ClearGroup(EasterEggsTable[egg].group);
    bool alreadyUnlocked = EasterEggsTable[egg].unlocked;
    EasterEggsTable[egg].unlocked = true;
    HaveUnlockMessage = true;
    UnlockMessage = EasterEggsTable[egg].unlock_message;
    NumberOfCurrentButtons = 0;
    g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(4));
    if (!alreadyUnlocked) TriggerSpecial(EasterEggsTable[egg].type);
}

void EasterEggs::HandleJoy()
{
    if (!ButtonsEnabled)
        return;
    for (int port = 0; port < 1; ++port)
    {
        if (!EasterEggActionQ[port])
            continue;
        while (!EasterEggActionQ[port]->IsEmpty())
        {
            ActionRef aRef = EasterEggActionQ[port]->GetAction();
            if (!aRef.IsNull() && aRef.Data() == 1.0 && NumberOfCurrentButtons < 32)
            {
                unsigned int button_buffer_index = (CurrentStartButton + NumberOfCurrentButtons) & 31;
                ButtonBuffer[button_buffer_index] = static_cast<char>(aRef.ID());
                ++NumberOfCurrentButtons;
                if (NumberOfCurrentButtons == 32)
                {
                    for (unsigned int egg = 0; egg < NumberOfEasterEggs; ++egg)
                    {
                        unsigned int button = 0;
                        do
                        {
                            button_buffer_index = (CurrentStartButton + button) & 31;
                            if (EasterEggsTable[egg].buttons[button] != ButtonBuffer[button_buffer_index])
                                goto nextEntry;
                            ++button;
                        } while (button < 32);
                        ActivateEasterEgg(static_cast<int>(egg));
                        goto consumeAction;
                    nextEntry:
                        continue;
                    }
                    CurrentStartButton = (CurrentStartButton + 1) & 31;
                    --NumberOfCurrentButtons;
                }
            }
        consumeAction:
            EasterEggActionQ[port]->PopAction();
        }
    }
}

void EasterEggs::KeyboardInput(char key)
{
    if (!ButtonsEnabled)
        return;
    ButtonBuffer[NumberOfCurrentButtons & 31] = key;
    ++NumberOfCurrentButtons;
    for (unsigned int egg = 0; egg < NumberOfEasterEggs; ++egg)
    {
        const char* buttons = EasterEggsTable[egg].buttons;
        const int length = bStrLen(buttons);
        if (NumberOfCurrentButtons >= static_cast<unsigned int>(length))
        {
            const unsigned int first = NumberOfCurrentButtons - length;
            int button = 0;
            for (; button < length; ++button)
                if (buttons[button] != ButtonBuffer[(first + button) & 31])
                    goto nextEntry;
            ActivateEasterEgg(static_cast<int>(egg));
        }
    nextEntry:
        continue;
    }
}

EasterEggs gEasterEggs;
