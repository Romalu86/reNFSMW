#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/Network.hpp"
#include "LobbyUsers.hpp"
#include "LobbyGames.hpp"
#include "OnlineMutex.hpp"
#include "NetworkCore.hpp"
#include "../../bware/inc/bware.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../misc/BuildRegion.hpp"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../physics/PhysicsInfo.hpp"
#include <new>
extern OnlineMutex lobbyMutex;
extern LobbyUsers* activeLobbyUsers;
extern "C" {
    void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
    int TagFieldSetFloat(char* record,int length,const char* name,float value);
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    int TagFieldSetStructure(char* record,int length,const char* name,const void* source,int byteCount,const char* pattern);
    int TagFieldDelete(char* record,const char* name);
}
void LobbyUsers::UpdateCarName()
{
    if (FEDatabase->GetOnlineSettings()->GetState() < 2) return;
    lobbyMutex.Lock(0);
    unsigned int selected = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->GetSelectedCar(0);
    if (mCar != selected)
    {
        mCar = selected;
        MaybeCreateAuxiBuffer();
        FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
        FECarRecord* car = cars->GetCarRecordByHandle(selected);
        TagFieldSetNumber(auxiData, 128, "CN", static_cast<int>(car->GetNameHash()));
        {
            Attrib::Gen::pvehicle attributes(car->VehicleKey, 0, 0);
            if (car->Customization != FE_RECORD_INVALID_HANDLE)
                cars->GetCustomizationRecordByHandle(car->Customization)->WriteRecordIntoPhysics(attributes);
            Physics::Info::Performance performance;
            Physics::Info::EstimatePerformance(attributes, performance);
            TagFieldSetFloat(auxiData, 128, "PT", performance.TopSpeed);
            TagFieldSetFloat(auxiData, 128, "PH", performance.Handling);
            TagFieldSetFloat(auxiData, 128, "PA", performance.Acceleration);
            SendAuxiData();
        }
    }
    lobbyMutex.Unlock(0);
}
void LobbyUsers::UpdateSessionConnectionStatus()
{
    if (FEDatabase->GetOnlineSettings()->GetState()<2) return;
    lobbyMutex.Lock(0);
    MaybeCreateAuxiBuffer();
    LobbyGames& games=LobbyGames::Instance();
    LobbyApiPlayT* game=games.myCurrentGame.iIdent==-1 ? 0 : &games.myCurrentGame;
    if (game && !bStrCmp(FEDatabase->GetOnlineSettings()->GetLobbyPersona(),game->strHost))
    {
        ConnectionCore& connections=ConnectionCore::Instance();
        int status[4];
        memset(status,0,sizeof(status));
        status[0]=CONNAPI_STATUS_ACTV;
        for (int i=1;i<game->iMaxsize;++i)
        {
            ConnApiClientT* client=connections.GetPlayer(game->aOpponents[i].strPers);
            status[i]=client?client->GameInfo.eStatus:CONNAPI_STATUS_INIT;
        }
        TagFieldSetStructure(auxiData,128,"CE",status,16,"l*");
    }
    else TagFieldDelete(auxiData,"CE");
    SendAuxiData();
    lobbyMutex.Unlock(0);
}

LobbyUsers& LobbyUsers::Instance()
{
    static LobbyUsers theLobbyUsers;
    activeLobbyUsers=&theLobbyUsers;
    return theLobbyUsers;
}

void LobbyUsers::MaybeCreateAuxiBuffer()
{
    if(!auxiData) {
        auxiData=static_cast<char*>(bMalloc(132,8));
        auxiData[0]=0;
    }
}

int LobbyUsers::SendAuxiData()
{
    if(!auxiData)return 0;
    TagFieldSetNumber(auxiData,128,"V",NetworkCore::Instance().GetNetworkVersionNumber());
    char buf[132]={0};
    TagFieldSetString(buf,128,"TEXT",auxiData);
    return LobbyCore::Instance().QueueCommand(NET_TAG_AUXILIARY_DATA,buf,LobbyCore::DefaultCB,this,0,0,false);
}

void LobbyUsers::SetSessionChangeFlag(bool setFlag)
{
    if(FEDatabase->GetOnlineSettings()->GetState()>=2) {
        MaybeCreateAuxiBuffer();
        TagFieldSetNumber(auxiData,128,"SCF",setFlag?1:0);
        SendAuxiData();
    }
}

