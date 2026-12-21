#include "uiRapSheetRankings.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);
#include "uiRapSheetRankingsDetail.hpp"
#pragma bss_seg(".bss$193")
bool uiRapSheetRankings::career_view;
#pragma bss_seg(MW_ZERO_SECTION)

uiRapSheetRankings::uiRapSheetRankings(ScreenConstructorData* sd) : MenuScreen(sd),button_pressed(0),init_button(0),focusedButtonHash_(0)
{
    Setup();
}

void uiRapSheetRankings::Setup()
{
    PrintRanking(0x7711109Bu,0xCDA0A66Bu,PD_PURUSIT_LENGTH);
    PrintRanking(0x7711109Cu,0xCDA0A66Cu,PD_COPS_INVOLVED);
    PrintRanking(0x7711109Du,0xCDA0A66Du,PD_COPS_DAMAGED);
    PrintRanking(0x7711109Eu,0xCDA0A66Eu,PD_COPS_DESTROYED);
    PrintRanking(0x7711109Fu,0xCDA0A66Fu,PD_ROADBLOCKS_DODGED);
    PrintRanking(0x771110A0u,0xCDA0A670u,PD_SPIKESTRIPS_DODGED);
    PrintRanking(0x771110A1u,0xCDA0A671u,PD_COST_TO_STATE);
    PrintRanking(0x771110A2u,0xCDA0A672u,PD_NUM_INFRACTIONS);
    PrintRanking(0x771110A3u,0xCDA0A673u,PD_HELICOPTERS_INVOLVED);
    PrintRanking(0x5933242Bu,0x81B573FBu,PD_BOUNTY);
    RefreshHeader();
}

void uiRapSheetRankings::PrintRanking(unsigned int fe_rank, unsigned int button_hash, ePursuitDetailTypes type)
{
    int rank=FEDatabase->GetUserProfile(0)->GetHighScores()->CalcPursuitRank(type,career_view);
    if (rank!=16) FEPrintf(GetPackageName(),fe_rank,"%$d",rank);
    else FEPrintf(GetPackageName(),fe_rank,"%s",GetLocalizedString(0xF3799455u));
    if (static_cast<unsigned char>(type)==FEngGetLastButton(GetPackageName())) init_button=button_hash;
}

void uiRapSheetRankings::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0xEB406FECu,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEngSetLanguageHash(GetPackageName(),0x001E4FDAu,career_view?0x96DDF504u:0x56E940F4u);
    FEngSetLanguageHash(GetPackageName(),0x0DD2F4FBu,career_view?0x554BBDB5u:0xA88B3FC5u);
    FEngSetLanguageHash(GetPackageName(),0x9AE9B5CDu,career_view?0x554BBDB5u:0xA88B3FC5u);
}

void uiRapSheetRankings::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case 0x0C407210u:button_pressed=pobj->NameHash;break;
    case 0x08B84A5Cu:button_pressed=FEngGetCurrentButton(GetPackageName())->NameHash;break;
    case 0x35F8620Bu:FEngSetCurrentButton(GetPackageName(),init_button);break;
    case 0x7EABCA56u:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->SendPackageNotification(0x0C407210u,GetPackageName(),pobj);
        break;
    case 0xABC08912u:focusedButtonHash_=pobj->NameHash;break;
    case 0xC519BFC4u:career_view=!career_view;Setup();break;
    case 0xE1FDE1D1u: {
        ePursuitDetailTypes type=PD_NUM_PD_TYPES;
        switch(button_pressed) {
        case 0xCDA0A66Bu:type=PD_PURUSIT_LENGTH;break;
        case 0xCDA0A66Cu:type=PD_COPS_INVOLVED;break;
        case 0xCDA0A66Du:type=PD_COPS_DAMAGED;break;
        case 0xCDA0A66Eu:type=PD_COPS_DESTROYED;break;
        case 0xCDA0A66Fu:type=PD_ROADBLOCKS_DODGED;break;
        case 0xCDA0A670u:type=PD_SPIKESTRIPS_DODGED;break;
        case 0xCDA0A671u:type=PD_COST_TO_STATE;break;
        case 0xCDA0A672u:type=PD_NUM_INFRACTIONS;break;
        case 0xCDA0A673u:type=PD_HELICOPTERS_INVOLVED;break;
        case 0x81B573FBu:type=PD_BOUNTY;break;
        }
        if (type!=PD_NUM_PD_TYPES) {
            uiRapSheetRankingsDetail::career_view=career_view;
            cFEng::Get()->QueuePackageSwitch("RapSheetRankingsDetail.fng",type,0,false);
            FEngSetLastButton(GetPackageName(),static_cast<unsigned char>(type));
        } else {
            cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);FEngSetLastButton(GetPackageName(),0);
        }
        break;
    }
    }
}
