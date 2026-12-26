#include "../../world/TrackInfo.hpp"
#include "../../generated/attribsys/classes/frontend.h"
#include "../database/FEDatabase.hpp"
#include "../database/RaceDB.hpp"

HighScoresDatabase::HighScoresDatabase() throw() {}
#include "../../Gameplay/GRaceDatabase.h"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEList.h"
#include "../../Interfaces/simables/IAI.h"

static int PackedPursuitDuration(IPursuit* pursuit)
{
    const double duration=pursuit->GetPursuitDuration();
    return static_cast<int>(static_cast<long long>(duration*4000.0+0.5));
}
static void AddPursuitCounter(int& destination,int value)
{
    destination=static_cast<int>(static_cast<unsigned int>(destination)+static_cast<unsigned int>(value));
}

void HighScoresDatabase::CommitPursuitInfo(IPursuit* iPursuit,unsigned int car_name_hash,int bounty,unsigned int num_infractions)
{
    PreviouslyPursuedCarNameHash=car_name_hash;
    const int cost=static_cast<int>(iPursuit->CalcTotalCostToState());
    if(iPursuit->IsPerpBusted()) return;

    AddPursuitCounter(CostToStateDetails.mNumCopCarsDeployed,iPursuit->GetNumCopCarsDeployed());
    AddPursuitCounter(CostToStateDetails.mNumHeliSpikeStripsDeployed,iPursuit->GetNumHeliSpikeStripDeployed());
    AddPursuitCounter(CostToStateDetails.mNumPropertiesDamaged,iPursuit->GetNumPropertyDamaged());
    AddPursuitCounter(CostToStateDetails.mNumRoadblocksDeployed,iPursuit->GetNumRoadblocksDeployed());
    AddPursuitCounter(CostToStateDetails.mNumSpikeStripsDeployed,iPursuit->GetNumSpikeStripsDeployed());
    AddPursuitCounter(CostToStateDetails.mNumSupportVehiclesDeployed,iPursuit->GetNumSupportVehiclesDeployed());
    AddPursuitCounter(CostToStateDetails.mNumTrafficCarsHit,iPursuit->GetNumTrafficCarsHit());
    AddPursuitCounter(CostToStateDetails.mPropertyDamageValue,iPursuit->GetValueOfPropertyDamaged());
    CareerPursuitDetails.IncValue(PD_PURUSIT_LENGTH,PackedPursuitDuration(iPursuit));
    CareerPursuitDetails.IncValue(PD_COPS_INVOLVED,iPursuit->GetTotalNumCopsInvolved());
    CareerPursuitDetails.IncValue(PD_COPS_DAMAGED,iPursuit->GetNumCopsDamaged());
    CareerPursuitDetails.IncValue(PD_COPS_DESTROYED,iPursuit->GetNumCopsDestroyed());
    CareerPursuitDetails.IncValue(PD_SPIKESTRIPS_DODGED,iPursuit->GetNumSpikeStripsDodged());
    CareerPursuitDetails.IncValue(PD_ROADBLOCKS_DODGED,iPursuit->GetNumRoadblocksDodged());
    CareerPursuitDetails.IncValue(PD_HELICOPTERS_INVOLVED,iPursuit->GetNumHeliSpawns());
    CareerPursuitDetails.IncValue(PD_COST_TO_STATE,cost);

    if(PackedPursuitDuration(iPursuit)>BestPursuitRankings[PD_PURUSIT_LENGTH].Value)
    { BestPursuitRankings[PD_PURUSIT_LENGTH].Value=PackedPursuitDuration(iPursuit);BestPursuitRankings[PD_PURUSIT_LENGTH].CarNameHash=car_name_hash; }
    if(iPursuit->GetTotalNumCopsInvolved()>BestPursuitRankings[PD_COPS_INVOLVED].Value)
    { BestPursuitRankings[PD_COPS_INVOLVED].Value=iPursuit->GetTotalNumCopsInvolved();BestPursuitRankings[PD_COPS_INVOLVED].CarNameHash=car_name_hash; }
    if(iPursuit->GetNumCopsDamaged()>BestPursuitRankings[PD_COPS_DAMAGED].Value)
    { BestPursuitRankings[PD_COPS_DAMAGED].Value=iPursuit->GetNumCopsDamaged();BestPursuitRankings[PD_COPS_DAMAGED].CarNameHash=car_name_hash; }
    if(iPursuit->GetNumCopsDestroyed()>BestPursuitRankings[PD_COPS_DESTROYED].Value)
    { BestPursuitRankings[PD_COPS_DESTROYED].Value=iPursuit->GetNumCopsDestroyed();BestPursuitRankings[PD_COPS_DESTROYED].CarNameHash=car_name_hash; }
    if(iPursuit->GetNumSpikeStripsDodged()>BestPursuitRankings[PD_SPIKESTRIPS_DODGED].Value)
    { BestPursuitRankings[PD_SPIKESTRIPS_DODGED].Value=iPursuit->GetNumSpikeStripsDodged();BestPursuitRankings[PD_SPIKESTRIPS_DODGED].CarNameHash=car_name_hash; }
    if(iPursuit->GetNumRoadblocksDodged()>BestPursuitRankings[PD_ROADBLOCKS_DODGED].Value)
    { BestPursuitRankings[PD_ROADBLOCKS_DODGED].Value=iPursuit->GetNumRoadblocksDodged();BestPursuitRankings[PD_ROADBLOCKS_DODGED].CarNameHash=car_name_hash; }
    if(iPursuit->GetNumHeliSpawns()>BestPursuitRankings[PD_HELICOPTERS_INVOLVED].Value)
    { BestPursuitRankings[PD_HELICOPTERS_INVOLVED].Value=iPursuit->GetNumHeliSpawns();BestPursuitRankings[PD_HELICOPTERS_INVOLVED].CarNameHash=car_name_hash; }
    if(static_cast<int>(num_infractions)>BestPursuitRankings[PD_NUM_INFRACTIONS].Value)
    { BestPursuitRankings[PD_NUM_INFRACTIONS].Value=static_cast<int>(num_infractions);BestPursuitRankings[PD_NUM_INFRACTIONS].CarNameHash=car_name_hash; }
    if(cost>BestPursuitRankings[PD_COST_TO_STATE].Value)
    { BestPursuitRankings[PD_COST_TO_STATE].Value=cost;BestPursuitRankings[PD_COST_TO_STATE].CarNameHash=car_name_hash; }
    if(bounty>BestPursuitRankings[PD_BOUNTY].Value)
    { BestPursuitRankings[PD_BOUNTY].Value=bounty;BestPursuitRankings[PD_BOUNTY].CarNameHash=car_name_hash; }

    int insert=5;
    for(int row=0;row<5;++row)
        if(bounty>TopEvadedPursuitScores[row].Bounty) { insert=row;break; }
    for(int row=4;row>insert;--row) TopEvadedPursuitScores[row]=TopEvadedPursuitScores[row-1];
    if(insert==5) return;
    TopEvadedPursuitDetail& detail=TopEvadedPursuitScores[insert];
    detail.GeneratePursuitID();
    detail.Bounty=bounty;
    detail.CarNameHash=car_name_hash;
    detail.Length=PackedPursuitDuration(iPursuit);
    detail.NumCops=iPursuit->GetTotalNumCopsInvolved();
    detail.NumCopsDamaged=iPursuit->GetNumCopsDamaged();
    detail.NumCopsDestroyed=iPursuit->GetNumCopsDestroyed();
    detail.NumHelicopters=iPursuit->GetNumHeliSpawns();
    detail.NumInfractions=static_cast<int>(num_infractions);
    detail.NumRoadblocksDodged=iPursuit->GetNumRoadblocksDodged();
    detail.NumSpikeStripsDodged=iPursuit->GetNumSpikeStripsDodged();
    detail.TotalCostToState=cost;
}

