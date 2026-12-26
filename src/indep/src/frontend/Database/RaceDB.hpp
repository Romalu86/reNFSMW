#include <cstring>
#pragma once
#include "../../misc/Timer.hpp"
#include "../../../bware/inc/bware.hpp"
class GRaceParameters;
class RacingCar;
class Race;
class IPursuit;
class RaceSettings
{
public:
    RaceSettings();
    explicit RaceSettings(unsigned int eventHash) { EventHash = eventHash; Default(); }
    void Default();
    void SetSelectedCar(unsigned int car, int player);
    unsigned int GetSelectedCar(int player);
    unsigned int EventHash;
    unsigned char NumLaps, TrackDirection;
    bool IsLapKO;
    unsigned char NumOpponents, AISkill, CopDensity, TrafficDensity;
    bool CatchUp, CopsOn;
    unsigned char RegionFilterBits;
    unsigned int SelectedCar[2];
};
enum ePursuitDetailTypes
{
    PD_PURUSIT_LENGTH=0, PD_COPS_INVOLVED=1, PD_COPS_DAMAGED=2,
    PD_COPS_DESTROYED=3, PD_SPIKESTRIPS_DODGED=4, PD_ROADBLOCKS_DODGED=5,
    PD_HELICOPTERS_INVOLVED=6, PD_COST_TO_STATE=7, PD_NUM_CAREER_TO_STORE=8,
    PD_NUM_INFRACTIONS=8, PD_BOUNTY=9, PD_NUM_SINGLE_PURSUIT_TO_STORE=10, PD_NUM_PD_TYPES=10
};
enum eHighScoresRaceTypes { HS_RACE_TYPE_UNKNOWN=-1, HS_RACE_TYPE_SPRINT=0, HS_RACE_TYPE_CIRCUIT=1, NUM_HS_RACE_TYPES=2 };
enum RAP_CTS_ITEM
{
    RAP_CTS_HELI_SPAWN=0, RAP_CTS_SUPPORT_VEHICLE_DEPLOYED=1,
    RAP_CTS_COP_CAR_DEPLOYED=2, RAP_CTS_COP_DESTROYED=3, RAP_CTS_COP_DAMAGED=4,
    RAP_CTS_ROADBLOCK_DEPLOYED=5, RAP_CTS_SPIKE_STRIP_DEPLOYED=6,
    RAP_CTS_HELI_SPIKE_STRIP_DEPLOYED=7, RAP_CTS_TRAFFIC_CAR_HIT=8, RAP_CTS_PROPERTY_DAMAGE=9
};
class FinishedRaceStatsEntry
{
public:
    void Construct(RacingCar* racing_car, bool ignore_online_info);
    Timer& GetLapTime(int lap);
    Timer& GetLapRunningTime(int lap);
    int FinishPosition, DriverNumber, FinishReason;
    Timer RaceTime, BestLapTime;
    int HandlingMode;
    float TopSpeed, AverageSpeed;
    Timer LapTimes[11], LapRunningTimes[11];
    int NumLapsCompleted;
    float NumLapsCompletedExact;
    int PositionPerLap[8], NumLapsLead;
    float Odometer;
    Timer ZeroToSixtyTime, QuarterMileTime;
    float QuarterMileSpeed, LongestJump, LongestPowerSlide;
    int WasRecordBreaker;
};
class cFinishedRaceStats
{
public:
    void Construct(Race* race);
    void CalculatePositionsForEachLap();
    FinishedRaceStatsEntry* GetStatsForDriver(int driver_number);
    FinishedRaceStatsEntry* GetFinisher(int position);
    FinishedRaceStatsEntry* GetIndex(int index);
    int GetNumStats();
    FinishedRaceStatsEntry RaceStats[8];
    int NumStats;
};
struct RaceTypeHighScores { int TotalStarts, TotalWins; };
class TopEvadedPursuitDetail
{
public:
    TopEvadedPursuitDetail();
    void GeneratePursuitID();
    char PursuitName[12];
    unsigned int CarNameHash;
    int Bounty, Length, NumCops, NumCopsDamaged, NumCopsDestroyed;
    int NumRoadblocksDodged, NumSpikeStripsDodged, TotalCostToState, NumInfractions, NumHelicopters;
};
class CareerPursuitScores
{
public:
    CareerPursuitScores();
    void IncValue(ePursuitDetailTypes type, int amount);
    int GetValue(ePursuitDetailTypes type) const;
private:
    int Value[8];
};
class PursuitScore
{
public:
    PursuitScore();
    unsigned int CarNameHash;
    int Value;
};
class CostToStateScores
{
public:
    CostToStateScores();
    int mNumRoadblocksDeployed, mNumTrafficCarsHit, mNumSpikeStripsDeployed;
    int mNumHeliSpikeStripsDeployed, mNumCopCarsDeployed, mNumSupportVehiclesDeployed;
    int mPropertyDamageValue, mNumPropertiesDamaged;
};
struct TrackHighScore { short TrackNumber; signed char NumLaps, Direction; int BestLapTime; };
struct PrimaryPlayer {};
class HighScoresDatabase
{
    friend class GameCompletionScreen;
public:
    HighScoresDatabase() throw();
    explicit HighScoresDatabase(PrimaryPlayer primaryPlayer) throw();
    void Default();
    void DebugPrint();
    float GetWinPercentage();
    TrackHighScore* FindHighScore(int track, int direction, int laps);
    bool IsAHighScore(eHighScoresRaceTypes race_type, int track, int direction, int laps, FinishedRaceStatsEntry* stats);
    void CommitHighScoresPreRace(eHighScoresRaceTypes race_type, bool is_splPD_screen);
    void CommitHighScoresPostRace(eHighScoresRaceTypes race_type, int track, int direction, int laps, int is_splPD_screen, FinishedRaceStatsEntry* stats);
    void CommitHighScoresPauseQuit();
    void CommitPursuitInfo(IPursuit* iPursuit, unsigned int car_name_hash, int bounty, unsigned int num_infractions);
    int CalcPursuitRank(ePursuitDetailTypes type, bool career_rank);
    const TopEvadedPursuitDetail& GetTopEvadedPursuitScores(unsigned short index) const;
    int GetCareerPursuitScore(ePursuitDetailTypes type) const;
    const PursuitScore& GetBestPursuitScore(ePursuitDetailTypes type) const;
    unsigned int GetPreviouslyPursuedCarNameHash() const;
    void GetCareerCST(RAP_CTS_ITEM item, int& quantity, unsigned int& value) const;
    TrackHighScore TrackHighScoreTable[320];
    float TotalOdometer;
    int TotalStarts, TotalWins, TotalLosses;
    RaceTypeHighScores RaceTypeScores[2], SplitScreenScores;
    int TotalDragTotalled;
private:
    TrackHighScore* GetEmptyHighScore();
    bool DidPlayerBreakRecord(eHighScoresRaceTypes race_type, TrackHighScore* highScore, FinishedRaceStatsEntry* stats);
    bool MaybeAddTrackHighScore(eHighScoresRaceTypes race_type, int track, int direction, int laps, FinishedRaceStatsEntry* stats);
    TopEvadedPursuitDetail TopEvadedPursuitScores[5];
    CareerPursuitScores CareerPursuitDetails;
    PursuitScore BestPursuitRankings[10];
    CostToStateScores CostToStateDetails;
    unsigned int PreviouslyPursuedCarNameHash;
};
void FixDot(char* buffer, int size);
unsigned int CalcLanguageHash(const char* prefix, GRaceParameters* parameters);

