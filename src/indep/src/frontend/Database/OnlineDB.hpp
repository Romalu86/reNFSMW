#pragma once
#include <cstddef>
#include "../../Gameplay/GRaceDatabase.h"
#include "RaceDB.hpp"
enum eOnlineGameDetails { eHOSTING=0, eJOINING=1, eVIEW_PLAYER=2, eVIEW_GAME=3 };
enum eOnlinePrevPage { ePrevPage_None=0, ePrevPage_LobbyRoom=1 };
enum eOnlineDisconnectPerc { OLS_DISCONNECT_PERC_5=0, OLS_DISCONNECT_PERC_10=1, OLS_DISCONNECT_PERC_15=2, OLS_DISCONNECT_PERC_20=3, OLS_DISCONNECT_PERC_25=4, OLS_DISCONNECT_PERC_50=5, OLS_DISCONNECT_PERC_ANY=6 };

class cOnlineSettings
{

    friend class StatsMainMenu;
    friend class UIOnlineMainMenu;
public:
    enum eOnlineState { OLS_NETWORK_UNINITIALIZED=0, OLS_CONNECTED_TO_ISP=1, OLS_LOBBY_LOGGED_IN=2, OLS_LOBBY_IDLE=2, OLS_LOBBY_REQUEST_PENDING=3, OLS_LOBBY_SEND_RACE_RESULTS_WAIT=4, OLS_LOBBY_SENT_RACE_RESULTS=5 };
    cOnlineSettings();
    void Default();
    void RestoreDefaultSettings();
    bool operator==(const cOnlineSettings& other) const;
    eOnlineState SetState(eOnlineState newState);
    eOnlineState GetState();
    eOnlineState GetLastState();
    void SetErrorState();
    bool IsInErrorState();
    OnlineRaceParameters* GetRaceSettings();
    const char* GetLobbyAccountName();
    const char* GetLobbyPersona();
    const char* GetLobbyPassword();
    void SetLobbyAccountName(const char* name);
    void SetLobbyPersona(const char* persona);
    void SetLobbyPassword(const char* password);
    const char* GetLobbyServerAddr();
    void SetLANServerAddressPC(const char* value);
    void SetUppercaseTextPC(const char* value);
    const char* GetUppercaseTextPC();
    unsigned short GetLobbyServerPort();
    char* SaveToBuffer(char* buf);
    char* LoadFromBuffer(char* buf);
    unsigned int GetSaveBufferSize();
    const char* GetGamePassword();
    void SetGamePassword(const char* pwd);
    void SetGameVerifyPassword(const char* pwd);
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

inline void cOnlineSettings::SetGameVerifyPassword(const char* pwd)
{ bStrNCpy(VerifyPassword, pwd, 12); }

enum OnlineGender { eMale=0,eFemale=1,eNum_Gender=2 };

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

inline cOnlineSettings::eOnlineState cOnlineSettings::GetState() { return onlineState; }

inline OnlineRaceParameters* cOnlineSettings::GetRaceSettings() { return &TheOnlineRaceSettings; }
