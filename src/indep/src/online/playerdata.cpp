#include "ConnectionCore.hpp"
#include "../../bware/inc/bware.hpp"
#include "playerdata.hpp"
#include "../misc/Timer.hpp"

unsigned int PlayerDataT::GetTotalWinsAsClient()
{
    return (stats.raceModeStats[2].clientWins+stats.raceModeStats[1].clientWins)+stats.raceModeStats[0].clientWins;
}

unsigned int PlayerDataT::GetTotalWinsAsHost()
{
    return (stats.raceModeStats[2].hostWins+stats.raceModeStats[1].hostWins)+stats.raceModeStats[0].hostWins;
}

unsigned int PlayerDataT::GetTotalLossesAsClient()
{
    return (stats.raceModeStats[2].clientLosses+stats.raceModeStats[1].clientLosses)+stats.raceModeStats[0].clientLosses;
}

unsigned int PlayerDataT::GetTotalLossesAsHost()
{
    return (stats.raceModeStats[2].hostLosses+stats.raceModeStats[1].hostLosses)+stats.raceModeStats[0].hostLosses;
}

unsigned int PlayerDataT::GetTotalWins(int mode)
{
    if(mode==3)return (((((stats.raceModeStats[2].hostWins+stats.raceModeStats[2].clientWins)+stats.raceModeStats[1].hostWins)+stats.raceModeStats[1].clientWins)+stats.raceModeStats[0].hostWins)+stats.raceModeStats[0].clientWins);
    return stats.raceModeStats[mode].hostWins+stats.raceModeStats[mode].clientWins;
}

unsigned int PlayerDataT::GetTotalLosses(int mode)
{
    if(mode==3)return (((((stats.raceModeStats[2].hostLosses+stats.raceModeStats[2].clientLosses)+stats.raceModeStats[1].hostLosses)+stats.raceModeStats[1].clientLosses)+stats.raceModeStats[0].hostLosses)+stats.raceModeStats[0].clientLosses);
    return stats.raceModeStats[mode].hostLosses+stats.raceModeStats[mode].clientLosses;
}

unsigned int PlayerDataT::GetTotalGamesPlayedAsClient()
{
    unsigned int wins=0;
    for(int i=0;i<3;i++) wins+=stats.raceModeStats[i].clientWins;
    unsigned int losses=0;
    for(int j=0;j<3;j++) losses+=stats.raceModeStats[j].clientLosses;
    return wins+losses;
}

unsigned int PlayerDataT::GetTotalGamesPlayedAsHost()
{
    unsigned int wins=0;
    for(int i=0;i<3;i++) wins+=stats.raceModeStats[i].hostWins;
    unsigned int losses=0;
    for(int j=0;j<3;j++) losses+=stats.raceModeStats[j].hostLosses;
    return wins+losses;
}

unsigned int PlayerDataT::GetTotalGamesPlayed(int mode)
{
    if(mode==3) {
        const unsigned int wins=GetTotalWins(mode);
        const unsigned int losses=GetTotalLosses(mode);
        return wins+losses;
    }
    return ((stats.raceModeStats[mode].hostLosses+stats.raceModeStats[mode].hostWins)+stats.raceModeStats[mode].clientLosses)+stats.raceModeStats[mode].clientWins;
}

unsigned int PlayerDataT::GetWeeklyPointTotals(int mode)
{
    if(mode<0 || mode>=3)return 0;
    return stats.raceModeStats[mode].points-lastWeekStats.raceModeStats[mode].points;
}

unsigned int PlayerDataT::GetMonthlyPointTotals(int mode)
{
    if(mode<0 || mode>=3)return 0;
    return stats.raceModeStats[mode].points-lastMonthStats.raceModeStats[mode].points;
}

float PlayerDataT::GetWinPercentage(int mode)
{
    const unsigned int total=GetTotalGamesPlayed(mode);
    if(!total)return 0.0f;
    return (static_cast<float>(GetTotalWins(mode))/static_cast<float>(total))*100.0f;
}

float PlayerDataT::GetClientDisconnectPercentage()
{
    const unsigned int total=GetTotalGamesPlayedAsClient();
    if(!total)return 0.0f;
    return (static_cast<float>(stats.clientDisconnects)/static_cast<float>(total))*100.0f;
}

float PlayerDataT::GetHostDisconnectPercentage()
{
    const unsigned int total=GetTotalGamesPlayedAsHost();
    if(!total)return 0.0f;
    return (static_cast<float>(stats.hostDisconnects)/static_cast<float>(total))*100.0f;
}

float PlayerDataT::GetTotalDisconnectPercentage()
{
    const unsigned int total=GetTotalGamesPlayedAsHost()+GetTotalGamesPlayedAsClient();
    if(!total)return 0.0f;
    return (static_cast<float>(stats.hostDisconnects+stats.clientDisconnects)/static_cast<float>(total))*100.0f;
}

float PlayerDataT::GetTopSpeedInMPS(int mode)
{
    return static_cast<float>(stats.raceModeStats[mode].topSpeed)*0.001f;
}

float PlayerDataT::GetFastestDragFinish()
{
    return static_cast<float>(stats.fastestDragFinish)*0.001f;
}

float PlayerDataT::GetLongestJumpDuration(int mode)
{
    return static_cast<float>(stats.raceModeStats[mode].jumpTime)*0.001f;
}

float PlayerDataT::GetLongestPowerSlideInMetres()
{
    return static_cast<float>(stats.longestPowerSlideDistance)*0.001f;
}

