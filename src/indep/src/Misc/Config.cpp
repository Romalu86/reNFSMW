#include "Joylog.hpp"
#include "../world/RaceParameters.hpp"
#include "../../libs/support/utility/UMath.h"

// Original Config.cpp declarations; each native binding is retained in the audit.
#pragma bss_seg(".bss$099")
int EmergencySaveMemory;
#pragma bss_seg(MW_ZERO_SECTION)
// Original FDR21 globals0136301C/01363064. Native00926064 is zero-initialized;
// the opponent preset pointer008F86B0 initially addresses the empty string.
#pragma bss_seg(".bss$381")
int SkipFE;
#pragma bss_seg(MW_ZERO_SECTION)
// Native00926150..0092615B: three actual BSS floats, read directly by
// World_DEBUGStartLocation. The PS2 similarly named option is pointer-typed;
// this PC storage therefore keeps a descriptive, unconfirmed identifier.
UMath::Vector3 worldStartPositionOverride = {0.0f,0.0f,0.0f};
// Original Config.cpp01363304, PC00926110 zero-filled configuration storage.
#pragma bss_seg(".bss$387")
int OnlineEnabled;
#pragma bss_seg(MW_ZERO_SECTION)
const char* SkipFEOpponentPresetRide = "";
// Original Config.cpp names01363040/4C/58; PC initial data and BSS.
const char* SkipFEPlayerCar = "bmwm3gtre46";
const char* SkipFEPlayer2Car = "911turbo";
float SkipFEPlayerPerformance = 0.0f;
#pragma bss_seg(".bss$493")
char SkipFERaceID[16];
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(".data$077")
int SkipFENumPlayerCars=1;
#pragma data_seg()
#pragma bss_seg(".bss$103")
int SkipFENumAICars;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(".data$078")
int SkipFENumLaps=2;
#pragma data_seg()
eTrackDirection SkipFETrackDirection=eDIRECTION_FORWARD;
int SkipFEPoint2Point=0;
int SkipFEDamageEnabled=1;
int SkipFEPovType1=2;
int SkipFEControllerConfig1=-1;
int SkipFEControllerConfig2=-1;
#pragma bss_seg(".bss$102")
int SkipFEMaxCops;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(push, ".data$W22")
int SkipFEDisableCops=1;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$W00")
int SkipFEDisableTraffic;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$101")
int SkipFEHelicopter;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$104")
int SkipFETrafficDensity;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma data_seg(".data$080")
float SkipFETrafficOncoming=0.5f;
#pragma data_seg()
#pragma bss_seg(push, ".bss$Y95")
RaceTypes SkipFERaceType;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$544")
eOpponentStrength SkipFEDifficulty=eOPPONENTSTRENGTH_MEDIUM;
#pragma data_seg(pop)
extern int IsSoundEnabled;
extern int IsAudioStreamingEnabled;
extern int IsSpeechEnabled;
extern int IsNISAudioEnabled;
#pragma data_seg(".data$089")
int IsMemcardEnabled = 1; // Original PS2 name/type; PC008F8708 contains1.
#pragma data_seg()
#pragma data_seg(".data$090")
int IsAutoSaveEnabled = 1; // Original PS2 name/type; PC008F870C contains1.
#pragma data_seg()
#pragma bss_seg(".bss$144")
bool UnlockAllThings;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(push, ".bss$W27")
bool SkipCareerIntro;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$Z14")
bool SkipDDayRaces;
#pragma bss_seg(pop)
#pragma data_seg(".data$083")
bool EnableParticleSystem = true;
#pragma data_seg()
#pragma bss_seg(push, ".bss$789")
int SkipNISs; // Original Config.cpp01363154; native zero-filled009260C0.
#pragma bss_seg(push, ".bss$X19")
int SkipMovies; // Original PS2 name/type; PC zero-filled word00926144.
#pragma bss_seg(pop)
#pragma bss_seg(pop)

// Original global at008F86A4.
#pragma data_seg(".data$075")
int SkipFETrackNumber=2000;
#pragma data_seg()

