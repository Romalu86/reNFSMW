#include "uiRapSheetUS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

// PC 005466D0; the native view flag follows the complete224-byte base.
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

// PC 0052CF40. Both counts and their sum are narrowed to16 bits by native code.
void uiRapSheetUS::Setup()
{
    ClearData();
    FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
    unsigned short unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Speeding,view_unserved);
    unsigned short total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Speeding,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0x676B575Cu,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Racing,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Racing,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0x81705AC5u,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Reckless,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Reckless,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0x0E9D1CB6u,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Assault,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Assault,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0x1536B1FAu,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_HitAndRun,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_HitAndRun,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0xAAF89AB3u,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Damage,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Damage,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0x706C0F0Du,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_Resist,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_Resist,!view_unserved));
    AddDatum(::new (__FILE__,__LINE__) RapSheetUSDatum(0xAD524B30u,unserved,total));
    unserved=stringTable->GetNumInfraction(GInfractionManager::kInfraction_OffRoad,view_unserved);
    total=static_cast<unsigned short>(unserved+stringTable->GetNumInfraction(GInfractionManager::kInfraction_OffRoad,!view_unserved));
    AddDatum(::new ("RapSheetUSDatum", 0) RapSheetUSDatum(0xF9748B0Bu,unserved,total));
    FEngSetLanguageHash(GetPackageName(),0x9D974DF3u,view_unserved?0xC225D554u:0x6A1151D1u);
    RefreshHeader();
}

void RapSheetUSArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetUSDatum* d=static_cast<RapSheetUSDatum*>(datum);
    FEngAssignStringLanguage(pItemName,d->getItemName());
    FEPrintf(pUnserved,"%$d",d->getNumUnserved());
    FEPrintf(pTotal,"%$d",d->getTotalUnserved());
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
    case 0xC519BFC4u:
        ToggleView();
        break;
    case 0xE1FDE1D1u:
        cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
        break;
    }
}

void uiRapSheetUS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0x1FFFB988u,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    unsigned int value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),0x1FFFB989u,GetLocalizedString(view_unserved?0xBDFE114Cu:0xAD0B7F09u),value);
    FEPrintf(GetPackageName(),0x1FFFB98Au,GetLocalizedString(0x364E4525u),stable->GetTotalBounty());
    value=stable->GetTotalFines(view_unserved);
    FEPrintf(GetPackageName(),0x1FFFB98Bu,GetLocalizedString(view_unserved?0x1FF24DD3u:0x1E424873u),value);
    value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),0x2ECAFA80u,GetLocalizedString(view_unserved?0x8422B22Au:0x3177BB0Du),value);
    value=stable->GetTotalNumInfractions(view_unserved);
    FEPrintf(GetPackageName(),0xBBE88932u,GetLocalizedString(view_unserved?0x8422B22Au:0x3177BB0Du),value);
    ArrayScrollerMenu::RefreshHeader();
}
