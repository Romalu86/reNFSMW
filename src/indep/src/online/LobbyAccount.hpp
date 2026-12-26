#pragma once
#include "../../bware/inc/bware.hpp"
struct LobbyApiMsgT;
struct LobbyApiRefT;

struct LobbyAccountT {
    char name[20],password[20],email[52];
    int birthDay,birthMonth,birthYear;
    bool male,spamFromEA,spamFromAll;
    char parentEmail[52];
    LobbyAccountT(const char* account_name,const char* account_password,const char* account_email,int day,int month,int year,bool is_male,bool spam_ea,bool spam_all,const char* parent_email);
private:
    LobbyAccountT();
};

class LobbyAccount {
    friend void ResetLobbySubsystems();
public:
    static LobbyAccount& Instance();
    ~LobbyAccount();
    int CreateAccount(const LobbyAccountT& accountData,void (*func)(LobbyApiMsgT*,void*),void* context);
    int RequestLostUsername(const char* email,void (*callback)(LobbyApiMsgT*,void*),void* context);
    int RequestLostPassword(const char* username,void (*callback)(LobbyApiMsgT*,void*),void* context);
    int CreatePersona(const char* name,void (*callback)(LobbyApiMsgT*,void*),void* context);
    int DeletePersona(const char* name,void (*callback)(LobbyApiMsgT*,void*),void* context);
    void CancelPersonaCreation(const int& commandID);
private:
    char pendingPersona[16];
    LobbyAccount();
    void Reset();
    static void CperCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void DperCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
};

inline LobbyAccountT::LobbyAccountT(const char* account_name,const char* account_password,const char* account_email,int day,int month,int year,bool is_male,bool spam_ea,bool spam_all,const char* parent_email)
    : birthDay(day),birthMonth(month),birthYear(year),male(is_male),spamFromEA(spam_ea),spamFromAll(spam_all)
{
    bStrNCpy(name,account_name?account_name:"",16); name[16]=0;
    bStrNCpy(password,account_password?account_password:"",16); password[16]=0;
    bStrNCpy(email,account_email?account_email:"",50); email[50]=0;
    bStrNCpy(parentEmail,parent_email?parent_email:"",50); parentEmail[50]=0;
}