// PC 00667440. The initializer fixes only the -1 sentinel.
void InitConfig()
{
    if(SkipFETrackNumber==-1) SkipFETrackNumber=2000;
}

// PC00667460. All fields use the native configuration channel and order.
void JoylogConfigItems()
{
    SkipFE=static_cast<int>(Joylog::AddOrGetData(SkipFE,32,JOYLOG_CHANNEL_CONFIG));
    SkipFETrackNumber=static_cast<int>(Joylog::AddOrGetData(SkipFETrackNumber,32,JOYLOG_CHANNEL_CONFIG));
    SkipFENumPlayerCars=static_cast<int>(Joylog::AddOrGetData(SkipFENumPlayerCars,32,JOYLOG_CHANNEL_CONFIG));
    SkipFENumAICars=static_cast<int>(Joylog::AddOrGetData(SkipFENumAICars,32,JOYLOG_CHANNEL_CONFIG));
    SkipFENumLaps=static_cast<int>(Joylog::AddOrGetData(SkipFENumLaps,32,JOYLOG_CHANNEL_CONFIG));
    SkipFERaceType=static_cast<RaceTypes>(Joylog::AddOrGetData(SkipFERaceType,32,JOYLOG_CHANNEL_CONFIG));
    SkipFEMaxCops=static_cast<int>(Joylog::AddOrGetData(SkipFEMaxCops,32,JOYLOG_CHANNEL_CONFIG));
    SkipFEHelicopter=static_cast<int>(Joylog::AddOrGetData(SkipFEHelicopter,32,JOYLOG_CHANNEL_CONFIG));
    SkipFETrafficDensity=static_cast<int>(Joylog::AddOrGetData(SkipFETrafficDensity,32,JOYLOG_CHANNEL_CONFIG));
    SkipFETrafficOncoming=Joylog::AddOrGetData(SkipFETrafficOncoming,JOYLOG_CHANNEL_CONFIG);
    SkipFEDifficulty=static_cast<eOpponentStrength>(Joylog::AddOrGetData(SkipFEDifficulty,32,JOYLOG_CHANNEL_CONFIG));
    IsSoundEnabled=static_cast<int>(Joylog::AddOrGetData(IsSoundEnabled,32,JOYLOG_CHANNEL_CONFIG));
    IsAudioStreamingEnabled=static_cast<int>(Joylog::AddOrGetData(IsAudioStreamingEnabled,32,JOYLOG_CHANNEL_CONFIG));
    IsSpeechEnabled=static_cast<int>(Joylog::AddOrGetData(IsSpeechEnabled,32,JOYLOG_CHANNEL_CONFIG));
    IsNISAudioEnabled=static_cast<int>(Joylog::AddOrGetData(IsNISAudioEnabled,32,JOYLOG_CHANNEL_CONFIG));
    SkipMovies=static_cast<int>(Joylog::AddOrGetData(SkipMovies,32,JOYLOG_CHANNEL_CONFIG));
    IsMemcardEnabled=static_cast<int>(Joylog::AddOrGetData(IsMemcardEnabled,32,JOYLOG_CHANNEL_CONFIG));
    IsAutoSaveEnabled=static_cast<int>(Joylog::AddOrGetData(IsAutoSaveEnabled,32,JOYLOG_CHANNEL_CONFIG));
    UnlockAllThings=Joylog::AddOrGetData(UnlockAllThings,32,JOYLOG_CHANNEL_CONFIG)!=0;
    EmergencySaveMemory=static_cast<int>(Joylog::AddOrGetData(EmergencySaveMemory,32,JOYLOG_CHANNEL_CONFIG));
    Joylog::AddOrGetData(SkipFERaceID,JOYLOG_CHANNEL_CONFIG);
}

// Separate original own procedures, independently called by WriteJoylogFileHeader.
void LoadConfigItems() { JoylogConfigItems(); }
void SaveConfigItems() { JoylogConfigItems(); }

// Original Config.cpp global01363370; native92612C is a zero-filled 32-bit word.
int MikeMannBuild;

bool AllowUnrestrictedCarCamera;
