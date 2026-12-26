#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuObjects.hpp"
#include "DebugCarCustomize.hpp"
#include "CustomizeManager.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include <new>
const char* GetCarSlotNameFromID(int id);
const char* GetCarPartNameFromID(int id);
static int gLookupCarSlotID;


int SortCarsByName(DebugCar* before,DebugCar* after)
{
    FEPlayerCarDB* stringTable=FEDatabase->GetPlayerCarStable(0);
    const char* before_name=stringTable->GetCarRecordByHandle(before->mHandle)->GetDebugName();
    return bStrCmp(before_name,stringTable->GetCarRecordByHandle(after->mHandle)->GetDebugName())<=0;
}

DebugCarCustomizeScreen::DebugCarCustomizeScreen(ScreenConstructorData* sd)
    : MenuScreen(sd),iFastScroll(1)
{


    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11));
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    for(int index=0;index<200;++index)
    {
        FECarRecord* car=stable->GetCarByIndex(index);
        if(car->Handle==FE_CAR_INVALID_HANDLE) continue;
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


DebugCarCustomizeScreen::~DebugCarCustomizeScreen()
{
    custom->Handle=FE_RECORD_INVALID_HANDLE_UINT;
}

DebugCarCustomizeScreen::DebugCarOption* DebugCarCustomizeScreen::FindElement(bTList<DebugCarOption>& list,int id)
{
    for (DebugCarOption* d=list.GetHead();d!=list.EndOfList();d=d->GetNext())
        if (d->GetValue()==id) return d;
    return 0;
}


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
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_NAME_LABEL),"CarName");
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_SLOT_LABEL),"LookupSlotID");
    FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
    const char* name=car?car->GetDebugName():"NULL";
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_NAME_VALUE),name);
    FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_SLOT_VALUE),CurrentLookupSlotID->GetString());
    if (CurrentInstallablePart!=InstallableParts.EndOfList() && car && car->IsCustomized()) {
        CarPart* selectedCarPart=static_cast<CarPart*>(CurrentInstallablePart->GetObject());
        CarTypeInfo* typeInfo=GetCarTypeInfoFromHash(selectedCarPart->GetCarTypeNameHash());
        FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_CARNAME),"%s",typeInfo->CarTypeName);
        const char* currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(FE_CUSTOM_PART_NAME),"%s",GetCarPartNameFromID(selectedCarPart->GetPartID()));
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(FE_KEY_PARTNAME),"%s",selectedCarPart->GetName());
        FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_MODELHASH),"0x%x",selectedCarPart->GetPartNameHash());
        int nodeNumber=InstallableParts.TraversebList(CurrentInstallablePart);
        currentPackageName=GetPackageName();
        FEPrintf(currentPackageName,static_cast<int>(FE_CUSTOM_PART_INFO),"Part Info (%d/%d)",nodeNumber,InstallableParts.CountElements());
    } else {
        FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_CARNAME),"----");
        FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_PART_NAME),"----");
        FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_PARTNAME),"----");
        FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_MODELHASH),"----");
        FEPrintf(GetPackageName(),static_cast<int>(FE_CUSTOM_PART_INFO),"Part Info (NONE)");
    }
}


void DebugCarCustomizeScreen::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1 ,unsigned int param2 )
{
    switch (msg) {
    case FE_MSG_PAD_BUTTON3: iFastScroll=10;break;
    case FE_MSG_PAD_BUTTON3_RELEASED: iFastScroll=1;break;
    case FE_MSG_PAD_BUTTON0:
        if (!InstallableParts.IsEmpty()) {
            gCarCustomizeManager.ResetToStockCarParts();
            NewPreviewPart();
        }
        break;
    case FE_MSG_PAD_BUTTON1: DumpPresetRide();break;
    case FE_MSG_PAD_LEFT:
        switch (pobj->NameHash) {
        case FE_CUSTOM_NAME_LABEL:
            {
                FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
                if (!wasCarCustomized) car->Customization=FE_RECORD_INVALID_HANDLE_UINT;
                for (int i=0;i<iFastScroll;++i) pDebugCar=FilteredCarsList.GetPrevCircular(pDebugCar);
                CurrentCarTypeNameHash=CarTypeNameHashes.GetPrevCircular(CurrentCarTypeNameHash);
                LoadCurrentCar();
                RebuildPartsList();
            }
            break;
        case FE_CUSTOM_SLOT_LABEL:
            for (int i=0;i<iFastScroll;++i) CurrentLookupSlotID=LookupCarSlotIDs.GetPrevCircular(CurrentLookupSlotID);
            RebuildPartsList();
            break;
        case FE_CUSTOM_PART_INFO:
            if (!InstallableParts.IsEmpty()) {
                for (int i=0;i<iFastScroll;++i) CurrentInstallablePart=InstallableParts.GetPrevCircular(CurrentInstallablePart);
                NewPreviewPart();
            }
            break;
        }
        Redraw();
        break;
    case FE_MSG_PAD_RIGHT:
        switch (pobj->NameHash) {
        case FE_CUSTOM_NAME_LABEL:
            {
                FECarRecord* car=FEDatabase->GetPlayerCarStable(0)->GetCarRecordByHandle(pDebugCar->mHandle);
                if (!wasCarCustomized) car->Customization=FE_RECORD_INVALID_HANDLE_UINT;
                for (int i=0;i<iFastScroll;++i) pDebugCar=FilteredCarsList.GetNextCircular(pDebugCar);
                CurrentCarTypeNameHash=CarTypeNameHashes.GetNextCircular(CurrentCarTypeNameHash);
                LoadCurrentCar();
                RebuildPartsList();
            }
            break;
        case FE_CUSTOM_SLOT_LABEL:
            for (int i=0;i<iFastScroll;++i) CurrentLookupSlotID=LookupCarSlotIDs.GetNextCircular(CurrentLookupSlotID);
            RebuildPartsList();
            break;
        case FE_CUSTOM_PART_INFO:
            if (!InstallableParts.IsEmpty()) {
                for (int i=0;i<iFastScroll;++i) CurrentInstallablePart=InstallableParts.GetNextCircular(CurrentInstallablePart);
                NewPreviewPart();
            }
            break;
        }
        Redraw();
        break;
    case FE_MSG_PAD_ACCEPT: InstallPreviewingPart();break;
    case FE_KEY_PAD_BACK:
        gCarCustomizeManager.RelinquishControl();
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        break;
    }
}
