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
    int TagFieldSetString(char*,int,const char*,const char*);
    int TagFieldSetNumber(char*,int,const char*,int);
}

// Original named16-byte class. Native7939C2 initializes only its first byte;
// the registered destructor88EFF0 performs this same one-byte reset.
LobbyAccount::LobbyAccount() { pendingPersona[0]=0; }
LobbyAccount::~LobbyAccount() { Reset(); }
void LobbyAccount::Reset() { pendingPersona[0]=0; }

LobbyAccount& LobbyAccount::Instance()
{
    static LobbyAccount account;
    return account;
}

// Complete PC64BAB0 country view used by this family. The original spelling
// of the wrapper is unproved; the language wrapper64BAA0 is a direct tail to
// the existing BuildRegion::GetLanguageISOCode and is reused below.
static const char* AccountCountry()
{
    const char* country=FEDatabase->GetOnlineSettings()->CountryCode;
    return *country?country:BuildRegion::GetCountryISOCode();
}

static void AppendAccountLocation(char* text,int size)
{
    // Both native wrappers are called again after their nonnull test.
    if (AccountCountry())
        TagFieldSetString(text,size,"FROM",AccountCountry());
    if (BuildRegion::GetLanguageISOCode())
        TagFieldSetString(text,size,"LANG",BuildRegion::GetLanguageISOCode());
}

// Complete PC00796680..007969BD; original own PS2 scope019FFE44.
int LobbyAccount::CreateAccount(const LobbyAccountT& account,
                               void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (bStrLen(account.name)<4 || bStrLen(account.name)>16 ||
        bStrLen(account.password)<4 || bStrLen(account.password)>16 ||
        bStrLen(account.email)<7 || bStrLen(account.email)>50 ||
        account.birthDay<1 || account.birthDay>31 ||
        account.birthMonth<1 || account.birthMonth>12 ||
        (account.parentEmail[0] &&
            (bStrLen(account.parentEmail)<7 || bStrLen(account.parentEmail)>50)))
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char birth[16]={0};
    bSPrintf(birth,"%04d%02d%02d",account.birthYear,account.birthMonth,account.birthDay);
    char gender[2]={0};
    bSPrintf(gender,"%c",static_cast<char>(account.male==true?'M':'F'));
    char spam[3]={0};
    bSPrintf(spam,"%c%c",static_cast<char>(account.spamFromEA==true?'Y':'N'),
             static_cast<char>(account.spamFromAll==true?'Y':'N'));
    char text[768]={0};
    TagFieldSetString(text,768,"NAME",account.name);
    TagFieldSetString(text,768,"PASS",account.password);
    TagFieldSetString(text,768,"MAIL",account.email);
    TagFieldSetString(text,768,"BORN",birth);
    TagFieldSetString(text,768,"GEND",gender);
    TagFieldSetString(text,768,"SPAM",spam);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(text,768,"FROM",ISOCodes::GetCountryISOCode());
    if (BuildRegion::GetLanguageISOCode())
        TagFieldSetString(text,768,"LANG",BuildRegion::GetLanguageISOCode());
    if (account.parentEmail[0])
        TagFieldSetString(text,768,"PMAIL",account.parentEmail);
    TagFieldSetNumber(text,768,"TOS",1);
    const int command=LobbyCore::Instance().QueueCommand(0x61636374,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

// Complete PC007969C0..00796AD8; original own PS2 scope01A000E4.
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
    if (BuildRegion::GetLanguageISOCode())
        TagFieldSetString(text,256,"LANG",BuildRegion::GetLanguageISOCode());
    const int command=LobbyCore::Instance().QueueCommand(0x6C6F7374,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

// Complete PC00796AE0..00796BF8; original own PS2 scope01A00270.
int LobbyAccount::RequestLostPassword(const char* name,
                                     void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!name || !*name)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char text[256]={0};
    TagFieldSetString(text,256,"NAME",name);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(text,256,"FROM",ISOCodes::GetCountryISOCode());
    if (BuildRegion::GetLanguageISOCode())
        TagFieldSetString(text,256,"LANG",BuildRegion::GetLanguageISOCode());
    const int command=LobbyCore::Instance().QueueCommand(0x6C6F7374,text,
        &LobbyCore::DefaultCB,0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

// Complete PC00798F10..00798FD2; original own PS2 scope01A003FC.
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
    const int command=LobbyCore::Instance().QueueCommand(0x63706572,text,
        &LobbyAccount::CperCB,this,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

// Complete PC00798FE0..0079912A; original own PS2 scope01A0060C.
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
        const int command=LobbyCore::Instance().QueueCommand(0x64706572,text,
            &LobbyAccount::DperCB,this,callback,context,false);
        if (command>0)
            bStrCpy(pendingPersona,personas.strNames[index]);
        lobbyMutex.Unlock(0);
        return command;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

// Complete PC00796C00..00796C1D; original own PS2 scope01A0057C.
void LobbyAccount::CancelPersonaCreation(const int& commandID)
{
    LobbyCore::Instance().AbortCommand(commandID);
    pendingPersona[0]=0;
}

void LobbyAccount::CperCB(LobbyApiRefT* ref,LobbyApiMsgT* message,void* context)
{
    (void)ref;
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

// Complete PC00796CC0..00796D21; original own PS2 scope01A009F0.
void LobbyAccount::DperCB(LobbyApiRefT* ref,LobbyApiMsgT* message,void* context)
{
    char* persona=static_cast<char*>(context);
    if (message->code==0)
        LobbyLogin::Instance().DeletePersona(persona);
    *persona=0;
    LobbyCore::DefaultCB(ref,message,context);
}

// POD account payload: native scalar cleanup has no own member effects.
// Every actual character-buffer store belongs to the existing full ctor.
LobbyAccountT::~LobbyAccountT() {}
