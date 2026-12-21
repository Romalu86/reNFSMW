#include "../../Gameplay/GRaceDatabase.h"
#include "RaceDB.hpp"
#include "OnlineDB.hpp"
#pragma once
#include "VehicleDB.hpp"
enum eControllerConfig { CC_CONFIG_1 = 0, CC_CONFIG_2 = 1, CC_CONFIG_3 = 2, CC_CONFIG_4 = 3, CC_CONFIG_5 = 4, NUM_CONTROLLER_CONFIGS = 5, MIN_CONFIG = 0, MAX_CONFIG = 4 };
enum eControllerAttribs { CA_HUD = 0, CA_DRIVING = 1 };
enum eOptionsCategory { OC_AUDIO = 0, OC_VIDEO = 1, OC_PC_ADV_DISPLAY = 2, OC_GAMEPLAY = 3, OC_PLAYER = 4, OC_CONTROLS = 5, OC_EATRAX = 6, OC_TRAILERS = 7, OC_CREDITS = 8, OC_ONLINE = 9, NUM_OPTIONS_CATEGORIES = 10 };
enum eWorldMapItemType { WMIT_NONE = 0, WMIT_PLAYER_CAR = 1, WMIT_AI_RACE_CAR = 2, WMIT_COP_CAR = 4, WMIT_COP_HELI = 8, WMIT_TRAFFIC_CAR = 16, WMIT_ROADBLOCK = 32, WMIT_CHECKPOINT = 64, WMIT_CIRCUIT_RACE = 128, WMIT_SPRINT_RACE = 256, WMIT_LAP_KO_RACE = 512, WMIT_DRAG_RACE = 1024, WMIT_SPEED_TRAP_RACE = 2048, WMIT_TOLLBOOTH_RACE = 4096, WMIT_MULTIPOINT_RACE = 8192, WMIT_CELL_PHONE_RACE = 16384, WMIT_RIVAL_RACE = 32768, WMIT_CASH_GRAB_RACE = 65536, WMIT_CASH_GRAB_SMALL = 131072, WMIT_CASH_GRAB_MED = 262144, WMIT_CASH_GRAB_LARGE = 524288, WMIT_CASH_GRAB_ALL = 917504, WMIT_SPEED_TRAP = 1048576, WMIT_SAFEHOUSE = 2097152, WMIT_SHOP = 4194304, WMIT_CAR_LOT = 8388608, WMIT_TOKEN = 16777216, WMIT_HIDING_SPOT = 33554432, WMIT_PURSUIT_BREAKER = 67108864 };

class FEKeyboardSettings
{
public:
    FEKeyboardSettings();
    int AcceptCallbackHash, DeclineCallbackHash, DefaultTextHash, MaxTextLength, Mode;
    char Buffer[156], Title[156];
};
class PlayerSettings
{
public:
    PlayerSettings();
    void Default();
    void DefaultFromOptionsScreen();
    bool operator==(const PlayerSettings&) const;
    void ScrollDriveCam(int);
    // PC has the additional wheel-connected argument, consumed at [esp+8].
    unsigned int GetControllerAttribs(eControllerAttribs, bool) const;
    bool GaugesOn, PositionOn, LapInfoOn, ScoreOn, Rumble, LeaderboardOn, TransmissionPromptOn, DriveWithAnalog;
    eControllerConfig Config;
    ePlayerSettingsCameras CurCam;
    unsigned char SplitTimeType, Transmission, Handling;
};
class GameplaySettings
{
public:
    GameplaySettings();
    void Default();
    bool IsMapItemEnabled(eWorldMapItemType);
    void SetMapItem(eWorldMapItemType, bool);
    bool operator==(const GameplaySettings&) const;
    bool AutoSaveOn, RearviewOn, Damage;
    unsigned char SpeedoUnits, RacingMiniMapMode, ExploringMiniMapMode;
    unsigned int MapItems;
    unsigned char LastMapZoom, LastPursuitMapZoom, LastMapView;
    bool JumpCam;
    float HighlightCam;
};
class VideoSettings
{
public:
    VideoSettings();
    void Default();
    bool operator==(const VideoSettings&) const;
    float FEScale, ScreenOffsetX, ScreenOffsetY;
    bool WideScreen;
};
class AudioSettings
{
public:
    AudioSettings();
    void Default();
    bool operator==(const AudioSettings&) const;
    float GetMasteredSpeechVol();
    float GetMasteredFEMusicVol();
    float GetMasteredIGMusicVol();
    float GetMasteredSoundEffectsVol();
    float GetMasteredEngineVol();
    float GetMasteredCarVol();
    float GetMasteredAmbientVol();
    float GetMasteredSpeedVol();
    float MasterVol, SpeechVol, FEMusicVol, IGMusicVol, SoundEffectsVol, EngineVol, CarVol, AmbientVol, SpeedVol;
    int AudioMode, InteractiveMusicMode, EATraxMode, PlayState;
};
class OptionsSettings
{
public:
    OptionsSettings();
    void Default();
    eOptionsCategory CurrentCategory;
    VideoSettings TheVideoSettings;
    GameplaySettings TheGameplaySettings;
    AudioSettings TheAudioSettings;
    PlayerSettings ThePlayerSettings[2];
};

