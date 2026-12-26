#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/MemoryFlags.hpp"
#include "../../Identifiers/MenuFlags.hpp"
#include "../../Identifiers/ProfileLayout.hpp"
#include "../../Identifiers/Attributes.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../../Identifiers/Menus.hpp"
#define MW_INLINE_REFSPEC 1
#include "../../../bware/inc/bware.hpp"
#include "../FECarViewer.hpp"
#include <new>
#include <cstdint>
#include "../../Misc/MD5.hpp"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../generated/attribsys/classes/frontend.h"
#include "../../Gameplay/GManager.h"
void GetLocalizedString(char* destination, unsigned int capacity, unsigned int hash);
#include "../../eaxsound/EAXSound.hpp"
#include <cstring>
#include "../database/FEDatabase.hpp"
#include "../../feng/FEList.h"
#include "../../../../pc/src/ProfileEncodedIntegers.h"
SMSMessage::SMSMessage() : Handle(FE_RECORD_INVALID_HANDLE), Flags(0), receivedOrder_(0) {}
PlayerSettings::PlayerSettings() { Default(); }
GameplaySettings::GameplaySettings() { Default(); }
VideoSettings::VideoSettings() { Default(); }
AudioSettings::AudioSettings() { Default(); }
float AudioSettings::GetMasteredFEMusicVol() { return FEMusicVol*MasterVol; }
float AudioSettings::GetMasteredIGMusicVol() { return IGMusicVol*MasterVol; }
float AudioSettings::GetMasteredSpeechVol() { return SpeechVol*MasterVol; }
float AudioSettings::GetMasteredSoundEffectsVol() { return SoundEffectsVol*MasterVol; }
float AudioSettings::GetMasteredCarVol() { return CarVol*MasterVol; }
OptionsSettings::OptionsSettings() { Default(); }
enum eLanguages { eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0, eLANGUAGE_FRENCH = 1, eLANGUAGE_GERMAN = 2, eLANGUAGE_ITALIAN = 3, eLANGUAGE_SPANISH = 4, eLANGUAGE_DUTCH = 5, eLANGUAGE_SWEDISH = 6, eLANGUAGE_DANISH = 7, eLANGUAGE_KOREAN = 8, eLANGUAGE_CHINESE = 9, eLANGUAGE_JAPANESE = 10, eLANGUAGE_THAI = 11, eLANGUAGE_POLISH = 12, eLANGUAGE_FINNISH = 13, eLANGUAGE_LARGEST = 14, eLANGUAGE_LABELS = 15, eLANGUAGE_MAX = 16 };
extern eLanguages CurrentLanguage;
static unsigned int DriveConfigs[5][2] = { { FE_KEY_PRIMARY_DRIVE_LAYOUT, FE_KEY_SECONDARY_DRIVE_LAYOUT }, { FE_KEY_PRIMARY_DRIVE_LAYOUT_ALTERNATE, FE_KEY_SECONDARY_DRIVE_LAYOUT_ALTERNATE }, { FE_KEY_PRIMARY_DRIVE_LAYOUT_THIRD, FE_KEY_SECONDARY_DRIVE_LAYOUT_THIRD }, { FE_KEY_PRIMARY_DRIVE_LAYOUT_FOURTH, FE_KEY_SECONDARY_DRIVE_LAYOUT_FOURTH }, { FE_KEY_PRIMARY_DRIVE_LAYOUT_FIFTH, FE_KEY_SECONDARY_DRIVE_LAYOUT_FIFTH } };
static unsigned int HudConfigs[5][2] = { { FE_KEY_PRIMARY_HUD_LAYOUT, FE_KEY_SECONDARY_HUD_LAYOUT }, { FE_KEY_PRIMARY_HUD_LAYOUT, FE_KEY_SECONDARY_HUD_LAYOUT }, { FE_KEY_PRIMARY_HUD_LAYOUT, FE_KEY_SECONDARY_HUD_LAYOUT }, { FE_KEY_PRIMARY_HUD_LAYOUT, FE_KEY_SECONDARY_HUD_LAYOUT }, { FE_KEY_PRIMARY_HUD_LAYOUT, FE_KEY_SECONDARY_HUD_LAYOUT } };
FEKeyboardSettings::FEKeyboardSettings()
: AcceptCallbackHash(static_cast<int>(FE_MSG_ACCEPT_CALLBACK)), DeclineCallbackHash(FE_MSG_DECLINE_CALLBACK),
  DefaultTextHash(0), MaxTextLength(64), Mode(0)
{ Buffer[0] = 0; }


void PlayerSettings::Default()
{
    GaugesOn = true;
    PositionOn = true;
    LapInfoOn = true;
    ScoreOn = true;
    LeaderboardOn = true;
    TransmissionPromptOn = true;
    Rumble = true;
    DriveWithAnalog = true;
    Config = CC_CONFIG_1;
    SplitTimeType = 0;
    CurCam = PSC_DEFAULT;
    Transmission = 0;
    Handling = 1;
}


bool PlayerSettings::operator==(const PlayerSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }


bool GameplaySettings::operator==(const GameplaySettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }


bool VideoSettings::operator==(const VideoSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }


bool AudioSettings::operator==(const AudioSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }


void PlayerSettings::DefaultFromOptionsScreen()
{
    GaugesOn = true;
    PositionOn = true;
    LapInfoOn = true;
    ScoreOn = true;
    LeaderboardOn = true;
    TransmissionPromptOn = true;
    SplitTimeType = 0;
    CurCam = PSC_DEFAULT;
    Transmission = 0;
    Handling = 1;
}


unsigned int PlayerSettings::GetControllerAttribs(eControllerAttribs type, bool wheelConnected) const
{
    int analog = 0;
    if (DriveWithAnalog) analog = 1;
    int config = Config;
    if (wheelConnected) { config = 0; analog = 1; }
    switch (type)
    {
    case CA_HUD: return HudConfigs[config][analog];
    case CA_DRIVING: return DriveConfigs[config][analog];
    default: return 0;
    }
}


void GameplaySettings::Default()
{
    AutoSaveOn = true;
    RearviewOn = true;
    Damage = true;
    RacingMiniMapMode = 1;
    ExploringMiniMapMode = 0;
    MapItems = FE_WORLD_MAP_ALL_ITEMS;
    LastMapZoom = 1;
    LastPursuitMapZoom = 2;
    LastMapView = 0;
    JumpCam = true;
    HighlightCam = 127.5f;
    SpeedoUnits = CurrentLanguage != eLANGUAGE_ENGLISH;
}


bool GameplaySettings::IsMapItemEnabled(eWorldMapItemType type)
{
    if ((MapItems & type) != 0)
        return true;
    return false;
}


void GameplaySettings::SetMapItem(eWorldMapItemType type, bool enabled)
{ if (enabled) MapItems |= type; else MapItems &= ~type; }


void VideoSettings::Default()
{ FEScale = 1.0f; ScreenOffsetX = 0.0f; ScreenOffsetY = 0.0f; WideScreen = false; }


void OptionsSettings::Default()
{
    CurrentCategory = OC_AUDIO;
    TheVideoSettings.Default();
    TheAudioSettings.Default();
    TheGameplaySettings.Default();
    ThePlayerSettings[0].Default();
    ThePlayerSettings[1].Default();
}


void AudioSettings::Default()
{
    MasterVol = 1.0f;
    SpeechVol = 1.0f;
    FEMusicVol = 0.8f;
    IGMusicVol = 0.8f;
    SoundEffectsVol = 1.0f;
    EngineVol = 1.0f;
    CarVol = 1.0f;
    AmbientVol = 1.0f;
    SpeedVol = 1.0f;
    AudioMode = 1;
    AudioMode = g_pEAXSound->GetDefaultPlatformAudioMode();
    InteractiveMusicMode = 1;
    EATraxMode = 1;
    PlayState = 0;
}


