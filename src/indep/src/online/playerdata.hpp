#pragma once
struct LobbyApiUserT;
struct PlayerDataT {
    struct Stats {
        struct OnlineModeStats {
            OnlineModeStats();
            ~OnlineModeStats();
            unsigned int points,clientWins,clientLosses,hostWins,hostLosses;
            unsigned int topSpeed,jumpTime,avgNOSused,totalNOSused,fastestFinishTime,winPercentage;
            unsigned int pcModeDisconnectCount;
        };
        unsigned int disqualifications,clientDisconnects,hostDisconnects,topSpeed;
        unsigned int longestPowerSlideDistance,longestJumpDuration,fastestDragFinish,totalNOSusage;
        OnlineModeStats raceModeStats[3];
        Stats();
        void Clear();
    };
    char persona[16];
    Stats stats,lastWeekStats,lastMonthStats;
    unsigned int lastGameTime;
    PlayerDataT();
    ~PlayerDataT();
    int ExtractRecord(const char* record);
    int ExtractRecord(const LobbyApiUserT& user);
    unsigned int GetTotalGamesPlayedAsClient();
    unsigned int GetTotalGamesPlayedAsHost();
    unsigned int GetTotalGamesPlayed(int mode);
    unsigned int GetTotalWinsAsClient();
    unsigned int GetTotalWinsAsHost();
    unsigned int GetTotalWins(int mode);
    unsigned int GetTotalLossesAsClient();
    unsigned int GetTotalLossesAsHost();
    unsigned int GetTotalLosses(int mode);
    float GetWinPercentage(int mode);
    unsigned int GetWeeklyPointTotals(int mode);
    unsigned int GetMonthlyPointTotals(int mode);
    float GetClientDisconnectPercentage();
    float GetHostDisconnectPercentage();
    float GetTotalDisconnectPercentage();
    float GetTotalDisconnectPercentage(int playerIndex);
    float GetTopSpeedInMPS(int mode);
    float GetFastestDragFinish();
    const char* GetFastestDragFinishString();
    float GetLongestJumpDuration(int mode);
    const char* GetLongestJumpDurationString();
    float GetLongestPowerSlideInMetres();
    unsigned int GetTotalNOS(int mode);
    void Clear();
private:
    bool IsFloatEqual(float x,float reference,float epsilon);
};
