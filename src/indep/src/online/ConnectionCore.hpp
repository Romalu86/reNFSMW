#pragma once
#include "NetworkCore.hpp"
struct ConnApiRefT;
struct ConnApiCbInfoT;
struct NetGameUtilRefT;
struct NetGameDistRefT;
struct LobbyApiPlayT;
struct LobbyApiColorT { unsigned char uRed,uGreen,uBlue,uAlpha; };
struct LobbyApiUserT {
    int ident,flags; char name[16],ping[8]; unsigned int addr; int rank;
    char stat[132],aux[132]; int game; unsigned int attr;
    LobbyApiColorT Color; unsigned int uLevel,uMedals; char aUserSets[4][36];
    unsigned int uHwFlags; int iReputation; char strReputation[4];
    DirtyAddrT MachineAddr; unsigned int uLocalAddr,uLocality;
    char strClubID[20],strClubTag[8];
};
struct LobbyApiPlayerT {
    int iIdent; char strPers[16]; unsigned int uAddr,uLocalAddr;
    char strMachineAddr[64]; int iPartition; unsigned int uFlags;
    int iPresence; char strParams[36];
};
struct ConnApiUserInfoT {
    unsigned int uAddr,uLocalAddr; DirtyAddrT DirtyAddr;
    char strName[32],strUniqueId[32];
};
enum ConnApiConnStatusE { CONNAPI_STATUS_INIT,CONNAPI_STATUS_CONN,CONNAPI_STATUS_MNGL,
    CONNAPI_STATUS_ACTV,CONNAPI_STATUS_CLSE,CONNAPI_STATUS_DISC,CONNAPI_NUMSTATUSTYPES };
enum ConnApiCbTypeE { CONNAPI_CBTYPE_GAMEEVENT,CONNAPI_CBTYPE_VOIPEVENT,
    CONNAPI_CBTYPE_SESSEVENT,CONNAPI_NUMCBTYPES };
struct ConnApiCbInfoT {
    int iClientId;
    ConnApiCbTypeE eType;
    ConnApiConnStatusE eOldStatus,eNewStatus;
};
struct ConnApiConnInfoT { ConnApiConnStatusE eStatus; unsigned short uMnglPort,bDemangling; };
struct ConnApiClientT {
    ConnApiUserInfoT UserInfo; ConnApiConnInfoT GameInfo,VoipInfo;
    NetGameUtilRefT* pGameUtilRef; NetGameLinkRefT* pGameLinkRef; NetGameDistRefT* pGameDistRef;
    int iConnStart,iVoipConnId; unsigned short uConnFlags,uFlags;
};
struct ConnApiClientListT { int iNumClients,iMaxClients; ConnApiClientT Clients[1]; };
static_assert(sizeof(ConnApiClientT)==176,"Native SDK client stride176");
static_assert(sizeof(LobbyApiUserT)==580,"Original typed SDK user");
class ConnectionCore {
    friend class NetworkCore;
    friend class Server;
    ConnApiRefT* connapi;
    void (*connapiCallback)(ConnApiRefT*,ConnApiCbInfoT*,void*);
    void* callbackContext;
    int numConnectedPlayers;
    bool isOnline;
public:
    static ConnectionCore& Instance();
    ConnectionCore();
    ~ConnectionCore();
    void Init(int,void (*)(ConnApiRefT*,ConnApiCbInfoT*,void*),void*);
    void HostSession(int,int);
    void JoinSession(ConnApiUserInfoT&,int,int);
    void JoinSession(LobbyApiUserT&,int,int);
    void JoinSession(LobbyApiPlayerT&,int,void*,int);
    void Reset();
    void SetCallback(void (*)(ConnApiRefT*,ConnApiCbInfoT*,void*),void*);
    template<class Mutex> void SetRaceCallback(void (*callback)(ConnApiRefT*,ConnApiCbInfoT*,void*),Mutex& mutex)
    {
        bool locked=false;
        if(connapi) {
            mutex.Lock(0);
            locked=true;
        }
        connapiCallback=callback;
        callbackContext=0;
        if(locked==true) mutex.Unlock(0);
    }

    int GetNumPlayers();
    int GetNumConnectedPlayers();
    ConnApiClientT* GetPlayer(int);
    ConnApiClientT* GetPlayer(const char*);
    static void BuildUserInfo(ConnApiUserInfoT&,const LobbyApiUserT&);
    static void BuildUserInfo(ConnApiUserInfoT&,const LobbyApiPlayerT&);
    void AddPlayer(ConnApiUserInfoT&);
    void AddPlayer(LobbyApiUserT&);
    void AddPlayer(LobbyApiPlayerT&);
    void LeaveSession();
    void RemovePlayer(int);
    void RemovePlayer(const char*);
    void UpdatePlayers(const LobbyApiPlayT&);
    void AddPlayer_HaveMutex(const LobbyApiPlayerT&);
    void UpdateNumConnectedPlayers();
    bool IsSessionStarted();
    void ResetSession_HaveMutex();
private:
    void MaybeGoOnline();
    static void ConnApiCallback(ConnApiRefT*,ConnApiCbInfoT*,void*);
};