inline TopEvadedPursuitDetail::TopEvadedPursuitDetail() { std::memset(this, 0, sizeof(TopEvadedPursuitDetail)); }

inline CareerPursuitScores::CareerPursuitScores() { std::memset(this, 0, sizeof(CareerPursuitScores)); }

inline PursuitScore::PursuitScore() { std::memset(this, 0, sizeof(PursuitScore)); }

inline CostToStateScores::CostToStateScores() { std::memset(this, 0, sizeof(CostToStateScores)); }

inline const TopEvadedPursuitDetail& HighScoresDatabase::GetTopEvadedPursuitScores(unsigned short index) const { return TopEvadedPursuitScores[index]; }

inline int HighScoresDatabase::GetCareerPursuitScore(ePursuitDetailTypes type) const { return CareerPursuitDetails.GetValue(type); }

inline const PursuitScore& HighScoresDatabase::GetBestPursuitScore(ePursuitDetailTypes type) const { return BestPursuitRankings[type]; }

inline RaceSettings::RaceSettings()
{
    EventHash = 0;
    NumOpponents = 3;
    AISkill = 1;
    CopDensity = 1;
    TrafficDensity = 1;
    CatchUp = true;
    CopsOn = false;
    TrackDirection = 0;
    NumLaps = 2;
    IsLapKO = false;
    std::memset(SelectedCar, 0, sizeof(SelectedCar));
    RegionFilterBits = 3;
}

class OnlineRaceParameters
{
public:
    void Default();
    unsigned int EventHash;
    unsigned char NumLaps, TrackDirection, CopDensity;
    float SunPhase;
};

inline unsigned int RaceSettings::GetSelectedCar(int player)
{ return SelectedCar[player]; }
inline void RaceSettings::SetSelectedCar(unsigned int car,int player)
{ SelectedCar[player]=car; }
