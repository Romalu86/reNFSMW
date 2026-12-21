#pragma once
#include "../../common/feUIWidgetMenu.hpp"
typedef int dialog_handle;
#include "../../../../Gameplay/GRaceDatabase.h"
struct LobbyApiMsgT;
// Complete native UIWidgetMenu292 includes its original FEScrollBar92.
// PC byte+124 keeps its registered temporary spelling; named tail at race+128
// ends at byte140 and compiler alignment closes the native324-byte screen.
class UIQRTrackOptions : public UIWidgetMenu
{
public:
    UIQRTrackOptions(ScreenConstructorData*);
    ~UIQRTrackOptions() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
private:
    void Setup() ;
    void SetupCircuit();
    void SetupSprint();
    void SetupDrag();
    void SetupKnockout();
    void SetupSpeedTrap();
    void SetupTollbooth();
    void BoilerPlateOnline(const bool&);
    void SetOnlineTogglesProperties();
    void LoadOnlineDefaults();
    unsigned int GetDisconnectPercentage(int*);
    static void GetExtendedStatsCB(LobbyApiMsgT*, void*);
    bool onlineTogglesRefreshPending_;
    GRaceParameters* race;
    unsigned int ConfirmPasswordId, EnterPasswordId, PasswordProtectedId;
    int m_code;
    dialog_handle msgHandle;
    bool m_boDisconnectPercAvail;
};


inline UIQRTrackOptions::~UIQRTrackOptions() {}
