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

SMSMessage::SMSMessage() : Handle(0xFF), Flags(0), receivedOrder_(0) {}

PlayerSettings::PlayerSettings() { Default(); }
GameplaySettings::GameplaySettings() { Default(); }
VideoSettings::VideoSettings() { Default(); }
AudioSettings::AudioSettings() { Default(); }
// Original inlined audio-settings products. Native4AEBB9/C2 and4B5A3B..
// 4B5AFF retain the stored channel value followed by the single master factor.
float AudioSettings::GetMasteredFEMusicVol() { return FEMusicVol*MasterVol; }
float AudioSettings::GetMasteredIGMusicVol() { return IGMusicVol*MasterVol; }
float AudioSettings::GetMasteredSpeechVol() { return SpeechVol*MasterVol; }
float AudioSettings::GetMasteredSoundEffectsVol() { return SoundEffectsVol*MasterVol; }
float AudioSettings::GetMasteredCarVol() { return CarVol*MasterVol; }
OptionsSettings::OptionsSettings() { Default(); }

enum eLanguages { eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0, eLANGUAGE_FRENCH = 1, eLANGUAGE_GERMAN = 2, eLANGUAGE_ITALIAN = 3, eLANGUAGE_SPANISH = 4, eLANGUAGE_DUTCH = 5, eLANGUAGE_SWEDISH = 6, eLANGUAGE_DANISH = 7, eLANGUAGE_KOREAN = 8, eLANGUAGE_CHINESE = 9, eLANGUAGE_JAPANESE = 10, eLANGUAGE_THAI = 11, eLANGUAGE_POLISH = 12, eLANGUAGE_FINNISH = 13, eLANGUAGE_LARGEST = 14, eLANGUAGE_LABELS = 15, eLANGUAGE_MAX = 16 };
extern eLanguages CurrentLanguage;
static unsigned int DriveConfigs[5][2] = { { 0x73928352u, 0xAD37E45Au }, { 0x35229E26u, 0x58341EC2u }, { 0xEAA1761Du, 0x58CB8BB8u }, { 0xE7901ECCu, 0xCFA829CCu }, { 0x80D3785Au, 0x2BC75215u } };
static unsigned int HudConfigs[5][2] = { { 0xCAAE372Fu, 0x26190AC6u }, { 0xCAAE372Fu, 0x26190AC6u }, { 0xCAAE372Fu, 0x26190AC6u }, { 0xCAAE372Fu, 0x26190AC6u }, { 0xCAAE372Fu, 0x26190AC6u } };

// PC 0056D400 | PS2 __18FEKeyboardSettings
FEKeyboardSettings::FEKeyboardSettings()
: AcceptCallbackHash(static_cast<int>(0xAE83B9DBu)), DeclineCallbackHash(0x6A97B51F),
  DefaultTextHash(0), MaxTextLength(64), Mode(0)
{ Buffer[0] = 0; }

// PC 0056D430 | PS2 Default__14PlayerSettings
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

// PC 0056D460 | PS2 __eq__C14PlayerSettingsRC14PlayerSettings
bool PlayerSettings::operator==(const PlayerSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }

// PC 0056D580 | PS2 __eq__C16GameplaySettingsRC16GameplaySettings
bool GameplaySettings::operator==(const GameplaySettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }

// PC 0056D5C0 | PS2 __eq__C13VideoSettingsRC13VideoSettings
bool VideoSettings::operator==(const VideoSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }

// PC 0056D640 | PS2 __eq__C13AudioSettingsRC13AudioSettings
bool AudioSettings::operator==(const AudioSettings& other) const
{ return std::memcmp(this, &other, sizeof(*this)) == 0; }

// PC 0056D480 | PS2 DefaultFromOptionsScreen__14PlayerSettings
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

// PC 0056D4B0 | PS2 GetControllerAttribs__C14PlayerSettings18eControllerAttribs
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

