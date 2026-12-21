#include "DebugCarCustomize.hpp"
#include "CustomizeManager.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include <new>

const char* GetCarSlotNameFromID(int id);
const char* GetCarPartNameFromID(int id);
// Original CPP-local name: PS2 33:01AB640C. Native009B9EB8 BSS word.
static int gLookupCarSlotID;

// PC007A74B0. The stable pointer is retained across both record/name queries.
int SortCarsByName(DebugCar* before,DebugCar* after)
{
    FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
    const char* before_name=stringTable->GetCarRecordByHandle(before->mHandle)->GetDebugName();
    return bStrCmp(before_name,stringTable->GetCarRecordByHandle(after->mHandle)->GetDebugName())<=0;
}

DebugCarCustomizeScreen::DebugCarCustomizeScreen(ScreenConstructorData* sd)
    : MenuScreen(sd),iFastScroll(1)
{
    static_assert(sizeof(DebugCarCustomizeScreen)==128,"Debug customization screen fields");
    static_assert(sizeof(DebugCar)==12,"Debug car list element fields");
    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11));
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    for(int index=0;index<200;++index)
    {
        FECarRecord* car=stable->GetCarByIndex(index);
        if(car->Handle==0xFFFFFFFFu) continue;
        void* storage=::operator new[](sizeof(DebugCar));
        DebugCar* entry=storage?::new(storage) DebugCar(car->Handle):0;
        FilteredCarsList.AddTail(entry);
    }
    FilteredCarsList.Sort(SortCarsByName);
    custom=stable->CreateNewCustomizationRecord();
    pDebugCar=FilteredCarsList.GetHead();
    LoadCurrentCar();
    BuildOptionsLists();
    RebuildPartsList();
    Redraw();
}

// PC007BE950. Member-list destruction then runs in reverse declaration order.
DebugCarCustomizeScreen::~DebugCarCustomizeScreen()
{
    custom->Handle=0xFFu;
}

DebugCarCustomizeScreen::DebugCarOption* DebugCarCustomizeScreen::FindElement(bTList<DebugCarOption>& list,int id)
{
    for (DebugCarOption* d=list.GetHead();d!=list.EndOfList();d=d->GetNext())
        if (d->GetValue()==id) return d;
    return 0;
}

// PC007B37A0. The PC iterates84 type records and139 slots.
void DebugCarCustomizeScreen::BuildOptionsLists()
{
    CarTypeNameHashes.AddTail(::new DebugCarOption("CARTYPENAME_ANY",0));
    for (int i=0;i<84;++i) {
        CarTypeInfo* typeInfo=&CarTypeInfoArray[i];
        if (typeInfo)
            CarTypeNameHashes.AddTail(::new (__FILE__,__LINE__) DebugCarOption(
                typeInfo->CarTypeName,static_cast<int>(typeInfo->CarTypeNameHash)));
    }
    CurrentCarTypeNameHash=CarTypeNameHashes.GetHead();
    for (int i=0;i<139;++i)
        LookupCarSlotIDs.AddTail(::new (__FILE__,__LINE__) DebugCarOption(GetCarSlotNameFromID(i),i));
    CurrentLookupSlotID=FindElement(LookupCarSlotIDs,gLookupCarSlotID);
    CarPartNameHashes.AddTail(::new ("DebugCarOption", 0) DebugCarOption("CARPARTNAME_ANY",0));
    CurrentPartNameHash=CarPartNameHashes.GetHead();
}

// PC007C3A50. The uncached car path performs the default Init and then typed Init.
void DebugCarCustomizeScreen::LoadCurrentCar()
{
    if (!pDebugCar) return;
    FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
    if (car->IsCustomized()) {
        wasCarCustomized=true;
    } else {
        wasCarCustomized=false;
        car->Customization=custom->Handle;
        RideInfo ride;
        ride.Init(car->GetType(),static_cast<CarRenderUsage>(0),0,0);
        ride.SetRandomPaint();
        ride.SetStockParts();
        custom->WriteRideIntoRecord(&ride);
    }
    gCarCustomizeManager.RelinquishControl();
    gCarCustomizeManager.TakeControl(static_cast<eCustomizeEntryPoint>(1),car);
}

