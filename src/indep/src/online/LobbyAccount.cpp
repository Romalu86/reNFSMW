#include "../Identifiers/Network.hpp"
#include "LobbyAccount.hpp"
#include "LobbyCore.hpp"
#include "LobbyLogin.hpp"
#include "OnlineMutex.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "WebOfferUG2.hpp"
#include "../misc/BuildRegion.hpp"
#include <cstring>

extern OnlineMutex lobbyMutex;
extern "C" {
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
}

LobbyAccount::LobbyAccount() { pendingPersona[0]=0; }
LobbyAccount::~LobbyAccount() { Reset(); }
void LobbyAccount::Reset() { pendingPersona[0]=0; }

LobbyAccount& LobbyAccount::Instance()
{
    static LobbyAccount account;
    return account;
}

static const char* AccountCountry()
{
    const char* country=FEDatabase->GetOnlineSettings()->CountryCode;
    return *country?country:BuildRegion::GetCountryISOCode();
}

static __declspec(noinline) const char* AccountLanguage()
{
    return BuildRegion::GetLanguageISOCode();
}

static void AppendAccountLocation(char* text,int size)
{

    if (AccountCountry())
        TagFieldSetString(text,size,"FROM",AccountCountry());
    if (AccountLanguage())
        TagFieldSetString(text,size,"LANG",AccountLanguage());
}

int LobbyAccount::CreateAccount(const LobbyAccountT& accountData,
                               void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (bStrLen(accountData.name)<4 || bStrLen(accountData.name)>16 ||
        bStrLen(accountData.password)<4 || bStrLen(accountData.password)>16 ||
        bStrLen(accountData.email)<7 || bStrLen(accountData.email)>50 ||
        accountData.birthDay<1 || accountData.birthDay>31 ||
        accountData.birthMonth<1 || accountData.birthMonth>12 ||
        (accountData.parentEmail[0] &&
            (bStrLen(accountData.parentEmail)<7 || bStrLen(accountData.parentEmail)>50)))
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char birth[16]={0};
    bSPrintf(birth,"%04d%02d%02d",accountData.birthYear,accountData.birthMonth,accountData.birthDay);
    char gender[2]={0};
    bSPrintf(gender,"%c",static_cast<char>(accountData.male==true?'M':'F'));
    char spam[3]={0};
    bSPrintf(spam,"%c%c",static_cast<char>(accountData.spamFromEA==true?'Y':'N'),
             static_cast<char>(accountData.spamFromAll==true?'Y':'N'));
    char text[768]={0};
    TagFieldSetString(text,768,"NAME",accountData.name);
    TagFieldSetString(text,768,"PASS",accountData.password);
    TagFieldSetString(text,768,"MAIL",accountData.email);
    TagFieldSetString(text,768,"BORN",birth);
    TagFieldSetString(text,768,"GEND",gender);
    TagFieldSetString(text,768,"SPAM",spam);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(text,768,"FROM",ISOCodes::GetCountryISOCode());
    if (AccountLanguage())
        TagFieldSetString(text,768,"LANG",AccountLanguage());
    if (accountData.parentEmail[0])
        TagFieldSetString(text,768,"PMAIL",accountData.parentEmail);
    TagFieldSetNumber(text,768,"TOS",1);
    const int command=LobbyCore::Instance().QueueCommand(NET_TAG_ACCOUNT,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyAccount::RequestLostUsername(const char* email,
                                     void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!email || !*email)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char text[256]={0};
    TagFieldSetString(text,256,"MAIL",email);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(text,256,"FROM",ISOCodes::GetCountryISOCode());
    if (AccountLanguage())
        TagFieldSetString(text,256,"LANG",AccountLanguage());
    const int command=LobbyCore::Instance().QueueCommand(NET_TAG_LOST,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyAccount::RequestLostPassword(const char* username,
                                     void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!username || !*username)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char text[256]={0};
    TagFieldSetString(text,256,"NAME",username);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(text,256,"FROM",ISOCodes::GetCountryISOCode());
    if (AccountLanguage())
        TagFieldSetString(text,256,"LANG",AccountLanguage());
    const int command=LobbyCore::Instance().QueueCommand(NET_TAG_LOST,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyAccount::CreatePersona(const char* name,
                               void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (pendingPersona[0])
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    bStrNCpy(pendingPersona,name,15);
    char text[64]={0};
    TagFieldSetString(text,64,"PERS",name);
    const int command=LobbyCore::Instance().QueueCommand(NET_TAG_CREATE_PERSONA,text,
        &LobbyAccount::CperCB,this,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyAccount::DeletePersona(const char* name,
                               void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!name || !*name || pendingPersona[0])
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    LobbyLoginNameListT& personas=LobbyLogin::Instance().personas;
    for (int index=0;index<personas.iNumNames;++index)
    {
        if (bStrCmp(name,personas.strNames[index])!=0) continue;
        char text[64]={0};
        TagFieldSetString(text,64,"PERS",name);
        const int command=LobbyCore::Instance().QueueCommand(NET_TAG_DELETE_PERSONA,text,
            &LobbyAccount::DperCB,this,callback,context,false);
        if (command>0)
            bStrCpy(pendingPersona,personas.strNames[index]);
        lobbyMutex.Unlock(0);
        return command;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

void LobbyAccount::CancelPersonaCreation(const int& commandID)
{
    LobbyCore::Instance().AbortCommand(commandID);
    pendingPersona[0]=0;
}

void LobbyAccount::CperCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    (void)pRef;
    char* persona=static_cast<char*>(context);
    if (!message->code) {
        LobbyLogin& login=LobbyLogin::Instance();
        if (login.lobbylogin && persona && *persona && login.personas.iNumNames<4) {
            bStrCpy(login.personas.strNames[login.personas.iNumNames],persona);
            ++login.personas.iNumNames;
        }
    }
    *persona=0;
    LobbyCore& lobby=LobbyCore::Instance();
    if (lobby.currentCommand) {
        if (lobby.currentCommand->commandCB)
            lobby.currentCommand->commandCB(message,lobby.currentCommand->commandContext);
        delete lobby.currentCommand;
        lobby.currentCommand=0;
    }
}

void LobbyAccount::DperCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    char* persona=static_cast<char*>(context);
    if (message->code==0)
        LobbyLogin::Instance().DeletePersona(persona);
    *persona=0;
    LobbyCore::DefaultCB(pRef,message,context);
}