// PC 0056D500 | PS2 Default__16GameplaySettings
void GameplaySettings::Default()
{
    AutoSaveOn = true;
    RearviewOn = true;
    Damage = true;
    RacingMiniMapMode = 1;
    ExploringMiniMapMode = 0;
    MapItems = 0xFFFFFFFFu;
    LastMapZoom = 1;
    LastPursuitMapZoom = 2;
    LastMapView = 0;
    JumpCam = true;
    HighlightCam = 127.5f;
    SpeedoUnits = CurrentLanguage != eLANGUAGE_ENGLISH;
}

// PC 0056D540 | PS2 IsMapItemEnabled__16GameplaySettings17eWorldMapItemType
bool GameplaySettings::IsMapItemEnabled(eWorldMapItemType type)
{
    if ((MapItems & type) != 0)
        return true;
    return false;
}

// PC 0056D550 | PS2 SetMapItem__16GameplaySettings17eWorldMapItemTypeb
void GameplaySettings::SetMapItem(eWorldMapItemType type, bool enabled)
{ if (enabled) MapItems |= type; else MapItems &= ~type; }

// PC 0056D5A0 | PS2 Default__13VideoSettings
void VideoSettings::Default()
{ FEScale = 1.0f; ScreenOffsetX = 0.0f; ScreenOffsetY = 0.0f; WideScreen = false; }

// PC 0056D660 | PS2 Default__15OptionsSettings
void OptionsSettings::Default()
{
    CurrentCategory = OC_AUDIO;
    TheVideoSettings.Default();
    TheAudioSettings.Default();
    TheGameplaySettings.Default();
    ThePlayerSettings[0].Default();
    ThePlayerSettings[1].Default();
}

// PC 0056D5E0 | PS2 Default__13AudioSettings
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

// PC 0056D750 | PS2 IsVoice__10SMSMessage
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

// PC 0056D7A0 | PS2 SpendCash__14CareerSettingsi
void CareerSettings::SpendCash(int amount)
{
    if (static_cast<unsigned int>(amount) > CurrentCash) CurrentCash = 0;
    else CurrentCash -= static_cast<unsigned int>(amount);
}

// PC 0056D7C0 | PS2 AwardOneTimeCashBonus__14CareerSettingsb
void CareerSettings::AwardOneTimeCashBonus(bool awardCash)
{
    SpecialFlags |= 2;
    if (awardCash) CurrentCash += 10000;
}

// PC 0056D7F0 | PS2 GetSaveBufferSize__14CareerSettingsb
int CareerSettings::GetSaveBufferSize(bool excludeGameplay)
{
    int size = 0x735;
    if (!excludeGameplay) size += 0x52C4;
    return size;
}

// PC 0056DBA0 | PS2 SetPlayersJoystickPort__17cFrontendDatabaseiSc
void cFrontendDatabase::SetPlayersJoystickPort(int player , signed char port )
{}

// PC 0056DBB0 | PS2 DeallocBackupDB__17cFrontendDatabase
void cFrontendDatabase::DeallocBackupDB()
{
    if (m_pDBBackup)
    {
        bFree(m_pDBBackup);
        m_pDBBackup = 0;
    }
}

// PC 0056DBE0 | PS2 GetQuickRaceSettings__17cFrontendDatabaseQ25GRace4Type
RaceSettings* cFrontendDatabase::GetQuickRaceSettings(GRace::Type type)
{
    if (static_cast<int>(type) >= 11)
        return &TheQuickRaceSettings[RaceMode];
    return &TheQuickRaceSettings[type];
}

// PC 0058FEA0 | PS2 DefaultRaceSettings__17cFrontendDatabase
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

// PC 0057FDC0 | PS2 GetChallengeHeaderHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetChallengeHeaderHash(unsigned int id)
{ return FEngHashString("CHALLENGE_SERIES_DESC_%02d_HEADER", id); }

