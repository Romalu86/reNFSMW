
#include "LobbyRanks.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
unsigned int LobbyRanks::tierPoints[3][10];
extern "C" int DispListCount(DispListRef*);
extern "C" void* DispListIndex(DispListRef*,int);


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


_RankListE LobbyRanks::GetRankListFromMode(_OnlineRaceModeE mode,_RankListSubcategoryE subcategory,int period)
{
    if(period==1) {
        if(mode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(subcategory+14);
        if(mode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(subcategory+18);
        if(mode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(subcategory+22);
    } else if(period==2) {
        if(mode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(subcategory+27);
        if(mode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(subcategory+31);
        if(mode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(subcategory+35);
    }
    if(mode==OL_RACE_MODE_CIRCUIT)return static_cast<_RankListE>(subcategory+1);
    if(mode==OL_RACE_MODE_SPRINT)return static_cast<_RankListE>(subcategory+5);
    if(mode==OL_RACE_MODE_DRAG)return static_cast<_RankListE>(subcategory+9);
    return RL_INVALID;
}


LobbyRanks::RankListMapping LobbyRanks::RankList2SnapIndex(_RankListE list,RankListTypeE type)
{
    RankListMapping result=static_cast<RankListMapping>(-1);
    if(type==RLT_TOP100) {
        if(list>=1 && list<=4)result=static_cast<RankListMapping>(5);
        else if(list>=5 && list<=8)result=static_cast<RankListMapping>(6);
        else if(list>=9 && list<=13)result=static_cast<RankListMapping>(7);
        else if(list>=14 && list<=17)result=static_cast<RankListMapping>(11);
        else if(list>=18 && list<=21)result=static_cast<RankListMapping>(12);
        else if(list>=22 && list<=26)result=static_cast<RankListMapping>(13);
        else if(list>=27 && list<=30)result=static_cast<RankListMapping>(17);
        else if(list>=31 && list<=34)result=static_cast<RankListMapping>(18);
        else if(list>=35 && list<=39)result=static_cast<RankListMapping>(19);
    } else if(type==RLT_PERSONAL) {
        if(list>=1 && list<=4)result=static_cast<RankListMapping>(8);
        else if(list>=5 && list<=8)result=static_cast<RankListMapping>(9);
        else if(list>=9 && list<=13)result=static_cast<RankListMapping>(10);
        else if(list>=14 && list<=17)result=static_cast<RankListMapping>(14);
        else if(list>=18 && list<=21)result=static_cast<RankListMapping>(15);
        else if(list>=22 && list<=26)result=static_cast<RankListMapping>(16);
        else if(list>=27 && list<=30)result=static_cast<RankListMapping>(20);
        else if(list>=31 && list<=34)result=static_cast<RankListMapping>(21);
        else if(list>=35 && list<=39)result=static_cast<RankListMapping>(22);
    } else if(type==RLT_CURRENT_WEEK) {
        if(list>=14 && list<=17)result=static_cast<RankListMapping>(11);
        else if(list>=18 && list<=21)result=static_cast<RankListMapping>(12);
        else if(list>=22 && list<=26)result=static_cast<RankListMapping>(13);
    } else if(type==RLT_CURRENT_MONTH) {
        if(list>=27 && list<=30)result=static_cast<RankListMapping>(17);
        else if(list>=31 && list<=34)result=static_cast<RankListMapping>(18);
        else if(list>=35 && list<=39)result=static_cast<RankListMapping>(19);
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


int LobbyRanks::RankList2DispListIndex(_RankListE list,RankListTypeE type)
{
    return RankListMapping2DispListIndex(RankList2SnapIndex(list,type));
}


DispListRef* LobbyRanks::GetDisplayListReference(_RankListE list)
{
    return rankDispLists[RankList2DispListIndex(list,RLT_TOP100)];
}


int LobbyRanks::RankSort(void* context ,int flags ,void* first,void* second)
{
    return static_cast<int>(static_cast<unsigned int>(static_cast<LobbyApiRankT*>(second)->pts)-static_cast<unsigned int>(static_cast<LobbyApiRankT*>(first)->pts));
}


LobbyApiRankT* LobbyRanks::GetRankData(_RankListE list,RankListTypeE type,int index)
{
    LobbyApiRankT* result=static_cast<LobbyApiRankT*>(DispListIndex(rankDispLists[RankList2DispListIndex(list,type)],index));
    if(type==RLT_PERSONAL && (!result || bStrCmp(result->name,FEDatabase->GetOnlineSettings()->GetLobbyPersona())))return 0;
    return result;
}


int LobbyRanks::GetRankListSize(_RankListE list,RankListTypeE type)
{
    const int index=RankList2DispListIndex(list,type);
    if(!rankDispLists[index])return 0;
    return DispListCount(rankDispLists[index]);
}

#include "LobbyCore.hpp"
extern "C" void LobbyApiListFree(LobbyApiRefT*,int,DispListRef*);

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
    DispListRef* LobbyApiListAlloc(LobbyApiRefT*,int,void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*);
    void DispListSort(DispListRef*,void*,int,int (*)(void*,int,void*,void*));
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetNumber(const char*,int);
}

void LobbyRanks::SnapsDispListCB(LobbyApiRefT*,LobbyApiMsgT* message,void* context)
{
    LobbyRanks* ranks=static_cast<LobbyRanks*>(context);
    const int index=message->kind-5;
    if (ranks->snapsTotal[index]!=static_cast<unsigned int>(DispListCount(ranks->rankDispLists[index]))) return;
    ranks->gotRankList[index]=true;
    LobbyCore& core=LobbyCore::Instance();
    if (core.currentCommand && core.currentCommand->kind==0x736E6170)
        core.FinishCommand(message,true);
}

void LobbyRanks::SnapCB(LobbyApiRefT*,LobbyApiMsgT* message,void* context)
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

int LobbyRanks::GetRanks(_RankListE list,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    const int result=GetRanksLocked(list,callback,context);
    lobbyMutex.Unlock(0);
    return result;
}

int LobbyRanks::GetRanksLocked(_RankListE list,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
        if (list<RL_FIRST || list>=NUM_RANK_LISTS) return -1;
        LobbyCore& core=LobbyCore::Instance();
        const int snap=0x736E6170;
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
