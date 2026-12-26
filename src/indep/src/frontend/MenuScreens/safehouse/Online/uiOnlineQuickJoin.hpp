#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../misc/Timer.hpp"
#include "../../../../online/LobbyGameSessions.hpp"

enum eOnlineConnectingType;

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

inline UIOnlineQuickJoin::~UIOnlineQuickJoin() {}

class UIOnlineGameSessionSearch : public MenuScreen
{
public:
    UIOnlineGameSessionSearch(ScreenConstructorData* sd, const eOnlineConnectingType& eSearchSection);
    ~UIOnlineGameSessionSearch() ;
    void NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2) ;
    void UpdateCallback(LobbyGameSessionsN::SessionStatusCode code, const LobbyApiUserSetT* session);
    void JoinSessionCallback(LobbyApiMsgT* msg);
    int GetDisconnectPercentage(int* pDisconnectPercentage);
    static void GetExtendedStatsCB(LobbyApiMsgT* msg, void* context);
private:
    void joinsession(const LobbyApiUserSetT* session);
    void checksessions();
    void startsearch();
    void ShowJoiningSession();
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
