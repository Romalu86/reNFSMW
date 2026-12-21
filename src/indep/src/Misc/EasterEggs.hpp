#pragma once
#include <cstdlib>

enum EasterEggsSpecial
{
    EASTER_EGG_UNLOCK_ALL_THINGS = 0,
    EASTER_EGG_SKIP_DDAY = 1,
    EASTER_EGG_DISABLE_MIKE_MANN_BUILD = 2,
    EASTER_EGG_BURGER_KING = 3,
    EASTER_EGG_CASTROL = 4,
    EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE = 5,
    EASTER_EGG_SPECIAL_XBOX_SAFEZONE = 6,
    EASTER_EGG_EREG2_200 = 7,
    EASTER_EGG_EREG2_VINYL = 8,
    EASTER_EGG_PREORDER = 9
};

class ActionQueue;

// Original declaration/member identities: FDR20 012F7430/012F743C.
// PC uses one queue and 32 character bytes, established by ctor,
// KeyboardInput and HandleJoy; no PS2 platform array sizes are imposed.
class EasterEggs
{
    struct EasterEggsData
    {
        char buttons[32];
        unsigned int type;
        unsigned int item;
        unsigned int group;
        unsigned int unlock_message;
        bool unlocked;
        bool persistent;
        bool enabled;
    };
public:
    ActionQueue* EasterEggActionQ[1];
private:
    bool ButtonsEnabled;
    bool HaveUnlockMessage;
    unsigned int UnlockMessage;
    EasterEggsData* EasterEggsTable;
    unsigned int NumberOfEasterEggs;
    char ButtonBuffer[32];
    unsigned int NumberOfCurrentButtons;
    unsigned int CurrentStartButton;
    void ClearGroup(unsigned int group);
    void TriggerSpecial(unsigned int special);
    void ActivateEasterEgg(int egg);
public:
    EasterEggs();
    virtual ~EasterEggs();
    static void operator delete(void* pointer) { std::free(pointer); }
    bool AreButtonsEnabled() { return ButtonsEnabled; }
    void Activate();
    void UnActivate();
    void KeyboardInput(char key);
    void HandleJoy();
    void ClearNonPersistent();
    void ClearButtons();
    bool IsEasterEggUnlocked(EasterEggsSpecial egg);
    bool IsEasterEggUnlocked(unsigned int type, unsigned int item);
};
extern EasterEggs gEasterEggs;