void LobbyUsers::SetSessionLatency(int late)
{
    if(FEDatabase->GetOnlineSettings()->GetState()<2)return;
    const int previous=mLate;
    if((mLate>=0 && late<0) || (mLate<0 && late>=0)
        || static_cast<int>(static_cast<unsigned int>(previous)-static_cast<unsigned int>(late))>25
        || static_cast<int>(static_cast<unsigned int>(late)-static_cast<unsigned int>(previous))>25) {
        mLate=late;
        MaybeCreateAuxiBuffer();
        TagFieldSetNumber(auxiData,128,"LT",late);
        SendAuxiData();
    }
}

void LobbyUsers::PublishSessionCounter(int value)
{
    if (FEDatabase->GetOnlineSettings()->GetState()<2 || mLap==value) return;
    mLap=value;
    MaybeCreateAuxiBuffer();
    TagFieldSetNumber(auxiData,128,"CD",mLap);
    SendAuxiData();
}

__declspec(noinline) void LobbyUsers::ClearUserOnlineRecordCache()
{
    OnlineUsersData* oud=userList.GetHead();
    while(oud!=userList.EndOfList()) {
        userList.RemoveHead();
        delete oud;
        oud=userList.GetHead();
    }
}

void LobbyUsers::ClearUserOnlineRecordCache(const LobbyApiPlayT& game)
{
    OnlineUsersData* oud=userList.GetHead();
    while(oud!=userList.EndOfList()) {
        bool found=false;
        for(int i=0;i<game.iCount;++i) {
            if(!bStrCmp(oud->user.name,game.aOpponents[i].strPers)) {
                found=true;
                break;
            }
        }
        if(!found) {
            OnlineUsersData* previous=static_cast<OnlineUsersData*>(oud->Prev);
            oud->Remove();
            ::operator delete(oud);
            oud=previous;
        }
        oud=oud->GetNext();
    }
}

void LobbyUsers::Reset()
{
    ClearUserOnlineRecordCache();
    PlayerDataT& stats=myStats;
    stats.persona[0]=0;
    stats.lastGameTime=0;
    stats.stats.Clear();
    stats.lastMonthStats.Clear();
    gotMyStats=false;
    bFree(auxiData);
    auxiData=0;
}

void LobbyUsers::AbortCommand(int commandID)
{
    LobbyCore::Instance().AbortCommand(commandID);
}

int LobbyUsers::GetOtherUserStats(PlayerDataT& userStats ,const char* persona,void (*func)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    char buf[128]={0};
    TagFieldSetString(buf,128,"PERS",persona);
    const int rc=LobbyCore::Instance().QueueCommand(NET_TAG_USER,buf,LobbyCore::DefaultCB,this,func,context,false);
    lobbyMutex.Unlock(0);
    return rc;
}

int LobbyUsers::GetMyUserStats(PlayerDataT& userStats,void (*func)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if(gotMyStats==true) {
        userStats=myStats;
        lobbyMutex.Unlock(0);
        return 0;
    }
    char statsRequest[128]={0};
    TagFieldSetString(statsRequest,128,"PERS",FEDatabase->GetOnlineSettings()->GetLobbyPersona());
    const int rc=LobbyCore::Instance().QueueCommand(NET_TAG_USER,statsRequest,UserCB,this,func,context,false);
    lobbyMutex.Unlock(0);
    return rc;
}

int LobbyUsers::SubmitFeedback(const char* persona,const char* feedback,void (*func)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if(!persona || !persona[0]) { lobbyMutex.Unlock(0); return -1; }
    char buf[64]={0};
    TagFieldSetString(buf,64,"PERS",persona);
    TagFieldSetString(buf,64,"LANG",BuildRegion::GetAbbreviation());
    if(feedback && feedback[0])TagFieldSetString(buf,64,"TYPE",feedback);
    const int rc=LobbyCore::Instance().QueueCommand(NET_TAG_REPORT,buf,LobbyCore::DefaultCB,0,func,context,false);
    lobbyMutex.Unlock(0);
    return rc;
}