// PC 0057FDE0 | PS2 GetChallengeDescHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetChallengeDescHash(unsigned int id)
{ return FEngHashString("CHALLENGE_SERIES_DESC_%02d", id); }

// PC 0057FE00 | PS2 GetBountyHeaderHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetBountyHeaderHash(unsigned int id)
{ return FEngHashString("BLACKLIST_BOUNTY_SPAWN_POINT_%02d", id); }

// PC 0057FE20 | PS2 GetBountyDescHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetBountyDescHash(unsigned int id)
{ return FEngHashString("BLACKLIST_BOUNTY_SPAWN_POINT_%02d_DESC", id); }

// PC 0057FE40 | PS2 GetMilestoneHeaderHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetMilestoneHeaderHash(unsigned int id)
{ return FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d_SHORT", id); }

// PC 0057FE60 | PS2 GetMilestoneDescHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetMilestoneDescHash(unsigned int id)
{ return FEngHashString("BLACKLIST_PURSUIT_MILESTONES_%02d", id); }

// PC 0056DE70 | PS2 GetBountyIconHash__17cFrontendDatabaseUi
unsigned int cFrontendDatabase::GetBountyIconHash(unsigned int id)
{
    if (id < 5) return 0x8A21B882u;
    if (id < 9) return 0x895EC0AEu;
    return 0x9129E7FBu;
}

// PC 0056DEA0 | PS2 GetMilestoneIconHash__17cFrontendDatabaseUib
unsigned int cFrontendDatabase::GetMilestoneIconHash(unsigned int type, bool milestone)
{
    switch (type)
    {
    case 0x033FA23Au: return milestone ? 0x950FCEBCu : 0x8C76CD0Fu;
    case 0x2377E50Du: return 0xB4E6456Bu;
    case 0x3FD1884Du: case 0x4FC942CAu: return 0x0FE608E6u;
    case 0x5392E4FDu: return 0x831B7EBEu;
    case 0x850A64BCu: return 0x88E8DE9Eu;
    case 0x9E3EBB78u: return 0x3FFE9EC9u;
    case 0xA61CAC24u: return 0x6784A80Eu;
    case 0xCDF36FC2u: return 0xE621B2EFu;
    case 0xEB45F99Du: return 0xC43959D2u;
    case 0xFD989A3Au: return 0x87807869u;
    default: return 0;
    }
}

// PC 0056DFF0 | PS2 IsMilestoneTimeFormat__C17cFrontendDatabasei
bool cFrontendDatabase::IsMilestoneTimeFormat(int type) const
{
    if (type == 0x033FA23A || type == 0x5392E4FD)
        return true;
    return false;
}

// PC 0056E010 | PS2 GetRaceNameHash__17cFrontendDatabaseQ25GRace4Type
unsigned int cFrontendDatabase::GetRaceNameHash(GRace::Type type)
{
    switch (static_cast<int>(type))
    {
    case 0: return 0xB94FD70Eu;
    case 1: return 0x034FA2C1u;
    case 2: return 0x6F547E4Cu;
    case 3: return 0x4930F5FCu;
    case 4: return 0xA15E4505u;
    case 5: return 0xEE1EDC76u;
    case 6: return 0x7818F85Eu;
    case 7: return 0x7818F85Eu;
    case 8: return 0x213CC8D1u;
    default: return 0x7818F85Eu;
    }
}

// PC 0056E090 | PS2 GetRaceIconHash__17cFrontendDatabaseQ25GRace4Type
unsigned int cFrontendDatabase::GetRaceIconHash(GRace::Type type)
{
    unsigned int icon = 0;
    switch (type)
    {
    case 0: icon = 0x2521E5EBu; break;
    case 1: icon = 0xE9638D3Eu; break;
    case 2: icon = 0xAAAB31E9u; break;
    case 3: icon = 0x3A015595u; break;
    case 5:
    case 9: icon = 0x66C9A7B6u; break;
    case 4:
    case 10: icon = 0x1A091045u; break;
    }
    return icon;
}

// PC 0056E100 | PS2 GetSafehouseIconHash__17cFrontendDatabasePCc
unsigned int cFrontendDatabase::GetSafehouseIconHash(const char* type)
{
    unsigned int hash = 0;
    if (!bStrICmp(type, "carlot")) hash = 0x4EAEE18Bu;
    else if (!bStrICmp(type, "safehouse")) hash = 0x0ED39F69u;
    else if (!bStrICmp(type, "customshop")) hash = 0x0CF07089u;
    return hash;
}

// PC 0056DB00 | PS2 GetProfileName__11UserProfile
const char* UserProfile::GetProfileName()
{ return m_aProfileName; }

// PC 0056DB10 | PS2 IsProfileNamed__11UserProfile
bool UserProfile::IsProfileNamed()
{ return m_bNamed; }

// PC 0056DA30 | PS2 SetProfileName__11UserProfilePCcb
void UserProfile::SetProfileName(const char* name, bool isPlayerOne)
{
    bool named = name && bStrLen(name) > 0;
    std::memset(m_aProfileName, 0, sizeof(m_aProfileName));
    if (named)
    {
        bStrNCpy(m_aProfileName, name, 32);
        m_bNamed = true;
    }
    else
    {
        char buffer[32];
        GetLocalizedString(buffer, 32, isPlayerOne ? 0x7B070984u : 0x7B070985u);
        bStrNCpy(m_aProfileName, buffer, 32);
        m_bNamed = false;
    }
}

// PC 0057F8E0 | PS2 CommitHighScoresPreRace__11UserProfile20eHighScoresRaceTypesi
void UserProfile::CommitHighScoresPreRace(eHighScoresRaceTypes type, int splitScreen)
{
    HighScoresDatabase* scores = GetHighScores();
    ++scores->TotalStarts;
    if (type != HS_RACE_TYPE_UNKNOWN) ++scores->RaceTypeScores[type].TotalStarts;
    if (splitScreen) ++scores->SplitScreenScores.TotalStarts;
}

// PC 0057F910 | PS2 CommitHighScoresPauseQuit__11UserProfile
void UserProfile::CommitHighScoresPauseQuit()
{ ++GetHighScores()->TotalLosses; }

// PC 0056D900 | PS2 SaveGameplayData__14CareerSettingsPvT1
char* CareerSettings::SaveGameplayData(void* buffer, void* maxptr )
{
    if (GManager::Exists()) GManager::Get().SaveGameplayData(static_cast<unsigned char*>(buffer), 0x4000);
    else std::memset(buffer, 0, 0x4000);
    return static_cast<char*>(buffer) + 0x4000;
}

// PC 0056D980 | PS2 LoadGameplayData__14CareerSettingsPvT1
char* CareerSettings::LoadGameplayData(void* buffer, void* maxptr )
{
    if (GManager::Exists()) GManager::Get().LoadGameplayData(static_cast<unsigned char*>(buffer), 0x4000);
    return static_cast<char*>(buffer) + 0x4000;
}

// PC 0056DC40 | PS2 GetRandomRace__17cFrontendDatabaseQ25GRace4Type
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

// PC 0056DCB0 | PS2 GetRandomRaceOptions__17cFrontendDatabaseP12RaceSettingsQ25GRace4Type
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

// PC 0056DD20 | PS2 FillCustomRace__17cFrontendDatabaseP11GRaceCustomP12RaceSettings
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

// PC 0057FB50 | PS2 GetDefaultCar__17cFrontendDatabase
unsigned int cFrontendDatabase::GetDefaultCar()
{
    Attrib::Gen::frontend defaults(0xEEC2271Au, 0, 0);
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

// PC 0057FC50 | PS2 BackupCarStable__17cFrontendDatabase
void cFrontendDatabase::BackupCarStable()
{
    if (!m_pCarStableBackup)
    {
        m_pCarStableBackup = bMalloc(sizeof(FEPlayerCarDB), 0);
        std::memcpy(m_pCarStableBackup, GetPlayerCarStable(0), sizeof(FEPlayerCarDB));
    }
}

// PC 0057FC90 | PS2 IsCarStableDirty__17cFrontendDatabase
bool cFrontendDatabase::IsCarStableDirty()
{
    if (!m_pCarStableBackup) return false;
    bool dirty = std::memcmp(m_pCarStableBackup, GetPlayerCarStable(0), sizeof(FEPlayerCarDB)) != 0;
    bFree(m_pCarStableBackup);
    m_pCarStableBackup = 0;
    return dirty;
}

// PC 0058FF30 | PS2 NotifyDeleteCar__17cFrontendDatabaseUi
void cFrontendDatabase::NotifyDeleteCar(unsigned int handle)
{
    unsigned int replacement = GetDefaultCar();
    for (int i = 0; i < 11; ++i)
    {
        if (TheQuickRaceSettings[i].SelectedCar[0] == handle) TheQuickRaceSettings[i].SelectedCar[0] = replacement;
        if (TheQuickRaceSettings[i].SelectedCar[1] == handle) TheQuickRaceSettings[i].SelectedCar[0] = replacement;
    }
}

// PC 005996B0 | PS2 BuildCurrentRideForPlayer__17cFrontendDatabaseiP8RideInfo
void cFrontendDatabase::BuildCurrentRideForPlayer(int player, RideInfo* ride)
{
    FEPlayerCarDB* cars = GetPlayerCarStable(player);
    if (FEDatabase->FEGameMode & (eFE_GAME_MODE_QUICK_RACE | eFE_GAME_MODE_LAN | eFE_GAME_MODE_ONLINE))
        cars->BuildRideForPlayer(TheQuickRaceSettings[RaceMode].SelectedCar[player], player, ride);
    else cars->BuildRideForPlayer(FEDatabase->GetCareerSettings()->CurrentCar, player, ride);
}

// PC 00590150 | PS2 SaveUserProfileToBuffer__17cFrontendDatabasePvi
void cFrontendDatabase::SaveUserProfileToBuffer(void* buffer, int size)
{ CurrentUserProfiles[0]->SaveToBuffer(buffer, size); }

// PC 005ACDD0 | PS2 LoadUserProfileFromBuffer__17cFrontendDatabasePvii
bool cFrontendDatabase::LoadUserProfileFromBuffer(void* buffer, int size, int player)
{
    if (player == 0) return CurrentUserProfiles[0]->LoadFromBuffer(buffer, size, true, player);
    bool result = CurrentUserProfiles[player]->LoadFromBuffer(buffer, size, false, player);
    CurrentUserProfiles[0]->GetOptions()->ThePlayerSettings[1] = CurrentUserProfiles[1]->GetOptions()->ThePlayerSettings[0];
    return result;
}

// PC 0057F920 | PS2 WriteProfileHash__11UserProfilePvT1iT1
void UserProfile::WriteProfileHash(void* buffer, void* output, int bytes, void* maxptr)
{
    MD5 hash;
    hash.Update(buffer, bytes);
    hash.GetRaw();
    void* digest = hash.GetRaw();
    if (reinterpret_cast<std::uintptr_t>(output) + 16 <= reinterpret_cast<std::uintptr_t>(maxptr))
        std::memcpy(output, digest, 16);
}

// PC 0057F9F0 | PS2 VerifyProfileHash__11UserProfilePvT1i
bool UserProfile::VerifyProfileHash(void* buffer, void* digest, int bytes)
{
    MD5 hash;
    hash.Update(buffer, bytes);
    hash.GetRaw();
    return std::memcmp(hash.GetRaw(), digest, 16) == 0;
}

// PC 0058FCF0 | PS2 CommitHighScoresPostRace__11UserProfile20eHighScoresRaceTypesiiiiP22FinishedRaceStatsEntry
void UserProfile::CommitHighScoresPostRace(eHighScoresRaceTypes type, int track, int direction, int laps, int splitScreen, FinishedRaceStatsEntry* stats)
{
    GetHighScores()->CommitHighScoresPostRace(type, track, direction, laps, splitScreen, stats);
}

#include "ProfileBuffer.hpp"

extern int MikeMannBuild;
int GetMikeMannBuild() { return MikeMannBuild; }

#include "../careers/UnlockSystem.hpp"
#include "../../../bware/inc/bMath.hpp"
bool DoesStringExist(unsigned int);
extern bool gVerboseTesterOutput;


SMSMessage* CareerSettings::GetSMSMessage(unsigned int index)
{ return index<150?&SMSMessages[index]:0; }


void CareerSettings::GenerateCaseFileName()
{
    unsigned int num=bRandom(0x19B3)+0x42D;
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
    return static_cast<char*>(save_to)+0x12C4;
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
    return static_cast<char*>(load_from_here)+0x12C4;
}


char* CareerSettings::LoadUnlockData(void* load_from_here,void* maxptr)
{
    char* buf=static_cast<char*>(load_from_here);
    for(unsigned int i=0;i<57;++i) buf=LoadSomeData(&TheUnlockData[i],buf,8,maxptr);
    return buf;
}


char* CareerSettings::SaveToBuffer(void* buffer,void* maxbuf)
{
    char* buf=SaveGameplayData(buffer,maxbuf);
    buf=SaveSomeData(buf,&CurrentCar,4,maxbuf);
    buf=SaveSomeData(buf,&CurrentBin,1,maxbuf);
    buf=SaveSomeData(buf,&CurrentCash,4,maxbuf);
    buf=SaveSomeData(buf,&AdaptiveDifficulty,2,maxbuf);
    buf=SaveSomeData(buf,&SpecialFlags,4,maxbuf);
    buf=SaveSomeData(buf,SMSMessages,600,maxbuf);
    buf=SaveSomeData(buf,&smsSortOrder_,2,maxbuf);
    buf=SaveSomeData(buf,CaseFileName,16,maxbuf);
    buf=SaveRaceData(buf,maxbuf);
    buf=SaveUnlockData(buf,maxbuf);
    return TheFEMarkerManager.SaveToBuffer(buf);
}


UserProfile::UserProfile() {}


UserProfile::~UserProfile() {}


void UserProfile::CommitPursuitInfo(IPursuit* pursuit,unsigned int car,unsigned int bounty,unsigned int infractions)
{ HighScores.CommitPursuitInfo(pursuit,car,static_cast<int>(bounty),infractions); }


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

// Original API name is present in the PS2 cFrontendDatabase header. The native receiver is unused.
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

// R26: complete native SMS ordering boundary, provisional original name.
unsigned short CareerSettings::PcNextSMSReceivedOrder()
{
    ++smsSortOrder_;
    return smsSortOrder_;
}

#include "../../Input/IOModule.h"
#include "../../Input/InputDevice.h"

int cFrontendDatabase::GetUserProfileSaveSize(bool excludeGameplay)
{
    int fixedSize = 0x735;
    if (!excludeGameplay) fixedSize = 0x59F9;
    const int controlCount = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
    return (controlCount + 0x825) * 19 + fixedSize;
}

void cFrontendDatabase::AllocBackupDB(bool create)
{
    if (!m_pDBBackup && create)
    {
        const int controls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        const int controlBytes = controls * 19 + 4;
        m_pDBBackup = bMalloc(controlBytes + 0xF4B4, 0x40);
        const int saveControls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        CurrentUserProfiles[0]->SaveToBuffer(m_pDBBackup, saveControls * 19 + 0xF4B8);
    }
}

void cFrontendDatabase::RestoreFromBackupDB()
{
    if (m_pDBBackup)
    {
        const int controls = IOModule::GetIOModule().GetDevice(0)->PcGetStoredControlByteSize();
        const int controlBytes = controls * 19 + 4;
        CurrentUserProfiles[0]->LoadFromBuffer(m_pDBBackup, controlBytes + 0xF4B4, true, 0);
        if (m_pDBBackup) { bFree(m_pDBBackup); m_pDBBackup = 0; }
    }
}

// The PC heap fills the entire allocation before member construction.
// The default garage checksum includes bytes untouched by those constructors.
static_assert(sizeof(UserProfile) == 0x9CB8, "PC profile layout");
static_assert(sizeof(FEPlayerCarDB) == 0x8CC8, "PC garage layout");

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
        SplitScreenCustomization = static_cast<FECustomizationRecord*>(bMalloc(0x198, 0x47));
        std::memcpy(SplitScreenCustomization, customization, 0x198);
    }
    else SplitScreenCustomization = 0;
    delete CurrentUserProfiles[1];
    CurrentUserProfiles[1] = 0;
}

