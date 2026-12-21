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

void HighScoresDatabase::CommitPursuitInfo(IPursuit* pursuit,unsigned int car,int bounty,unsigned int infractions)
{
    PreviouslyPursuedCarNameHash=car;
    const int cost=static_cast<int>(pursuit->CalcTotalCostToState());
    if(pursuit->IsPerpBusted()) return;

    AddPursuitCounter(CostToStateDetails.mNumCopCarsDeployed,pursuit->GetNumCopCarsDeployed());
    AddPursuitCounter(CostToStateDetails.mNumHeliSpikeStripsDeployed,pursuit->GetNumHeliSpikeStripDeployed());
    AddPursuitCounter(CostToStateDetails.mNumPropertiesDamaged,pursuit->GetNumPropertyDamaged());
    AddPursuitCounter(CostToStateDetails.mNumRoadblocksDeployed,pursuit->GetNumRoadblocksDeployed());
    AddPursuitCounter(CostToStateDetails.mNumSpikeStripsDeployed,pursuit->GetNumSpikeStripsDeployed());
    AddPursuitCounter(CostToStateDetails.mNumSupportVehiclesDeployed,pursuit->GetNumSupportVehiclesDeployed());
    AddPursuitCounter(CostToStateDetails.mNumTrafficCarsHit,pursuit->GetNumTrafficCarsHit());
    AddPursuitCounter(CostToStateDetails.mPropertyDamageValue,pursuit->GetValueOfPropertyDamaged());
    CareerPursuitDetails.IncValue(PD_PURUSIT_LENGTH,PackedPursuitDuration(pursuit));
    CareerPursuitDetails.IncValue(PD_COPS_INVOLVED,pursuit->GetTotalNumCopsInvolved());
    CareerPursuitDetails.IncValue(PD_COPS_DAMAGED,pursuit->GetNumCopsDamaged());
    CareerPursuitDetails.IncValue(PD_COPS_DESTROYED,pursuit->GetNumCopsDestroyed());
    CareerPursuitDetails.IncValue(PD_SPIKESTRIPS_DODGED,pursuit->GetNumSpikeStripsDodged());
    CareerPursuitDetails.IncValue(PD_ROADBLOCKS_DODGED,pursuit->GetNumRoadblocksDodged());
    CareerPursuitDetails.IncValue(PD_HELICOPTERS_INVOLVED,pursuit->GetNumHeliSpawns());
    CareerPursuitDetails.IncValue(PD_COST_TO_STATE,cost);

    if(PackedPursuitDuration(pursuit)>BestPursuitRankings[PD_PURUSIT_LENGTH].Value)
    { BestPursuitRankings[PD_PURUSIT_LENGTH].Value=PackedPursuitDuration(pursuit);BestPursuitRankings[PD_PURUSIT_LENGTH].CarNameHash=car; }
    if(pursuit->GetTotalNumCopsInvolved()>BestPursuitRankings[PD_COPS_INVOLVED].Value)
    { BestPursuitRankings[PD_COPS_INVOLVED].Value=pursuit->GetTotalNumCopsInvolved();BestPursuitRankings[PD_COPS_INVOLVED].CarNameHash=car; }
    if(pursuit->GetNumCopsDamaged()>BestPursuitRankings[PD_COPS_DAMAGED].Value)
    { BestPursuitRankings[PD_COPS_DAMAGED].Value=pursuit->GetNumCopsDamaged();BestPursuitRankings[PD_COPS_DAMAGED].CarNameHash=car; }
    if(pursuit->GetNumCopsDestroyed()>BestPursuitRankings[PD_COPS_DESTROYED].Value)
    { BestPursuitRankings[PD_COPS_DESTROYED].Value=pursuit->GetNumCopsDestroyed();BestPursuitRankings[PD_COPS_DESTROYED].CarNameHash=car; }
    if(pursuit->GetNumSpikeStripsDodged()>BestPursuitRankings[PD_SPIKESTRIPS_DODGED].Value)
    { BestPursuitRankings[PD_SPIKESTRIPS_DODGED].Value=pursuit->GetNumSpikeStripsDodged();BestPursuitRankings[PD_SPIKESTRIPS_DODGED].CarNameHash=car; }
    if(pursuit->GetNumRoadblocksDodged()>BestPursuitRankings[PD_ROADBLOCKS_DODGED].Value)
    { BestPursuitRankings[PD_ROADBLOCKS_DODGED].Value=pursuit->GetNumRoadblocksDodged();BestPursuitRankings[PD_ROADBLOCKS_DODGED].CarNameHash=car; }
    if(pursuit->GetNumHeliSpawns()>BestPursuitRankings[PD_HELICOPTERS_INVOLVED].Value)
    { BestPursuitRankings[PD_HELICOPTERS_INVOLVED].Value=pursuit->GetNumHeliSpawns();BestPursuitRankings[PD_HELICOPTERS_INVOLVED].CarNameHash=car; }
    if(static_cast<int>(infractions)>BestPursuitRankings[PD_NUM_INFRACTIONS].Value)
    { BestPursuitRankings[PD_NUM_INFRACTIONS].Value=static_cast<int>(infractions);BestPursuitRankings[PD_NUM_INFRACTIONS].CarNameHash=car; }
    if(cost>BestPursuitRankings[PD_COST_TO_STATE].Value)
    { BestPursuitRankings[PD_COST_TO_STATE].Value=cost;BestPursuitRankings[PD_COST_TO_STATE].CarNameHash=car; }
    if(bounty>BestPursuitRankings[PD_BOUNTY].Value)
    { BestPursuitRankings[PD_BOUNTY].Value=bounty;BestPursuitRankings[PD_BOUNTY].CarNameHash=car; }

    int insert=5;
    for(int row=0;row<5;++row)
        if(bounty>TopEvadedPursuitScores[row].Bounty) { insert=row;break; }
    for(int row=4;row>insert;--row) TopEvadedPursuitScores[row]=TopEvadedPursuitScores[row-1];
    if(insert==5) return;
    TopEvadedPursuitDetail& detail=TopEvadedPursuitScores[insert];
    detail.GeneratePursuitID();
    detail.Bounty=bounty;
    detail.CarNameHash=car;
    detail.Length=PackedPursuitDuration(pursuit);
    detail.NumCops=pursuit->GetTotalNumCopsInvolved();
    detail.NumCopsDamaged=pursuit->GetNumCopsDamaged();
    detail.NumCopsDestroyed=pursuit->GetNumCopsDestroyed();
    detail.NumHelicopters=pursuit->GetNumHeliSpawns();
    detail.NumInfractions=static_cast<int>(infractions);
    detail.NumRoadblocksDodged=pursuit->GetNumRoadblocksDodged();
    detail.NumSpikeStripsDodged=pursuit->GetNumSpikeStripsDodged();
    detail.TotalCostToState=cost;
}
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(HighScoresDatabase)==3032,"Native high-scores storage extent");
static_assert(sizeof(TopEvadedPursuitDetail)==56,"Native top-pursuit copy stride");
#endif

