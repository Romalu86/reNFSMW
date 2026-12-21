#include "LobbyLogin.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
// Native88D990 constructs this28-byte mutex; zero-initialized owner at9B4234.
RealSystem::Mutex lobbyLoginMutex;
extern const LobbyLoginAlertT defaultLoginAlerts[]; // Temporary global name, PC008B5E98.
extern "C" {
    LobbyLoginRefT* LobbyLoginCreate(const LobbyApiRefT*,const LobbyLoginAlertT*);
    void LobbyLoginDestroy(LobbyLoginRefT*);
    void LobbyLoginAbort(LobbyLoginRefT*,LobbyLoginContextE);
    void LobbyLoginAutomaticCB(LobbyLoginRefT*,LobbyLoginNameListT*,int,void (*)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void*);
    void LobbyLoginSetContextCB(LobbyLoginRefT*,LobbyLoginContextE,void (*)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void*);
    int LobbyLoginSubmitCB(LobbyLoginRefT*,LobbyLoginContextE,char*,void (*)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void*);
    LobbyLoginContextE LobbyLoginGetContext(LobbyLoginRefT*);
    LobbyLoginStatusE LobbyLoginGetStatus(LobbyLoginRefT*,LobbyLoginContextE);
    LobbyLoginNameListT* LobbyLoginGetNameList(LobbyLoginRefT*,int);
    LobbyLoginAlertT* LobbyLoginAlert(LobbyLoginRefT*,LobbyLoginContextE);
    LobbyLoginAlertE LobbyLoginGetAlertEnum(LobbyLoginRefT*,LobbyLoginAlertT*);
    int TagFieldSetString(char*,int,const char*,const char*);
    int TagFieldSetNumber(char*,int,const char*,int);
}


void _LoginSubmitCallback(LobbyLoginRefT* login ,LobbyLoginContextE context ,LobbyLoginStatusE status ,void* data )
{
    
}


LobbyLogin::LobbyLogin()
{
    lobbylogin=0;
    pcConnectParams[0]=0;
    pcLoginParams[0]=0;
    pcTosParams[0]=0;
    pcShareParams[0]=0;
    pcPersonaParams[0]=0;
    std::memset(&personas,0,sizeof(personas));
}


LobbyLogin& LobbyLogin::Instance()
{
    static LobbyLogin instance;
    return instance;
}


bool LobbyLogin::IsStarted()
{
    return lobbylogin!=0;
}


bool LobbyLogin::IsFinished()
{
    return LobbyLoginGetContext(lobbylogin)==LOBBYLOGIN_CONTEXT_DONE;
}


LobbyLoginContextE LobbyLogin::GetContext()
{
    if (!lobbylogin) return LOBBYLOGIN_CONTEXT_INVALID;
    return LobbyLoginGetContext(lobbylogin);
}


LobbyLoginStatusE LobbyLogin::GetStatus()
{
    const LobbyLoginContextE context=GetContext();
    return LobbyLoginGetStatus(lobbylogin,context);
}


LobbyLoginNameListT& LobbyLogin::GetPersonaList()
{
    return personas;
}

// PC 0078B3F0
void LobbyLogin::RefreshPersonaList()
{
    LobbyLoginNameListT* names=LobbyLoginGetNameList(lobbylogin,0);
    if (names) personas=*names;
}


bool LobbyLogin::IsAlertSet()
{
    return GetStatus()==LOBBYLOGIN_STATUS_ALERT;
}


LobbyLoginAlertT* LobbyLogin::GetAlert(LobbyLoginContextE context)
{
    if(context==LOBBYLOGIN_NUMCONTEXTS)context=GetContext();
    return LobbyLoginAlert(lobbylogin,context);
}


LobbyLoginAlertE LobbyLogin::GetAlertEnum(LobbyLoginContextE context)
{
    LobbyLoginAlertT* alert=GetAlert(context);
    return LobbyLoginGetAlertEnum(lobbylogin,alert);
}


void LobbyLogin::AddPersona(char* name)
{
    if(lobbylogin && name && name[0] && personas.iNumNames<4) {
        bStrCpy(personas.strNames[personas.iNumNames],name);
        ++personas.iNumNames;
    }
}


void LobbyLogin::DeletePersona(char* name)
{
    if(!lobbylogin || !name || !name[0] || personas.iNumNames<=0)return;
    for(int i=0;i<personas.iNumNames;++i) {
        if(!bStrCmp(personas.strNames[i],name)) {
            personas.strNames[i][0]=0;
            for(++i;i<personas.iNumNames;++i) {
                bStrCpy(personas.strNames[i-1],personas.strNames[i]);
                personas.strNames[i][0]=0;
            }
            --personas.iNumNames;
            return;
        }
    }
}


void LobbyLogin::ContextLoginCB(LobbyLoginRefT* login,LobbyLoginContextE context ,LobbyLoginStatusE status,void* data)
{
    if(status==LOBBYLOGIN_STATUS_GOTO) {
        LobbyLoginNameListT* list=LobbyLoginGetNameList(login,0);
        if(list)static_cast<LobbyLogin*>(data)->personas=*list;
    }
}


bool LobbyLogin::DoContext(LobbyLoginContextE context,char* params)
{
    if(GetContext()!=context)LobbyLoginSetContextCB(lobbylogin,context,0,0);
    char empty=0;
    if(context==LOBBYLOGIN_CONTEXT_LOGIN) {
        if(LobbyLoginSubmitCB(lobbylogin,context,params?params:&empty,ContextLoginCB,this))return false;
        return true;
    }
    if(LobbyLoginSubmitCB(lobbylogin,context,params?params:&empty,_LoginSubmitCallback,this))return false;
    return true;
}