bool SMSMessage::IsVoice()
{
    switch (Handle)
    {
    case 110: case 111:
    case 120: case 121: case 122: case 123: case 124: case 125:
    case 126: case 127: case 128: case 129: case 130:
    case 132: case 133: case 134: case 135: case 136: case 137:
        return false;
    default: return true;
    }
}


void CareerSettings::SpendCash(int amount)
{
    if (static_cast<unsigned int>(amount) > CurrentCash) CurrentCash = 0;
    else CurrentCash -= static_cast<unsigned int>(amount);
}


void CareerSettings::AwardOneTimeCashBonus(bool bGiveCashBonus)
{
    SpecialFlags |= 2;
    if (bGiveCashBonus) CurrentCash += 10000;
}


int CareerSettings::GetSaveBufferSize(bool bExcludeGameplay)
{
    int size = CAREER_SAVE_BASE_SIZE;
    if (!bExcludeGameplay) size += CAREER_SAVE_GAMEPLAY_AND_RACE_BYTES;
    return size;
}


void cFrontendDatabase::SetPlayersJoystickPort(int player , signed char joy_port )
{}


void cFrontendDatabase::DeallocBackupDB()
{
    if (m_pDBBackup)
    {
        bFree(m_pDBBackup);
        m_pDBBackup = 0;
    }
}


RaceSettings* cFrontendDatabase::GetQuickRaceSettings(GRace::Type type)
{
    if (static_cast<int>(type) >= 11)
        return &TheQuickRaceSettings[RaceMode];
    return &TheQuickRaceSettings[type];
}


void cFrontendDatabase::DefaultRaceSettings()
{
    unsigned int car = GetDefaultCar();
    for (int i = 0; i < 11; ++i)
    {
        RaceSettings& settings = TheQuickRaceSettings[i];
        settings.NumOpponents = 3;
        settings.AISkill = 1;
        settings.CopDensity = 1;
        settings.TrafficDensity = 1;
        settings.CatchUp = true;
        settings.CopsOn = false;
        settings.TrackDirection = 0;
        settings.NumLaps = 2;
        settings.IsLapKO = false;
        std::memset(settings.SelectedCar, 0, sizeof(settings.SelectedCar));
        settings.RegionFilterBits = 3;
        settings.SelectedCar[0] = car;
        settings.SelectedCar[1] = car;
    }
    TheQuickRaceSettings[0].NumLaps = 1;
    TheQuickRaceSettings[2].NumLaps = 1;
    TheQuickRaceSettings[5].NumLaps = 1;
    TheQuickRaceSettings[4].NumLaps = 1;
    TheQuickRaceSettings[3].NumLaps = TheQuickRaceSettings[3].NumOpponents;
    TheQuickRaceSettings[4].NumOpponents = 0;
}


unsigned int cFrontendDatabase::GetChallengeHeaderHash(unsigned int hal_id)
{ return FEngHashString("CHALLENGE_SERIES_DESC_%02d_HEADER", hal_id); }


unsigned int cFrontendDatabase::GetChallengeDescHash(unsigned int hal_id)
{ return FEngHashString("CHALLENGE_SERIES_DESC_%02d", hal_id); }


unsigned int cFrontendDatabase::GetBountyHeaderHash(unsigned int hal_id)
{ return FEngHashString("BLACKLIST_BOUNTY_SPAWN_POINT_%02d", hal_id); }


unsigned int cFrontendDatabase::GetBountyDescHash(unsigned int hal_id)
{ return FEngHashString("BLACKLIST_BOUNTY_SPAWN_POINT_%02d_DESC", hal_id); }