void FixDot(char* buffer, int size)
{
    for (int i = 0; i < size; ++i) if (buffer[i] == '.') buffer[i] = '_';
}

unsigned int CalcLanguageHash(const char* prefix, GRaceParameters* pRaceParams)
{
    char buffer[64];
    FEngSNPrintf(buffer, 64, "%s%s", prefix, pRaceParams->GetEventID());
    FixDot(buffer, 64);
    return FEHashUpper(buffer);
}

void RaceSettings::Default()
{
    AISkill = 1;
    CopDensity = 1;
    TrafficDensity = 1;
    CatchUp = true;
    NumOpponents = 3;
    CopsOn = false;
    TrackDirection = 0;
    NumLaps = 2;
    IsLapKO = false;
    SelectedCar[0] = 0;
    SelectedCar[1] = 0;
    RegionFilterBits = 3;
}

void HighScoresDatabase::CommitHighScoresPreRace(eHighScoresRaceTypes race_type, bool is_splPD_screen)
{
    ++TotalStarts;
    if (race_type != HS_RACE_TYPE_UNKNOWN) ++RaceTypeScores[race_type].TotalStarts;
    if (is_splPD_screen) ++SplitScreenScores.TotalStarts;
}

void HighScoresDatabase::CommitHighScoresPauseQuit()
{ ++TotalLosses; }

