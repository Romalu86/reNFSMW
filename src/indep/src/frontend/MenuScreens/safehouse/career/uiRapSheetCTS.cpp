#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetCTS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetCTS::uiRapSheetCTS(ScreenConstructorData* sd)
: ArrayScrollerMenu(sd,1,9,false)
{
    for (int i=1;i<=GetWidth()*GetHeight();++i)
    {
        const char* currentPackageName=GetPackageName();
        unsigned int lookupHash=FEngHashString("TXT_QUANTITY_%d",i);
        FEString* pTimes=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("TXT_CATEGORY_%d",i);
        FEString* pItem=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("TXT_CASH_%d",i);
        FEString* pValue=FEngLookupString(currentPackageName,lookupHash);
        AddSlot(::new ("RapSheetCTSArraySlot", 0) RapSheetCTSArraySlot(pTimes,pItem,pValue));
    }
    Setup();
}


void uiRapSheetCTS::Setup()
{
    ClearData();
    int quantity=0;
    unsigned int value=0;
    HighScoresDatabase* scoreValues=FEDatabase->GetUserProfile(0)->GetHighScores();
    scoreValues->GetCareerCST(RAP_CTS_PROPERTY_DAMAGE,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_DAMAGE_TO_PROPERTY_UPPER,value));
    scoreValues->GetCareerCST(RAP_CTS_TRAFFIC_CAR_HIT,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_INSURANCE_CLAIMS,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_CAR_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_PATROL_VEHICLES_DEPLOYED,value));
    scoreValues->GetCareerCST(RAP_CTS_SUPPORT_VEHICLE_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_SPECIAL_UNITS_DEPLOYED,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_DAMAGED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_DAMAGED_POLICE_VEHICLES_UPPER,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_DESTROYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_IMMOBILIZED_POLICE_VEHICLES_UPPER,value));
    scoreValues->GetCareerCST(RAP_CTS_ROADBLOCK_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_ROADBLOCKS_DEPLOYED,value));
    scoreValues->GetCareerCST(RAP_CTS_SPIKE_STRIP_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,FE_TEXT_SPIKE_STRIPS_DEPLOYED,value));
    scoreValues->GetCareerCST(RAP_CTS_HELI_SPAWN,quantity,value);
    AddDatum(::new ("RapSheetCTSDatum", 0) RapSheetCTSDatum(quantity,FE_TEXT_HELICOPTERS_DEPLOYED_UPPER,value));
    RefreshHeader();
}

void RapSheetCTSArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetCTSDatum* costDatum=static_cast<RapSheetCTSDatum*>(datum);
    FEPrintf(pTimes,"%$d",costDatum->getNumTimes());
    FEngAssignStringLanguage(pItem,costDatum->getItemHash());
    FEPrintf(pValue,"%$d",costDatum->getTotalValue());
}

void uiRapSheetCTS::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    if (msg==FE_KEY_EXIT_COMPLETE) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetCTS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_BOUNTY,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_COST_TO_STATE,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_COST_TO_STATE),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    ArrayScrollerMenu::RefreshHeader();
}