unsigned int FEngHashString(const char* format, ...);
// Complete native SMS size4. The ushort+2 is PC-specific ordering state;
// its temporary name is recorded in R22_FRONTEND temporary-name evidence.
class SMSMessage
{
public:
    SMSMessage();
    ~SMSMessage();
    void SetHandle(unsigned short handle);
    unsigned int GetMsgHash();
    unsigned int GetFromHash();
    unsigned int GetSubjectHash();
    bool IsUnRead();
    bool IsRead();
    bool IsValid();
    bool IsVoice();
    unsigned char Handle, Flags;
    // R26: visibility corrects an earlier provisional private hypothesis.
    unsigned short receivedOrder_;
};
// Complete native CareerSettings size0x27C: SMSMessages150 at+12,
// temporary ordering counter+26A and original CaseFileName[16]+26C.
class CareerSettings
{
public:
    ~CareerSettings();
    void Default();
    SMSMessage* GetSMSMessage(unsigned int);
    unsigned short PcNextSMSReceivedOrder();
    char* SaveToBuffer(void*,void*);
    char* LoadFromBuffer(void*,void*);
    void ResumeCareer();
    const char* GetCaseFileName();
    void SpendCash(int amount);
    void AwardCash(int amount);
    int GetCash();
    int GetSaveBufferSize(bool excludeGameplay);
    void AwardOneTimeCashBonus(bool awardCash);
    void StartNewCareer(bool);
    void PcAwardEngineMarker();
    bool PcHasEngineMarker() const { return (SpecialFlags & 0x20000u) != 0; }
    bool PcHasCastrolCar() const { return (SpecialFlags & 0x40000u) != 0; }
    bool HasCareerStarted();
    bool IsGameOver();
    bool HasBeenBustedOnce();
    void SetBeenBustedOnce();
    bool HasBeenAwardedBKReward();
    void SetAwardedBKReward();
    void SetCurrentCar(unsigned int car);
    unsigned int GetCurrentCar();
    void SetHasRapSheet();
    bool HasRapSheet();
    bool HasDoneCareerIntro();
    void SetHasDoneCareerIntro();
    bool HasDoneDragTutorial();
    bool HasDoneSpeedTrapTutorial();
    bool HasDoneTollBoothTutorial();
    bool HasDonePursuitTutorial();
    bool HasDoneBountyTutorial();
    void SetHasDoneDragTutorial();
    void SetHasDoneSpeedTrapTutorial();
    void SetHasDoneTollBoothTutorial();
    void SetHasDonePursuitTutorial();
    void SetHasDoneBountyTutorial();
private:
    void GenerateCaseFileName();
    char* SaveRaceData(void*,void*);
    char* SaveUnlockData(void*,void*);
    char* LoadRaceData(void*,void*);
    char* LoadUnlockData(void*,void*);
    char* SaveGameplayData(void* buffer, void* maxptr);
    char* LoadGameplayData(void* buffer, void* maxptr);
public:
    unsigned int CurrentCar, SpecialFlags;
    unsigned char CurrentBin;
    unsigned int CurrentCash;
    float GetAdaptiveDifficulty();
    void SetAdaptiveDifficulty(float);
    short AdaptiveDifficulty;
private:
    SMSMessage SMSMessages[150];
    unsigned short smsSortOrder_;
    char CaseFileName[16];
};