TrackHighScore* HighScoresDatabase::FindHighScore(int track, int direction, int num_laps)
{
    for (int i = 0; i < 320; ++i)
        if (TrackHighScoreTable[i].TrackNumber == track && TrackHighScoreTable[i].Direction == direction && TrackHighScoreTable[i].NumLaps == num_laps)
            return &TrackHighScoreTable[i];
    return 0;
}

TrackHighScore* HighScoresDatabase::GetEmptyHighScore()
{
    for (int i = 0; i < 320; ++i) if (TrackHighScoreTable[i].TrackNumber == 0) return &TrackHighScoreTable[i];
    return 0;
}

bool HighScoresDatabase::DidPlayerBreakRecord(eHighScoresRaceTypes race_type , TrackHighScore* highScore, FinishedRaceStatsEntry* stats)
{
    if (stats->BestLapTime.IsSet())
        return stats->BestLapTime.GetPackedTime() < highScore->BestLapTime ? true : false;
    return false;
}

bool HighScoresDatabase::MaybeAddTrackHighScore(eHighScoresRaceTypes race_type, int track, int direction, int laps, FinishedRaceStatsEntry* stats)
{
    TrackHighScore* highScore = FindHighScore(track, direction, laps);
    bool changed = false;
    if (highScore)
    {
        if (DidPlayerBreakRecord(race_type, highScore, stats)) changed = true;
    }
    else
    {
        highScore = GetEmptyHighScore();
        if (highScore && stats->BestLapTime.IsSet() && stats->BestLapTime.GetSeconds() != 0.0f)
        {
            highScore->TrackNumber = static_cast<short>(track);
            highScore->Direction = static_cast<signed char>(direction);
            highScore->NumLaps = static_cast<signed char>(laps);
            changed = true;
        }
    }
    if (changed && stats->BestLapTime.IsSet()) highScore->BestLapTime = static_cast<int>(stats->BestLapTime.GetPackedTime());
    return changed;
}

bool HighScoresDatabase::IsAHighScore(eHighScoresRaceTypes race_type , int track , int direction , int laps , FinishedRaceStatsEntry* stats)
{
    if (stats->WasRecordBreaker != 0)
        return true;
    return false;
}

float HighScoresDatabase::GetWinPercentage()
{
    float starts = static_cast<float>(TotalStarts);
    const float wins=static_cast<float>(TotalWins);
    return starts != 0.0f ? wins / starts : 0.0f;
}

void HighScoresDatabase::Default()
{ std::memset(this, 0, sizeof(HighScoresDatabase)); }

void HighScoresDatabase::DebugPrint()
{
    for (int i = 0; i < 320; ++i)
    {
        if (TrackHighScoreTable[i].TrackNumber != 0)
        {
            Timer time(TrackHighScoreTable[i].BestLapTime);
            char buffer[16];
            time.PrintToString(buffer, 0);
        }
    }
}