void cFrontendDatabase::NotifyExitRaceToFrontend(eExitRacePlaces place)
{
    PostRaceOptionChosen = POST_RACE_OPT_QUIT;
    if (static_cast<int>(place) == 0)
    {
        HighScoresDatabase& scores = CurrentUserProfiles[0]->HighScores;
        scores.TotalLosses = scores.TotalLosses + 1;
    }
}

#include "../../misc/bFile.hpp"

// Native PC external configuration operands. Exact original spellings unproved.
extern int SkipFE;
extern unsigned int replaySplitScreen;

#pragma bss_seg(".bss$237")
cFrontendDatabase* FEDatabase;
#pragma bss_seg(MW_ZERO_SECTION)

// PC005ABAD0..005ABB30. The store and Default call use the same native pointer.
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

// The primary player is constructed inline at boot. Extra player slots
// use the ordinary out-of-line constructors.
__forceinline HighScoresDatabase::HighScoresDatabase(PrimaryPlayer) throw() {}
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
        void* stable = bMalloc(0x8CC8, 0x40);
        std::memcpy(stable, playerStable, 0x8CC8);
        iDefaultStableHash = bCalculateCrc32(stable, 0x8CC8, 0xFFFFFFFFu);
        bFree(stable);
    }
}

#include "../../generated/attribsys/classes/audiosystem.h"
#include "../../generated/attribsys/classes/music.h"
#include "../../eaxsound/EAXSoundTypes.h"
#include "../../misc/EasterEggs.hpp"
void InitializeEATrax(bool);

