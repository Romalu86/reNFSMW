#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetRankings.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);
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
    PrintRanking(FE_RAP_SHEET_RANK_DURATION,FE_KEY_MARKER_BUTTON1,PD_PURUSIT_LENGTH);
    PrintRanking(FE_RAP_SHEET_RANK_COPS_INVOLVED,FE_KEY_MARKER_BUTTON2,PD_COPS_INVOLVED);
    PrintRanking(FE_RAP_SHEET_RANK_DAMAGED,FE_KEY_MARKER_BUTTON3,PD_COPS_DAMAGED);
    PrintRanking(FE_RAP_SHEET_RANK_DESTROYED,FE_KEY_MARKER_BUTTON4,PD_COPS_DESTROYED);
    PrintRanking(FE_RAP_SHEET_RANK_ROADBLOCKS,FE_KEY_MARKER_BUTTON5,PD_ROADBLOCKS_DODGED);
    PrintRanking(FE_RAP_SHEET_RANK_SPIKES,FE_KEY_MARKER_BUTTON6,PD_SPIKESTRIPS_DODGED);
    PrintRanking(FE_RAP_SHEET_RANK_COST,FE_RAP_SHEET_RANK_BUTTON7,PD_COST_TO_STATE);
    PrintRanking(FE_RAP_SHEET_RANK_INFRACTIONS,FE_RAP_SHEET_RANK_BUTTON8,PD_NUM_INFRACTIONS);
    PrintRanking(FE_RAP_SHEET_RANK_HELICOPTERS,FE_RAP_SHEET_RANK_BUTTON9,PD_HELICOPTERS_INVOLVED);
    PrintRanking(FE_RAP_SHEET_RANK_BOUNTY,FE_KEY_BUTTON10,PD_BOUNTY);
    RefreshHeader();
}

void uiRapSheetRankings::PrintRanking(unsigned int fe_rank, unsigned int button_hash, ePursuitDetailTypes type)
{
    int rank=FEDatabase->GetUserProfile(0)->GetHighScores()->CalcPursuitRank(type,career_view);
    if (rank!=16) FEPrintf(GetPackageName(),fe_rank,"%$d",rank);
    else FEPrintf(GetPackageName(),fe_rank,"%s",GetLocalizedString(FE_TEXT_UNRANKED));
    if (static_cast<unsigned char>(type)==FEngGetLastButton(GetPackageName())) init_button=button_hash;
}

void uiRapSheetRankings::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_KEY_PLAYER_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEngSetLanguageHash(GetPackageName(),FE_KEY_VIEW,career_view?FE_TEXT_LIFETIME_PURSUIT:FE_TEXT_SINGLE_PURSUIT_UPPER);
    FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_CAREER_VIEW,career_view?FE_TEXT_SINGLE_PURSUIT:FE_TEXT_LIFETIME);
    FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_CAREER_VIEW_TITLE,career_view?FE_TEXT_SINGLE_PURSUIT:FE_TEXT_LIFETIME);
}

void uiRapSheetRankings::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case FE_KEY_BUTTON_PRESSED:button_pressed=pobj->NameHash;break;
    case FE_RAP_SHEET_UPDATE_RECORD:button_pressed=FEngGetCurrentButton(GetPackageName())->NameHash;break;
    case FE_KEY_INIT_COMPLETE:FEngSetCurrentButton(GetPackageName(),init_button);break;
    case FE_KEY_HANDLE_MOUSE_OBJECT:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->SendPackageNotification(FE_KEY_BUTTON_PRESSED,GetPackageName(),pobj);
        break;
    case FE_KEY_BUTTON_HIGHLIGHT:focusedButtonHash_=pobj->NameHash;break;
    case FE_MSG_PAD_BUTTON5:career_view=!career_view;Setup();break;
    case FE_KEY_EXIT_COMPLETE: {
        ePursuitDetailTypes type=PD_NUM_PD_TYPES;
        switch(button_pressed) {
        case FE_KEY_MARKER_BUTTON1:type=PD_PURUSIT_LENGTH;break;
        case FE_KEY_MARKER_BUTTON2:type=PD_COPS_INVOLVED;break;
        case FE_KEY_MARKER_BUTTON3:type=PD_COPS_DAMAGED;break;
        case FE_KEY_MARKER_BUTTON4:type=PD_COPS_DESTROYED;break;
        case FE_KEY_MARKER_BUTTON5:type=PD_ROADBLOCKS_DODGED;break;
        case FE_KEY_MARKER_BUTTON6:type=PD_SPIKESTRIPS_DODGED;break;
        case FE_RAP_SHEET_RANK_BUTTON7:type=PD_COST_TO_STATE;break;
        case FE_RAP_SHEET_RANK_BUTTON8:type=PD_NUM_INFRACTIONS;break;
        case FE_RAP_SHEET_RANK_BUTTON9:type=PD_HELICOPTERS_INVOLVED;break;
        case FE_KEY_BUTTON10:type=PD_BOUNTY;break;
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