void TopEvadedPursuitDetail::GeneratePursuitID()
{
    PursuitName[0] = 'M';
    PursuitName[1] = 'W';
    PursuitName[2] = '-';
    char* out = reinterpret_cast<char*>(this) + 3;
    for (int i = 0; i < 11; ++i)
    {
        if (i & 1) *out = static_cast<char>(bRandom(26) + 'A');
        else *out = static_cast<char>(bRandom(10) + '0');
        ++out;
    }
    PursuitName[11] = 0;
}

void FinishedRaceStatsEntry::Construct(RacingCar* racing_car , bool ignore_online_info )
{}

void cFinishedRaceStats::Construct(Race* race )
{}

FinishedRaceStatsEntry* cFinishedRaceStats::GetStatsForDriver(int driver_number)
{
    for (int i = 0; i < NumStats; ++i) if (RaceStats[i].DriverNumber == driver_number) return &RaceStats[i];
    return 0;
}

FinishedRaceStatsEntry* cFinishedRaceStats::GetFinisher(int position)
{
    for (int i = 0; i < NumStats; ++i) if (RaceStats[i].FinishPosition == position) return &RaceStats[i];
    return 0;
}

void CareerPursuitScores::IncValue(ePursuitDetailTypes type, int amount)
{
    if (type != PD_PURUSIT_LENGTH)
        Value[type] += amount;
    else
    {
        Timer time(Value[0]);
        time += Timer(amount);
        Value[0] = static_cast<int>(time.GetPackedTime());
    }
}

#pragma inline_depth(0)
int CareerPursuitScores::GetValue(ePursuitDetailTypes type) const
{
    if (type == PD_NUM_INFRACTIONS)
    {
        FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
        unsigned int unserved = cars->GetTotalNumInfractions(true);
        return static_cast<int>(unserved + cars->GetTotalNumInfractions(false));
    }
    if (type == PD_BOUNTY) return static_cast<int>(FEDatabase->GetPlayerCarStable(0)->GetTotalBounty());
    return Value[type];
}
#pragma inline_depth()

unsigned int HighScoresDatabase::GetPreviouslyPursuedCarNameHash() const
{
    if (!PreviouslyPursuedCarNameHash) return 0;
    FECarRecord car;
    car.FEKey = PreviouslyPursuedCarNameHash;
    return car.GetNameHash();
}

int HighScoresDatabase::CalcPursuitRank(ePursuitDetailTypes type, bool career_rank)
{
    unsigned int key;
    switch (type)
    {
    case 0: key = Attrib::StringToKey(career_rank ? "pursuit_length" : "pursuit_length_in_pursuit"); break;
    case 1: key = Attrib::StringToKey(career_rank ? "cops_involved" : "cops_involved_in_pursuit"); break;
    case 2: key = Attrib::StringToKey(career_rank ? "cops_damaged" : "cops_damaged_in_pursuit"); break;
    case 3: key = Attrib::StringToKey(career_rank ? "cops_destroyed" : "cops_destroyed_in_pursuit"); break;
    case 4: key = Attrib::StringToKey(career_rank ? "tire_spikes_dodged" : "tire_spikes_dodged_in_pursuit"); break;
    case 5: key = Attrib::StringToKey(career_rank ? "roadblocks_dodged" : "roadblocks_dodged_in_pursuit"); break;
    case 6: key = Attrib::StringToKey(career_rank ? "helis_involved" : "helis_involved_in_pursuit"); break;
    case 7: key = Attrib::StringToKey(career_rank ? "cost_to_state" : "cost_to_state_in_pursuit"); break;
    case 8: key = Attrib::StringToKey(career_rank ? "total_infractions" : "total_infractions_in_pursuit"); break;
    case 9: key = Attrib::StringToKey(career_rank ? "bounty" : "bounty_in_pursuit"); break;
    default: key = 0; break;
    }
    Attrib::Gen::frontend rankings(key, 0, 0);
    int rank = 16;
    if (rankings.IsValid() && rankings.Num_RapSheetRanks() == 15)
    {
        int value = career_rank ? CareerPursuitDetails.GetValue(type) : BestPursuitRankings[type].Value;
        bool time = type == PD_PURUSIT_LENGTH;
        for (int i = 0; i < static_cast<int>(rankings.Num_RapSheetRanks()); ++i)
        {
            float limit = rankings.RapSheetRanks(i);
            bool reached;
            if (time) reached = Timer(value) >= Timer(limit);
            else reached = value >= static_cast<int>(static_cast<long long>(limit));
            if (reached)
            {
                rank = i + 1;
                break;
            }
        }
    }
    return rank;
}