void LobbyLogin::Finish()
{
    if(lobbylogin) {
        lobbyLoginMutex.Lock();
        const LobbyLoginContextE currentContext=GetContext();
        LobbyLoginAbort(lobbylogin,currentContext);
        LobbyLoginDestroy(lobbylogin);
        lobbylogin=0;
        lobbyLoginMutex.Unlock();
        lobbyLoginMutex.Destroy();
    }
}


bool LobbyLogin::Start(const LobbyApiRefT* lobby,const LobbyLoginAlertT* alerts,LobbyLoginContextE context,LobbyLoginNameListT* names,char* params)
{
    if(!alerts)alerts=defaultLoginAlerts;
    if(lobbylogin) {
        lobbyLoginMutex.Lock();
        const LobbyLoginContextE currentContext=GetContext();
        LobbyLoginAbort(lobbylogin,currentContext);
    } else {
        lobbyLoginMutex.Create();
        lobbyLoginMutex.Lock();
        lobbylogin=LobbyLoginCreate(lobby,alerts);
        if(!lobbylogin) { lobbyLoginMutex.Unlock(); return false; }
    }
    std::memset(&personas,0,sizeof(personas));
    bool result=true;
    if(names) {
        LobbyLoginAutomaticCB(lobbylogin,names,1,0,0);
        result=DoContext(context,params);
    } else LobbyLoginSetContextCB(lobbylogin,context,0,0);
    lobbyLoginMutex.Unlock();
    return result;
}


bool LobbyLogin::DoContextConnect(const char* name,unsigned short port,int timeout)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcConnectParams,72,"NAME",name);
    TagFieldSetNumber(pcConnectParams,72,"PORT",port);
    TagFieldSetNumber(pcConnectParams,72,"TIME",timeout);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_CONNECT,pcConnectParams);
    lobbyLoginMutex.Unlock();
    return result;
}


bool LobbyLogin::DoContextTOS(bool accepted)
{
    lobbyLoginMutex.Lock();
    TagFieldSetNumber(pcTosParams,8,"TOS",accepted==true?1:0);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_TOS,pcTosParams);
    lobbyLoginMutex.Unlock();
    return result;
}


bool LobbyLogin::DoContextShare(bool first,bool second)
{
    lobbyLoginMutex.Lock();
    char share[4]={0};
    bSPrintf(share,"%c%c",first?'Y':'N',second?'Y':'N');
    TagFieldSetString(pcShareParams,12,"SPAM",share);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_SHARE,pcShareParams);
    lobbyLoginMutex.Unlock();
    return result;
}


bool LobbyLogin::DoContextSelPers(const char* name)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcPersonaParams,48,"PERS",name);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_SELPERS,pcPersonaParams);
    lobbyLoginMutex.Unlock();
    return result;
}

// Current Instance exit thunk88F000 tail-calls the already restored Finish
// body78FDD0. This source identity adds no second authored implementation.
LobbyLogin::~LobbyLogin() { Finish(); }
// Native default alert table8B5E98, complete16 indexed records.
const LobbyLoginAlertT defaultLoginAlerts[LOBBYLOGIN_NUMALERTS]={
    {1,"Unknown Error","An unknown error occurred.","Please retry again later."},
    {1,"Error","We are currently experiencing network difficulty.","Please try again later."},
    {1,"Invalid Name","The Account Name or Persona you selected is not appropriate.","Please enter a different name and try again."},
    {1,"Invalid Name","The Account Name you selected is invalid.","Please enter a valid name and try again."},
    {1,"Error","Missing parameter(s).",""},
    {1,"Error","Someone is already logged in with this account.","Please try again later."},
    {1,"Locked Account","Your account has been locked by Electronic Arts.","Please contact EA customer support."},
    {1,"Reserved","The Account Name you selected is reserved.","Please enter another account name and try again."},
    {1,"Server Error","You are unable to connect to the EA server at this time.","Please check your network connection or try again later."},
    {1,"Error","The EA server is currently down.",""},
    {1,"Error","Your connection has been interrupted.","Please check to see if you are still connected to your ISP or try again later."},
    {1,"Invalid Device","A cheat device has been detected on your system.","You will now be disconnected from the EA server. Remove the device if you want to reconnect."},
    {1,"EA Connect","Your Account requires maintainance.","You will need to launch EA Connect before you will be able to log in."},
    {1,"Error","Someone is already logged in with this account.","Please try again later."},
    {0,0,0,0},
    {0,0,0,0},
};

#include "../frontend/database/FEDatabase.hpp"
extern "C" LobbyApiMsgT* LobbyLoginGetLastResponse(LobbyLoginRefT*,LobbyApiMsgT*);

void LobbyLogin::GetLastResponse(LobbyApiMsgT* message)
{
    LobbyLoginGetLastResponse(lobbylogin,message);
}

// PC 00792CA0
bool LobbyLogin::DoContextLogin(const char* name,const char* password)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"NAME",name);
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"PASS",password);
    TagFieldSetNumber(pcLoginParams,sizeof(pcLoginParams),"MULTIPERS",1);
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"REGKEY",FEDatabase->GetOnlineSettings()->GetUppercaseTextPC());
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_LOGIN,pcLoginParams);
    lobbyLoginMutex.Unlock();
    return result;
}
