#pragma once
#include "../common/FEIconScrollerMenu.hpp"
class PauseMenu : public IconScrollerMenu
{
public:
    PauseMenu(ScreenConstructorData* sd); ~PauseMenu() ;
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe) ;
    static void SetSelectionHash(unsigned int selectionHash); static unsigned int GetSelectionHash();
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
