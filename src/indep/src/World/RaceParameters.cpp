#include "RaceParameters.hpp"
#include <cstring>
#include <cstddef>

// Original PS2 globals017C36FC/017C3714, native BSS009B0894/009B089C.
int g_tweakIsBurnout = 0;
int g_tweakIsDriftRace = 0;
int g_tweakIsShortTrackRace = 0;
static_assert(offsetof(RaceParameters,bDriftRaceFlag)==0x41,"Native drift flag");
static_assert(offsetof(RaceParameters,bShortRaceFlag)==0x43,"Native short-track flag");

// Whole inlined predicates in004DBDE8..004DBE01 and004B5041..004B508D.
// Both retain their member flag and the independent nonzero integer override.
bool RaceParameters::IsDriftRace()
{
    return bDriftRaceFlag || g_tweakIsDriftRace != 0;
}
bool RaceParameters::IsShortTrackRace()
{
    return bShortRaceFlag || g_tweakIsShortTrackRace != 0;
}
// PC00733B00: zero all132 bytes then preserve explicit native store order.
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
// PC00733BD0, independent native caller005A36EF. Genuine original empty body.
void RaceParameters::AddDriverInfo(DriverInfo&) {}

// PC00733C30..00733C35; original own procedure017C3E28.
int RaceParameters::GetDriverNumber(int index)
{
    (void)index;
    return 0;
}

// Native7402A0: automatic Timer initialization then the existing full default algorithm.
RaceParameters::RaceParameters() { InitWithDefaults(); }
static_assert(sizeof(RaceParameters)==132,"Native race parameter extent");
RaceParameters TheRaceParameters;