int g_MaxSongs = -1; // Original FDR13 global spelling; native008F42C4.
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
            Attrib::Gen::audiosystem* audio = new Attrib::Gen::audiosystem(0x7E4B0ED2u, 0, 0);
            // The native allocation is not released here, including its invalid case.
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
        if (!(career->SpecialFlags & 0x40000u)) career->SpecialFlags |= 0x40000u;
    }
    if (!(TheCareerSettings.SpecialFlags & 0x20000u) &&
        gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
    {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
        TheCareerSettings.SpecialFlags |= 0x20000u;
    }
}
#pragma inline_depth()

#include "../../Generated/Messages/MControlPathfinder.h"
unsigned int stringhash32(const char*);
char* PcSaveInputBindings(char*, void*);
char* PcLoadInputBindings(char*, void*);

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
    cursor = SaveSomeData(cursor, &HighScores, 0xBD8, end);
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
        if (!(TheCareerSettings.SpecialFlags & 0x20000u) &&
            gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
        {
            TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
            TheCareerSettings.SpecialFlags |= 0x20000u;
        }
    }
    else cursor += 0x59F9;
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
        if (!(career->SpecialFlags & 0x40000u)) career->SpecialFlags |= 0x40000u;
    }
    cursor = LoadSomeData(&CareerModeHasBeenCompletedAtLeastOnce, cursor, 1, end);
    cursor = LoadSomeData(&HighScores, cursor, 0xBD8, end);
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

