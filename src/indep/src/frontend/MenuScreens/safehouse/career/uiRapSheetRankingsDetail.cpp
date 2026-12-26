#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetRankingsDetail.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
#include "../../../../generated/attribsys/classes/frontend.h"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include <new>
char* GetLocalizedString(unsigned int string_label);
#include "uiRapSheetRankings.hpp"
#pragma bss_seg(".bss$194")
bool uiRapSheetRankingsDetail::career_view;
#pragma bss_seg(MW_ZERO_SECTION)

template<class T> static ArraySlot* CreateRankingsSlot(FEString* rank,FEString* name,FEString* car,FEString* value)
{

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
        FEString* feString=FEngFindString(GetPackageName(),FEngHashString("VEHICLE_%d",row));
        FEString* value=FEngFindString(GetPackageName(),FEngHashString("TIME_%d",row));
        if(rank_type==PD_PURUSIT_LENGTH)
            AddSlot(CreateRankingsSlot<RapSheetRankingsTimerArraySlot>(rank,name,feString,value));
        else AddSlot(CreateRankingsSlot<RapSheetRankingsArraySlot>(rank,name,feString,value));
    }
    Setup();
}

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

    if(static_cast<unsigned int>(rank_type)<10)
    {
        static const char* const careerNames[10]={"pursuit_length","cops_involved","cops_damaged","cops_destroyed","tire_spikes_dodged","roadblocks_dodged","helis_involved","cost_to_state","total_infractions","bounty"};
        static const char* const pursuitNames[10]={"pursuit_length_in_pursuit","cops_involved_in_pursuit","cops_damaged_in_pursuit","cops_destroyed_in_pursuit","tire_spikes_dodged_in_pursuit","roadblocks_dodged_in_pursuit","helis_involved_in_pursuit","cost_to_state_in_pursuit","total_infractions_in_pursuit","bounty_in_pursuit"};
        static const unsigned int captions[10]={FE_TEXT_PURSUIT_LENGTH,FE_TEXT_POLICE_VEHICLES_INVOLVED,FE_TEXT_POLICE_VEHICLES_DAMAGED,FE_TEXT_POLICE_VEHICLES_IMMOBILIZED,FE_TEXT_SPIKE_STRIPS_DODGED_UPPER,FE_TEXT_ROADBLOCKS_DODGED_UPPER,FE_TEXT_RAP_SHEET_RANKINGS_DETAIL_HELICOPTERS_DEPLOYED_UPPER,FE_TEXT_COST_TO_STATE_UPPER,FE_TEXT_INFRACTIONS_RECORDED,FE_TEXT_BOUNTY_ACCUMULATED};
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
    FEngSetLanguageHash(GetPackageName(),FE_KEY_PURSUIT_LENGTH,caption);
    UpdateHighlight();
    RefreshHeader();
}

void RapSheetRankingsArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetRankingsDatum* rankingDatum=static_cast<RapSheetRankingsDatum*>(datum);
    FEPrintf(pValue,"%$.0f",rankingDatum->getValue());
    if (rankingDatum->getItemNum()!=16) FEPrintf(pItemNum,"%$d",rankingDatum->getItemNum());
    else FEngSetLanguageHash(pItemNum,FE_TEXT_STAT_UNAVAILABLE);
    if (rankingDatum->getCarName()) FEngSetLanguageHash(pCarName,rankingDatum->getCarName()); else FEPrintf(pCarName,"");
    if (rankingDatum->getPlayerName()!=1) FEngSetLanguageHash(pPlayerName,rankingDatum->getPlayerName());
    else FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void RapSheetRankingsTimerArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetRankingsDatum* rankingDatum=static_cast<RapSheetRankingsDatum*>(datum);
    if (rankingDatum->getItemNum()!=16) FEPrintf(pItemNum,"%$d",rankingDatum->getItemNum()); else FEPrintf(pItemNum,"--");
    if (rankingDatum->getCarName()) FEngSetLanguageHash(pCarName,rankingDatum->getCarName()); else FEPrintf(pCarName,"");
    char time_str[16]; Timer(rankingDatum->getValue()).PrintToString(time_str,16); FEPrintf(pValue,"%s",time_str);
    if (rankingDatum->getPlayerName()!=1) FEngSetLanguageHash(pPlayerName,rankingDatum->getPlayerName());
    else FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void uiRapSheetRankingsDetail::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEngSetLanguageHash(GetPackageName(),FE_KEY_VIEW,career_view?FE_TEXT_LIFETIME_PURSUIT:FE_TEXT_SINGLE_PURSUIT_UPPER);
    FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_CAREER_VIEW,career_view?FE_TEXT_SINGLE_PURSUIT:FE_TEXT_LIFETIME);
    FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_CAREER_VIEW_TITLE,career_view?FE_TEXT_SINGLE_PURSUIT:FE_TEXT_LIFETIME);
    ArrayScrollerMenu::RefreshHeader();
}

void uiRapSheetRankingsDetail::UpdateHighlight()
{
    int row=player_rank-GetStartDatumNum();
    if (row>0 && row<=GetNumSlots()) FEngEnqueuePackageMessage(cFEng::Get(), FEngHashString("POS%d",row),0,0);
    else FEngEnqueuePackageMessage(cFEng::Get(), FE_RAP_SHEET_RANKING_DETAIL_UPDATE,0,0);
}

void uiRapSheetRankingsDetail::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch(msg) {
    case FE_KEY_INIT_COMPLETE:case FE_KEY_PAD_UP:case FE_KEY_PAD_DOWN:UpdateHighlight();break;
    case FE_MSG_PAD_BUTTON5:career_view=!career_view;Setup();break;
    case FE_KEY_EXIT_COMPLETE:uiRapSheetRankings::career_view=career_view;cFEng::Get()->QueuePackageSwitch("RapSheetRankings.fng",0,0,false);break;
    }
}
