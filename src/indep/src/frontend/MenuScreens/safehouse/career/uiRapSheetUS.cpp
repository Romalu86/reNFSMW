#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetUS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetUS::uiRapSheetUS(ScreenConstructorData* sd)
: ArrayScrollerMenu(sd,1,8,false),view_unserved(true)
{
    for (int i=1;i<=GetWidth()*GetHeight();++i)
    {
        const char* currentPackageName=GetPackageName();
        unsigned int lookupHash=FEngHashString("INFRACTION_TYPE_%d",i);
        FEString* pItemName=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("UNSERVED_QTY_%d",i);
        FEString* pUnserved=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("TOTAL_QTY_%d",i);
        FEString* pTotal=FEngLookupString(currentPackageName,lookupHash);
        AddSlot(::new ("RapSheetUSArraySlot", 0) RapSheetUSArraySlot(pItemName,pItemName,pUnserved,pTotal));
    }
    Setup();
}


void uiRapSheetUS::Setup()
{
    ClearData();
    FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
    unsigned short unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Speeding,view_unserved);
    unsigned short total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Speeding,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_SPEEDING_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Racing,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Racing,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_EXCESSIVE_SPEEDING_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Reckless,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Reckless,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_RECKLESS_DRIVING_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Assault,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Assault,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_RAMMING_A_POLICE_VEHICLE_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_HitAndRun,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_HitAndRun,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_HIT_AND_RUN_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Damage,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Damage,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_RAP_SHEET_US_DAMAGE_TO_PROPERTY_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Resist,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Resist,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(FE_TEXT_RESISTING_ARREST_UPPER,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_OffRoad,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_OffRoad,!view_unserved));
    AddDatum(::new ("RapSheetUSDatum", 0) RapSheetUSDatum(FE_TEXT_DRIVING_OFF_ROADWAY_UPPER,unserved,total));
    FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_INFRACTIONS_TITLE,view_unserved?FE_TEXT_UNSERVED_UPPER:FE_TEXT_SERVED_UPPER);
    RefreshHeader();
}

void RapSheetUSArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetUSDatum* infractionDatum=static_cast<RapSheetUSDatum*>(datum);
    FEngAssignStringLanguage(pItemName,infractionDatum->getItemName());
    FEPrintf(pUnserved,"%$d",infractionDatum->getNumUnserved());
    FEPrintf(pTotal,"%$d",infractionDatum->getTotalUnserved());
}

void uiRapSheetUS::ToggleView()
{
    view_unserved=!view_unserved; Setup();
}

void uiRapSheetUS::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg)
    {
    case FE_MSG_PAD_BUTTON5:
        ToggleView();
        break;
    case FE_KEY_EXIT_COMPLETE:
        cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
        break;
    }
}

void uiRapSheetUS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTIONS_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    unsigned int value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_COUNT,GetLocalizedString(view_unserved?FE_TEXT_RAP_SHEET_US_UNSERVED_INFRACTIONS:FE_TEXT_SERVED_INFRACTIONS),value);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_BOUNTY,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),stable->GetTotalBounty());
    value=stable->GetTotalFines(view_unserved);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_FINES,GetLocalizedString(view_unserved?FE_TEXT_RAP_SHEET_US_FINES_DUE:FE_TEXT_RAP_SHEET_US_FINES_PAID),value);
    value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTIONS_SECONDARY,GetLocalizedString(view_unserved?FE_TEXT_RAP_SHEET_US_SERVED_INFRACTIONS:FE_TEXT_RAP_SHEET_US_UNSERVED_INFRACTIONS_VARIANT),value);
    value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTIONS_TERTIARY,GetLocalizedString(view_unserved?FE_TEXT_RAP_SHEET_US_SERVED_INFRACTIONS:FE_TEXT_RAP_SHEET_US_UNSERVED_INFRACTIONS_VARIANT),value);
    ArrayScrollerMenu::RefreshHeader();
}
