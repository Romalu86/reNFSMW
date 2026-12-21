#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../misc/Timer.hpp"
#include "../../../../online/LobbyGameSessions.hpp"

enum eOnlineConnectingType;

// Native14C class: complete148-byte IconScrollerMenu plus the launch flag.
// The unused PS2 m_dialogHandle field does not fit the native allocation.
class UIOnlineQuickJoin : public IconScrollerMenu
{
public:
    UIOnlineQuickJoin(ScreenConstructorData* sd);
    ~UIOnlineQuickJoin() ;
    void NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2) ;
private:
    void Setup() ;
    bool m_boLaunchMatchList;
};

// PC 0054AAD0. Explicit original header destructor; deleting wrapper excluded.
inline UIOnlineQuickJoin::~UIOnlineQuickJoin() {}

// Original member declarations. Lifecycle and SDK callbacks remain pending;
// this declaration supplies no allocating-factory or complete callback ABI claim.
class UIOnlineGameSessionSearch : public MenuScreen
{
public:
    UIOnlineGameSessionSearch(ScreenConstructorData*, const eOnlineConnectingType&);
    ~UIOnlineGameSessionSearch() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
    void UpdateCallback(LobbyGameSessionsN::SessionStatusCode code, const LobbyApiUserSetT* session);
    void JoinSessionCallback(LobbyApiMsgT* msg);
    int GetDisconnectPercentage(int* pDisconnectPercentage);
    static void GetExtendedStatsCB(LobbyApiMsgT* msg, void* context);
private:
    void joinsession(const LobbyApiUserSetT* session);
    void checksessions();
    void startsearch();
    void createsession();
    static void FindSessionsCB(LobbyApiMsgT* msg, void* context);
    unsigned int pick_random_event(GRace::Type& gamemode);
    bool dialogactive, sessionstarted, searchactive, searcherror;
    Timer searchtimeout;
    bool m_bWaitingToExit, m_bWaitingForJoinResult, m_bJoinSessionOK;
    int m_numSessions, m_dialogHandle;
    eOnlineConnectingType m_eSearchSection;
    int m_nDiscPercCBRetCode;
    static bool m_bConnectionStatusOK;
};