inline void SMSMessage::SetHandle(unsigned short handle) { Handle = static_cast<unsigned char>(handle); }

inline unsigned int SMSMessage::GetMsgHash() { return FEngHashString("SMS_MESSAGE_%d", static_cast<unsigned int>(Handle)); }

inline unsigned int SMSMessage::GetFromHash() { return FEngHashString("SMS_MESSAGE_%d_FROM", static_cast<unsigned int>(Handle)); }

inline unsigned int SMSMessage::GetSubjectHash() { return FEngHashString("SMS_MESSAGE_%d_SUBJECT", static_cast<unsigned int>(Handle)); }

inline bool SMSMessage::IsUnRead() { return static_cast<bool>(Flags & 2); }

inline bool SMSMessage::IsRead() { unsigned char result=(Flags >> 2) & 1u; return result; }

inline bool SMSMessage::IsValid() { return Handle != 0xFF; }

inline void CareerSettings::AwardCash(int amount) { CurrentCash += static_cast<unsigned int>(amount); }

inline int CareerSettings::GetCash() { return static_cast<int>(CurrentCash); }

inline bool CareerSettings::HasCareerStarted() { return (SpecialFlags & 1) != 0; }

inline bool CareerSettings::IsGameOver() { return static_cast<bool>(SpecialFlags & 0x800); }

inline bool CareerSettings::HasBeenBustedOnce() { return static_cast<bool>(SpecialFlags & 0x1000); }

inline void CareerSettings::SetBeenBustedOnce() { SpecialFlags |= 0x1000; }

inline bool CareerSettings::HasBeenAwardedBKReward() { unsigned char result=(SpecialFlags >> 13) & 1u; return result; }

inline void CareerSettings::SetAwardedBKReward() { SpecialFlags |= 0x2000; }

inline void CareerSettings::SetCurrentCar(unsigned int car) { CurrentCar = car; }

inline void CareerSettings::SetHasRapSheet() { SpecialFlags |= 0x10; }

inline bool CareerSettings::HasRapSheet() { return static_cast<bool>(SpecialFlags & 0x10); }

inline bool CareerSettings::HasDoneCareerIntro() { return static_cast<bool>(SpecialFlags & 0x20); }

inline void CareerSettings::SetHasDoneCareerIntro() { SpecialFlags |= 0x20; }

inline bool CareerSettings::HasDoneDragTutorial() { return static_cast<bool>(SpecialFlags & 0x40); }

inline bool CareerSettings::HasDoneSpeedTrapTutorial() { return static_cast<bool>(SpecialFlags & 0x80); }

inline bool CareerSettings::HasDoneTollBoothTutorial() { return static_cast<bool>(SpecialFlags & 0x100); }
inline bool CareerSettings::HasDonePursuitTutorial() { return (SpecialFlags & 0x200) != 0; }
inline bool CareerSettings::HasDoneBountyTutorial() { return (SpecialFlags & 0x400) != 0; }
inline void CareerSettings::SetHasDonePursuitTutorial() { SpecialFlags |= 0x200; }
inline void CareerSettings::SetHasDoneBountyTutorial() { SpecialFlags |= 0x400; }
inline unsigned int CareerSettings::GetCurrentCar() { return CurrentCar; }
inline const char* CareerSettings::GetCaseFileName() { return CaseFileName; }