void HighScoresDatabase::GetCareerCST(RAP_CTS_ITEM item, int& quantity, unsigned int& value) const
{
    switch (item)
    {
    case RAP_CTS_HELI_SPAWN:
        quantity = CareerPursuitDetails.GetValue(PD_HELICOPTERS_INVOLVED);
        value = static_cast<unsigned int>(quantity) * 2000u;
        break;
    case RAP_CTS_SUPPORT_VEHICLE_DEPLOYED:
        quantity = CostToStateDetails.mNumSupportVehiclesDeployed;
        value = static_cast<unsigned int>(quantity) * 450u;
        break;
    case RAP_CTS_COP_CAR_DEPLOYED:
        quantity = CostToStateDetails.mNumCopCarsDeployed;
        value = static_cast<unsigned int>(quantity) * 250u;
        break;
    case RAP_CTS_COP_DESTROYED:
        quantity = CareerPursuitDetails.GetValue(PD_COPS_DESTROYED);
        value = static_cast<unsigned int>(quantity) * 5000u;
        break;
    case RAP_CTS_COP_DAMAGED:
        quantity = CareerPursuitDetails.GetValue(PD_COPS_DAMAGED);
        value = static_cast<unsigned int>(quantity) * 250u;
        break;
    case RAP_CTS_ROADBLOCK_DEPLOYED:
        quantity = CostToStateDetails.mNumRoadblocksDeployed;
        value = static_cast<unsigned int>(quantity) * 500u;
        break;
    case RAP_CTS_SPIKE_STRIP_DEPLOYED:
        quantity = CostToStateDetails.mNumSpikeStripsDeployed;
        value = static_cast<unsigned int>(quantity) * 250u;
        break;
    case RAP_CTS_HELI_SPIKE_STRIP_DEPLOYED:
        quantity = CostToStateDetails.mNumHeliSpikeStripsDeployed;
        value = static_cast<unsigned int>(quantity) * 225u;
        break;
    case RAP_CTS_TRAFFIC_CAR_HIT:
        quantity = CostToStateDetails.mNumTrafficCarsHit;
        value = static_cast<unsigned int>(quantity) * 500u;
        break;
    case RAP_CTS_PROPERTY_DAMAGE:
        quantity = CostToStateDetails.mNumPropertiesDamaged;
        value = static_cast<unsigned int>(CostToStateDetails.mPropertyDamageValue);
        break;
    }
}

void HighScoresDatabase::CommitHighScoresPostRace(eHighScoresRaceTypes race_type, int track, int direction, int laps, int is_splPD_screen, FinishedRaceStatsEntry* stats)
{
    if (!stats) return;
    const int won = stats->FinishPosition == 1;
    const int lost = stats->FinishPosition != 1;
    if (race_type != HS_RACE_TYPE_UNKNOWN) RaceTypeScores[race_type].TotalWins += won;
    if (is_splPD_screen) SplitScreenScores.TotalWins = won;
    TotalOdometer += stats->Odometer;
    TotalWins += stats->FinishPosition == 1;
    TotalLosses += lost;
    stats->WasRecordBreaker = MaybeAddTrackHighScore(race_type, track, direction, laps, stats);
    TrackInfo::GetTrackInfo(track);
    DebugPrint();
}

void OnlineRaceParameters::Default()
{
    TrackDirection=0;
    NumLaps=3;
    CopDensity=0;
    SunPhase=0;
}
