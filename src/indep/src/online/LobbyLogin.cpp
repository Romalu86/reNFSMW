#include "LobbyLogin.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

RealSystem::Mutex lobbyLoginMutex;
extern const LobbyLoginAlertT defaultLoginAlerts[];
extern "C" {
    LobbyLoginRefT* LobbyLoginCreate(const LobbyApiRefT* lobby,const LobbyLoginAlertT* alerts);
    void LobbyLoginDestroy(LobbyLoginRefT* login);
    int LobbyLoginAbort(LobbyLoginRefT* login,LobbyLoginContextE context);
    void LobbyLoginAutomaticCB(LobbyLoginRefT* login,LobbyLoginNameListT* names,int automatic,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* context);
    void LobbyLoginSetContextCB(LobbyLoginRefT* login,LobbyLoginContextE context,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* callbackData);
    int LobbyLoginSubmitCB(LobbyLoginRefT* login,LobbyLoginContextE context,char* parameters,void (*callback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*),void* callbackData);
    LobbyLoginContextE LobbyLoginGetContext(LobbyLoginRefT* login);
    LobbyLoginStatusE LobbyLoginGetStatus(LobbyLoginRefT* login,LobbyLoginContextE context);
    LobbyLoginNameListT* LobbyLoginGetNameList(LobbyLoginRefT* login,int type);
    LobbyLoginAlertT* LobbyLoginAlert(LobbyLoginRefT* login,LobbyLoginContextE context);
    LobbyLoginAlertE LobbyLoginGetAlertEnum(LobbyLoginRefT* login,LobbyLoginAlertT* alert);
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
}

void _LoginSubmitCallback(LobbyLoginRefT* pLogin ,LobbyLoginContextE eContext ,LobbyLoginStatusE eStatus ,void* pCallbackData )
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

void LobbyLogin::AddPersona(char* persona)
{
    if(lobbylogin && persona && persona[0] && personas.iNumNames<4) {
        bStrCpy(personas.strNames[personas.iNumNames],persona);
        ++personas.iNumNames;
    }
}

void LobbyLogin::DeletePersona(char* persona)
{
    if(!lobbylogin || !persona || !persona[0] || personas.iNumNames<=0)return;
    for(int i=0;i<personas.iNumNames;++i) {
        if(!bStrCmp(personas.strNames[i],persona)) {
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

void LobbyLogin::ContextLoginCB(LobbyLoginRefT* pLogin,LobbyLoginContextE eContext ,LobbyLoginStatusE eStatus,void* pCallbackData)
{
    if(eStatus==LOBBYLOGIN_STATUS_GOTO) {
        LobbyLoginNameListT* list=LobbyLoginGetNameList(pLogin,0);
        if(list)static_cast<LobbyLogin*>(pCallbackData)->personas=*list;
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

bool LobbyLogin::Start(const LobbyApiRefT* lobbyRef,const LobbyLoginAlertT* alertTable,LobbyLoginContextE startContext,LobbyLoginNameListT* autoLoginName,char* autoLoginParams)
{
    if(!alertTable)alertTable=defaultLoginAlerts;
    if(lobbylogin) {
        lobbyLoginMutex.Lock();
        const LobbyLoginContextE currentContext=GetContext();
        LobbyLoginAbort(lobbylogin,currentContext);
    } else {
        lobbyLoginMutex.Create();
        lobbyLoginMutex.Lock();
        lobbylogin=LobbyLoginCreate(lobbyRef,alertTable);
        if(!lobbylogin) { lobbyLoginMutex.Unlock(); return false; }
    }
    std::memset(&personas,0,sizeof(personas));
    bool result=true;
    if(autoLoginName) {
        LobbyLoginAutomaticCB(lobbylogin,autoLoginName,1,0,0);
        result=DoContext(startContext,autoLoginParams);
    } else LobbyLoginSetContextCB(lobbylogin,startContext,0,0);
    lobbyLoginMutex.Unlock();
    return result;
}

bool LobbyLogin::DoContextConnect(const char* ipaddr,unsigned short port,int timeoutMsec)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcConnectParams,72,"NAME",ipaddr);
    TagFieldSetNumber(pcConnectParams,72,"PORT",port);
    TagFieldSetNumber(pcConnectParams,72,"TIME",timeoutMsec);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_CONNECT,pcConnectParams);
    lobbyLoginMutex.Unlock();
    return result;
}

bool LobbyLogin::DoContextTOS(bool acceptedTOS)
{
    lobbyLoginMutex.Lock();
    TagFieldSetNumber(pcTosParams,8,"TOS",acceptedTOS==true?1:0);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_TOS,pcTosParams);
    lobbyLoginMutex.Unlock();
    return result;
}

bool LobbyLogin::DoContextShare(bool wantsEASpam,bool wantsEmailShared)
{
    lobbyLoginMutex.Lock();
    char spamString[4]={0};
    bSPrintf(spamString,"%c%c",wantsEASpam?'Y':'N',wantsEmailShared?'Y':'N');
    TagFieldSetString(pcShareParams,12,"SPAM",spamString);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_SHARE,pcShareParams);
    lobbyLoginMutex.Unlock();
    return result;
}

bool LobbyLogin::DoContextSelPers(const char* persona)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcPersonaParams,48,"PERS",persona);
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_SELPERS,pcPersonaParams);
    lobbyLoginMutex.Unlock();
    return result;
}

LobbyLogin::~LobbyLogin() { Finish(); }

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
extern "C" LobbyApiMsgT* LobbyLoginGetLastResponse(LobbyLoginRefT* login,LobbyApiMsgT* response);

void LobbyLogin::GetLastResponse(LobbyApiMsgT* message)
{
    LobbyLoginGetLastResponse(lobbylogin,message);
}

bool LobbyLogin::DoContextLogin(const char* username,const char* password)
{
    lobbyLoginMutex.Lock();
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"NAME",username);
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"PASS",password);
    TagFieldSetNumber(pcLoginParams,sizeof(pcLoginParams),"MULTIPERS",1);
    TagFieldSetString(pcLoginParams,sizeof(pcLoginParams),"REGKEY",FEDatabase->GetOnlineSettings()->GetUppercaseTextPC());
    const bool result=DoContext(LOBBYLOGIN_CONTEXT_LOGIN,pcLoginParams);
    lobbyLoginMutex.Unlock();
    return result;
}