unsigned int cFrontendDatabase::GetMilestoneHeaderHash(unsigned int hal_id)
{ return FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d_SHORT", hal_id); }


unsigned int cFrontendDatabase::GetMilestoneDescHash(unsigned int hal_id)
{ return FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d", hal_id); }


unsigned int cFrontendDatabase::GetBountyIconHash(unsigned int hal_id)
{
    if (hal_id < 5) return FE_ICON_BOUNTY_LOW;
    if (hal_id < 9) return FE_ICON_BOUNTY_MEDIUM;
    return FE_ICON_BOUNTY_HIGH;
}


unsigned int cFrontendDatabase::GetMilestoneIconHash(unsigned int type, bool isMilestone)
{
    switch (type)
    {
    case FE_MILESTONE_PURSUIT_TIME: return isMilestone ? FE_MILESTONE_PURSUIT_TIME_OBJECTIVE_ICON : FE_MILESTONE_PURSUIT_TIME_ICON;
    case FE_MILESTONE_POSITION_ONE: return FE_MILESTONE_POSITION_ONE_ICON;
    case FE_MILESTONE_COP_TAKEDOWN_OBJECTIVE: case FE_MILESTONE_COP_TAKEDOWN_UINT: return FE_KEY_COPS_TAKEN_OUT_ICON;
    case FE_MILESTONE_EVADE_TIME: return FE_MILESTONE_EVADE_TIME_ICON;
    case FE_MILESTONE_POSITION_SIX: return FE_MILESTONE_POSITION_SIX_ICON;
    case FE_MILESTONE_OTHER_OBJECTIVE: return FE_MILESTONE_OTHER_OBJECTIVE_ICON;
    case FE_MILESTONE_POSITION_TWO: return FE_MILESTONE_POSITION_TWO_ICON;
    case FE_MILESTONE_POSITION_FIVE: return FE_MILESTONE_POSITION_FIVE_ICON;
    case FE_MILESTONE_POSITION_FOUR: return FE_MILESTONE_POSITION_FOUR_ICON;
    case FE_MILESTONE_POSITION_THREE: return FE_MILESTONE_POSITION_THREE_ICON;
    default: return 0;
    }
}


bool cFrontendDatabase::IsMilestoneTimeFormat(int milestoneType) const
{
    if (milestoneType == FE_MILESTONE_PURSUIT_TIME_INT || milestoneType == FE_MILESTONE_EVADE_TIME_INT)
        return true;
    return false;
}


unsigned int cFrontendDatabase::GetRaceNameHash(GRace::Type raceType)
{
    switch (static_cast<int>(raceType))
    {
    case 0: return FE_TEXT_SPRINT;
    case 1: return FE_TEXT_CIRCUIT;
    case 2: return FE_TEXT_DRAG;
    case 3: return FE_TEXT_LAP_KNOCKOUT;
    case 4: return FE_TEXT_TOLLBOOTH;
    case 5: return FE_TEXT_SPEEDTRAP;
    case 6: return FE_TEXT_UNKNOWN_SIGNAL;
    case 7: return FE_TEXT_UNKNOWN_SIGNAL;
    case 8: return FE_TEXT_CHALLENGE;
    default: return FE_TEXT_UNKNOWN_SIGNAL;
    }
}


unsigned int cFrontendDatabase::GetRaceIconHash(GRace::Type raceType)
{
    unsigned int icon = 0;
    switch (raceType)
    {
    case 0: icon = FE_ICON_SPRINT; break;
    case 1: icon = FE_ICON_CIRCUIT; break;
    case 2: icon = FE_ICON_DRAG; break;
    case 3: icon = FE_ICON_KNOCKOUT; break;
    case 5:
    case 9: icon = FE_ICON_SPEED_TRAP; break;
    case 4:
    case 10: icon = FE_KEY_MILESTONE_TOLLBOOTH; break;
    }
    return icon;
}


unsigned int cFrontendDatabase::GetSafehouseIconHash(const char* safehouseType)
{
    unsigned int hash = 0;
    if (!bStrICmp(safehouseType, "carlot")) hash = FE_ICON_CAR_LOT;
    else if (!bStrICmp(safehouseType, "safehouse")) hash = FE_ICON_SAFE_HOUSE;
    else if (!bStrICmp(safehouseType, "customshop")) hash = FE_ICON_CUSTOM_SHOP;
    return hash;
}


const char* UserProfile::GetProfileName()
{ return m_aProfileName; }


bool UserProfile::IsProfileNamed()
{ return m_bNamed; }


void UserProfile::SetProfileName(const char* pName, bool isPlayerOne)
{
    bool named = pName && bStrLen(pName) > 0;
    std::memset(m_aProfileName, 0, sizeof(m_aProfileName));
    if (named)
    {
        bStrNCpy(m_aProfileName, pName, 32);
        m_bNamed = true;
    }
    else
    {
        char buffer[32];
        GetLocalizedString(buffer, 32, isPlayerOne ? GAMEPLAY_SYMBOL_COMMON_PLAYER1 : GAMEPLAY_SYMBOL_COMMON_PLAYER2);
        bStrNCpy(m_aProfileName, buffer, 32);
        m_bNamed = false;
    }
}


void UserProfile::CommitHighScoresPreRace(eHighScoresRaceTypes race_type, int is_split_screen)
{
    HighScoresDatabase* scores = GetHighScores();
    ++scores->TotalStarts;
    if (race_type != HS_RACE_TYPE_UNKNOWN) ++scores->RaceTypeScores[race_type].TotalStarts;
    if (is_split_screen) ++scores->SplitScreenScores.TotalStarts;
}


void UserProfile::CommitHighScoresPauseQuit()
{ ++GetHighScores()->TotalLosses; }


char* CareerSettings::SaveGameplayData(void* save_to, void* maxptr )
{
    if (GManager::Exists()) GManager::Get().SaveGameplayData(static_cast<unsigned char*>(save_to), GAME_OBJECT_STATE_BUFFER_SIZE);
    else std::memset(save_to, 0, GAME_OBJECT_STATE_BUFFER_SIZE);
    return static_cast<char*>(save_to) + GAME_OBJECT_STATE_BUFFER_SIZE;
}


char* CareerSettings::LoadGameplayData(void* load_from_here, void* maxptr )
{
    if (GManager::Exists()) GManager::Get().LoadGameplayData(static_cast<unsigned char*>(load_from_here), GAME_OBJECT_STATE_BUFFER_SIZE);
    return static_cast<char*>(load_from_here) + GAME_OBJECT_STATE_BUFFER_SIZE;
}


GRaceParameters* cFrontendDatabase::GetRandomRace(GRace::Type type)
{
    if (static_cast<int>(type) > 11) return 0;
    for (;;)
    {
        unsigned int index = bRandom(static_cast<int>(GRaceDatabase::Get().GetRaceCount()));
        GRaceParameters* race = GRaceDatabase::Get().GetRaceParameters(index);
        if (static_cast<int>(race->GetRaceType()) == 10) continue;
        if (static_cast<int>(race->GetRaceType()) == 9) continue;
        if (static_cast<int>(race->GetRaceType()) == 8) continue;
        if (static_cast<int>(type) != -1 && type != race->GetRaceType()) continue;
        return race;
    }
}


void cFrontendDatabase::GetRandomRaceOptions(RaceSettings* settings, GRace::Type type)
{
    settings->CatchUp = true;
    settings->CopDensity = static_cast<unsigned char>(bRandom(4));
    settings->AISkill = 1;
    unsigned char opponents = static_cast<unsigned char>(bRandom(3) + 1);
    settings->NumOpponents = opponents;
    switch (type)
    {
    case 1: settings->NumLaps = static_cast<unsigned char>(bRandom(5) + 1); break;
    case 3: settings->NumLaps = opponents; break;
    default: settings->NumLaps = 1; break;
    }
    settings->TrafficDensity = static_cast<unsigned char>(bRandom(4));
    settings->TrackDirection = static_cast<unsigned char>(bRandom(1));
}


void cFrontendDatabase::FillCustomRace(GRaceCustom* race, RaceSettings* settings)
{
    if (!settings || !race) return;
    race->SetCatchUp(settings->CatchUp);
    race->SetCopsEnabled(settings->CopsOn);
    if (settings->CopsOn) race->SetCopDensity(static_cast<GRace::CopDensity>(settings->CopDensity));
    race->SetDifficulty(static_cast<GRace::Difficulty>(settings->AISkill));
    race->SetNumLaps(settings->NumLaps);
    race->SetNumOpponents(settings->NumOpponents);
    switch (settings->TrafficDensity)
    {
    case 1: race->SetTrafficDensity(10); break;
    case 2: race->SetTrafficDensity(30); break;
    case 3: race->SetTrafficDensity(50); break;
    default: race->SetTrafficDensity(0); break;
    }
    race->SetReversed(settings->TrackDirection == 1);
}


unsigned int cFrontendDatabase::GetDefaultCar()
{
    Attrib::Gen::frontend defaults(ATTR_COLLECTION_DEFAULT_COLLECTION, 0, 0);
    Attrib::RefSpec reference;
    unsigned int handle = 0;
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
    reference = defaults.default_car();
    Attrib::Gen::pvehicle vehicle(reference, 0, 0);
    unsigned int vehicleKey = vehicle.GetCollection();
    for (int i = 0; i < 200; ++i)
    {
        FECarRecord* car = i < 200 ? &cars->CarTable[i] : 0;
        if (car->IsValid() && car->VehicleKey == vehicleKey)
        {
            handle = car->Handle;
            break;
        }
    }
    return handle;
}


void cFrontendDatabase::BackupCarStable()
{
    if (!m_pCarStableBackup)
    {
        m_pCarStableBackup = bMalloc(sizeof(FEPlayerCarDB), 0);
        std::memcpy(m_pCarStableBackup, GetPlayerCarStable(0), sizeof(FEPlayerCarDB));
    }
}


bool cFrontendDatabase::IsCarStableDirty()
{
    if (!m_pCarStableBackup) return false;
    bool dirty = std::memcmp(m_pCarStableBackup, GetPlayerCarStable(0), sizeof(FEPlayerCarDB)) != 0;
    bFree(m_pCarStableBackup);
    m_pCarStableBackup = 0;
    return dirty;
}


void cFrontendDatabase::NotifyDeleteCar(unsigned int handle)
{
    unsigned int replacement = GetDefaultCar();
    for (int i = 0; i < 11; ++i)
    {
        if (TheQuickRaceSettings[i].SelectedCar[0] == handle) TheQuickRaceSettings[i].SelectedCar[0] = replacement;
        if (TheQuickRaceSettings[i].SelectedCar[1] == handle) TheQuickRaceSettings[i].SelectedCar[0] = replacement;
    }
}


void cFrontendDatabase::BuildCurrentRideForPlayer(int player, RideInfo* ride)
{
    FEPlayerCarDB* cars = GetPlayerCarStable(player);
    if (FEDatabase->FEGameMode & (eFE_GAME_MODE_QUICK_RACE | eFE_GAME_MODE_LAN | eFE_GAME_MODE_ONLINE))
        cars->BuildRideForPlayer(TheQuickRaceSettings[RaceMode].SelectedCar[player], player, ride);
    else cars->BuildRideForPlayer(FEDatabase->GetCareerSettings()->CurrentCar, player, ride);
}


void cFrontendDatabase::SaveUserProfileToBuffer(void* buffer, int bufsize)
{ CurrentUserProfiles[0]->SaveToBuffer(buffer, bufsize); }


bool cFrontendDatabase::LoadUserProfileFromBuffer(void* buffer, int bufsize, int player)
{
    if (player == 0) return CurrentUserProfiles[0]->LoadFromBuffer(buffer, bufsize, true, player);
    bool result = CurrentUserProfiles[player]->LoadFromBuffer(buffer, bufsize, false, player);
    CurrentUserProfiles[0]->GetOptions()->ThePlayerSettings[1] = CurrentUserProfiles[1]->GetOptions()->ThePlayerSettings[0];
    return result;
}


void UserProfile::WriteProfileHash(void* bufferToHash, void* bufferToWrite, int bytes, void* maxptr)
{
    MD5 hash;
    hash.Update(bufferToHash, bytes);
    hash.GetRaw();
    void* digest = hash.GetRaw();
    if (reinterpret_cast<std::uintptr_t>(bufferToWrite) + 16 <= reinterpret_cast<std::uintptr_t>(maxptr))
        std::memcpy(bufferToWrite, digest, 16);
}


bool UserProfile::VerifyProfileHash(void* bufferToHash, void* bufferHash, int bytes)
{
    MD5 hash;
    hash.Update(bufferToHash, bytes);
    hash.GetRaw();
    return std::memcmp(hash.GetRaw(), bufferHash, 16) == 0;
}


void UserProfile::CommitHighScoresPostRace(eHighScoresRaceTypes race_type, int track, int direction, int laps, int is_split_screen, FinishedRaceStatsEntry* stats)
{
    GetHighScores()->CommitHighScoresPostRace(race_type, track, direction, laps, is_split_screen, stats);
}

#include "ProfileBuffer.hpp"

extern int MikeMannBuild;
int GetMikeMannBuild() { return MikeMannBuild; }

#include "../careers/UnlockSystem.hpp"
#include "../../../bware/inc/bMath.hpp"
bool DoesStringExist(unsigned int label);
extern bool gVerboseTesterOutput;


SMSMessage* CareerSettings::GetSMSMessage(unsigned int index)
{ return index<150?&SMSMessages[index]:0; }


void CareerSettings::GenerateCaseFileName()
{
    unsigned int num=bRandom(CASE_FILE_NUMBER_RANGE)+CASE_FILE_NUMBER_BASE;
    const char* profile_name=FEDatabase->GetUserProfile(0)->GetProfileName();
    bSNPrintf(CaseFileName,13,"MW-%d-%.4sXXX",num,profile_name);
    bToUpper(CaseFileName);
}


char* CareerSettings::SaveRaceData(void* save_to,void* maxptr)
{
    if(!GRaceDatabase::Exists()) return static_cast<char*>(save_to);
    unsigned int nEntries=GRaceDatabase::Get().GetScoreInfoCount();
    if(static_cast<int>(nEntries)>=300) nEntries=300;
    char* buf=static_cast<char*>(save_to)+4;
    if (buf>maxptr) buf=static_cast<char*>(save_to);
    else std::memcpy(save_to,&nEntries,4);
    GRaceSaveInfo* current=GRaceDatabase::Get().GetScoreInfo();
    for(unsigned int index=0;index<nEntries;++index)
    {
        if(gVerboseTesterOutput && current->mRaceHash && (current->mFlags&2))
            GRaceDatabase::Get().GetRaceFromHash(current->mRaceHash);
        if(buf+16 <= maxptr) {
            std::memcpy(buf,current,16);
            buf+=16;
        }
        ++current;
    }
    return static_cast<char*>(save_to)+CAREER_SAVE_RACE_DATA_SIZE;
}


char* CareerSettings::SaveUnlockData(void* save_to,void* maxptr)
{
    char* buf=static_cast<char*>(save_to);
    for(unsigned int i=0;i<57;++i) buf=SaveSomeData(buf,&TheUnlockData[i],8,maxptr);
    return buf;
}


char* CareerSettings::LoadRaceData(void* load_from_here,void* maxptr)
{
    if(!GRaceDatabase::Exists()) return static_cast<char*>(load_from_here);
    unsigned int nEntries=0;
    char* buf=LoadSomeData(&nEntries,load_from_here,4,maxptr);
    if(static_cast<int>(nEntries)>=300) nEntries=300;
    GRaceSaveInfo saveInfoEntries[300];
    GRaceSaveInfo* current=saveInfoEntries;
    for(unsigned int index=0;index<nEntries;++index)
    {
        buf=LoadSomeData(current,buf,16,maxptr);
        if(gVerboseTesterOutput && current->mRaceHash && (current->mFlags&2))
            GRaceDatabase::Get().GetRaceFromHash(current->mRaceHash);
        ++current;
    }
    GRaceDatabase::Get().LoadBestScores(saveInfoEntries,nEntries);
    return static_cast<char*>(load_from_here)+CAREER_SAVE_RACE_DATA_SIZE;
}


char* CareerSettings::LoadUnlockData(void* load_from_here,void* maxptr)
{
    char* buf=static_cast<char*>(load_from_here);
    for(unsigned int i=0;i<57;++i) buf=LoadSomeData(&TheUnlockData[i],buf,8,maxptr);
    return buf;
}


char* CareerSettings::SaveToBuffer(void* buffer,void* maxbuf)
{
    char* gameplayDataEnd=SaveGameplayData(buffer,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&CurrentCar,4,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&CurrentBin,1,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&CurrentCash,4,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&AdaptiveDifficulty,2,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&SpecialFlags,4,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,SMSMessages,600,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,&smsSortOrder_,2,maxbuf);
    gameplayDataEnd=SaveSomeData(gameplayDataEnd,CaseFileName,16,maxbuf);
    gameplayDataEnd=SaveRaceData(gameplayDataEnd,maxbuf);
    gameplayDataEnd=SaveUnlockData(gameplayDataEnd,maxbuf);
    return TheFEMarkerManager.SaveToBuffer(gameplayDataEnd);
}


UserProfile::UserProfile() {}


UserProfile::~UserProfile() {}


void UserProfile::CommitPursuitInfo(IPursuit* iPursuit,unsigned int car_handle,unsigned int bounty,unsigned int num_infractions)
{ HighScores.CommitPursuitInfo(iPursuit,car_handle,static_cast<int>(bounty),num_infractions); }


void PlayerSettings::ScrollDriveCam(int dir)
{
    int camera=CurCam;
    if(dir==1) {
        do { if(++camera>6) camera=0; }
        while(!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
    } else if(dir==-1) {
        do { if(--camera<0) camera=6; }
        while(!IsPlayerCameraSelectable(GetPOVTypeFromPlayerCamera(static_cast<ePlayerSettingsCameras>(camera))));
    }
    CurCam=static_cast<ePlayerSettingsCameras>(camera);
}

#include "../../world/TrackInfo.hpp"
#include "../../world/RaceParameters.hpp"
extern RaceParameters TheRaceParameters;
#pragma data_seg(push, ".data$999")
bool IsCollectorsEdition = true;
#pragma data_seg(pop)


GameCompletionStats::GameCompletionStats()
{
    m_nOverall=0;m_nCareer=0;m_nRapSheetRankings=0;m_nChallenge=0;m_nTotalChallengeRaces=0;m_nCompletedChallengeRaces=0;
}


bool GetIsCollectorsEdition()
{ return IsCollectorsEdition; }


void cFrontendDatabase::RestartDemoCareer()
{
    unsigned int car=FEHashUpper("E3_DEMO_BMW");
    CurrentUserProfiles[0]->GetCareer()->Default();
    DefaultRaceSettings();
    CurrentUserProfiles[0]->GetCareer()->CurrentCar=car;
}


void cFrontendDatabase::NotifyStartNewRace()
{
    bool is_split=iNumPlayers==2;
    TrackInfo* track=TrackInfo::GetTrackInfo(TheRaceParameters.TrackNumber);
    eHighScoresRaceTypes race_type=HS_RACE_TYPE_UNKNOWN;
    if(track)
    {
        if(track->UsageFlags&1)race_type=HS_RACE_TYPE_CIRCUIT;
        else if(track->UsageFlags&4)race_type=HS_RACE_TYPE_SPRINT;
    }
    HighScoresDatabase& scores=CurrentUserProfiles[0]->HighScores;
    ++scores.TotalStarts;
    if(race_type!=HS_RACE_TYPE_UNKNOWN)++scores.RaceTypeScores[race_type].TotalStarts;
    if(is_split)++scores.SplitScreenScores.TotalStarts;
}

#include "../../feng/FEList.h"

#include "../../Gameplay/GRaceStatus.h"


bool cFrontendDatabase::IsFinalEpicChase()
{
    if(!GRaceStatus::Exists()) return false;
    GRaceParameters* raceParams=GRaceStatus::Get().GetRaceParameters();
    if(!raceParams) return false;
    unsigned int eventHash=raceParams->GetEventHash();
    return eventHash==Attrib::StringHash32("1.8.1");
}


GameCompletionStats cFrontendDatabase::GetGameCompletionStats()
{
    static const float percentScale=100.0f;
    GameCompletionStats stats;
    float nCompletedCareerRaces=0.0f;
    float nTotalCareerRaces=0.0f;
    const float nTotalMilestones=static_cast<float>(GManager::Get().GetNumMilestones());
    float nMilestonesAwarded=0.0f;
    float nRapSheetRankings=0.0f;
    for (unsigned int i=1;i<=16;++i) {
        GRaceBin* pBin=GRaceDatabase::Get().GetBinNumber(static_cast<int>(i));
        const unsigned int nBossRaces=pBin->GetBossRaceCount();
        for (unsigned int j=0;j<nBossRaces;++j) {
            GRaceDatabase& database=GRaceDatabase::Get();
            const unsigned int hash=pBin->GetBossRaceHash(j);
            if (database.CheckRaceScoreFlags(hash,GRaceDatabase::kCompleted_ContextCareer))
                nCompletedCareerRaces=static_cast<float>(static_cast<float>(nCompletedCareerRaces)+1.0f);
        }
        const unsigned int nWorldRaces=pBin->GetWorldRaceCount();
        for (unsigned int j=0;j<nWorldRaces;++j) {
            GRaceDatabase& database=GRaceDatabase::Get();
            const unsigned int hash=pBin->GetWorldRaceHash(j);
            if (database.CheckRaceScoreFlags(hash,GRaceDatabase::kCompleted_ContextCareer))
                nCompletedCareerRaces=static_cast<float>(static_cast<float>(nCompletedCareerRaces)+1.0f);
        }
        nTotalCareerRaces=static_cast<float>(static_cast<float>(nBossRaces+nWorldRaces)+nTotalCareerRaces);
    }
    for (unsigned int i=0;i<GRaceDatabase::Get().GetRaceCount();++i) {
        GRaceParameters* pParams=GRaceDatabase::Get().GetRaceParameters(i);
        if (bStrCmp(pParams->GetEventID(),"19.8.31")==0) continue;
        if (!GetIsCollectorsEdition() && pParams->PcIsCollectorsEditionRace()) continue;
        if (pParams->GetIsChallengeSeriesRace()) {
            ++stats.m_nTotalChallengeRaces;
            GRaceDatabase& database=GRaceDatabase::Get();
            const unsigned int hash=pParams->GetEventHash();
            if (database.CheckRaceScoreFlags(hash,GRaceDatabase::kCompleted_ContextQuickRace))
                ++stats.m_nCompletedChallengeRaces;
        }
    }
    for (unsigned int i=0;static_cast<long double>(i)<nTotalMilestones;++i)
        if (GManager::Get().GetMilestone(i)->GetIsAwarded())
            nMilestonesAwarded=static_cast<float>(static_cast<float>(nMilestonesAwarded)+1.0f);
    for (unsigned int i=0;i<10;++i) {
        const int rankMovement=15-FEDatabase->CurrentUserProfiles[0]->HighScores.CalcPursuitRank(static_cast<ePursuitDetailTypes>(i),true);
        if (rankMovement>=0)
            nRapSheetRankings=static_cast<float>(static_cast<float>(rankMovement)+nRapSheetRankings);
    }
    stats.m_nRapSheetRankings=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(nRapSheetRankings)*0.0071428571827709675f*static_cast<const volatile float&>(percentScale)));
    stats.m_nCareer=static_cast<unsigned char>(static_cast<long long>((static_cast<float>(nMilestonesAwarded)+nCompletedCareerRaces)/(static_cast<float>(nTotalMilestones)+nTotalCareerRaces)*100.0f));
    stats.m_nChallenge=static_cast<unsigned char>(static_cast<long long>(static_cast<float>(stats.m_nCompletedChallengeRaces)/stats.m_nTotalChallengeRaces*100.0f));
    stats.m_nOverall=static_cast<unsigned char>(static_cast<long long>((static_cast<long double>(stats.m_nChallenge)*0.2+static_cast<long double>(stats.m_nRapSheetRankings)*0.1)+static_cast<long double>(stats.m_nCareer)*0.7));
    return stats;
}

#include "../menuscreens/safehouse/FEPkg_GarageMain.hpp"


void cFrontendDatabase::RefreshCurrentRide()
{
    RideInfo ride;
    if (IsCareerMode() || IsSafehouseMode() || IsCareerManagerMode())
    {
        FEPlayerCarDB* stable=&CurrentUserProfiles[0]->PlayersCarStable;
        cFrontendDatabase* database=FEDatabase;
        unsigned int mode=database->GetGameMode();
        unsigned int car;
        if (mode & (eFE_GAME_MODE_QUICK_RACE|eFE_GAME_MODE_LAN|eFE_GAME_MODE_ONLINE))
            car=TheQuickRaceSettings[RaceMode].SelectedCar[0];
        else car=database->GetCareerSettings()->CurrentCar;
        stable->BuildRideForPlayer(car,0,&ride);
    }
    else CurrentUserProfiles[0]->PlayersCarStable.BuildRideForPlayer(TheQuickRaceSettings[RaceMode].SelectedCar[0],0,&ride);
    CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_CATCHALL,eCARVIEWER_PLAYER1_CAR);
}


