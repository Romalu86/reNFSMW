#pragma once
#include "../common/FEIconScrollerMenu.hpp"
class PauseMenu : public IconScrollerMenu
{
public:
    PauseMenu(ScreenConstructorData*); ~PauseMenu() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int, eMenuSoundTriggers) ;
    static void SetSelectionHash(unsigned int); static unsigned int GetSelectionHash();
private:
    bool IsTuningAvailable(); void Setup() ; void SetupOptions(); void SetupOnlineOptions();
    static unsigned int mSelectionHash; bool mCalledFromPostRace;
};

inline void PauseMenu::SetSelectionHash(unsigned int selectionHash)
{
    mSelectionHash=selectionHash;
}

inline unsigned int PauseMenu::GetSelectionHash()
{
    return mSelectionHash;
}
