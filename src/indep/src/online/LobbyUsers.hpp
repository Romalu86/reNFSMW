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

    LobbyUsers();
    ~LobbyUsers();
    void ClearUserOnlineRecordCache();
    void ClearUserOnlineRecordCache(const LobbyApiPlayT& game);
    void MaybeCreateAuxiBuffer();
    void SetSessionChangeFlag(bool setFlag);
    void SetSessionLatency(int late);
    void PublishSessionCounter(int value);
    int SendAuxiData();
    void Reset();
    static void OnlnCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void UserCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
public:
    static LobbyUsers& Instance();
    void UpdateCarName();

    void UpdateSessionConnectionStatus();
    void ClearUserStats();
    LobbyApiUserT* GetUserRecord(const char* persona);
    bool GetCarNameFromUserRecord(const char* persona,unsigned int& carNameHash,Physics::Info::Performance& performance);
    bool GetPointsFromUserRecord(const char* persona,unsigned int& points,_OnlineRaceModeE mode);
    bool GetDisqualificationsFromUserRecord(const char* persona,unsigned int& disqs);
    int GetUserOnlineRecord(const char* persona,void (*callback)(LobbyApiMsgT*,void*),void* context);
    void AbortCommand(int commandID);
    LobbyApiUserT* GetMyUserRecord() const;
    int GetMyUserStats(PlayerDataT& userStats,void (*func)(LobbyApiMsgT*,void*),void* context);
    int GetOtherUserStats(PlayerDataT& userStats,const char* persona,void (*func)(LobbyApiMsgT*,void*),void* context);
    int SubmitFeedback(const char* persona,const char* feedback,void (*func)(LobbyApiMsgT*,void*),void* context);
    int SubmitFeedbackCodePC(const char* persona,unsigned int code,void (*callback)(LobbyApiMsgT*,void*),void* context);
};

inline LobbyUsers::~LobbyUsers() { Reset(); }