// PC007BEA80. Keep the two query results whose values PC discards.
void DebugCarCustomizeScreen::RebuildPartsList()
{
    FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
    if (!car->IsCustomized()) return;
    while (!InstallableParts.IsEmpty()) InstallableParts.RemoveHead();
    CAR_SLOT_ID part_slot=static_cast<CAR_SLOT_ID>(CurrentLookupSlotID->GetValue());
    GetCarPartFromSlot(part_slot);
    bStringHash("CARPARTNAME_ANY");
    CarType car_type=car->GetType();
    CarPart* part=CarPartDB.NewGetFirstCarPart(car_type,static_cast<int>(part_slot),0,-1);
    while (part) {
        InstallableParts.AddTail(part);
        part=CarPartDB.NewGetNextCarPart(part,car_type,static_cast<int>(part_slot),0,-1);
    }
    CurrentInstallablePart=InstallableParts.GetHead();
    for (bPNode* node=InstallableParts.GetHead();node!=InstallableParts.EndOfList();node=node->GetNext()) {
        part=static_cast<CarPart*>(node->GetObject());
        FECustomizationRecord* installedRecord=FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(gCarCustomizeManager.GetTuningCar()->Customization);
        if (part==installedRecord->GetInstalledPart(const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType(),static_cast<int>(part_slot))) {
            CurrentInstallablePart=node;
            break;
        }
    }
    gCarCustomizeManager.ResetPreview();
    NewPreviewPart();
}

void DebugCarCustomizeScreen::NewPreviewPart()
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    if (stable->GetCarRecordByHandle(pDebugCar->mHandle)->IsCustomized()
        && !InstallableParts.IsEmpty()) {
        CarPart* selectedCarPart=static_cast<CarPart*>(CurrentInstallablePart->GetObject());
        GetCarTypeInfoFromHash(selectedCarPart->GetCarTypeNameHash());
        gCarCustomizeManager.PreviewPart(CurrentLookupSlotID->GetValue(),selectedCarPart);
    }
}

void DebugCarCustomizeScreen::InstallPreviewingPart()
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    if (stable->GetCarRecordByHandle(pDebugCar->mHandle)->IsCustomized()
        && !InstallableParts.IsEmpty()) {
        CarPart* selectedCarPart=static_cast<CarPart*>(CurrentInstallablePart->GetObject());
        GetCarTypeInfoFromHash(selectedCarPart->GetCarTypeNameHash());
        gCarCustomizeManager.InstallPart(CurrentLookupSlotID->GetValue(),selectedCarPart);
    }
}

void DebugCarCustomizeScreen::DumpPresetRide()
{
    FECarRecord* carRecord=const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar());
    RideInfo bla(carRecord->GetType(),0,0,0);
    gCarCustomizeManager.GetPreviewRecord()->WriteRecordIntoRide(&bla);
    bla.DumpForPreset(carRecord);
}

