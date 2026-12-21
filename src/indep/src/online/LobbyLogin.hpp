#pragma once
enum LobbyLoginContextE { LOBBYLOGIN_CONTEXT_INVALID=-1, LOBBYLOGIN_CONTEXT_OFFLINE=0, LOBBYLOGIN_CONTEXT_CONNECT=1, LOBBYLOGIN_CONTEXT_LOGIN=2, LOBBYLOGIN_CONTEXT_TOS=3, LOBBYLOGIN_CONTEXT_SHARE=4, LOBBYLOGIN_CONTEXT_SELPERS=5, LOBBYLOGIN_CONTEXT_DONE=6, LOBBYLOGIN_NUMCONTEXTS=7, LOBBYLOGIN_CONTEXT_PREVIOUS=4096 };
enum LobbyLoginStatusE { LOBBYLOGIN_STATUS_IDLE=0, LOBBYLOGIN_STATUS_NETWORK=1, LOBBYLOGIN_STATUS_ALERT=2, LOBBYLOGIN_STATUS_GOTO=3, LOBBYLOGIN_STATUS_OFFLINE=4, LOBBYLOGIN_NUMSTATUS=5 };
enum LobbyLoginAlertE { LOBBYLOGIN_ALERT_ERROR=0, LOBBYLOGIN_ALERT_DB_ERROR=1, LOBBYLOGIN_ALERT_FILTER=2, LOBBYLOGIN_ALERT_INV_MASTER=3, LOBBYLOGIN_ALERT_MISSING_PARAM=4, LOBBYLOGIN_ALERT_ALREADY_LOGGED_IN=5, LOBBYLOGIN_ALERT_LOCKED=6, LOBBYLOGIN_ALERT_RESERVED=7, LOBBYLOGIN_ALERT_CONNTIMEOUT=8, LOBBYLOGIN_ALERT_SERVERDOWN=9, LOBBYLOGIN_ALERT_DISC=10, LOBBYLOGIN_ALERT_CHEAT_DEVICE=11, LOBBYLOGIN_ALERT_DASHBOARD=12, LOBBYLOGIN_ALERT_PERSONA_SET=13, LOBBYLOGIN_ALERT_INV_PASS=14, LOBBYLOGIN_ALERT_INV_REGKEY=15, LOBBYLOGIN_NUMALERTS=16 };
struct LobbyApiRefT;
struct LobbyApiMsgT;
struct LobbyLoginRefT;
struct LobbyLoginAlertT { int uFlags; const char *pTitle,*pBody,*pFooter; };
struct LobbyLoginNameListT { char strNames[4][32]; int iNumNames; };
class LobbyLogin {
    friend class LobbyAccount;
    LobbyLoginRefT* lobbylogin;
    LobbyLoginNameListT personas;
    // PC-only cached tag records. Names temporary; capacities and offsets native.
    char pcConnectParams[72],pcLoginParams[96],pcTosParams[8],pcShareParams[12],pcPersonaParams[48];
    LobbyLogin();
    ~LobbyLogin();
    bool DoContext(LobbyLoginContextE,char*);
    void AddPersona(char*);
    void DeletePersona(char*);
    static void ContextLoginCB(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*);
public:
    static LobbyLogin& Instance();
    void GetLastResponse(LobbyApiMsgT*);
    bool Start(const LobbyApiRefT*,const LobbyLoginAlertT*,LobbyLoginContextE,LobbyLoginNameListT*,char*);
    void Finish();
    bool IsStarted();
    bool IsFinished();
    LobbyLoginContextE GetContext();
    LobbyLoginStatusE GetStatus();
    LobbyLoginNameListT& GetPersonaList();
    void RefreshPersonaList();
    bool IsAlertSet();
    LobbyLoginAlertT* GetAlert(LobbyLoginContextE);
    LobbyLoginAlertE GetAlertEnum(LobbyLoginContextE);
    bool DoContextConnect(const char*,unsigned short,int);
    bool DoContextLogin(const char*,const char*);
    bool DoContextTOS(bool);
    bool DoContextShare(bool,bool);
    bool DoContextSelPers(const char*);
};
static_assert(sizeof(LobbyLoginNameListT)==132,"Native list copy132");
static_assert(sizeof(LobbyLogin)==372,"Native PC buffers end at guard boundary+174");
