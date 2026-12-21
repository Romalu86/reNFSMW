#pragma once
#include "ConnectionCore.hpp"
#include "playerdata.hpp"
#include "LobbyCore.hpp"
#include "LobbyRanks.hpp"
namespace Physics { namespace Info { struct Performance; } }
class LobbyUsers {
    friend void ResetLobbySubsystems();
    friend class LobbyGames;
    friend class LobbyGameSessions;
    struct OnlineUsersData : public bTNode<OnlineUsersData> {
        LobbyApiUserT user;
        int commandID;
        OnlineUsersData();
        ~OnlineUsersData();
    };
    bTList<OnlineUsersData> userList;
    PlayerDataT myStats;
    bool gotMyStats;
    char* auxiData;
    int mLate;
    unsigned int mCar;
    int mLap;
    // PC object ends here; PS2-only mMapX/mMapY are not transplanted.
    LobbyUsers();
    ~LobbyUsers();
    void ClearUserOnlineRecordCache();
    void ClearUserOnlineRecordCache(const LobbyApiPlayT&);
    void MaybeCreateAuxiBuffer();
    void SetSessionChangeFlag(bool);
    void SetSessionLatency(int);
    void PublishSessionCounter(int);
    int SendAuxiData();
    void Reset();
    static void OnlnCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void UserCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
public:
    static LobbyUsers& Instance();
    void UpdateCarName();
    // PC-only connection-status update; original spelling unconfirmed.
    void UpdateSessionConnectionStatus();
    void ClearUserStats();
    LobbyApiUserT* GetUserRecord(const char*);
    bool GetCarNameFromUserRecord(const char*,unsigned int&,Physics::Info::Performance&);
    bool GetPointsFromUserRecord(const char*,unsigned int&,_OnlineRaceModeE);
    bool GetDisqualificationsFromUserRecord(const char*,unsigned int&);
    int GetUserOnlineRecord(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    void AbortCommand(int);
    LobbyApiUserT* GetMyUserRecord() const;
    int GetMyUserStats(PlayerDataT&,void (*)(LobbyApiMsgT*,void*),void*);
    int GetOtherUserStats(PlayerDataT&,const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int SubmitFeedback(const char*,const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int SubmitFeedbackCodePC(const char*,unsigned int,void (*)(LobbyApiMsgT*,void*),void*);
};
static_assert(sizeof(LobbyUsers)==576,"PC static object9B5850 ends at guard9B5A90");

// Original header-owned procedure _$_10LobbyUsers, PS2 own N_SOL01A25DDC
// and full stProc01A25DE8/size100. The complete PC7946A0 boundary performs
// Reset first, then the normal automatic typed member cleanup.
inline LobbyUsers::~LobbyUsers() { Reset(); }