unsigned short CareerSettings::PcNextSMSReceivedOrder()
{
    ++smsSortOrder_;
    return smsSortOrder_;
}

#include "../../Input/IOModule.h"
#include "../../Input/InputDevice.h"

int cFrontendDatabase::GetUserProfileSaveSize(bool bExcludeGameplay)
{
    int fixedSize = CAREER_SAVE_BASE_SIZE;
    if (!bExcludeGameplay) fixedSize = CAREER_SAVE_FULL_SIZE;
    const int controlCount = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
    return (controlCount + PROFILE_SIZE_FIXED_UNITS) * 19 + fixedSize;
}

void cFrontendDatabase::AllocBackupDB(bool bForce)
{
    if (!m_pDBBackup && bForce)
    {
        const int controls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        const int controlBytes = controls * 19 + 4;
        m_pDBBackup = bMalloc(controlBytes + PROFILE_BACKUP_FIXED_BYTES, B_MEMORY_FROM_TOP);
        const int saveControls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        CurrentUserProfiles[0]->SaveToBuffer(m_pDBBackup, saveControls * 19 + PROFILE_BACKUP_BYTES_WITH_CONTROL_COUNT);
    }
}

void cFrontendDatabase::RestoreFromBackupDB()
{
    if (m_pDBBackup)
    {
        const int controls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        const int controlBytes = controls * 19 + 4;
        CurrentUserProfiles[0]->LoadFromBuffer(m_pDBBackup, controlBytes + PROFILE_BACKUP_FIXED_BYTES, true, 0);
        if (m_pDBBackup) { bFree(m_pDBBackup); m_pDBBackup = 0; }
    }
}






