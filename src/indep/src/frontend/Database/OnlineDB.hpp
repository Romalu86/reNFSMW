#pragma once
#include <cstddef>
#include "../../Gameplay/GRaceDatabase.h"
#include "RaceDB.hpp"
enum eOnlineGameDetails { eHOSTING=0, eJOINING=1, eVIEW_PLAYER=2, eVIEW_GAME=3 };
enum eOnlinePrevPage { ePrevPage_None=0, ePrevPage_LobbyRoom=1 };
enum eOnlineDisconnectPerc { OLS_DISCONNECT_PERC_5=0, OLS_DISCONNECT_PERC_10=1, OLS_DISCONNECT_PERC_15=2, OLS_DISCONNECT_PERC_20=3, OLS_DISCONNECT_PERC_25=4, OLS_DISCONNECT_PERC_50=5, OLS_DISCONNECT_PERC_ANY=6 };
// Complete native256. The additional byte option, default mode
// and uppercase21-byte text have explicit temporary identities.
// OnlineRaceParameters is native12, inErrorState+64, states+68/+6C.
class cOnlineSettings
{
    // These screens use the native menu-entry state at+54, not the room selection at+48.
    friend class StatsMainMenu;
    friend class UIOnlineMainMenu;
public:
    enum eOnlineState { OLS_NETWORK_UNINITIALIZED=0, OLS_CONNECTED_TO_ISP=1, OLS_LOBBY_LOGGED_IN=2, OLS_LOBBY_IDLE=2, OLS_LOBBY_REQUEST_PENDING=3, OLS_LOBBY_SEND_RACE_RESULTS_WAIT=4, OLS_LOBBY_SENT_RACE_RESULTS=5 };
    cOnlineSettings();
    void Default();
    void RestoreDefaultSettings();
    bool operator==(const cOnlineSettings&) const;
    eOnlineState SetState(eOnlineState);
    eOnlineState GetState();
    eOnlineState GetLastState();
    void SetErrorState();
    bool IsInErrorState();
    OnlineRaceParameters* GetRaceSettings();
    const char* GetLobbyAccountName();
    const char* GetLobbyPersona();
    const char* GetLobbyPassword();
    void SetLobbyAccountName(const char*);
    void SetLobbyPersona(const char*);
    void SetLobbyPassword(const char*);
    const char* GetLobbyServerAddr();
    void SetLANServerAddressPC(const char*);
    void SetUppercaseTextPC(const char*);
    const char* GetUppercaseTextPC();
    unsigned short GetLobbyServerPort();
    char* SaveToBuffer(char*);
    char* LoadFromBuffer(char*);
    unsigned int GetSaveBufferSize();
    const char* GetGamePassword();
    void SetGamePassword(const char*);
    void SetGameVerifyPassword(const char*);
    void SetBuddyServerLoggedIn(bool value) { bLoggedInToBuddyServer=value; }
    bool IsLoggedInToBuddyServer() { return bLoggedInToBuddyServer; }
    int iNumPlayers;
    static unsigned char MaxOnlinePlayers;
    unsigned char MinOnlinePlayers;
    eOnlineGameDetails GameDetails;
    bool AnyCarClassAllowed, RankedGame, UseNOS, CollisionDetection, Passworded;
    char Password[13], VerifyPassword[13];
    bool PerformanceMatching;
    eOnlineDisconnectPerc DisconnectPerc, CurrPlayerDisconnectPerc;
    GRace::Type RaceMode;
    bool QuickJoinRace, EmailInformation, ShareEmailAddress;
    char CountryCode[3];
    bool IsUserHostingLANServer, IsPrivateRoom, ShowPlayerNames,
         ShowBadConnectionWarning, AppearOffline, ShowForeignReg;
private:
    unsigned char additionalOnlineOption_;
public:
    int SelectedGameRoomListOption, SelectedConnectingScreen;
    eOnlinePrevPage ePrevPage;
private:
    unsigned int defaultOnlineMode_;
    OnlineRaceParameters TheOnlineRaceSettings;
    bool inErrorState;
    eOnlineState onlineState, lastState;
    char NetworkUserName[20], NetworkPersona[20], NetworkPasswd[20],
         LANUserName[20], LANPersona[20], LANPasswd[20];
    bool bLoggedInToBuddyServer;
    char pcUppercaseText_[21];
    static char LobbyServerAddr[32];
    static unsigned short LobbyServerPort;
};

inline void cOnlineSettings::SetGameVerifyPassword(const char* value)
{ bStrNCpy(VerifyPassword, value, 12); }

enum OnlineGender { eMale=0,eFemale=1,eNum_Gender=2 };
// Native size0xE4; three17-byte and three51-byte buffers, byte booleans.
class OnlineCreateUserSettings
{
public:
    OnlineCreateUserSettings();
    void Initialize();
    char UserName[17],Password[17],ConfirmPassword[17],EmailAddress[51],ParentalEmail[51],TruncatedLongEmail[51];
    bool EmailInformProducts,EmailInformPartners;
    int BirthMonth,BirthDay,BirthYear;
    bool TermsOfService;
    OnlineGender Gender;
};


inline void cOnlineSettings::SetGamePassword(const char* pwd)
{ bStrNCpy(Password,pwd,12); }

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(OnlineRaceParameters)==12,"PC online race payload: final DWORD+8");
static_assert(sizeof(cOnlineSettings)==256,"Native online-settings allocation/copy/compare extent256");
static_assert(offsetof(cOnlineSettings,SelectedGameRoomListOption)==0x48,"Online room selection member");
static_assert(offsetof(cOnlineSettings,SelectedConnectingScreen)==0x4C,"Online connecting screen member");
static_assert(offsetof(cOnlineSettings,ePrevPage)==0x50,"Online previous page member");
#endif

inline cOnlineSettings::eOnlineState cOnlineSettings::GetState() { return onlineState; }

inline OnlineRaceParameters* cOnlineSettings::GetRaceSettings() { return &TheOnlineRaceSettings; }
