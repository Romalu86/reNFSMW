#pragma once
struct LobbyApiUserT;
struct PlayerDataT {
    struct Stats {
        struct OnlineModeStats {
            unsigned int points,clientWins,clientLosses,hostWins,hostLosses;
            unsigned int topSpeed,jumpTime,avgNOSused,totalNOSused,fastestFinishTime,winPercentage;
            unsigned int pcModeDisconnectCount; // R20 temporary name; PC unsigned counter+44.
        };
        unsigned int disqualifications,clientDisconnects,hostDisconnects,topSpeed;
        unsigned int longestPowerSlideDistance,longestJumpDuration,fastestDragFinish,totalNOSusage;
        OnlineModeStats raceModeStats[3];
        void Clear();
    };
    char persona[16];
    Stats stats,lastWeekStats,lastMonthStats;
    unsigned int lastGameTime;
    PlayerDataT();
    ~PlayerDataT();
    int ExtractRecord(const char*);
    int ExtractRecord(const LobbyApiUserT&);
    unsigned int GetTotalGamesPlayedAsClient();
    unsigned int GetTotalGamesPlayedAsHost();
    unsigned int GetTotalGamesPlayed(int);
    unsigned int GetTotalWinsAsClient();
    unsigned int GetTotalWinsAsHost();
    unsigned int GetTotalWins(int);
    unsigned int GetTotalLossesAsClient();
    unsigned int GetTotalLossesAsHost();
    unsigned int GetTotalLosses(int);
    float GetWinPercentage(int);
    unsigned int GetWeeklyPointTotals(int);
    unsigned int GetMonthlyPointTotals(int);
    float GetClientDisconnectPercentage();
    float GetHostDisconnectPercentage();
    float GetTotalDisconnectPercentage();
    float GetTotalDisconnectPercentage(int);
    float GetTopSpeedInMPS(int);
    float GetFastestDragFinish();
    const char* GetFastestDragFinishString();
    float GetLongestJumpDuration(int);
    const char* GetLongestJumpDurationString();
    float GetLongestPowerSlideInMetres();
    unsigned int GetTotalNOS(int);
    void Clear();
private:
    bool IsFloatEqual(float,float,float);
};
static_assert(sizeof(PlayerDataT::Stats::OnlineModeStats)==48,"PC mode stride");
static_assert(sizeof(PlayerDataT::Stats)==176,"PC serialized stats size");
static_assert(sizeof(PlayerDataT)==548,"PC lastGameTime+544");