void cFrontendDatabase::CreateMultiplayerProfile(int player)
{
    if (!CurrentUserProfiles[player])
    {
        CurrentUserProfiles[player] = ::new ("FEDatabase UserProfile", 0) UserProfile;
        CurrentUserProfiles[player]->Default(player, true);
    }
}

void cFrontendDatabase::DeleteMultiplayerProfile(int player)
{
    if (player != 1 || !CurrentUserProfiles[1]) return;
    FEPlayerCarDB* stable = &CurrentUserProfiles[1]->PlayersCarStable;
    FECarRecord* record = stable->GetCarRecordByHandle(TheQuickRaceSettings[RaceMode].SelectedCar[1]);
    FECustomizationRecord* customization = stable->GetCustomizationRecordByHandle(record->Customization);
    bStrCpy(SplitScreenCarType, record->GetDebugName());
    if (customization)
    {
        SplitScreenCustomization = static_cast<FECustomizationRecord*>(bMalloc(PROFILE_SPLIT_SCREEN_CUSTOMIZATION_BYTES, B_MEMORY_POOL7_FROM_TOP));
        std::memcpy(SplitScreenCustomization, customization, PROFILE_SPLIT_SCREEN_CUSTOMIZATION_BYTES);
    }
    else SplitScreenCustomization = 0;
    delete CurrentUserProfiles[1];
    CurrentUserProfiles[1] = 0;
}

