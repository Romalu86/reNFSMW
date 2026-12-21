#include "uiRapSheetVD.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

// PC 00546A50; native rows contain seven strings and complete48-byte slots.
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

// PC 0052D640. Native scans all200 car records before filling vacant rows.
void uiRapSheetVD::Setup()
{
    ClearData();
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    int numCars=0;
    for (int i=0;i<200;++i)
    {
        FECarRecord* fe_car=stable->GetCarByIndex(i);
        if (!fe_car->IsValid() || !fe_car->MatchesFilter(0x000F0002)) continue;
        FECareerRecord* record=stable->GetCareerRecordByHandle(fe_car->CareerHandle);
        if (!record) continue;
        unsigned int name_hash=fe_car->GetNameHash();
        unsigned int bounty=record->GetBounty();
        unsigned int fines=record->GetInfractions(true).GetFineValue();
        unsigned short unserved=stable->GetNumInfractionsOnCar(fe_car->Handle,true);
        unsigned int evaded=record->GetNumEvadedPursuits();
        unsigned int busted=record->GetNumBustedPursuits();
        unsigned int status_hash=record->TheImpoundData.IsImpounded()?0x35E4E01Fu:(busted?0x2089554Cu:0xD3EFE2E5u);
        AddDatum(::new ("RapSheetVDDatum", 0) RapSheetVDDatum(name_hash,status_hash,bounty,fines,unserved,evaded,busted));
        ++numCars;
    }
    for (int i=numCars+1;i<=GetWidth()*GetHeight();++i)
    {
        const char* currentPackageName=GetPackageName();
        char* text=GetLocalizedString(0x73AF0386u);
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
    RapSheetVDDatum* d=static_cast<RapSheetVDDatum*>(datum);
    FEngAssignStringLanguage(pCar,d->getCarHash());
    FEPrintf(pBounty,GetLocalizedString(0xDFC1111Bu),d->getBounty());
    FEPrintf(pFines,GetLocalizedString(0x092D727Eu),d->getFines());
    FEPrintf(pUnserved,GetLocalizedString(0x71DAD325u),d->getUnserved());
    FEPrintf(pToDrive,"%s",GetLocalizedString(d->getStatusHash()));
    FEPrintf(pEvaded,GetLocalizedString(0x49F29E04u),d->getEvaded());
    FEPrintf(pBusted,GetLocalizedString(0x42EB2E82u),d->getBusted());
}

void uiRapSheetVD::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    if (msg==0xE1FDE1D1u) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetVD::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0x1FFFB988u,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPrintf(GetPackageName(),0x1FFFB989u,GetLocalizedString(0x364E4525u),stable->GetTotalBounty());
    unsigned int preferred=stable->GetPreferedCarName()?stable->GetPreferedCarName():0x73AF0386u;
    FEPrintf(GetPackageName(),0x1FFFB98Au,GetLocalizedString(0xFBAF89DFu),GetLocalizedString(preferred));
    unsigned int previous=scores->GetPreviouslyPursuedCarNameHash()?scores->GetPreviouslyPursuedCarNameHash():0x73AF0386u;
    FEPrintf(GetPackageName(),0x1FFFB98Bu,GetLocalizedString(0x074A86E1u),GetLocalizedString(previous));
    ArrayScrollerMenu::RefreshHeader();
}
