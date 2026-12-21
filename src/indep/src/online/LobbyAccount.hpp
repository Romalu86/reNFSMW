#pragma once
#include "../../bware/inc/bware.hpp"
struct LobbyApiMsgT;
struct LobbyApiRefT;
// Original arrays20/52 and native packed bools give sizeA0. Only the
// observed16/50-byte copies and terminators are initialized by the constructor.
struct LobbyAccountT {
    char name[20],password[20],email[52];
    int birthDay,birthMonth,birthYear;
    bool male,spamFromEA,spamFromAll;
    char parentEmail[52];
    LobbyAccountT(const char*,const char*,const char*,int,int,int,bool,bool,bool,const char*);
    ~LobbyAccountT();
private:
    LobbyAccountT();
};
// Original class declaration, complete named16-byte pending-persona storage.
// Account commands and callbacks share this pending-persona state.
class LobbyAccount {
    friend void ResetLobbySubsystems();
public:
    static LobbyAccount& Instance();
    ~LobbyAccount();
    int CreateAccount(const LobbyAccountT&,void (*)(LobbyApiMsgT*,void*),void*);
    int RequestLostUsername(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int RequestLostPassword(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int CreatePersona(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int DeletePersona(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    void CancelPersonaCreation(const int& commandID);
private:
    char pendingPersona[16];
    LobbyAccount();
    void Reset();
    static void CperCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void DperCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
};

static_assert(sizeof(LobbyAccount)==16,"Original pending persona and native instance extent");


inline LobbyAccountT::LobbyAccountT(const char* account_name,const char* account_password,const char* account_email,int day,int month,int year,bool is_male,bool spam_ea,bool spam_all,const char* parent_email)
    : birthDay(day),birthMonth(month),birthYear(year),male(is_male),spamFromEA(spam_ea),spamFromAll(spam_all)
{
    bStrNCpy(name,account_name?account_name:"",16); name[16]=0;
    bStrNCpy(password,account_password?account_password:"",16); password[16]=0;
    bStrNCpy(email,account_email?account_email:"",50); email[50]=0;
    bStrNCpy(parentEmail,parent_email?parent_email:"",50); parentEmail[50]=0;
}
