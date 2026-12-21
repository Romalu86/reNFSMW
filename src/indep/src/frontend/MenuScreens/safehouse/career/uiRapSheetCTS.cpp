#include "uiRapSheetCTS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

// PC 0052DA20; nine rows, each with a complete 32-byte slot.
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

// PC 0051E6E0. The native item order includes no helicopter-spike entry.
void uiRapSheetCTS::Setup()
{
    ClearData();
    int quantity=0;
    unsigned int value=0;
    HighScoresDatabase* scoreValues=FEDatabase->GetUserProfile(0)->GetHighScores();
    scoreValues->GetCareerCST(RAP_CTS_PROPERTY_DAMAGE,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0x3682A8CFu,value));
    scoreValues->GetCareerCST(RAP_CTS_TRAFFIC_CAR_HIT,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0x6DE4810Au,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_CAR_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0x89A9C941u,value));
    scoreValues->GetCareerCST(RAP_CTS_SUPPORT_VEHICLE_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0x443B615Fu,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_DAMAGED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0xD3AA88DAu,value));
    scoreValues->GetCareerCST(RAP_CTS_COP_DESTROYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0xBDB16FEAu,value));
    scoreValues->GetCareerCST(RAP_CTS_ROADBLOCK_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0xD320C6C3u,value));
    scoreValues->GetCareerCST(RAP_CTS_SPIKE_STRIP_DEPLOYED,quantity,value);
    AddDatum(::new (__FILE__,__LINE__) RapSheetCTSDatum(quantity,0xA83862AFu,value));
    scoreValues->GetCareerCST(RAP_CTS_HELI_SPAWN,quantity,value);
    AddDatum(::new ("RapSheetCTSDatum", 0) RapSheetCTSDatum(quantity,0x80E9CCB2u,value));
    RefreshHeader();
}

void RapSheetCTSArraySlot::Update(ArrayDatum* datum, bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if (!datum) return;
    RapSheetCTSDatum* d=static_cast<RapSheetCTSDatum*>(datum);
    FEPrintf(pTimes,"%$d",d->getNumTimes());
    FEngAssignStringLanguage(pItem,d->getItemHash());
    FEPrintf(pValue,"%$d",d->getTotalValue());
}

void uiRapSheetCTS::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    if (msg==0xE1FDE1D1u) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetCTS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0xE3DA78E7u,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPrintf(GetPackageName(),0xE3DA78E8u,GetLocalizedString(0x364E4525u),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),0x358672CCu,GetLocalizedString(0xA355FEDDu),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    ArrayScrollerMenu::RefreshHeader();
}