inline void CareerSettings::SetHasDoneDragTutorial() { SpecialFlags |= 0x40; }

inline void CareerSettings::SetHasDoneSpeedTrapTutorial() { SpecialFlags |= 0x80; }

inline void CareerSettings::SetHasDoneTollBoothTutorial() { SpecialFlags |= 0x100; }

inline SMSMessage::~SMSMessage() {}

// Native UserProfile offsets: Options+24, Career+A8, Playlist+324,
// PlayersCarStable+414, completion flag+90DC, HighScores+90E0.
// Field layout evidence does not establish all dependent lifecycle/target ABI.
struct JukeboxEntry { unsigned int SongIndex; unsigned char PlayabilityField; };
class UserProfile
{
public:
    UserProfile();
    explicit UserProfile(PrimaryPlayer);
    ~UserProfile();
    void Default(int, bool);
    void CommitPursuitInfo(IPursuit*,unsigned int,unsigned int,unsigned int);
    OptionsSettings* GetOptions();
    CareerSettings* GetCareer();
    HighScoresDatabase* GetHighScores();
    void SaveToBuffer(void* buffer, int size);
    bool LoadFromBuffer(void* buffer, int size, bool commitChanges, int player);
    void WriteProfileHash(void* buffer, void* output, int bytes, void* maxptr);
    bool VerifyProfileHash(void* buffer, void* digest, int bytes);
    void SetProfileName(const char* name, bool isPlayerOne);
    const char* GetProfileName();
    bool IsProfileNamed();
    void CommitHighScoresPreRace(eHighScoresRaceTypes type, int splitScreen);
    void CommitHighScoresPostRace(eHighScoresRaceTypes type, int track, int direction, int laps, int splitScreen, FinishedRaceStatsEntry* stats);
    void CommitHighScoresPauseQuit();
private:
    char m_aProfileName[32];
    bool m_bNamed;
    OptionsSettings TheOptionsSettings;
    CareerSettings TheCareerSettings;
public:
    // PC serializes the inline 0xF0-byte array; PS2 uses an allocated pointer.
    JukeboxEntry Playlist[30];
    FEPlayerCarDB PlayersCarStable;
    bool CareerModeHasBeenCompletedAtLeastOnce;
    HighScoresDatabase HighScores;
};
enum eFEGameModes
{
    eFE_GAME_MODE_NONE=0, eFE_GAME_MODE_CAREER=1, eFE_GAME_MODE_CHALLENGE=2,
    eFE_GAME_MODE_QUICK_RACE=4, eFE_GAME_MODE_ONLINE=8, eFE_GAME_MODE_OPTIONS=16,
    eFE_GAME_MODE_CUSTOMIZE=32, eFE_GAME_MODE_LAN=64, eFE_GAME_MODE_PROFILE_MANAGER=128,
    eFE_GAME_MODE_CAREER_MANAGER=256, eFE_GAME_MODE_RAP_SHEET=512,
    eFE_GAME_MODE_MODE_SELECT=1024, eFE_GAME_MODE_CAR_LOT=32768,
    eFE_GAME_MODE_SAFEHOUSE=65536, eFE_GAME_MODE_POST_RIVAL=131072,
    eFE_GAME_MODE_ALL=0xFFFFFFFFu
};
// Complete native cFrontendDatabase size0xB78: original named payloads and native ctor/consumer offsets.
enum eLoadSaveGame { eLOADSAVE_LOAD=0, eLOADSAVE_SAVE=1 };
enum ePostRaceOptions { POST_RACE_OPT_NEXT_RACE=0, POST_RACE_OPT_QUIT=1, POST_RACE_OPT_RESTART_RACE=2, POST_RACE_OPT_RESTART_EVENT=3 };
enum eExitRacePlaces;
struct GameCompletionStats;
class cFrontendDatabase
{
public:
    cFrontendDatabase();
    ~cFrontendDatabase();
    void Default();
    void NotifyExitRaceToFrontend(eExitRacePlaces);
    void SetPlayersJoystickPort(int player, signed char port);
    signed char GetPlayersJoystickPort(int player);
    UserProfile* GetMultiplayerProfile(int player);
    void CreateMultiplayerProfile(int); void DeleteMultiplayerProfile(int);
    OptionsSettings* GetOptionsSettings();
    FEKeyboardSettings* GetFEKeyboardSettings();
    VideoSettings* GetVideoSettings();
    GameplaySettings* GetGameplaySettings();
    AudioSettings* GetAudioSettings();
    PlayerSettings* GetPlayerSettings(int player);
    CareerSettings* GetCareerSettings();
    FEPlayerCarDB* GetPlayerCarStable(int player);
    UserProfile* GetUserProfile(int player);
    RaceSettings* GetQuickRaceSettings(GRace::Type type);
    cOnlineSettings* GetOnlineSettings();
    unsigned int GetDefaultCar();
    void NotifyDeleteCar(unsigned int handle);
    GRaceParameters* GetRandomRace(GRace::Type type);
    void GetRandomRaceOptions(RaceSettings* settings, GRace::Type type);
    void FillCustomRace(GRaceCustom* race, RaceSettings* settings);
    void BackupCarStable();
    int GetUserProfileSaveSize(bool);
    void AllocBackupDB(bool);
    bool IsCarStableDirty();
    void BuildCurrentRideForPlayer(int player, RideInfo* ride);
    void SaveUserProfileToBuffer(void* buffer, int size);
    bool LoadUserProfileFromBuffer(void* buffer, int size, int player);
    void DefaultRaceSettings();
    void DefaultProfile();
    void RestartDemoCareer();
    void NotifyStartNewRace();
    void RefreshCurrentRide();
    void RestoreFromBackupDB();
    void DeallocBackupDB();
    void SetGameMode(eFEGameModes mode);
    void ClearGameMode(eFEGameModes mode);
    void ResetGameMode();
    bool IsDDay();
    bool IsFinalEpicChase();
    void SetMilestoneDescriptionString(char*,int,float,float,bool) const;
    void SetOptionsDirty(bool dirty);
    bool IsOptionsDirty();
    bool IsCareerMode();
    bool IsOnlineCustomizeMode();
    bool IsChallengeMode();
    bool IsLANMode();
    bool IsOnlineMode();
    bool IsSplitScreenMode();
    bool IsQuickRaceMode();
    bool IsCustomizeMode();
    bool IsOptionsMode();
    bool IsProfileManagerMode();
    bool IsCareerManagerMode();
    bool IsPostRivalMode();
    bool IsAutoSave();
    bool IsModeSelectMode();
    bool IsRapSheetMode();
    bool IsSafehouseMode();
    bool MatchesGameMode(unsigned int mode);
    unsigned int GetGameMode();
    GameCompletionStats GetGameCompletionStats();
    unsigned int GetChallengeHeaderHash(unsigned int id);
    unsigned int GetChallengeDescHash(unsigned int id);
    unsigned int GetBountyHeaderHash(unsigned int id);
    unsigned int GetBountyDescHash(unsigned int id);
    unsigned int GetBountyIconHash(unsigned int id);
    unsigned int GetMilestoneHeaderHash(unsigned int id);
    unsigned int GetMilestoneDescHash(unsigned int id);
    unsigned int GetMilestoneIconHash(unsigned int type, bool milestone);
    bool IsMilestoneTimeFormat(int type) const;
    unsigned int GetRaceNameHash(GRace::Type type);
    unsigned int GetRaceIconHash(GRace::Type type);
    unsigned int GetSafehouseIconHash(const char* type);
    unsigned char iNumPlayers;
    bool bComingFromBoot, bSavedProfileForMP, bProfileLoaded, bIsOptionsDirty;
    unsigned int iDefaultStableHash;
    signed char PlayerJoyports[2];
    UserProfile* CurrentUserProfiles[2];
    GRace::Type RaceMode;
private:
    RaceSettings TheQuickRaceSettings[11];
public:
    void* m_pCarStableBackup;
    void* m_pDBBackup;
private:
    unsigned int FEGameMode;
public:
    eLoadSaveGame LoadSaveGame;
    cOnlineSettings OnlineSettings;
    OnlineCreateUserSettings mOnlineCreateUserSettings;
    FEKeyboardSettings mFEKeyboardSettings;
    int iCurPauseSubOptionType, iCurPauseOptionType;
    FECustomizationRecord* SplitScreenCustomization;
    char SplitScreenCarType[256];
    cFinishedRaceStats FinishedRaceStats;
    ePostRaceOptions PostRaceOptionChosen;
};
extern cFrontendDatabase& gFEDatabase;
// Original pointer declaration00F44090; native startup stores0091CF90.
// The separately declared reference above is not assumed to alias this storage.
extern cFrontendDatabase* FEDatabase;
void InitFrontendDatabase();

