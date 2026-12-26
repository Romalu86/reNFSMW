#include "../database/OnlineDB.hpp"
#include "../../World/RaceParameters.hpp"
#include "../database/FEDatabase.hpp"
#include "../../../bware/inc/bware.hpp"
extern cFrontendDatabase* FEDatabase;
#include <cstring>
void cOnlineSettings::RestoreDefaultSettings()
{
    ShowPlayerNames = true;
    ShowBadConnectionWarning = true;
    AppearOffline = false;
}

cOnlineSettings::eOnlineState cOnlineSettings::SetState(eOnlineState newState)
{
    eOnlineState oldState = onlineState;
    lastState = oldState;
    onlineState = newState;
    SelectedGameRoomListOption = 0;
    return oldState;
}

const char* cOnlineSettings::GetLobbyAccountName()
{
    return FEDatabase->IsLANMode() ? LANUserName : NetworkUserName;
}

const char* cOnlineSettings::GetLobbyPersona()
{
    return FEDatabase->IsLANMode() ? LANPersona : NetworkPersona;
}

const char* cOnlineSettings::GetLobbyPassword()
{
    return FEDatabase->IsLANMode() ? LANPasswd : NetworkPasswd;
}

void cOnlineSettings::SetLobbyAccountName(const char* name)
{
    if (name) bStrNCpy(FEDatabase->IsLANMode() ? LANUserName : NetworkUserName, name, 16);
}

void cOnlineSettings::SetLobbyPersona(const char* persona)
{
    if (persona) bStrNCpy(FEDatabase->IsLANMode() ? LANPersona : NetworkPersona, persona, 16);
}

void cOnlineSettings::SetLobbyPassword(const char* password)
{
    if (password) bStrNCpy(FEDatabase->IsLANMode() ? LANPasswd : NetworkPasswd, password, 16);
}

#include "ProfileBuffer.hpp"
static inline char* LoadOnlineData(void* destination,char* buf,int size,char* maxbuf)
{
    if (buf+size>maxbuf) return buf+size;
    std::memcpy(destination,buf,size);
    return buf+size;
}

char* cOnlineSettings::SaveToBuffer(char* buf)
{
    char* maxbuf = buf + GetSaveBufferSize();
    float voip_volume = 0.0f;
    unsigned int voip_state = 0;
    buf = SaveSomeData(buf, &voip_state, sizeof(voip_state), maxbuf);
    buf = SaveSomeData(buf, &voip_volume, sizeof(voip_volume), maxbuf);
    buf = SaveSomeData(buf, &ShowPlayerNames, 1, maxbuf);
    buf = SaveSomeData(buf, &ShowBadConnectionWarning, 1, maxbuf);
    buf = SaveSomeData(buf, &AppearOffline, 1, maxbuf);
    buf = SaveSomeData(buf, NetworkUserName, 20, maxbuf);
    buf = SaveSomeData(buf, NetworkPasswd, 20, maxbuf);
    return SaveSomeData(buf, CountryCode, 3, maxbuf);
}

char* cOnlineSettings::LoadFromBuffer(char* buf)
{
    char* maxbuf = buf + GetSaveBufferSize();
    float voip_volume;
    unsigned int voip_state;
    buf = LoadOnlineData(&voip_state, buf, sizeof(voip_state), maxbuf);
    buf = LoadOnlineData(&voip_volume, buf, sizeof(voip_volume), maxbuf);
    buf = LoadOnlineData(&ShowPlayerNames, buf, sizeof(ShowPlayerNames), maxbuf);
    buf = LoadOnlineData(&ShowBadConnectionWarning, buf, sizeof(ShowBadConnectionWarning), maxbuf);
    buf = LoadOnlineData(&AppearOffline, buf, sizeof(AppearOffline), maxbuf);
    buf = LoadOnlineData(NetworkUserName, buf, 20, maxbuf);
    buf = LoadOnlineData(NetworkPasswd, buf, 20, maxbuf);
    return LoadOnlineData(CountryCode, buf, 3, maxbuf);
}