char* CareerSettings::LoadFromBuffer(void* buffer,void* maxptr)
{
    char* cursor=static_cast<char*>(buffer)+ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadGameplayData(cursor,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(&CurrentCar,cursor,4,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(&CurrentBin,cursor,1,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(&CurrentCash,cursor,4,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(&AdaptiveDifficulty,cursor,2,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    unsigned int flags=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(buffer));
    cursor=LoadSomeData(&flags,cursor,4,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    SpecialFlags=(SpecialFlags|flags)&0xFFFFF7FFu;
    cursor=LoadSomeData(SMSMessages,cursor,600,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(&smsSortOrder_,cursor,2,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadSomeData(CaseFileName,cursor,16,maxptr);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    const unsigned int afterRace=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadRaceData(cursor,maxptr);
    const unsigned int afterUnlock=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    cursor=LoadUnlockData(cursor+afterRace,maxptr);
    cursor=TheFEMarkerManager.LoadFromBuffer(cursor+afterUnlock);
    cursor+=ReadProfileEncodedInteger(0x6A02D7C6u,0x6A02D7C6u);
    MultiplyProfileEncodedIntegers(0x6A02D7C6u,0xC80156EDu);
    return cursor;
}

extern bool SkipCareerIntro;
extern bool SkipDDayRaces;

void CareerSettings::StartNewCareer(bool start)
{
    Default();
    CurrentCar=FEDatabase->GetDefaultCar();
    bSNPrintf(CaseFileName,13,"MW-%d-%.4sXXX",bRandom(0x19B3)+0x42D,
              FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    bToUpper(CaseFileName);
    SpecialFlags|=1u;
    if(SkipCareerIntro && SkipDDayRaces) {
        CurrentBin=15;
        // The native PC boundary called here has a complete one-byte RET body.
        FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
        CurrentCar=cars->CreateNewCareerCar(0x2CF385B2u)->Handle;
        CurrentCar=cars->CreateNewCareerCar(0x03A94520u)->Handle;
    }
    if(!PcHasEngineMarker() && gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE)) {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE,0);
        SpecialFlags|=0x20000u;
    }
    if(!start) return;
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
    if(!(SpecialFlags&0x4000u)) {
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

void cFrontendDatabase::SetMilestoneDescriptionString(char* text, int type,
    float current, float goal, bool showProgress) const
{
    if (showProgress && current > goal) current = goal;
    if (static_cast<unsigned int>(type) != 0x033FA23Au && static_cast<unsigned int>(type) != 0x5392E4FDu)
    {
        if (showProgress) bSPrintf(text, "%$0.0f/%$0.0f", static_cast<double>(current), static_cast<double>(goal));
        else bSPrintf(text, "%$0.0f", static_cast<double>(goal));
        return;
    }
    float displayedCurrent = current;
    if (static_cast<unsigned int>(type) == 0x5392E4FDu && current == 0.0f && IPlayer::Count(PLAYER_LOCAL))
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
                        float remaining = goal - pursuit->GetPursuitDuration();
                        displayedCurrent = 0.0f > remaining ? 0.0f : remaining;
                    }
                }
            }
        }
    }
    char currentTime[16], goalTime[16];
    Timer(displayedCurrent).PrintToString(currentTime, 4);
    Timer(goal).PrintToString(goalTime, 4);
    if (showProgress) bSPrintf(text, "%s/%s", currentTime, goalTime);
    else bSPrintf(text, "%s", goalTime);
}

// PC 0057F530. The engine marker and the Castrol car have separate flags.
void CareerSettings::PcAwardEngineMarker()
{
    if (!PcHasEngineMarker() &&
        gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_SPECIAL_LANGUAGES_TOGGLE))
    {
        TheFEMarkerManager.AddMarkerToInventory(FEMarkerManager::MARKER_ENGINE, 0);
        SpecialFlags |= 0x20000u;
    }
}