inline signed char cFrontendDatabase::GetPlayersJoystickPort(int player) { return PlayerJoyports[player]; }

// Original typed accessors, inlined by native QuickGame::CreateCars.
inline CareerSettings* UserProfile::GetCareer() { return &TheCareerSettings; }
inline CareerSettings* cFrontendDatabase::GetCareerSettings()
{ return CurrentUserProfiles[0]->GetCareer(); }
inline bool cFrontendDatabase::IsCareerMode()
{ return (FEGameMode & eFE_GAME_MODE_CAREER) != 0; }

inline UserProfile* cFrontendDatabase::GetMultiplayerProfile(int player) { return CurrentUserProfiles[player]; }
inline UserProfile* cFrontendDatabase::GetUserProfile(int player) { return CurrentUserProfiles[player]; }
inline cOnlineSettings* cFrontendDatabase::GetOnlineSettings() { return &OnlineSettings; }
inline FEKeyboardSettings* cFrontendDatabase::GetFEKeyboardSettings() { return &mFEKeyboardSettings; }

inline OptionsSettings* cFrontendDatabase::GetOptionsSettings() { return CurrentUserProfiles[0]->GetOptions(); }

inline VideoSettings* cFrontendDatabase::GetVideoSettings() { return &CurrentUserProfiles[0]->GetOptions()->TheVideoSettings; }

