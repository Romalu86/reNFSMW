#include "RaceParameters.hpp"
#include <cstring>
#include <cstddef>

int g_tweakIsBurnout = 0;
int g_tweakIsDriftRace = 0;
int g_tweakIsShortTrackRace = 0;

bool RaceParameters::IsDriftRace()
{
    return bDriftRaceFlag || g_tweakIsDriftRace != 0;
}
bool RaceParameters::IsShortTrackRace()
{
    return bShortRaceFlag || g_tweakIsShortTrackRace != 0;
}

void RaceParameters::InitWithDefaults()
{
    std::memset(this,0,sizeof(*this));
    DriftOpponentScoreMultiplier=1.0f;
    BoostScale[0]=1.0f;BoostScale[1]=1.0f;
    PlayerJoyports[0]=-1;PlayerJoyports[1]=-1;
    PlayerDriverNumber[0]=-1;PlayerDriverNumber[1]=-1;
    TrackNumber=2000;TrackDirection=eDIRECTION_FORWARD;
    TrafficDensity=eTRAFFICDENSITY_HIGH;TrafficOncoming=0.5f;
    AIDemoMode=false;ReplayDemoMode=false;
    RaceType=RACE_TYPE_NONE;Point2Point=0;RollingStartSpeed=0.0f;
    NumLapsInRace=2;NumPlayerCars=1;NumAICars=7;
    NumOnlinePlayerCars=0;NumOnlineAICars=0;
    PlayerStartPosition[0]=7;PlayerStartPosition[1]=8;DamageEnabled=true;
    HandlingMode=HANDLING_MODE_EXTREME;FinishLineNumber=0;
    bDragRaceFlag=false;bDriftRaceFlag=false;bShortRaceFlag=false;bBurnoutFlag=false;
    bOnlineRace=false;bCarShowFlag=false;bGamebreakerOn=true;
    nMaxCops=0;CopStrength=eOPPONENTSTRENGTH_LOW;
    OpponentStrength=eOPPONENTSTRENGTH_LOW;Boost=1;
    AIDifficultyModifier=eAI_DIFFICULTY_MODIFIER_NORMAL;NumDriverInfo=0;
    TimeTrialTime.ResetLow();bCareerEventRace=false;
}

void RaceParameters::AddDriverInfo(DriverInfo& driver_info) {}

int RaceParameters::GetDriverNumber(int player_number)
{
    (void)player_number;
    return 0;
}

RaceParameters::RaceParameters() { InitWithDefaults(); }

RaceParameters TheRaceParameters;