void FixDot(char* buffer, int size)
{
    for (int i = 0; i < size; ++i) if (buffer[i] == '.') buffer[i] = '_';
}

unsigned int CalcLanguageHash(const char* prefix, GRaceParameters* parameters)
{
    char buffer[64];
    FEngSNPrintf(buffer, 64, "%s%s", prefix, parameters->GetEventID());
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

void HighScoresDatabase::CommitHighScoresPreRace(eHighScoresRaceTypes type, bool splitScreen)
{
    ++TotalStarts;
    if (type != HS_RACE_TYPE_UNKNOWN) ++RaceTypeScores[type].TotalStarts;
    if (splitScreen) ++SplitScreenScores.TotalStarts;
}

void HighScoresDatabase::CommitHighScoresPauseQuit()
{ ++TotalLosses; }

TrackHighScore* HighScoresDatabase::FindHighScore(int track, int direction, int laps)
{
    for (int i = 0; i < 320; ++i)
        if (TrackHighScoreTable[i].TrackNumber == track && TrackHighScoreTable[i].Direction == direction && TrackHighScoreTable[i].NumLaps == laps)
            return &TrackHighScoreTable[i];
    return 0;
}

TrackHighScore* HighScoresDatabase::GetEmptyHighScore()
{
    for (int i = 0; i < 320; ++i) if (TrackHighScoreTable[i].TrackNumber == 0) return &TrackHighScoreTable[i];
    return 0;
}

bool HighScoresDatabase::DidPlayerBreakRecord(eHighScoresRaceTypes type , TrackHighScore* highScore, FinishedRaceStatsEntry* stats)
{
    if (stats->BestLapTime.IsSet())
        return stats->BestLapTime.GetPackedTime() < highScore->BestLapTime ? true : false;
    return false;
}

bool HighScoresDatabase::MaybeAddTrackHighScore(eHighScoresRaceTypes type, int track, int direction, int laps, FinishedRaceStatsEntry* stats)
{
    TrackHighScore* highScore = FindHighScore(track, direction, laps);
    bool changed = false;
    if (highScore)
    {
        if (DidPlayerBreakRecord(type, highScore, stats)) changed = true;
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

bool HighScoresDatabase::IsAHighScore(eHighScoresRaceTypes type , int track , int direction , int laps , FinishedRaceStatsEntry* stats)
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

void FinishedRaceStatsEntry::Construct(RacingCar* car , bool ignoreOnlineInfo )
{}

void cFinishedRaceStats::Construct(Race* race )
{}

FinishedRaceStatsEntry* cFinishedRaceStats::GetStatsForDriver(int driver)
{
    for (int i = 0; i < NumStats; ++i) if (RaceStats[i].DriverNumber == driver) return &RaceStats[i];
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

int HighScoresDatabase::CalcPursuitRank(ePursuitDetailTypes type, bool careerRank)
{
    unsigned int key;
    switch (type)
    {
    case 0: key = Attrib::StringToKey(careerRank ? "pursuit_length" : "pursuit_length_in_pursuit"); break;
    case 1: key = Attrib::StringToKey(careerRank ? "cops_involved" : "cops_involved_in_pursuit"); break;
    case 2: key = Attrib::StringToKey(careerRank ? "cops_damaged" : "cops_damaged_in_pursuit"); break;
    case 3: key = Attrib::StringToKey(careerRank ? "cops_destroyed" : "cops_destroyed_in_pursuit"); break;
    case 4: key = Attrib::StringToKey(careerRank ? "tire_spikes_dodged" : "tire_spikes_dodged_in_pursuit"); break;
    case 5: key = Attrib::StringToKey(careerRank ? "roadblocks_dodged" : "roadblocks_dodged_in_pursuit"); break;
    case 6: key = Attrib::StringToKey(careerRank ? "helis_involved" : "helis_involved_in_pursuit"); break;
    case 7: key = Attrib::StringToKey(careerRank ? "cost_to_state" : "cost_to_state_in_pursuit"); break;
    case 8: key = Attrib::StringToKey(careerRank ? "total_infractions" : "total_infractions_in_pursuit"); break;
    case 9: key = Attrib::StringToKey(careerRank ? "bounty" : "bounty_in_pursuit"); break;
    default: key = 0; break;
    }
    Attrib::Gen::frontend rankings(key, 0, 0);
    int rank = 16;
    if (rankings.IsValid() && rankings.Num_RapSheetRanks() == 15)
    {
        int value = careerRank ? CareerPursuitDetails.GetValue(type) : BestPursuitRankings[type].Value;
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

void HighScoresDatabase::CommitHighScoresPostRace(eHighScoresRaceTypes type, int track, int direction, int laps, int splitScreen, FinishedRaceStatsEntry* stats)
{
    if (!stats) return;
    const int won = stats->FinishPosition == 1;
    const int lost = stats->FinishPosition != 1;
    if (type != HS_RACE_TYPE_UNKNOWN) RaceTypeScores[type].TotalWins += won;
    if (splitScreen) SplitScreenScores.TotalWins = won;
    TotalOdometer += stats->Odometer;
    TotalWins += stats->FinishPosition == 1;
    TotalLosses += lost;
    stats->WasRecordBreaker = MaybeAddTrackHighScore(type, track, direction, laps, stats);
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
