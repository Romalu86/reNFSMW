#pragma once
#include "../misc/Timer.hpp"
// Original enum/field declarations. PC has byte booleans: native size132.
enum eTrackDirection { eDIRECTION_FORWARD=0,eDIRECTION_BACKWARD=1,NUM_TRACK_DIRECTIONS=2 };
enum eTrafficDensity { eTRAFFICDENSITY_OFF=0,eTRAFFICDENSITY_LOW=1,eTRAFFICDENSITY_MEDIUM=2,eTRAFFICDENSITY_HIGH=3,NUM_TRAFFIC_DENSITIES=4 };
enum RaceTypes { RACE_TYPE_NONE=0,RACE_TYPE_SINGLE_RACE=1,RACE_TYPE_TIME_TRIAL=2,RACE_TYPE_LAP_KNOCKOUT=3,RACE_TYPE_RACE_KNOCKOUT=4,RACE_TYPE_TOURNAMENT=5,RACE_TYPE_CAR_SHOW=6,RACE_TYPE_GET_AWAY=7 };
enum eHandlingMode { HANDLING_MODE_CLASSIC=0,HANDLING_MODE_EXTREME=1 };
enum eOpponentStrength { eOPPONENTSTRENGTH_LOW=0,eOPPONENTSTRENGTH_MEDIUM=1,eOPPONENTSTRENGTH_HIGH=2,NUM_OPPONENT_STRENGTHS=3 };
enum eAIDifficultyModifier { eAI_DIFFICULTY_MODIFIER_EASY=0,eAI_DIFFICULTY_MODIFIER_SOMEWHAT_EASY=1,eAI_DIFFICULTY_MODIFIER_NORMAL=2,NUM_AI_DIFFICULTY_MODIFIERS=3 };
class DriverInfo;
struct RaceParameters {
    RaceParameters();
    void InitWithDefaults();
    bool IsDriftRace();
    bool IsShortTrackRace();
    void AddDriverInfo(DriverInfo&);
    int GetDriverNumber(int);
    int TrackNumber;
    eTrackDirection TrackDirection;
    eTrafficDensity TrafficDensity;
    float TrafficOncoming;
    bool AIDemoMode,ReplayDemoMode;
    RaceTypes RaceType;
    int Point2Point;
    float RollingStartSpeed;
    int NumLapsInRace,NumPlayerCars,NumAICars,NumOnlinePlayerCars,NumOnlineAICars;
    signed char PlayerStartPosition[2];
    bool DamageEnabled;
    eHandlingMode HandlingMode;
    int FinishLineNumber;
    bool bDragRaceFlag,bDriftRaceFlag,bBurnoutFlag,bShortRaceFlag,bOnlineRace,bCarShowFlag,bGamebreakerOn;
    int PlayerJoyports[2],nMaxCops;
    eOpponentStrength CopStrength;
    float DriftOpponentScoreMultiplier;
    eOpponentStrength OpponentStrength;
    int Boost;
    float BoostScale[2];
    eAIDifficultyModifier AIDifficultyModifier;
    int PlayerDriverNumber[2];
    int NumDriverInfo;
    Timer TimeTrialTime;
    bool bCareerEventRace;
};
extern RaceParameters TheRaceParameters;
