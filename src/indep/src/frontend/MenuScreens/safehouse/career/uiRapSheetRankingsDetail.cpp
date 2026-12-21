#include "uiRapSheetRankingsDetail.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
#include "../../../../generated/attribsys/classes/frontend.h"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <new>
char* GetLocalizedString(unsigned int);
#include "uiRapSheetRankings.hpp"
#pragma bss_seg(".bss$194")
bool uiRapSheetRankingsDetail::career_view;
#pragma bss_seg(MW_ZERO_SECTION)

template<class T> static ArraySlot* CreateRankingsSlot(FEString* rank,FEString* name,FEString* car,FEString* value)
{
    static_assert(sizeof(T)==36,"Native RapSheet row slot extent");
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new (memory) T(rank,name,car,value); }
    catch(...) { ::operator delete[](memory);throw; }
}
uiRapSheetRankingsDetail::uiRapSheetRankingsDetail(ScreenConstructorData* data)
    : ArrayScrollerMenu(data,1,10,false),rank_type(static_cast<ePursuitDetailTypes>(data->Arg)),player_rank(16)
{
    for(int row=1;row<=GetWidth()*GetHeight();++row)
    {
        FEString* rank=FEngFindString(GetPackageName(),FEngHashString("RANK_%d",row));
        FEString* name=FEngFindString(GetPackageName(),FEngHashString("PLAYER_NAME_%d",row));
        FEString* car=FEngFindString(GetPackageName(),FEngHashString("VEHICLE_%d",row));
        FEString* value=FEngFindString(GetPackageName(),FEngHashString("TIME_%d",row));
        if(rank_type==PD_PURUSIT_LENGTH)
            AddSlot(CreateRankingsSlot<RapSheetRankingsTimerArraySlot>(rank,name,car,value));
        else AddSlot(CreateRankingsSlot<RapSheetRankingsArraySlot>(rank,name,car,value));
    }
    Setup();
}

// Original native car-name wrapper constructs the ordinary20-byte FECarRecord
// with FEKey set, then calls the existing GetNameHash provider.
unsigned int PursuitCarDisplayHash(unsigned int key)
{
    if(!key) return 0;
    FECarRecord record;
    record.FEKey=key;
    return record.GetNameHash();
}
static float PursuitRankValue(int packed,ePursuitDetailTypes type)
{

    return static_cast<float>(static_cast<long double>(packed)*(type==PD_PURUSIT_LENGTH?static_cast<long double>(0.00025f):1.0L));

}
static RapSheetRankingsDatum* CreateRankingDatum(unsigned int row,unsigned int name,unsigned int car,float value)
{
    static_assert(sizeof(RapSheetRankingsDatum)==40,"Native RapSheet datum extent");
    void* memory=::operator new[](sizeof(RapSheetRankingsDatum));
    if(!memory) return 0;
    try { return ::new (memory) RapSheetRankingsDatum(row,name,car,value); }
    catch(...) { ::operator delete[](memory);throw; }
}
void uiRapSheetRankingsDetail::Setup()
{
    ClearData();
    UserProfile* profile=FEDatabase->GetUserProfile(0);
    player_rank=profile->GetHighScores()->CalcPursuitRank(rank_type,career_view);
    unsigned int key=0,caption=0;
    // The index ordering and pairs are the complete native ten-way switch.
    if(static_cast<unsigned int>(rank_type)<10)
    {
        static const char* const careerNames[10]={"pursuit_length","cops_involved","cops_damaged","cops_destroyed","tire_spikes_dodged","roadblocks_dodged","helis_involved","cost_to_state","total_infractions","bounty"};
        static const char* const pursuitNames[10]={"pursuit_length_in_pursuit","cops_involved_in_pursuit","cops_damaged_in_pursuit","cops_destroyed_in_pursuit","tire_spikes_dodged_in_pursuit","roadblocks_dodged_in_pursuit","helis_involved_in_pursuit","cost_to_state_in_pursuit","total_infractions_in_pursuit","bounty_in_pursuit"};
        static const unsigned int captions[10]={0xD70811D1u,0xC6113FCFu,0x2A1815D9u,0x189EAF7Bu,0xDCD6B9BAu,0x9EF589BEu,0x39A1413Cu,0xE34B2E6Fu,0xB3F963F8u,0x48B4B99Cu};
        key=Attrib::StringToKey(career_view?careerNames[rank_type]:pursuitNames[rank_type]);
        caption=captions[rank_type];
    }
    Attrib::Gen::frontend ranks(key,0,0);
    if(ranks.mCollection && ranks.Num_RapSheetRanks()==15)
    {
        ranks.Num_RapSheetRanks();
        const int playerSlot=player_rank-1;
        const int count=15+(player_rank==16);
        int offset=0;
        for(int row=0;row<count;++row)
        {
            if(row==playerSlot)
            {
                unsigned int car=0;
                int packed;
                if(career_view) packed=profile->GetHighScores()->GetCareerPursuitScore(rank_type);
                else
                {
                    const PursuitScore& score=profile->GetHighScores()->GetBestPursuitScore(rank_type);
                    car=PursuitCarDisplayHash(score.CarNameHash);
                    packed=score.Value;
                }
                const float value=PursuitRankValue(packed,rank_type);
                AddDatum(CreateRankingDatum(player_rank,1,car,value));
                --offset;
            }
            else
            {
                const unsigned int index=row+offset;
                const unsigned int name=FEngHashString("BLACKLIST_RIVAL_%.2d_AKA",static_cast<int>(ranks.NameId(index)));
                const unsigned int car=career_view?0:FEngHashString("BLACKLIST_RIVAL_%.2d_CAR",static_cast<int>(ranks.NameId(index)));
                void* memory=::operator new[](sizeof(RapSheetRankingsDatum));
                RapSheetRankingsDatum* datum=0;
                if(memory)
                {
                    try
                    {
                        const float value=ranks.RapSheetRanks(index);
                        datum=::new (memory) RapSheetRankingsDatum(row+1,name,car,value);
                    }
                    catch(...) { ::operator delete[](memory);throw; }
                }
                AddDatum(datum);
            }
        }
        SetInitialPosition(0);
        const int moves=player_rank-GetHeight()+4;
        for(int move=0;move<moves;++move) ScrollDown();
    }
    FEngSetLanguageHash(GetPackageName(),0x8224E17Cu,caption);
    UpdateHighlight();
    RefreshHeader();
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(uiRapSheetRankingsDetail)==232,"Native RapSheet detail allocation");
#endif

void RapSheetRankingsArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetRankingsDatum* d=static_cast<RapSheetRankingsDatum*>(datum);
    FEPrintf(pValue,"%$.0f",d->getValue());
    if (d->getItemNum()!=16) FEPrintf(pItemNum,"%$d",d->getItemNum());
    else FEngSetLanguageHash(pItemNum,0x0FC1BF40u);
    if (d->getCarName()) FEngSetLanguageHash(pCarName,d->getCarName()); else FEPrintf(pCarName,"");
    if (d->getPlayerName()!=1) FEngSetLanguageHash(pPlayerName,d->getPlayerName());
    else FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void RapSheetRankingsTimerArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetRankingsDatum* d=static_cast<RapSheetRankingsDatum*>(datum);
    if (d->getItemNum()!=16) FEPrintf(pItemNum,"%$d",d->getItemNum()); else FEPrintf(pItemNum,"--");
    if (d->getCarName()) FEngSetLanguageHash(pCarName,d->getCarName()); else FEPrintf(pCarName,"");
    char time_str[16]; Timer(d->getValue()).PrintToString(time_str,16); FEPrintf(pValue,"%s",time_str);
    if (d->getPlayerName()!=1) FEngSetLanguageHash(pPlayerName,d->getPlayerName());
    else FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void uiRapSheetRankingsDetail::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEngSetLanguageHash(GetPackageName(),0x001E4FDAu,career_view?0x96DDF504u:0x56E940F4u);
    FEngSetLanguageHash(GetPackageName(),0x0DD2F4FBu,career_view?0x554BBDB5u:0xA88B3FC5u);
    FEngSetLanguageHash(GetPackageName(),0x9AE9B5CDu,career_view?0x554BBDB5u:0xA88B3FC5u);
    ArrayScrollerMenu::RefreshHeader();
}

void uiRapSheetRankingsDetail::UpdateHighlight()
{
    int row=player_rank-GetStartDatumNum();
    if (row>0 && row<=GetNumSlots()) FEngEnqueuePackageMessage(cFEng::Get(), FEngHashString("POS%d",row),0,0);
    else FEngEnqueuePackageMessage(cFEng::Get(), 0x58B123F7u,0,0);
}

void uiRapSheetRankingsDetail::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch(msg) {
    case 0x35F8620Bu:case 0x72619778u:case 0x911C0A4Bu:UpdateHighlight();break;
    case 0xC519BFC4u:career_view=!career_view;Setup();break;
    case 0xE1FDE1D1u:uiRapSheetRankings::career_view=career_view;cFEng::Get()->QueuePackageSwitch("RapSheetRankings.fng",0,0,false);break;
    }
}
