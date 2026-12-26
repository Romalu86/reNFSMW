#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetVD.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetVD::uiRapSheetVD(ScreenConstructorData* sd)
: ArrayScrollerMenu(sd,1,2,false)
{
    for (int i=0;i<GetWidth()*GetHeight();++i)
    {
        const char* currentPackageName=GetPackageName();
        const int row=i+1;
        unsigned int lookupHash=FEngHashString("CAR_%d",row);
        FEString* pCar=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("BOUNTY_%d",row);
        FEString* pBounty=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("FINES_%d",row);
        FEString* pFines=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("UNSERVED_%d",row);
        FEString* pUnserved=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("TO_DRIVE_%d",row);
        FEString* pToDrive=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("EVADED_%d",row);
        FEString* pEvaded=FEngLookupString(currentPackageName,lookupHash);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("BUSTED_%d",row);
        FEString* pBusted=FEngLookupString(currentPackageName,lookupHash);
        AddSlot(::new ("RapSheetVDArraySlot", 0) RapSheetVDArraySlot(pCar,pBounty,pFines,pUnserved,pToDrive,pEvaded,pBusted));
    }
    Setup();
}

void uiRapSheetVD::Setup()
{
    ClearData();
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    int numCars=0;
    for (int i=0;i<200;++i)
    {
        FECarRecord* fe_car=stable->GetCarByIndex(i);
        if (!fe_car->IsValid() || !fe_car->MatchesFilter(FE_CAR_CAREER_FILTER)) continue;
        FECareerRecord* record=stable->GetCareerRecordByHandle(fe_car->CareerHandle);
        if (!record) continue;
        unsigned int name_hash=fe_car->GetNameHash();
        unsigned int bounty=record->GetBounty();
        unsigned int fines=record->GetInfractions(true).GetFineValue();
        unsigned short unserved=stable->GetNumInfractionsOnCar(fe_car->Handle,true);
        unsigned int evaded=record->GetNumEvadedPursuits();
        unsigned int busted=record->GetNumBustedPursuits();
        unsigned int status_hash=record->TheImpoundData.IsImpounded()?FE_TEXT_VEHICLE_IMPOUNDED_UPPER:(busted?FE_TEXT_CONFIRMED_TO_DRIVE_UPPER:FE_TEXT_SUSPECTED_TO_DRIVE_UPPER);
        AddDatum(::new ("RapSheetVDDatum", 0) RapSheetVDDatum(name_hash,status_hash,bounty,fines,unserved,evaded,busted));
        ++numCars;
    }
    for (int i=numCars+1;i<=GetWidth()*GetHeight();++i)
    {
        const char* currentPackageName=GetPackageName();
        char* text=GetLocalizedString(FE_TEXT_NO_RECORD_LOWER);
        unsigned int lookupHash=FEngHashString("CAR_%d",i);
        FEPrintf(currentPackageName,lookupHash,text);
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("BOUNTY_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("FINES_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("UNSERVED_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("TO_DRIVE_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("EVADED_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
        currentPackageName=GetPackageName();
        lookupHash=FEngHashString("BUSTED_%d",i);
        FEPrintf(currentPackageName,lookupHash,"");
    }
    SetInitialPosition(0);
    RefreshHeader();
}

void RapSheetVDArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetVDDatum* vehicleDatum=static_cast<RapSheetVDDatum*>(datum);
    FEngAssignStringLanguage(pCar,vehicleDatum->getCarHash());
    FEPrintf(pBounty,GetLocalizedString(FE_TEXT_RAP_SHEET_VD_BOUNTY),vehicleDatum->getBounty());
    FEPrintf(pFines,GetLocalizedString(FE_TEXT_RAP_SHEET_VD_FINES_DUE),vehicleDatum->getFines());
    FEPrintf(pUnserved,GetLocalizedString(FE_TEXT_RAP_SHEET_VD_UNSERVED_INFRACTIONS),vehicleDatum->getUnserved());
    FEPrintf(pToDrive,"%s",GetLocalizedString(vehicleDatum->getStatusHash()));
    FEPrintf(pEvaded,GetLocalizedString(FE_TEXT_RAP_SHEET_VD_TIMES_EVADED),vehicleDatum->getEvaded());
    FEPrintf(pBusted,GetLocalizedString(FE_TEXT_RAP_SHEET_VD_TIMES_BUSTED),vehicleDatum->getBusted());
}

void uiRapSheetVD::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    if (msg==FE_KEY_EXIT_COMPLETE) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetVD::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTIONS_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_COUNT,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),stable->GetTotalBounty());
    unsigned int preferred=stable->GetPreferedCarName()?stable->GetPreferedCarName():FE_TEXT_NO_RECORD_LOWER;
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_BOUNTY,GetLocalizedString(FE_TEXT_PREFERRED_VEHICLE),GetLocalizedString(preferred));
    unsigned int previous=scores->GetPreviouslyPursuedCarNameHash()?scores->GetPreviouslyPursuedCarNameHash():FE_TEXT_NO_RECORD_LOWER;
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTION_FINES,GetLocalizedString(FE_TEXT_RECENT_VEHICLE),GetLocalizedString(previous));
    ArrayScrollerMenu::RefreshHeader();
}
