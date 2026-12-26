#include "../Identifiers/Network.hpp"
#include "LobbyRanks.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
unsigned int LobbyRanks::tierPoints[3][10];
extern "C" int DispListCount(DispListRef* list);
extern "C" void* DispListIndex(DispListRef* list,int index);

LobbyRanks::LobbyRanks()
{
    std::memset(rankDispLists,0,sizeof(rankDispLists));
    std::memset(gotRankList,0,sizeof(gotRankList));
    std::memset(snapsTotal,0,sizeof(snapsTotal));
    std::memset(tierPoints,0,sizeof(tierPoints));
}

void LobbyRanks::ClearCache()
{
    std::memset(gotRankList,0,sizeof(gotRankList));
}

_RankListE LobbyRanks::GetRankListFromMode(_OnlineRaceModeE raceMode,_RankListSubcategoryE category,int weekOffset)
{
    if(weekOffset==1) {
        if(raceMode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(category+14);
        if(raceMode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(category+18);
        if(raceMode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(category+22);
    } else if(weekOffset==2) {
        if(raceMode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(category+27);
        if(raceMode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(category+31);
        if(raceMode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(category+35);
    }
    if(raceMode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(category+1);
    if(raceMode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(category+5);
    if(raceMode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(category+9);
    return RL_INVALID;
}

LobbyRanks::RankListMapping LobbyRanks::RankList2SnapIndex(_RankListE rankList,RankListTypeE type)
{
    RankListMapping result=static_cast<RankListMapping>(-1);
    if(type==RLT_TOP100) {
        if(rankList>=1 && rankList<=4)result=static_cast<RankListMapping>(5);
        else if(rankList>=5 && rankList<=8)result=static_cast<RankListMapping>(6);
        else if(rankList>=9 && rankList<=13)result=static_cast<RankListMapping>(7);
        else if(rankList>=14 && rankList<=17)result=static_cast<RankListMapping>(11);
        else if(rankList>=18 && rankList<=21)result=static_cast<RankListMapping>(12);
        else if(rankList>=22 && rankList<=26)result=static_cast<RankListMapping>(13);
        else if(rankList>=27 && rankList<=30)result=static_cast<RankListMapping>(17);
        else if(rankList>=31 && rankList<=34)result=static_cast<RankListMapping>(18);
        else if(rankList>=35 && rankList<=39)result=static_cast<RankListMapping>(19);
    } else if(type==RLT_PERSONAL) {
        if(rankList>=1 && rankList<=4)result=static_cast<RankListMapping>(8);
        else if(rankList>=5 && rankList<=8)result=static_cast<RankListMapping>(9);
        else if(rankList>=9 && rankList<=13)result=static_cast<RankListMapping>(10);
        else if(rankList>=14 && rankList<=17)result=static_cast<RankListMapping>(14);
        else if(rankList>=18 && rankList<=21)result=static_cast<RankListMapping>(15);
        else if(rankList>=22 && rankList<=26)result=static_cast<RankListMapping>(16);
        else if(rankList>=27 && rankList<=30)result=static_cast<RankListMapping>(20);
        else if(rankList>=31 && rankList<=34)result=static_cast<RankListMapping>(21);
        else if(rankList>=35 && rankList<=39)result=static_cast<RankListMapping>(22);
    } else if(type==RLT_CURRENT_WEEK) {
        if(rankList>=14 && rankList<=17)result=static_cast<RankListMapping>(11);
        else if(rankList>=18 && rankList<=21)result=static_cast<RankListMapping>(12);
        else if(rankList>=22 && rankList<=26)result=static_cast<RankListMapping>(13);
    } else if(type==RLT_CURRENT_MONTH) {
        if(rankList>=27 && rankList<=30)result=static_cast<RankListMapping>(17);
        else if(rankList>=31 && rankList<=34)result=static_cast<RankListMapping>(18);
        else if(rankList>=35 && rankList<=39)result=static_cast<RankListMapping>(19);
    }
    return result;
}

int LobbyRanks::RankListMapping2DispListIndex(RankListMapping mapping)
{
    return static_cast<int>(static_cast<unsigned int>(mapping)-5u);
}

RankListTypeE LobbyRanks::RankListMapping2RankListType(RankListMapping mapping)
{
    if(mapping>=5 && mapping<=7)return static_cast<RankListTypeE>(0);
    if(mapping>=8 && mapping<=10)return static_cast<RankListTypeE>(1);
    if(mapping>=11 && mapping<=13)return static_cast<RankListTypeE>(2);
    if(mapping>=14 && mapping<=16)return static_cast<RankListTypeE>(3);
    if(mapping>=17 && mapping<=19)return static_cast<RankListTypeE>(4);
    if(mapping>=20 && mapping<=22)return static_cast<RankListTypeE>(5);
    return RLT_INVALID;
}

int LobbyRanks::RankList2DispListIndex(_RankListE rankList,RankListTypeE type)
{
    return RankListMapping2DispListIndex(RankList2SnapIndex(rankList,type));
}

DispListRef* LobbyRanks::GetDisplayListReference(_RankListE index)
{
    return rankDispLists[RankList2DispListIndex(index,RLT_TOP100)];
}

int LobbyRanks::RankSort(void* sortref ,int sortcon ,void* recptr1,void* recptr2)
{
    return static_cast<int>(static_cast<unsigned int>(static_cast<LobbyApiRankT*>(recptr2)->pts)-static_cast<unsigned int>(static_cast<LobbyApiRankT*>(recptr1)->pts));
}

LobbyApiRankT* LobbyRanks::GetRankData(_RankListE rankList,RankListTypeE type,int index)
{
    LobbyApiRankT* result=static_cast<LobbyApiRankT*>(DispListIndex(rankDispLists[RankList2DispListIndex(rankList,type)],index));
    if(type==RLT_PERSONAL && (!result || bStrCmp(result->name,FEDatabase->GetOnlineSettings()->GetLobbyPersona())))return 0;
    return result;
}

int LobbyRanks::GetRankListSize(_RankListE rankList,RankListTypeE type)
{
    const int index=RankList2DispListIndex(rankList,type);
    if(!rankDispLists[index])return 0;
    return DispListCount(rankDispLists[index]);
}

#include "LobbyCore.hpp"
extern "C" void LobbyApiListFree(LobbyApiRefT* lobby,int kind,DispListRef* list);

LobbyRanks& LobbyRanks::Instance()
{
    static LobbyRanks instance;
    return instance;
}

void LobbyRanks::Reset()
{
    if(LobbyCore::Instance().GetLobbyApiRef()) {
        for(int index=0;index<18;++index) {
            DispListRef* display=rankDispLists[index];
            if(display)
                LobbyApiListFree(LobbyCore::Instance().pLobbyRef,index+5,display);
        }
    }
    std::memset(rankDispLists,0,sizeof(rankDispLists));
    std::memset(gotRankList,0,sizeof(gotRankList));
    std::memset(snapsTotal,0,sizeof(snapsTotal));
    std::memset(tierPoints,0,sizeof(tierPoints));
}

#include "OnlineMutex.hpp"
extern OnlineMutex lobbyMutex;
extern "C" {
    DispListRef* LobbyApiListAlloc(LobbyApiRefT* lobby,int kind,void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
    void DispListSort(DispListRef* list,void* context,int argument,int (*compare)(void*,int,void*,void*));
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetNumber(const char* value,int defaultValue);
}

void LobbyRanks::SnapsDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    LobbyRanks* ranks=static_cast<LobbyRanks*>(context);
    const int index=message->kind-5;
    if (ranks->snapsTotal[index]!=static_cast<unsigned int>(DispListCount(ranks->rankDispLists[index]))) return;
    ranks->gotRankList[index]=true;
    LobbyCore& core=LobbyCore::Instance();
    if (core.currentCommand && core.currentCommand->kind==NET_TAG_SNAPSHOT)
        core.FinishCommand(message,true);
}

void LobbyRanks::SnapCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    if (message->code) { LobbyCore::Instance().FinishCommand(message,true);return; }
    LobbyRanks* ranks=static_cast<LobbyRanks*>(context);
    const int index=TagFieldGetNumber(TagFieldFind(message->pData,"CHAN"),0)-5;
    TagFieldGetNumber(TagFieldFind(message->pData,"START"),0);
    const int range=TagFieldGetNumber(TagFieldFind(message->pData,"RANGE"),0);
    if (!range)
    {
        ranks->gotRankList[index]=true;
        LobbyCore::Instance().FinishCommand(message,true);
    }
    ranks->snapsTotal[index]=static_cast<unsigned int>(range);
}

int LobbyRanks::GetRanks(_RankListE rankList,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    const int result=GetRanksLocked(rankList,callback,context);
    lobbyMutex.Unlock(0);
    return result;
}

int LobbyRanks::GetRanksLocked(_RankListE list,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
        if (list<RL_FIRST || list>=NUM_RANK_LISTS) return -1;
        LobbyCore& core=LobbyCore::Instance();
        const int snap=NET_TAG_SNAPSHOT;
        if (core.currentCommand && core.currentCommand->kind==snap && core.currentCommand->commandID!=-1) return -1;
        for (LobbyCore::LobbyCommand* queued=core.lobbyCommandQueue.GetHead();queued!=core.lobbyCommandQueue.EndOfList();queued=queued->GetNext())
            if (queued->kind==snap && queued->commandID!=-1) return -1;
        const int top=RankList2SnapIndex(list,RLT_TOP100);
        const int personal=RankList2SnapIndex(list,RLT_PERSONAL);
        const int channels[]={top,personal};
        for (int i=0;i<2;++i)
        {
            const int channel=channels[i];
            DispListRef*& display=rankDispLists[channel-5];
            if (display) continue;
            display=LobbyApiListAlloc(core.GetLobbyApiRef(),channel,SnapsDispListCB,this);
            if (!display) { Reset();return -1; }
            DispListSort(display,0,0,RankSort);
        }
        if (gotRankList[top-5] && gotRankList[personal-5]) return 0;
        core.groupStarted=true;
        char command[64];
        bSPrintf(command,"INDEX=%d CHAN=%d RANGE=1 FIND=$",static_cast<int>(list),personal);
        const int first=core.QueueCommand(snap,command,SnapCB,this,0,0,false);
        if (first<0) { core.groupStarted=false;return -1; }
        bSPrintf(command,"INDEX=%d CHAN=%d START=0 RANGE=100",static_cast<int>(list),top);
        const int last=core.QueueCommand(snap,command,SnapCB,this,callback,context,false);
        if (last<0) core.AbortGroup(first);
        core.groupStarted=false;
        return last;
}