unsigned int PlayerDataT::GetTotalNOS(int mode)
{
    return stats.raceModeStats[mode].totalNOSused;
}

const char* PlayerDataT::GetFastestDragFinishString()
{
    static char time[32];
    Timer timer(static_cast<float>(stats.fastestDragFinish)*0.001f);
    timer.PrintToString(time,0);
    return time;
}

const char* PlayerDataT::GetLongestJumpDurationString()
{
    static char time[32];
    Timer timer(static_cast<float>(stats.longestJumpDuration)*0.001f);
    timer.PrintToString(time,0);
    return time;
}

void PlayerDataT::Clear()
{
    persona[0]=0;
    lastGameTime=0;
    stats.Clear();
    lastMonthStats.Clear();
}

bool PlayerDataT::IsFloatEqual(float x,float reference,float epsilon)
{
    return x>reference-epsilon && x<reference+epsilon;
}

void PlayerDataT::Stats::Clear()
{
    topSpeed=0;
    hostDisconnects=0;
    clientDisconnects=0;
    disqualifications=0;
    totalNOSusage=0;
    fastestDragFinish=0;
    longestJumpDuration=0;
    longestPowerSlideDistance=0;
    raceModeStats[0].pcModeDisconnectCount=0;
    raceModeStats[0].winPercentage=0;
    raceModeStats[0].fastestFinishTime=0;
    raceModeStats[0].totalNOSused=0;
    raceModeStats[0].avgNOSused=0;
    raceModeStats[0].jumpTime=0;
    raceModeStats[0].topSpeed=0;
    raceModeStats[0].hostLosses=0;
    raceModeStats[0].hostWins=0;
    raceModeStats[0].clientLosses=0;
    raceModeStats[0].clientWins=0;
    raceModeStats[0].points=0;
    raceModeStats[1].pcModeDisconnectCount=0;
    raceModeStats[1].winPercentage=0;
    raceModeStats[1].fastestFinishTime=0;
    raceModeStats[1].totalNOSused=0;
    raceModeStats[1].avgNOSused=0;
    raceModeStats[1].jumpTime=0;
    raceModeStats[1].topSpeed=0;
    raceModeStats[1].hostLosses=0;
    raceModeStats[1].hostWins=0;
    raceModeStats[1].clientLosses=0;
    raceModeStats[1].clientWins=0;
    raceModeStats[1].points=0;
    raceModeStats[2].pcModeDisconnectCount=0;
    raceModeStats[2].winPercentage=0;
    raceModeStats[2].fastestFinishTime=0;
    raceModeStats[2].totalNOSused=0;
    raceModeStats[2].avgNOSused=0;
    raceModeStats[2].jumpTime=0;
    raceModeStats[2].topSpeed=0;
    raceModeStats[2].hostLosses=0;
    raceModeStats[2].hostWins=0;
    raceModeStats[2].clientLosses=0;
    raceModeStats[2].clientWins=0;
    raceModeStats[2].points=0;
}

extern "C" {
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
    int TagFieldGetStructure(const char* value,void* destination,int byteCount,const char* pattern);
    int TagFieldGetNumber(const char* value,int defaultValue);
}

int PlayerDataT::ExtractRecord(const char* record)
{
    if(!record || !record[0])return -1;
    Clear();
    TagFieldGetString(TagFieldFind(record,"PERS"),persona,16,"");
    TagFieldGetStructure(TagFieldFind(record,"STAT"),&stats,176,"l*");
    TagFieldGetStructure(TagFieldFind(record,"LWSTAT"),&lastWeekStats,176,"l*");
    TagFieldGetStructure(TagFieldFind(record,"LMSTAT"),&lastMonthStats,176,"l*");
    lastGameTime=TagFieldGetNumber(TagFieldFind(record,"LGAME"),0);
    return 0;
}

#include "LobbyUsers.hpp"
#include "OnlineMutex.hpp"
extern OnlineMutex lobbyMutex;

void LobbyUsers::ClearUserStats()
{
    lobbyMutex.Lock(0);
    PlayerDataT& stats=myStats;
    stats.persona[0]=0;
    stats.lastGameTime=0;
    stats.stats.Clear();
    stats.lastMonthStats.Clear();
    gotMyStats=false;
    lobbyMutex.Unlock(0);
}

int PlayerDataT::ExtractRecord(const LobbyApiUserT& user)
{
    Clear();
    if(!user.name[0])return -1;
    bStrCpy(persona,user.name);
    TagFieldGetStructure(user.stat,&stats,176,"l*");
    return 0;
}

PlayerDataT::Stats::OnlineModeStats::OnlineModeStats()
    : points(0),clientWins(0),clientLosses(0),hostWins(0),hostLosses(0),
      topSpeed(0),jumpTime(0),avgNOSused(0),totalNOSused(0),fastestFinishTime(0),
      winPercentage(0),pcModeDisconnectCount(0)
{
}

PlayerDataT::Stats::OnlineModeStats::~OnlineModeStats() {}

inline PlayerDataT::Stats::Stats()
    : disqualifications(0),clientDisconnects(0),hostDisconnects(0),topSpeed(0),
      longestPowerSlideDistance(0),longestJumpDuration(0),fastestDragFinish(0),totalNOSusage(0)
{
}

PlayerDataT::PlayerDataT() : lastGameTime(0)
{
    persona[0]=0;
}

PlayerDataT::~PlayerDataT() {}
