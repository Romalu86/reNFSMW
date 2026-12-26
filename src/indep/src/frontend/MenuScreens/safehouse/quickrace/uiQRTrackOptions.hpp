#pragma once
#include "../../common/feUIWidgetMenu.hpp"
typedef int dialog_handle;
#include "../../../../Gameplay/GRaceDatabase.h"
struct LobbyApiMsgT;

class UIQRTrackOptions : public UIWidgetMenu
{
public:
    UIQRTrackOptions(ScreenConstructorData* sd);
    ~UIQRTrackOptions() ;
    void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) ;
private:
    void Setup() ;
    void SetupCircuit();
    void SetupSprint();
    void SetupDrag();
    void SetupKnockout();
    void SetupSpeedTrap();
    void SetupTollbooth();
    void BoilerPlateOnline(const bool& boAddLaps);
    void SetOnlineTogglesProperties();
    void LoadOnlineDefaults();
    unsigned int GetDisconnectPercentage(int* pDisconnectPercentage);
    static void GetExtendedStatsCB(LobbyApiMsgT* msg, void* context);
    bool onlineTogglesRefreshPending_;
    GRaceParameters* race;
    unsigned int ConfirmPasswordId, EnterPasswordId, PasswordProtectedId;
    int m_code;
    dialog_handle msgHandle;
    bool m_boDisconnectPercAvail;
};

inline UIQRTrackOptions::~UIQRTrackOptions() {}