inline PlayerSettings* cFrontendDatabase::GetPlayerSettings(int player) { return &CurrentUserProfiles[0]->GetOptions()->ThePlayerSettings[player]; }

inline bool cFrontendDatabase::IsDDay() { return GetCareerSettings()->CurrentBin > 15; }

inline void cFrontendDatabase::SetOptionsDirty(bool dirty) { bIsOptionsDirty = dirty; }

inline bool cFrontendDatabase::IsOptionsDirty() { return bIsOptionsDirty; }

inline void cFrontendDatabase::SetGameMode(eFEGameModes mode) { FEGameMode |= static_cast<unsigned int>(mode); }

inline void cFrontendDatabase::ClearGameMode(eFEGameModes mode) { FEGameMode &= ~static_cast<unsigned int>(mode); }

inline void cFrontendDatabase::ResetGameMode() { FEGameMode = 0; }

inline bool cFrontendDatabase::IsChallengeMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_CHALLENGE); }

inline bool cFrontendDatabase::IsCustomizeMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_CUSTOMIZE); }

inline bool cFrontendDatabase::IsOptionsMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_OPTIONS); }

inline bool cFrontendDatabase::IsProfileManagerMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_PROFILE_MANAGER); }

inline bool cFrontendDatabase::IsCareerManagerMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_CAREER_MANAGER); }