unsigned int cOnlineSettings::GetSaveBufferSize()
{ return 54; }

#pragma data_seg(push, ".data$527")
unsigned short cOnlineSettings::LobbyServerPort=30920;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$529")
unsigned short pcLanLobbyServerPort=9900;
#pragma data_seg(pop)

unsigned short cOnlineSettings::GetLobbyServerPort()
{ return FEDatabase->IsLANMode()?pcLanLobbyServerPort:LobbyServerPort; }

#include <cstring>
extern int SkipFE;
extern eTrackDirection SkipFETrackDirection;
extern int SkipFENumLaps;
extern char pcLANLobbyServerAddress[];

void cOnlineSettings::Default()
{
    TheOnlineRaceSettings.TrackDirection=0;
    TheOnlineRaceSettings.NumLaps=3;
    TheOnlineRaceSettings.CopDensity=0;
    TheOnlineRaceSettings.SunPhase=0;
    inErrorState=false;
    if(SkipFE) {
        RaceMode=static_cast<GRace::Type>(1);
        TheOnlineRaceSettings.TrackDirection=static_cast<unsigned char>(SkipFETrackDirection);
        TheOnlineRaceSettings.NumLaps=static_cast<unsigned char>(SkipFENumLaps);
    }
    iNumPlayers=1;
    AnyCarClassAllowed=true;RankedGame=true;CollisionDetection=true;
    PerformanceMatching=true;ShowPlayerNames=true;ShowBadConnectionWarning=true;
    defaultOnlineMode_=1;
    MinOnlinePlayers=2;GameDetails=eVIEW_GAME;
    onlineState=OLS_NETWORK_UNINITIALIZED;lastState=OLS_NETWORK_UNINITIALIZED;
    UseNOS=false;QuickJoinRace=false;Passworded=false;EmailInformation=false;ShareEmailAddress=false;
    IsPrivateRoom=false;ShowForeignReg=false;
    additionalOnlineOption_=0;
    DisconnectPerc=OLS_DISCONNECT_PERC_ANY;AppearOffline=false;
    std::memset(Password,0,13);std::memset(VerifyPassword,0,13);
    std::memset(NetworkUserName,0,20);std::memset(NetworkPersona,0,20);std::memset(NetworkPasswd,0,20);
    std::memset(LANUserName,0,20);std::memset(LANPersona,0,20);
    std::memset(CountryCode,0,3);std::memset(pcUppercaseText_,0,21);
    SelectedConnectingScreen=0;ePrevPage=ePrevPage_None;
}

bool cOnlineSettings::operator==(const cOnlineSettings& other) const
{
    return std::memcmp(this,&other,256)==0;
}

const char* cOnlineSettings::GetGamePassword() { return Password; }

const char* cOnlineSettings::GetLobbyServerAddr()
{
    return FEDatabase->IsLANMode()?pcLANLobbyServerAddress:LobbyServerAddr;
}

void cOnlineSettings::SetLANServerAddressPC(const char* value)
{
    if(value)bStrCpy(pcLANLobbyServerAddress,value);
}

void cOnlineSettings::SetUppercaseTextPC(const char* value)
{
    if(value) {
        bStrNCpy(pcUppercaseText_,value,21);
        bToUpper(pcUppercaseText_);
    }
}

const char* cOnlineSettings::GetUppercaseTextPC() { return pcUppercaseText_; }

#pragma data_seg(push, ".data$526")
char cOnlineSettings::LobbyServerAddr[32]="*pcnfs06.ea.com";
#pragma data_seg(pop)
#pragma data_seg(push, ".data$528")
char pcLANLobbyServerAddress[32]="127.0.0.1";
#pragma data_seg(pop)

unsigned char cOnlineSettings::MaxOnlinePlayers=4;