int LobbyUsers::SubmitFeedbackCodePC(const char* persona,unsigned int code,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!persona || !persona[0]) { lobbyMutex.Unlock(0); return -1; }
    if (code<USER_FEEDBACK_FIRST_CODE || code>USER_FEEDBACK_LAST_CODE) return -1;
    char buffer[64]={0};
    TagFieldSetString(buffer,64,"PERS",persona);
    TagFieldSetString(buffer,64,"LANG",BuildRegion::GetAbbreviation());
    TagFieldSetNumber(buffer,64,"TYPE",static_cast<int>(code));
    int result=LobbyCore::Instance().QueueCommand(NET_TAG_REPORT,buffer,LobbyCore::DefaultCB,
        0,callback,context,false);
    lobbyMutex.Unlock(0);
    return result;
}

#include <cstring>

#include "../Physics/PhysicsInfo.hpp"
#include "../../../pc/src/Network/NetworkRuntime.hpp"
extern "C" {
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetNumber(const char* value,int defaultValue);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
}
extern "C" void LobbyApiExtractUserRecord(LobbyApiUserT* user,const char* record);
extern "C" float TagFieldGetFloat(const char* value,float defaultValue);

LobbyUsers* activeLobbyUsers=0;
LobbyUsers::LobbyUsers() : gotMyStats(false),auxiData(0),mLate(-1),
                          mCar(FE_CAR_INVALID_HANDLE),mLap(-1) {}
LobbyUsers::OnlineUsersData::~OnlineUsersData() {}

LobbyApiUserT* LobbyUsers::GetUserRecord(const char* persona)
{
    lobbyMutex.Lock(0);
    LobbyApiUserT* result=0;
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        lobbyMutex.Unlock(0);
        if(!LobbyCore::Instance().pLobbyRef) return 0;
        return static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(
            LobbyCore::Instance().pLobbyRef,NET_TAG_SELF));
    }
    for(OnlineUsersData* node=userList.GetHead();node!=userList.EndOfList();node=node->GetNext()) {
        if(!bStrCmp(node->user.name,persona) && node->commandID==0) {
            result=&node->user;
            break;
        }
    }
    lobbyMutex.Unlock(0);
    return result;
}

bool LobbyUsers::GetCarNameFromUserRecord(const char* persona,unsigned int& carNameHash,
                                         Physics::Info::Performance& performance)
{
    lobbyMutex.Lock(0);
    const char* fields=0;
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        if(LobbyCore::Instance().GetLobbyApiRef()) {
            LobbyApiUserT* me=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(
                LobbyCore::Instance().GetLobbyApiRef(),NET_TAG_SELF));
            if(me && me->aux[0]) fields=me->aux;
        }
    } else {
        for(OnlineUsersData* oud=userList.GetHead();oud!=userList.EndOfList();oud=oud->GetNext()) {
            if(!bStrCmp(oud->user.name,persona) && oud->commandID==0 && oud->user.aux[0]) {
                fields=oud->user.aux;
                break;
            }
        }
    }
    if(!fields) { lobbyMutex.Unlock(0); return false; }
    carNameHash=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(fields,"CN"),0));
    performance.TopSpeed=TagFieldGetFloat(TagFieldFind(fields,"PT"),0.0f);
    performance.Handling=TagFieldGetFloat(TagFieldFind(fields,"PH"),0.0f);
    performance.Acceleration=TagFieldGetFloat(TagFieldFind(fields,"PA"),0.0f);
    lobbyMutex.Unlock(0);
    return true;
}

bool LobbyUsers::GetPointsFromUserRecord(const char* persona,unsigned int& points,_OnlineRaceModeE mode)
{
    lobbyMutex.Lock(0);
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        if(gotMyStats==true) {
            points=myStats.stats.raceModeStats[mode].points;
            lobbyMutex.Unlock(0);
            return true;
        }
        if(LobbyCore::Instance().pLobbyRef) {
            LobbyApiUserT* user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(
                LobbyCore::Instance().pLobbyRef,NET_TAG_SELF));
            if(user) {
                PlayerDataT data;
                data.ExtractRecord(*user);
                points=data.stats.raceModeStats[mode].points;
                lobbyMutex.Unlock(0);
                return true;
            }
        }
    } else {
        for(OnlineUsersData* node=userList.GetHead();node!=userList.EndOfList();node=node->GetNext()) {
            if(!bStrCmp(node->user.name,persona) && node->commandID==0) {
                PlayerDataT data;
                data.ExtractRecord(node->user);
                points=data.stats.raceModeStats[mode].points;
                lobbyMutex.Unlock(0);
                return true;
            }
        }
    }
    lobbyMutex.Unlock(0);
    return false;
}