inline bool cFrontendDatabase::IsPostRivalMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_POST_RIVAL); }

inline bool cFrontendDatabase::IsAutoSave() { return GetGameplaySettings()->AutoSaveOn; }

inline bool cFrontendDatabase::IsModeSelectMode() { unsigned char result=(FEGameMode >> 10) & 1u; return result; }

inline bool cFrontendDatabase::IsSafehouseMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_SAFEHOUSE); }

inline bool cFrontendDatabase::MatchesGameMode(unsigned int mode) { return mode == eFE_GAME_MODE_ALL || FEGameMode == mode; }

inline OptionsSettings* UserProfile::GetOptions() { return &TheOptionsSettings; }

inline GameplaySettings* cFrontendDatabase::GetGameplaySettings()
{ return &CurrentUserProfiles[0]->GetOptions()->TheGameplaySettings; }

inline HighScoresDatabase* UserProfile::GetHighScores() { return &HighScores; }

inline bool cFrontendDatabase::IsSplitScreenMode() { return (FEGameMode & eFE_GAME_MODE_QUICK_RACE) != 0 && iNumPlayers == 2; }

inline bool cFrontendDatabase::IsLANMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_LAN); }

inline unsigned int cFrontendDatabase::GetGameMode() { return FEGameMode; }

// Original nullable pointer declaration (separate from gFEDatabase reference).
extern cFrontendDatabase *FEDatabase;


inline bool cFrontendDatabase::IsOnlineMode() { return static_cast<bool>(FEGameMode & eFE_GAME_MODE_ONLINE); }


inline CareerSettings::~CareerSettings() {}


inline FEPlayerCarDB* cFrontendDatabase::GetPlayerCarStable(int index)
{ return index>=0&&index<2?&CurrentUserProfiles[index]->PlayersCarStable:0; }


inline float CareerSettings::GetAdaptiveDifficulty()
{
    return bMath::Clamp(AdaptiveDifficulty*3.0518509447574615e-05f,-1.0f,1.0f);
}

// Original complete six-byte statistics value type.
struct GameCompletionStats
{
    GameCompletionStats();
    unsigned char m_nOverall,m_nCareer,m_nRapSheetRankings,m_nChallenge,m_nTotalChallengeRaces,m_nCompletedChallengeRaces;
};
bool GetIsCollectorsEdition();

inline bool cFrontendDatabase::IsRapSheetMode() { return (FEGameMode & eFE_GAME_MODE_RAP_SHEET) != 0; }

// R26: complete native GetAudioSettings operation in EAXSound::InitializeFrontEnd.
inline AudioSettings* cFrontendDatabase::GetAudioSettings()
{
    return &CurrentUserProfiles[0]->GetOptions()->TheAudioSettings;
}

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(cFrontendDatabase)==0xB78, "Native full frontend database allocation");
static_assert(sizeof(cFinishedRaceStats)==0x604, "Native inline finished race statistics extent");
#endif

// Native005DB470. PS2 original class declaration proves name/signature.
inline void CareerSettings::SetAdaptiveDifficulty(float difficulty)
{
    // Native first branch selects -1 for NaN as well as <= -1.
    const float lowerClamped = difficulty > -1.0f ? difficulty : -1.0f;
    const float clamped = lowerClamped > 1.0f ? 1.0f : lowerClamped;
    AdaptiveDifficulty = static_cast<short>(static_cast<int>(static_cast<long double>(clamped) * 32767.0f));
}

// Native7A4033 tests the original FEGameMode bit4 before its player/race gates.
inline bool cFrontendDatabase::IsQuickRaceMode() { return (FEGameMode&eFE_GAME_MODE_QUICK_RACE)!=0; }
// Native7A4DCE..7A4DE6 requires both the online and customize bits.
inline bool cFrontendDatabase::IsOnlineCustomizeMode() {
    return (FEGameMode&(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_CUSTOMIZE))==(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_CUSTOMIZE);
}