void cFrontendDatabase::NotifyExitRaceToFrontend(eExitRacePlaces from_where)
{
    PostRaceOptionChosen = POST_RACE_OPT_QUIT;
    if (static_cast<int>(from_where) == 0)
    {
        HighScoresDatabase& scores = CurrentUserProfiles[0]->HighScores;
        scores.TotalLosses = scores.TotalLosses + 1;
    }
}

#include "../../misc/bFile.hpp"


extern int SkipFE;
extern unsigned int replaySplitScreen;

#pragma bss_seg(".bss$237")
cFrontendDatabase* FEDatabase;
#pragma bss_seg(MW_ZERO_SECTION)


void InitFrontendDatabase()
{
    FEDatabase = ::new ("cFrontendDatabase", 0) cFrontendDatabase;
    FEDatabase->Default();
}

cOnlineSettings::cOnlineSettings()
{
    Default();
}


void OnlineCreateUserSettings::Initialize()
{
    UserName[0]=0;Password[0]=0;EmailAddress[0]=0;ConfirmPassword[0]=0;ParentalEmail[0]=0;
    EmailInformProducts=true;EmailInformPartners=true;TermsOfService=false;
    BirthMonth=1;BirthDay=1;BirthYear=2003;Gender=eMale;
}

OnlineCreateUserSettings::OnlineCreateUserSettings()
{ Initialize(); }



__forceinline HighScoresDatabase::HighScoresDatabase(PrimaryPlayer primaryPlayer) throw() {}
__forceinline UserProfile::UserProfile(PrimaryPlayer player) : HighScores(player) {}

cFrontendDatabase::cFrontendDatabase()
    : iDefaultStableHash(0), m_pCarStableBackup(0), m_pDBBackup(0),
      SplitScreenCustomization(0)
{
    CurrentUserProfiles[0] = 0;
    CurrentUserProfiles[1] = 0;
    CurrentUserProfiles[0] = ::new ("Player 1 UserProfile", 0) UserProfile(PrimaryPlayer());
    IsCollectorsEdition = bFileExists(".\\GLOBAL\\INGAMEC.BUN") != 0;
}

void cFrontendDatabase::Default()
{
    iNumPlayers = 1;
    bComingFromBoot = true;
    bProfileLoaded = false;
    bIsOptionsDirty = false;
    CurrentUserProfiles[0]->Default(0, true);
    iCurPauseSubOptionType = 0;
    iCurPauseOptionType = 0;
    FEGameMode = 0;
    if (SkipFE && replaySplitScreen)
    {
        FEGameMode = eFE_GAME_MODE_QUICK_RACE;
        iNumPlayers = 2;
    }
    PlayerJoyports[0] = 0;
    PlayerJoyports[1] = -1;
    RaceMode = static_cast<GRace::Type>(1);
    const unsigned int defaultCar = GetDefaultCar();
    DefaultRaceSettings();
    CurrentUserProfiles[0]->GetCareer()->SetCurrentCar(defaultCar);
    if (!iDefaultStableHash)
    {
        FEPlayerCarDB* playerStable = &CurrentUserProfiles[0]->PlayersCarStable;
        void* stable = bMalloc(PROFILE_CAR_STABLE_BYTES, B_MEMORY_FROM_TOP);
        std::memcpy(stable, playerStable, PROFILE_CAR_STABLE_BYTES);
        iDefaultStableHash = bCalculateCrc32(stable, PROFILE_CAR_STABLE_BYTES, FE_STABLE_CRC_SEED);
        bFree(stable);
    }
}

#include "../../generated/attribsys/classes/audiosystem.h"
#include "../../generated/attribsys/classes/music.h"
#include "../../eaxsound/EAXSoundTypes.h"
#include "../../misc/EasterEggs.hpp"
void InitializeEATrax(bool breset);

int g_MaxSongs = -1;
static bool pcSongMetadataInitialized = false;