bool LobbyUsers::GetDisqualificationsFromUserRecord(const char* persona,unsigned int& disqs)
{
    lobbyMutex.Lock(0);
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        if(gotMyStats==true) {
            disqs=myStats.stats.disqualifications;
            lobbyMutex.Unlock(0);
            return true;
        }
        if(LobbyCore::Instance().pLobbyRef) {
            LobbyApiUserT* user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(
                LobbyCore::Instance().pLobbyRef,NET_TAG_SELF));
            if(user) {
                PlayerDataT data;
                data.ExtractRecord(*user);
                disqs=data.stats.disqualifications;
                lobbyMutex.Unlock(0);
                return true;
            }
        }
    } else {
        for(OnlineUsersData* node=userList.GetHead();node!=userList.EndOfList();node=node->GetNext()) {
            if(!bStrCmp(node->user.name,persona) && node->commandID==0) {
                PlayerDataT data;
                data.ExtractRecord(node->user);
                disqs=data.stats.disqualifications;
                lobbyMutex.Unlock(0);
                return true;
            }
        }
    }
    lobbyMutex.Unlock(0);
    return false;
}

inline void* operator new(std::size_t size,const char* allocationName,int sourceLine,unsigned int flags) throw()
{
    return PcAllocateWithFlags(size,flags);
}

inline void operator delete(void* memory,const char* allocationName,int sourceLine,unsigned int allocationFlags) throw()
{
    std::free(memory);
}

inline LobbyUsers::OnlineUsersData::OnlineUsersData()
    : commandID(0)
{
    std::memset(&user,0,sizeof(user));
}

int LobbyUsers::GetUserOnlineRecord(const char* persona,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        lobbyMutex.Unlock(0);
        return 0;
    }
    for(OnlineUsersData* node=userList.GetHead();node!=userList.EndOfList();node=node->GetNext()) {
        if(!bStrCmp(node->user.name,persona)) {
            const int command=node->commandID;
            lobbyMutex.Unlock(0);
            return command;
        }
    }
    OnlineUsersData* node;
    if(userList.CountElements()==32) {
        node=userList.GetTail();
        node->Remove();
        userList.AddHead(node);
        std::memset(&node->user,0,sizeof(node->user));
        node->commandID=0;
        bStrCpy(node->user.name,persona);
    } else {
        node=::new (__FILE__,__LINE__,8u) OnlineUsersData;
        if(node) {
            bStrCpy(node->user.name,persona);
            userList.AddHead(node);
        }
    }
    if(node) {
        char buffer[64]={0};
        TagFieldSetString(buffer,64,"PERS",persona);
        const int command=LobbyCore::Instance().QueueCommand(NET_TAG_ONLINE,buffer,
            OnlnCB,this,callback,context,false);
        node->commandID=command;
        if(command==-1) {
            std::memset(&node->user,0,sizeof(node->user));
            node->commandID=0;
            lobbyMutex.Unlock(0);
            return -1;
        }
        lobbyMutex.Unlock(0);
        return command;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

void LobbyUsers::OnlnCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    LobbyUsers* lobbyUsers=static_cast<LobbyUsers*>(pData);
    if(pMsg->code==0) {
        char newName[16]="";
        TagFieldGetString(TagFieldFind(pMsg->pData,"N"),newName,sizeof(newName),"");
        for(OnlineUsersData* oud=lobbyUsers->userList.GetHead();oud!=lobbyUsers->userList.EndOfList();oud=oud->GetNext()) {
            if(!bStrCmp(oud->user.name,newName)) {
                LobbyApiExtractUserRecord(&oud->user,pMsg->pData);
                oud->commandID=0;
                break;
            }
        }
    }
    LobbyCore::Instance().FinishCommand(pMsg,true);
}

void LobbyUsers::UserCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    if(message->code==0) {
        LobbyUsers* users=static_cast<LobbyUsers*>(context);
        users->myStats.ExtractRecord(message->pData);
        users->gotMyStats=true;
    }
    LobbyCore::Instance().FinishCommand(message,true);
}