void DebugCarCustomizeScreen::Redraw()
{
    FEPrintf(GetPackageName(),static_cast<int>(0x036DB742u),"CarName");
    FEPrintf(GetPackageName(),static_cast<int>(0x036DB743u),"LookupSlotID");
    FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
    const char* name=car?car->GetDebugName():"NULL";
    FEPrintf(GetPackageName(),static_cast<int>(0x03E40712u),name);
    FEPrintf(GetPackageName(),static_cast<int>(0x03E40713u),CurrentLookupSlotID->GetString());
    if (CurrentInstallablePart!=InstallableParts.EndOfList() && car && car->IsCustomized()) {
        CarPart* selectedCarPart=static_cast<CarPart*>(CurrentInstallablePart->GetObject());
        CarTypeInfo* typeInfo=GetCarTypeInfoFromHash(selectedCarPart->GetCarTypeNameHash());
        FEPrintf(GetPackageName(),static_cast<int>(0xD6D32016u),"%s",typeInfo->CarTypeName);
        const char* currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0xEFFE7224u),"%s",GetCarPartNameFromID(selectedCarPart->GetPartID()));
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0xB1027477u),"%s",selectedCarPart->GetName());
        FEPrintf(GetPackageName(),static_cast<int>(0x06A81554u),"0x%x",selectedCarPart->GetPartNameHash());
        int nodeNumber=InstallableParts.TraversebList(CurrentInstallablePart);
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(0x036DB746u),"Part Info (%d/%d)",nodeNumber,InstallableParts.CountElements());
    } else {
        FEPrintf(GetPackageName(),static_cast<int>(0xD6D32016u),"----");
        FEPrintf(GetPackageName(),static_cast<int>(0xEFFE7224u),"----");
        FEPrintf(GetPackageName(),static_cast<int>(0xB1027477u),"----");
        FEPrintf(GetPackageName(),static_cast<int>(0x06A81554u),"----");
        FEPrintf(GetPackageName(),static_cast<int>(0x036DB746u),"Part Info (NONE)");
    }
}

// PC007C3B10. There is no base notification call in this native function.
void DebugCarCustomizeScreen::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1 ,unsigned int param2 )
{
    switch (msg) {
    case 0xC519BFC2u: iFastScroll=10;break;
    case 0xE086D2E6u: iFastScroll=1;break;
    case 0xC519BFBFu:
        if (!InstallableParts.IsEmpty()) {
            gCarCustomizeManager.ResetToStockCarParts();
            NewPreviewPart();
        }
        break;
    case 0xC519BFC0u: DumpPresetRide();break;
    case 0x9120409Eu:
        switch (pobj->NameHash) {
        case 0x036DB742u:
            {
                FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
                if (!wasCarCustomized) car->Customization=0xFFu;
                for (int i=0;i<iFastScroll;++i) pDebugCar=FilteredCarsList.GetPrevCircular(pDebugCar);
                CurrentCarTypeNameHash=CarTypeNameHashes.GetPrevCircular(CurrentCarTypeNameHash);
                LoadCurrentCar();
                RebuildPartsList();
            }
            break;
        case 0x036DB743u:
            for (int i=0;i<iFastScroll;++i) CurrentLookupSlotID=LookupCarSlotIDs.GetPrevCircular(CurrentLookupSlotID);
            RebuildPartsList();
            break;
        case 0x036DB746u:
            if (!InstallableParts.IsEmpty()) {
                for (int i=0;i<iFastScroll;++i) CurrentInstallablePart=InstallableParts.GetPrevCircular(CurrentInstallablePart);
                NewPreviewPart();
            }
            break;
        }
        Redraw();
        break;
    case 0xB5971BF1u:
        switch (pobj->NameHash) {
        case 0x036DB742u:
            {
                FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
                if (!wasCarCustomized) car->Customization=0xFFu;
                for (int i=0;i<iFastScroll;++i) pDebugCar=FilteredCarsList.GetNextCircular(pDebugCar);
                CurrentCarTypeNameHash=CarTypeNameHashes.GetNextCircular(CurrentCarTypeNameHash);
                LoadCurrentCar();
                RebuildPartsList();
            }
            break;
        case 0x036DB743u:
            for (int i=0;i<iFastScroll;++i) CurrentLookupSlotID=LookupCarSlotIDs.GetNextCircular(CurrentLookupSlotID);
            RebuildPartsList();
            break;
        case 0x036DB746u:
            if (!InstallableParts.IsEmpty()) {
                for (int i=0;i<iFastScroll;++i) CurrentInstallablePart=InstallableParts.GetNextCircular(CurrentInstallablePart);
                NewPreviewPart();
            }
            break;
        }
        Redraw();
        break;
    case 0x406415E3u: InstallPreviewingPart();break;
    case 0x911AB364u:
        gCarCustomizeManager.RelinquishControl();
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        break;
    }
}