#pragma inline_depth(1)
void UserProfile::Default(int player_number, bool commit_default )
{
    SetProfileName(0, player_number == 0);
    PlayersCarStable.Default();
    if (player_number == 0)
    {
        TheOptionsSettings.Default();
        TheCareerSettings.Default();
        HighScores.Default();
        CareerModeHasBeenCompletedAtLeastOnce = false;
        if (!pcSongMetadataInitialized)
        {
            pcSongMetadataInitialized = true;
            Attrib::Gen::audiosystem* audio = new Attrib::Gen::audiosystem(ATTR_COLLECTION_MOST_WANTED, 0, 0);

            if (audio->IsValid())
            {
                Attrib::Gen::audiosystem licensed_music(audio->LicensedMusic(), 0, 0);
                g_MaxSongs = static_cast<int>(licensed_music.Num_PFMapping());
                for (int i = 0; i < static_cast<int>(Songs.size()); ++i) delete Songs[i];
                { Sound::SongInfoList empty; Songs.swap(empty); }
                if (g_MaxSongs > 0) Songs.reserve(static_cast<unsigned int>(g_MaxSongs));
                for (int i = 0; i < g_MaxSongs; ++i)
                {
                    Sound::stSongInfo* newsong = ::new (__FILE__, __LINE__) Sound::stSongInfo;
                    Attrib::Gen::music currsong(static_cast<const Attrib::Collection*>(0), 0, 0);
                    currsong.ChangeWithDefault(licensed_music.PFMapping(static_cast<unsigned int>(i)));
                    newsong->SongName = const_cast<char*>(currsong.SongName().GetString());
                    newsong->Album = const_cast<char*>(currsong.Album().GetString());
                    newsong->Artist = const_cast<char*>(currsong.Artist().GetString());
                    newsong->DefPlay = const_cast<char*>(currsong.DefPlay().GetString());
                    newsong->PathEvent = currsong.PathEvent();
                    Songs.push_back(newsong);
                }
            }
        }
        for (int i = 0; i < g_MaxSongs; ++i)
        {
            Playlist[i].SongIndex = static_cast<unsigned int>(i);
            Sound::stSongInfo* song = Songs[i];
            unsigned char mode = 0;
            if (song)
            {
                if (!bStrCmp(song->DefPlay, "FE")) mode = 1;
                else if (!bStrCmp(song->DefPlay, "IG")) mode = 2;
                else if (!bStrCmp(song->DefPlay, "AL")) mode = 3;
            }
            Playlist[i].PlayabilityField = mode;
        }
        InitializeEATrax(true);
    }
    if (gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_CASTROL))
    {
        CareerSettings* career = FEDatabase->GetCareerSettings();
        if (!(career->SpecialFlags & CAREER_FLAG_HAS_CASTROL_CAR)) career->SpecialFlags |= CAREER_FLAG_HAS_CASTROL_CAR;
    }
    if (!(TheCareerSettings.SpecialFlags & CAREER_FLAG_HAS_ENGINE_MARKER) &&
        gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
    {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
        TheCareerSettings.SpecialFlags |= CAREER_FLAG_HAS_ENGINE_MARKER;
    }
}
#pragma inline_depth()

#include "../../Generated/Messages/MControlPathfinder.h"
unsigned int stringhash32(const char* k);
char* PcSaveInputBindings(char* cursor, void* end);
char* PcLoadInputBindings(char* cursor, void* end);

#pragma optimize("s", on)
void UserProfile::SaveToBuffer(void* buffer, int size)
{
    char* cursor = static_cast<char*>(buffer);
    void* end = cursor + size;
    char* hashedData = cursor + 16;
    std::memset(buffer, 0, size);
    unsigned int reserved[4] = {0, 0, 0, 0};
    cursor = SaveSomeData(cursor, reserved, 16, end);
    cursor = TheCareerSettings.SaveToBuffer(cursor, end);
    cursor = SaveSomeData(cursor, &FEDatabase->iDefaultStableHash, 4, end);
    cursor = SaveSomeData(cursor, m_aProfileName, 32, end);
    cursor = SaveSomeData(cursor, Playlist, 240, end);
    cursor = SaveSomeData(cursor, &TheOptionsSettings, 132, end);
    cursor = PlayersCarStable.SaveToBuffer(cursor, 0);
    cursor = SaveSomeData(cursor, &CareerModeHasBeenCompletedAtLeastOnce, 1, end);
    cursor = SaveSomeData(cursor, &HighScores, PROFILE_HIGH_SCORES_BYTES, end);
    for (int index = 0; index < 11; ++index)
    {
        unsigned int car = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(index))->SelectedCar[0];
        cursor = SaveSomeData(cursor, &car, 4, end);
    }
    cursor = FEDatabase->OnlineSettings.SaveToBuffer(cursor);
    cursor = PcSaveInputBindings(cursor, end);
    WriteProfileHash(hashedData, cursor, size - 32, end);
}
#pragma optimize("", on)

bool UserProfile::LoadFromBuffer(void* buffer, int size, bool commitChanges, int player)
{
    char* hashedData = static_cast<char*>(buffer) + 16;
    char* cursor = hashedData;
    void* end = static_cast<char*>(buffer) + size;
    if (player == 0)
    {
        cursor = TheCareerSettings.LoadFromBuffer(cursor, end);
        if (!(TheCareerSettings.SpecialFlags & CAREER_FLAG_HAS_ENGINE_MARKER) &&
            gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
        {
            TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
            TheCareerSettings.SpecialFlags |= CAREER_FLAG_HAS_ENGINE_MARKER;
        }
    }
    else cursor += CAREER_SAVE_FULL_SIZE;
    unsigned int stableHash = static_cast<unsigned int>(commitChanges);
    cursor = LoadSomeData(&stableHash, cursor, 4, end);
    if (stableHash != FEDatabase->iDefaultStableHash)
    {
        return false;
    }
    cursor = LoadSomeData(m_aProfileName, cursor, 32, end);
    if (player == 0) cursor = LoadSomeData(Playlist, cursor, 240, end);
    else cursor += 240;
    cursor = LoadSomeData(&TheOptionsSettings, cursor, 132, end);
    cursor = PlayersCarStable.LoadFromBuffer(cursor, 0);
    if (gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_CASTROL))
    {
        CareerSettings* career = FEDatabase->GetCareerSettings();
        if (!(career->SpecialFlags & CAREER_FLAG_HAS_CASTROL_CAR)) career->SpecialFlags |= CAREER_FLAG_HAS_CASTROL_CAR;
    }
    cursor = LoadSomeData(&CareerModeHasBeenCompletedAtLeastOnce, cursor, 1, end);
    cursor = LoadSomeData(&HighScores, cursor, PROFILE_HIGH_SCORES_BYTES, end);
    unsigned int car = static_cast<unsigned int>(commitChanges);
    int index = 0;
    while (index < 11) {
        cursor = LoadSomeData(&car, cursor, 4, end);
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(index))->SelectedCar[player] = car;
        ++index;
    }
    cursor = FEDatabase->OnlineSettings.LoadFromBuffer(cursor);
    cursor = PcLoadInputBindings(cursor, end);
    if (!VerifyProfileHash(hashedData, cursor, size - 32))
    {
        return false;
    }
    m_bNamed = true;
    if (commitChanges)
    {
        AudioSettings& audio = TheOptionsSettings.TheAudioSettings;
        audio.AudioMode = static_cast<int>(g_pEAXSound->SetAudioModeFromMemoryCard(static_cast<eSndAudioMode>(audio.AudioMode)));
        g_pEAXSound->UpdateVolumes(&audio, -1.0f);
        unsigned int id = stringhash32("EATraxInit");
        MControlPathfinder message(true, 0, 0, 0);
        message.Send(UCrc32(id));
    }
    return true;
}

#include "../MemoryCard/MemoryCard.hpp"
#include "../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../../misc/GameFlow.hpp"
#include "../FEManager.hpp"

void cFrontendDatabase::DefaultProfile()
{
    CurrentUserProfiles[0]->Default(0,true);
    DefaultRaceSettings();
    const unsigned int defaultCar=GetDefaultCar();
    CurrentUserProfiles[0]->GetCareer()->SetCurrentCar(defaultCar);
    bIsOptionsDirty=false;
    CurrentUserProfiles[0]->PlayersCarStable.Default();
    MemoryCard::GetInstance()->SetCardRemovedWithAutoSaveEnabled(false);
    DefaultUnlockData();
    TheFEMarkerManager.Default();
    if(GRaceDatabase::Exists()) GRaceDatabase::Get().ClearRaceScores();
    if(GManager::Exists()) GManager::Get().ResetAllGameplayData();
}

