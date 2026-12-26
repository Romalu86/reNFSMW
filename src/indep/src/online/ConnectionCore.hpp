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
    void Init(int maxNumPlayers,void (*cbfunc)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context);
    void HostSession(int sessionID,int connectionType);
    void JoinSession(ConnApiUserInfoT& hostInfo,int sessionID,int connectionType);
    void JoinSession(LobbyApiUserT& hostInfo,int sessionID,int connectionType);
    void JoinSession(LobbyApiPlayerT& hostInfo,int sessionID,void* strSess,int connectionType);
    void Reset();
    void SetCallback(void (*cbfunc)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context);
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
    ConnApiClientT* GetPlayer(int index);
    ConnApiClientT* GetPlayer(const char* name);
    static void BuildUserInfo(ConnApiUserInfoT& info,const LobbyApiUserT& user);
    static void BuildUserInfo(ConnApiUserInfoT& info,const LobbyApiPlayerT& player);
    void AddPlayer(ConnApiUserInfoT& info);
    void AddPlayer(LobbyApiUserT& user);
    void AddPlayer(LobbyApiPlayerT& player);
    void LeaveSession();
    void RemovePlayer(int index);
    void RemovePlayer(const char* playerName);
    void UpdatePlayers(const LobbyApiPlayT& game);
    void AddPlayer_HaveMutex(const LobbyApiPlayerT& userInfo);
    void UpdateNumConnectedPlayers();
    bool IsSessionStarted();
    void ResetSession_HaveMutex();
private:
    void MaybeGoOnline();
    static LobbyApiUserT* GetMyUserRecord();
    static void ConnApiCallback(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void* context);
};