char* CareerSettings::LoadFromBuffer(void* buffer,void* maxbuf)
{
    char* cursor=static_cast<char*>(buffer)+ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadGameplayData(cursor,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(&CurrentCar,cursor,4,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(&CurrentBin,cursor,1,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(&CurrentCash,cursor,4,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(&AdaptiveDifficulty,cursor,2,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    unsigned int flags=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(buffer));
    cursor=LoadSomeData(&flags,cursor,4,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    SpecialFlags=(SpecialFlags|flags)&CAREER_CLEAR_GAME_OVER_MASK;
    cursor=LoadSomeData(SMSMessages,cursor,600,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(&smsSortOrder_,cursor,2,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadSomeData(CaseFileName,cursor,16,maxbuf);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    const unsigned int afterRace=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadRaceData(cursor,maxbuf);
    const unsigned int afterUnlock=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    cursor=LoadUnlockData(cursor+afterRace,maxbuf);
    cursor=TheFEMarkerManager.LoadFromBuffer(cursor+afterUnlock);
    cursor+=ReadProfileEncodedInteger(PROFILE_KEY_ENCODED_SECTION_STRIDE,PROFILE_KEY_ENCODED_SECTION_STRIDE);
    MultiplyProfileEncodedIntegers(PROFILE_KEY_ENCODED_SECTION_STRIDE,FE_PROFILE_ENCODED_PROFILE_MULTIPLIER);
    return cursor;
}

extern bool SkipCareerIntro;
extern bool SkipDDayRaces;

void CareerSettings::StartNewCareer(bool bEnterGameplay)
{
    Default();
    CurrentCar=FEDatabase->GetDefaultCar();
    bSNPrintf(CaseFileName,13,"MW-%d-%.4sXXX",bRandom(CASE_FILE_NUMBER_RANGE)+CASE_FILE_NUMBER_BASE,
              FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    bToUpper(CaseFileName);
    SpecialFlags|=1u;
    if(SkipCareerIntro && SkipDDayRaces) {
        CurrentBin=15;

        FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
        CurrentCar=cars->CreateNewCareerCar(FE_CAR_BONUS_CHALLENGE)->Handle;
        CurrentCar=cars->CreateNewCareerCar(FE_KEY_E3_DEMO_BMW)->Handle;
    }
    if(!PcHasEngineMarker() && gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE)) {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE,0);
        SpecialFlags|=CAREER_FLAG_HAS_ENGINE_MARKER;
    }
    if(!bEnterGameplay) return;
    FEDatabase->ResetGameMode();
    FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
    if(SkipDDayRaces) {
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(2));
        FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        if(SkipCareerIntro) CurrentBin=15;
        return;
    }
    const unsigned int startCar=FEHashUpper("M3GTRCAREERSTART");
    FEDatabase->GetCareerSettings()->CurrentCar=startCar;
    FEDatabase->GetQuickRaceSettings(FEDatabase->RaceMode)->SelectedCar[0]=startCar;
    gMemcardSetup.Clear();
    GRaceDatabase& database=GRaceDatabase::Get();
    GRaceParameters* race=database.GetRaceFromHash(Attrib::StringHash32("16.1.0"));
    GRaceCustom* custom=database.AllocCustomRace(race);
    database.SetStartupRace(custom,static_cast<GRace::Context>(2));
    database.FreeCustomRace(custom);
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) TheGameFlowManager.UnloadFrontend();
    else TheGameFlowManager.LoadTrack();
}

void CareerSettings::ResumeCareer()
{
    bool openingComplete=SkipDDayRaces;
    if(!openingComplete) {
        GRaceDatabase& database=GRaceDatabase::Get();
        GRaceParameters* race=database.GetRaceFromHash(Attrib::StringHash32("16.2.1"));
        openingComplete=database.CheckRaceScoreFlags(race->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer);
    }
    bool finalChase=false;
    if(!(SpecialFlags&CAREER_SPECIAL_FLAG_END_GAME_TRANSITION)) {
        GRaceDatabase& database=GRaceDatabase::Get();
        GRaceParameters* race=database.GetRaceFromHash(Attrib::StringHash32("1.2.3"));
        finalChase=database.CheckRaceScoreFlags(race->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer);
    }
    if(CurrentBin==16) {
        if(!openingComplete) {
            const unsigned int startCar=FEHashUpper("M3GTRCAREERSTART");
            FEDatabase->GetCareerSettings()->CurrentCar=startCar;
            FEDatabase->GetQuickRaceSettings(FEDatabase->RaceMode)->SelectedCar[0]=startCar;
            GRaceDatabase& database=GRaceDatabase::Get();
            const char* nextRace=database.GetNextDDayRace();
            GRaceCustom* custom=database.AllocCustomRace(database.GetRaceFromHash(Attrib::StringHash32(nextRace)));
            database.SetStartupRace(custom,static_cast<GRace::Context>(2));
            database.FreeCustomRace(custom);
            if(bStrCmp(nextRace,"16.1.0")) MemoryCard::GetInstance()->skipNextAutoSave_=true;
        }
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) TheGameFlowManager.UnloadFrontend();
        else TheGameFlowManager.LoadTrack();
    } else if(finalChase) {
        GRaceDatabase& database=GRaceDatabase::Get();
        GRaceCustom* custom=database.AllocCustomRace(database.GetRaceFromHash(Attrib::StringHash32("1.8.1")));
        database.SetStartupRace(custom,static_cast<GRace::Context>(2));
        database.FreeCustomRace(custom);
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) TheGameFlowManager.UnloadFrontend();
        else TheGameFlowManager.LoadTrack();
        MemoryCard::GetInstance()->skipNextAutoSave_=true;
    } else {
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(2));
        FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER_MANAGER);
    }
    FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
}

#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IAI.h"

void cFrontendDatabase::SetMilestoneDescriptionString(char* outputStr, int milestoneType,
    float currVal, float goalVal, bool showProgress) const
{
    if (showProgress && currVal > goalVal) currVal = goalVal;
    if (static_cast<unsigned int>(milestoneType) != FE_MILESTONE_PURSUIT_TIME && static_cast<unsigned int>(milestoneType) != FE_MILESTONE_EVADE_TIME)
    {
        if (showProgress) bSPrintf(outputStr, "%$0.0f/%$0.0f", static_cast<double>(currVal), static_cast<double>(goalVal));
        else bSPrintf(outputStr, "%$0.0f", static_cast<double>(goalVal));
        return;
    }
    float displayedCurrent = currVal;
    if (static_cast<unsigned int>(milestoneType) == FE_MILESTONE_EVADE_TIME && currVal == 0.0f && IPlayer::Count(PLAYER_LOCAL))
    {
        IPlayer* player = IPlayer::First(PLAYER_LOCAL);
        ISimable* simable = player ? player->GetSimable() : 0;
        if (simable)
        {
            IVehicle* vehicle = simable->PcQueryInterface<IVehicle>();
            if (vehicle)
            {
                IVehicleAI* ai = vehicle->GetAIVehiclePtr();
                if (ai)
                {
                    IPursuit* pursuit = ai->GetPursuit();
                    if (pursuit)
                    {
                        float remaining = goalVal - pursuit->GetPursuitDuration();
                        displayedCurrent = 0.0f > remaining ? 0.0f : remaining;
                    }
                }
            }
        }
    }
    char currentTime[16], goalTime[16];
    Timer(displayedCurrent).PrintToString(currentTime, 4);
    Timer(goalVal).PrintToString(goalTime, 4);
    if (showProgress) bSPrintf(outputStr, "%s/%s", currentTime, goalTime);
    else bSPrintf(outputStr, "%s", goalTime);
}


void CareerSettings::PcAwardEngineMarker()
{
    if (!PcHasEngineMarker() &&
        gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
    {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
        SpecialFlags |= CAREER_FLAG_HAS_ENGINE_MARKER;
    }
}
