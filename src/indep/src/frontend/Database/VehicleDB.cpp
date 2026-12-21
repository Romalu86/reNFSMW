#include "../../generated/attribsys/classes/presetride.h"
#include "FEDatabase.hpp"
float g_fImpoundPercentageOfOriginalCost = 0.25f;
// Original localization free-function declaration.
bool DoesStringExist(unsigned int hash);
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../feng/FEList.h"
#include "../../ecstasy/Texture.hpp"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../generated/attribsys/classes/frontend.h"
#include "../../generated/attribsys/classes/ecar.h"
#include "../../generated/attribsys/classes/camerainfo.h"
#include "../../Interfaces/simentities/IPlayer.h"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../Generated/attribsys/classes/infractions.h"
#include "../../Generated/attribsys/classes/fecooling.h"
#include "../../../bware/inc/bware.hpp"
#include <cstring>
#include "../database/VehicleDB.hpp"

FECarRecord* FEPlayerCarDB::AwardRivalCar(unsigned int presetHash)
{
    if (presetHash==0x03A94520u)
        FEDatabase->GetCareerSettings()->SpecialFlags|=0x100000u;
    PresetCar* preset=FindFEPresetCar(presetHash);
    FECarRecord* source=GetCarRecordByHandle(presetHash);
    if (!source) CreateNewPresetCar(preset->PresetName);
    FECarRecord* car=CreateNewCareerCar(source->Handle);
    car->FilterBits|=0x40u;
    FECustomizationRecord* customization=GetCustomizationRecordByHandle(car->Customization);
    RideInfo ride;
    ride.Init(static_cast<CarType>(-1),static_cast<CarRenderUsage>(0),0,0);
    ride.FillWithPreset(FEHashUpper(preset->PresetName));
    customization->WriteRideIntoRecord(&ride);
    Attrib::Gen::presetride settings(Attrib::StringToLowerCaseKey(preset->PresetName),0,0);
    if (settings.IsValid() && customization)
    {
        Attrib::Gen::pvehicle vehicle(car->VehicleKey,0,0);
        if (Physics::Upgrades::ApplyPreset(vehicle,settings))
            Physics::Upgrades::GetPackage(vehicle,*customization->GetInstalledPhysics());
    }
    return car;
}

bool IsPlayerCameraSelectable(POVTypes cameraType)
{
    Attrib::Gen::ecar model(0xEEC2271Au, 0, 0);
    const IPlayer::List& players = IPlayer::GetList(PLAYER_LOCAL);
    if (players.size() && players.front())
        (void)players.front()->GetSimable();
    model.ChangeWithDefault(0);
    Attrib::Gen::camerainfo camera(0xEEC2271Au, 0, 0);
    switch (static_cast<int>(cameraType))
    {
    case 0: camera.Change(model.CameraInfo_Bumper()); break;
    case 1: camera.Change(model.CameraInfo_Hood()); break;
    case 2: camera.Change(model.CameraInfo_Close()); break;
    case 3: camera.Change(model.CameraInfo_Far()); break;
    case 4: camera.Change(model.CameraInfo_SuperFar()); break;
    case 5: camera.Change(model.CameraInfo_Drift()); break;
    case 6: camera.Change(model.CameraInfo_Pursuit()); break;
    default: camera.Change(Attrib::FindCollection(Attrib::Gen::camerainfo::ClassKey(), 0xEEC2271Au)); break;
    }
    return camera.SELECTABLE(static_cast<int>(eGetCurrentViewMode()) == 3 ? 1u : 0u);
}

// Original automatic lifetime: native007AFCBF..007AFCDF initializes only
// UnservedInfractions/ServedInfractions through their existing default ctors.
// Default() is a separate reset and is deliberately not called here.
FECareerRecord::FECareerRecord() {}

// PC 0056F410 | PS2 __17FEInfractionsDataUi
FEInfractionsData::FEInfractionsData(unsigned int mask)
{
    std::memset(this, 0, sizeof(*this));
    if (mask & 8u) ++Assault;
    if (mask & 32u) ++Damage;
    if (mask & 16u) ++HitAndRun;
    if (mask & 128u) ++OffRoad;
    if (mask & 2u) ++Racing;
    if (mask & 4u) ++Reckless;
    if (mask & 64u) ++Resist;
    if (mask & 1u) ++Speeding;
}


// PC 0056F4C0 | PS2 __apl__17FEInfractionsDataRC17FEInfractionsData
void FEInfractionsData::operator+=(const FEInfractionsData& other)
{
    Speeding = static_cast<unsigned short>(Speeding + other.Speeding);
    Racing = static_cast<unsigned short>(Racing + other.Racing);
    Reckless = static_cast<unsigned short>(Reckless + other.Reckless);
    Assault = static_cast<unsigned short>(Assault + other.Assault);
    HitAndRun = static_cast<unsigned short>(HitAndRun + other.HitAndRun);
    Damage = static_cast<unsigned short>(Damage + other.Damage);
    Resist = static_cast<unsigned short>(Resist + other.Resist);
    OffRoad = static_cast<unsigned short>(OffRoad + other.OffRoad);
}

// PC 0056F510 | PS2 GetValue__C17FEInfractionsDataQ218GInfractionManager14InfractionType
unsigned short FEInfractionsData::GetValue(GInfractionManager::InfractionType type) const
{
    switch (type)
    {
    case GInfractionManager::kInfraction_Speeding: return Speeding;
    case GInfractionManager::kInfraction_Racing: return Racing;
    case GInfractionManager::kInfraction_Reckless: return Reckless;
    case GInfractionManager::kInfraction_Assault: return Assault;
    case GInfractionManager::kInfraction_HitAndRun: return HitAndRun;
    case GInfractionManager::kInfraction_Damage: return Damage;
    case GInfractionManager::kInfraction_Resist: return Resist;
    case GInfractionManager::kInfraction_OffRoad: return OffRoad;
    default: return 0;
    }
}

// PC 0056F610 | PS2 Default__13FEImpoundData
void FEImpoundData::Default()
{ MaxBusted = 3; TimesBusted = 0; ImpoundedState = 0; DaysBeforeRelease = 0; EvadeCount = 0; Pad2 = 0; Pad1 = 0; }

// PC 0056F630 | PS2 BecomeImpounded__13FEImpoundDataQ213FEImpoundData15eImpoundReasons
void FEImpoundData::BecomeImpounded(eImpoundReasons reason)
{ ImpoundedState = static_cast<signed char>(reason); TimesBusted = static_cast<signed char>(MaxBusted); DaysBeforeRelease = 5; }

// PC 0056F650 | PS2 NotifyPlayerPaidToRelease__13FEImpoundData
void FEImpoundData::NotifyPlayerPaidToRelease()
{ TimesBusted = 0; ImpoundedState = 0; DaysBeforeRelease = 0; }

// PC 0056F660 | PS2 NotifyPlayerUsedMarkerToRelease__13FEImpoundData
void FEImpoundData::NotifyPlayerUsedMarkerToRelease()
{ TimesBusted = 0; ImpoundedState = 0; DaysBeforeRelease = 0; }

// PC 0056F670 | PS2 NotifyWin__13FEImpoundData
bool FEImpoundData::NotifyWin()
{
    if (ImpoundedState)
    {
        if (DaysBeforeRelease > 0) --DaysBeforeRelease;
        if (DaysBeforeRelease == 0 && ImpoundedState != IMPOUND_RELEASED)
        { ImpoundedState = IMPOUND_RELEASED; return true; }
    }
    return false;
}


// PC 0056F6C0 | PS2 NotifyEvade__13FEImpoundData
bool FEImpoundData::NotifyEvade()
{
    if (!ImpoundedState)
    {
        ++EvadeCount;
        if (EvadeCount > 2) { --TimesBusted; EvadeCount = 0; }
        if (TimesBusted < 0) TimesBusted = 0;
    }
    if (ImpoundedState)
    {
        if (DaysBeforeRelease > 0) --DaysBeforeRelease;
        if (DaysBeforeRelease == 0 && ImpoundedState != IMPOUND_RELEASED)
        { ImpoundedState = IMPOUND_RELEASED; return true; }
    }
    return false;
}

// PC 0056F750 | PS2 Default__14FECareerRecord
void FECareerRecord::Default()
{
    Handle = 0xFF;
    TheImpoundData.Default();
    VehicleHeat = 0.0f;
    Bounty = 0;
    NumEvadedPursuits = 0;
    NumBustedPursuits = 0;
    UnservedInfractions = FEInfractionsData();
    ServedInfractions = FEInfractionsData();
}

// PC 0056F7A0 | PS2 SetVehicleHeat__14FECareerRecordf
void FECareerRecord::SetVehicleHeat(float heat)
{ VehicleHeat = heat; }

// PC 0056F7B0 | PS2 GetVehicleHeat__14FECareerRecord
float FECareerRecord::GetVehicleHeat()
{ return VehicleHeat; }

// PC 0056F7C0 | PS2 CommitPursuitCarData__14FECareerRecordUiUib
void FECareerRecord::CommitPursuitCarData(unsigned int infractions, unsigned int bounty, bool evaded)
{
    UnservedInfractions += FEInfractionsData(infractions);
    if (evaded) { Bounty += bounty; ++NumEvadedPursuits; }
    else ++NumBustedPursuits;
}

// PC 0056F840 | PS2 WaiveIncractions__14FECareerRecordUi
void FECareerRecord::WaiveIncractions(unsigned int mask)
{
    if (mask & 8u) --UnservedInfractions.Assault;
    if (mask & 32u) --UnservedInfractions.Damage;
    if (mask & 16u) --UnservedInfractions.HitAndRun;
    if (mask & 128u) --UnservedInfractions.OffRoad;
    if (mask & 2u) --UnservedInfractions.Racing;
    if (mask & 4u) --UnservedInfractions.Reckless;
    if (mask & 64u) --UnservedInfractions.Resist;
    if (mask & 1u) --UnservedInfractions.Speeding;
    --NumBustedPursuits;
}

// PC 0056F890 | PS2 ServeAllIncractions__14FECareerRecord
void FECareerRecord::ServeAllIncractions()
{
    ServedInfractions += UnservedInfractions;
    UnservedInfractions = FEInfractionsData();
}

// PC 0056F8F0 | PS2 GetNumInfraction__C14FECareerRecordQ218GInfractionManager14InfractionTypeb
unsigned int FECareerRecord::GetNumInfraction(GInfractionManager::InfractionType type, bool unserved) const
{
    return (unserved ? UnservedInfractions : ServedInfractions).GetValue(type);
}


// PC 0056F160 | PS2 __as__11FECarRecordRC11FECarRecord
FECarRecord& FECarRecord::operator=(const FECarRecord& other)
{ FEKey = other.FEKey; VehicleKey = other.VehicleKey; FilterBits = other.FilterBits; return *this; }

// PC 0056F180 | PS2 MatchesFilter__11FECarRecordi
bool FECarRecord::MatchesFilter(int filter)
{ unsigned int match = FilterBits & static_cast<unsigned int>(filter); return (match & 0xFFFF0000u) != 0 && (match & 0xFFFFu) != 0; }

// PC 0056F1B0 | PS2 Default__21FECustomizationRecord
void FECustomizationRecord::Default()
{
    std::memset(InstalledPartIndices, 0xFF, sizeof(InstalledPartIndices));
    InstalledPhysics.Default();
    for (int i=0; i<3; ++i) Tunings[i].Default();
    ActiveTuning = CTT_SETTING_1;
    Preset = 0;
}

// PC 00581C20 | PS2 __21FECustomizationRecord
FECustomizationRecord::FECustomizationRecord()
: Handle(0xFF) { Default(); }

// PC 0056F210 | PS2 WriteRecordIntoPhysics__C21FECustomizationRecordRQ36Attrib3Gen8pvehicle
bool FECustomizationRecord::WriteRecordIntoPhysics(Attrib::Gen::pvehicle& vehicle) const
{ if (Physics::Upgrades::SetPackage(vehicle, InstalledPhysics)) return true; return false; }

// PC 0056F230 | PS2 WritePhysicsIntoRecord__21FECustomizationRecordRCQ36Attrib3Gen8pvehicle
void FECustomizationRecord::WritePhysicsIntoRecord(const Attrib::Gen::pvehicle& vehicle)
{ Physics::Upgrades::GetPackage(vehicle, InstalledPhysics); }

// PC 0056F250 | PS2 GetInstalledPart__C21FECustomizationRecord7CarTypei
CarPart* FECustomizationRecord::GetInstalledPart(CarType type , int slot) const
{ return CarPartDB.GetCarPartByIndex(InstalledPartIndices[slot]); }

// PC 0056F270 | PS2 SetInstalledPart__21FECustomizationRecordiP7CarPart
void FECustomizationRecord::SetInstalledPart(int slot, CarPart* part)
{
    if (part)
    {
        CarPartDB.GetPartIndex(part);
        InstalledPartIndices[slot] = static_cast<short>(CarPartDB.GetPartIndex(part));
    }
    else InstalledPartIndices[slot] = -1;
}

// PC 0056F2B0 | PS2 WriteRecordIntoRide__C21FECustomizationRecordP8RideInfo
void FECustomizationRecord::WriteRecordIntoRide(RideInfo* ride) const
{
    for (int slot = 0; slot < 139; ++slot)
        ride->SetPart(slot, CarPartDB.GetCarPartByIndex(InstalledPartIndices[slot]), true);
}

// PC 0056F2F0 | PS2 WriteRideIntoRecord__21FECustomizationRecordPC8RideInfo
void FECustomizationRecord::WriteRideIntoRecord(const RideInfo* ride)
{
    for (int slot = 0; slot < 139; ++slot)
    {
        CarPart* part = ride->GetPart(slot);
        if (part)
        {
            CarPartDB.GetPartIndex(part);
            InstalledPartIndices[slot] = static_cast<short>(CarPartDB.GetPartIndex(part));
        }
        else InstalledPartIndices[slot] = -1;
    }
}

// PC 0056F340 | PS2 BecomePreset__21FECustomizationRecordP9PresetCar
void FECustomizationRecord::BecomePreset(PresetCar* preset)
{
    Default();
    CarType type = CarPartDB.GetCarType(bStringHash(preset->CarTypeName));
    for (int slot = 0; slot < 139; ++slot)
    {
        unsigned int hash = static_cast<unsigned int>(preset->PartNameHashes[slot]);
        if (hash != 1 && hash != 0)
        {
            CarPart* part = CarPartDB.NewGetCarPart(type, slot, hash, 0, -1);
            InstalledPartIndices[slot] = static_cast<short>(CarPartDB.GetPartIndex(part));
        }
    }
    Preset = static_cast<int>(bStringHashUpper(preset->PresetName));
}

// PC 0056ECC0 | PS2 GetCarRecordByHandle__13FEPlayerCarDBUi
FECarRecord* FEPlayerCarDB::GetCarRecordByHandle(unsigned int handle)
{
    for (int i = 0; i < 200; ++i)
        if (CarTable[i].Handle == handle) return &CarTable[i];
    return 0;
}

// PC 0056ECF0 | PS2 GetCarByIndex__13FEPlayerCarDBi
FECarRecord* FEPlayerCarDB::GetCarByIndex(int index)
{ return index < 200 ? &CarTable[index] : 0; }

// PC 0056ED10 | PS2 CanCreateNewCarRecord__13FEPlayerCarDB
bool FEPlayerCarDB::CanCreateNewCarRecord()
{ for (int i = 0; i < 200; ++i) if (CarTable[i].Handle == 0xFFFFFFFFu) return true; return false; }

// PC 0056ED30 | PS2 CanCreateNewCustomizationRecord__13FEPlayerCarDB
bool FEPlayerCarDB::CanCreateNewCustomizationRecord()
{ for (int i = 0; i < 75; ++i) if (Customizations[i].Handle == 0xFF) return true; return false; }

// PC 0056F100 | PS2 GetCustomizationRecordByHandle__13FEPlayerCarDBUc
FECustomizationRecord* FEPlayerCarDB::GetCustomizationRecordByHandle(unsigned char handle)
{
    if (handle > 75) return 0;
    return &Customizations[handle];
}

// PC 0056F120 | PS2 GetCareerRecordByHandle__13FEPlayerCarDBUc
FECareerRecord* FEPlayerCarDB::GetCareerRecordByHandle(unsigned char handle)
{ if (handle <= 25 && CareerRecords[handle].Handle != 0xFF) return &CareerRecords[handle]; return 0; }

// PC 00590380 | PS2 CreateNewCarRecord__13FEPlayerCarDB
FECarRecord* FEPlayerCarDB::CreateNewCarRecord()
{ for (int i = 0; i < 200; ++i) if (CarTable[i].Handle == 0xFFFFFFFFu) { CarTable[i].Default(); CarTable[i].Handle = i; return &CarTable[i]; } return 0; }

// PC 00580CD0 | PS2 CreateNewCustomizationRecord__13FEPlayerCarDB
FECustomizationRecord* FEPlayerCarDB::CreateNewCustomizationRecord()
{ for (int i = 0; i < 75; ++i) if (Customizations[i].Handle == 0xFF) { Customizations[i].Default(); Customizations[i].Handle = static_cast<unsigned char>(i); return &Customizations[i]; } return 0; }

// PC 00580D60 | PS2 CreateNewCareerRecord__13FEPlayerCarDB
FECareerRecord* FEPlayerCarDB::CreateNewCareerRecord()
{ for (int i = 0; i < 25; ++i) if (CareerRecords[i].Handle == 0xFF) { CareerRecords[i].Default(); CareerRecords[i].Handle = static_cast<unsigned char>(i); return &CareerRecords[i]; } return 0; }

// PC 0056EFB0 | PS2 DeleteAllCars__13FEPlayerCarDB
void FEPlayerCarDB::DeleteAllCars()
{ for (int i = 0; i < 200; ++i) CarTable[i].Handle = 0xFFFFFFFFu; }

// PC 0056EFD0 | PS2 DeleteAllCustomizations__13FEPlayerCarDB
void FEPlayerCarDB::DeleteAllCustomizations()
{ for (int i = 0; i < 75; ++i) Customizations[i].Handle = 0xFF; }

// PC 0056EFF0 | PS2 DeleteAllCareerRecords__13FEPlayerCarDB
void FEPlayerCarDB::DeleteAllCareerRecords()
{ for (int i = 0; i < 25; ++i) CareerRecords[i].Handle = 0xFF; }



// PC 0056F0B0 | PS2 GetSaveBufferSize__13FEPlayerCarDB
int FEPlayerCarDB::GetSaveBufferSize()
{ return sizeof(*this); }

// PC 005812C0 | PS2 GetNumCars__13FEPlayerCarDBUi
int FEPlayerCarDB::GetNumCars(unsigned int filter)
{
    int numCars = 0;
    for (int i = 0; i < 200; ++i)
    {
        FECarRecord& car = CarTable[i];
        if (car.Handle == 0xFFFFFFFFu) continue;
        if (car.MatchesFilter(static_cast<int>(filter))) ++numCars;
    }
    return numCars;
}

// PC 005811A0 | PS2 GetNumAvailableCareerCars__13FEPlayerCarDB
int FEPlayerCarDB::GetNumAvailableCareerCars()
{
    int count = 0;
    for (int i = 0; i < 200; ++i)
        if (CarTable[i].Handle != 0xFFFFFFFFu && CarTable[i].CareerHandle != 0xFF)
            if (GetCareerRecordByHandle(CarTable[i].CareerHandle)->TheImpoundData.ImpoundedState == 0) ++count;
    return count;
}

// PC 005906F0 | PS2 GetNumQuickRaceCars__13FEPlayerCarDB
int FEPlayerCarDB::GetNumQuickRaceCars()
{ return GetNumCars(0x000F0004u); }


// PC 00590D00 | PS2 DeleteCustomCar__13FEPlayerCarDBUi
void FEPlayerCarDB::DeleteCustomCar(unsigned int handle)
{ DeleteCar(handle, 4, false); }

// PC 00590D20 | PS2 DeleteCareerCar__13FEPlayerCarDBUib
void FEPlayerCarDB::DeleteCareerCar(unsigned int handle, bool wasSold)
{ DeleteCar(handle, 2, wasSold); }

// PC 00581470 | PS2 SetCarToPreset__13FEPlayerCarDBUiP9PresetCar
void FEPlayerCarDB::SetCarToPreset(unsigned int handle, PresetCar* preset)
{
    FECarRecord* car = GetCarRecordByHandle(handle);
    car->FEKey = static_cast<unsigned int>(preset->FEKey);
    car->VehicleKey = static_cast<unsigned int>(preset->VehicleKey);
    car->FilterBits = preset->FilterBits;
    FECustomizationRecord* custom = GetCustomizationRecordByHandle(car->Customization);
    if (custom) custom->BecomePreset(preset);
}

// PC 005814E0 | PS2 WriteRecordIntoPhysics__13FEPlayerCarDBUiRQ36Attrib3Gen8pvehicle
bool FEPlayerCarDB::WriteRecordIntoPhysics(unsigned int handle, Attrib::Gen::pvehicle& vehicle)
{
    FECarRecord* car = GetCarRecordByHandle(handle);
    if (!car) return false;
    FECustomizationRecord* custom = GetCustomizationRecordByHandle(car->Customization);
    if (!custom) return false;
    return custom->WriteRecordIntoPhysics(vehicle);
}

// PC 00580F40 | PS2 ForAllCareerRecordsSum__13FEPlayerCarDBRCQ213FEPlayerCarDB10MyCallback
unsigned int FEPlayerCarDB::ForAllCareerRecordsSum(const MyCallback& callback)
{
    unsigned int sum = 0;
    for (int i = 0; i < 200; ++i)
    {
        FECarRecord* car = GetCarByIndex(i);
        if (car->IsValid() && car->MatchesFilter(0x000F0002))
        {
            FECareerRecord* record = GetCareerRecordByHandle(car->CareerHandle);
            if (record) sum += callback.Callback(*record);
        }
    }
    return sum;
}

// PC 00580FD0 | PS2 BackupSoldCarHistory__13FEPlayerCarDBUc
void FEPlayerCarDB::BackupSoldCarHistory(unsigned char handle)
{
    FECareerRecord* record = GetCareerRecordByHandle(handle);
    if (!record) return;
    SoldHistoryBounty += record->GetBounty();
    SoldHistoryNumEvadedPursuits = static_cast<unsigned short>(SoldHistoryNumEvadedPursuits + record->GetNumEvadedPursuits());
    SoldHistoryNumBustedPursuits = static_cast<unsigned short>(SoldHistoryNumBustedPursuits + record->GetNumBustedPursuits());
    SoldHistoryUnservedInfractions += record->GetInfractions(true);
    SoldHistoryServedInfractions += record->GetInfractions(false);
}

// PC 00581370 | PS2 DeleteCar__13FEPlayerCarDBUiUib
bool FEPlayerCarDB::DeleteCar(unsigned int handle, unsigned int filter, bool wasSold)
{
    FECarRecord* car = GetCarRecordByHandle(handle);
    if (!car || !car->IsValid() || !(car->FilterBits & filter)) return false;
    if (wasSold) BackupSoldCarHistory(car->CareerHandle);
    car->Handle = 0xFFFFFFFFu;
    if (car->Customization != 0xFF) GetCustomizationRecordByHandle(car->Customization)->Handle = 0xFF;
    if (car->CareerHandle != 0xFF) GetCareerRecordByHandle(car->CareerHandle)->Handle = 0xFF;
    return true;
}

// PC 00580EA0 | PS2 GetNumInfractionsOnCar__13FEPlayerCarDBUib
unsigned short FEPlayerCarDB::GetNumInfractionsOnCar(unsigned int handle, bool unserved)
{
    FECarRecord* car = GetCarRecordByHandle(handle);
    FECareerRecord* record = GetCareerRecordByHandle(car->CareerHandle);
    if (record)
    {
        const FEInfractionsData& data = record->GetInfractions(unserved);
        return data.NumInfractions();
    }
    return 0;
}

// PC 00590500 | PS2 GetTotalBounty__13FEPlayerCarDB
unsigned int FEPlayerCarDB::GetTotalBounty()
{
    class Bounty : public MyCallback
    {
    public:
        unsigned int Callback(const FECareerRecord& record) const  { return record.GetBounty(); }
    } callback;
    return ForAllCareerRecordsSum(callback) + SoldHistoryBounty;
}

// PC 00590550 | PS2 GetTotalEvadedPursuits__13FEPlayerCarDB
unsigned int FEPlayerCarDB::GetTotalEvadedPursuits()
{
    class EvadedPursuits : public MyCallback
    {
    public:
        unsigned int Callback(const FECareerRecord& record) const  { return record.GetNumEvadedPursuits(); }
    } callback;
    return ForAllCareerRecordsSum(callback) + SoldHistoryNumEvadedPursuits;
}

// PC 005905A0 | PS2 GetTotalBustedPursuits__13FEPlayerCarDB
unsigned int FEPlayerCarDB::GetTotalBustedPursuits()
{
    class BustedPursuits : public MyCallback
    {
    public:
        unsigned int Callback(const FECareerRecord& record) const  { return record.GetNumBustedPursuits(); }
    } callback;
    return ForAllCareerRecordsSum(callback) + SoldHistoryNumBustedPursuits;
}

// PC 005905F0 | PS2 GetNumImpoundedCars__13FEPlayerCarDB
unsigned int FEPlayerCarDB::GetNumImpoundedCars()
{
    class IsImpounded : public MyCallback
    {
    public:
        unsigned int Callback(const FECareerRecord& record) const  { return record.TheImpoundData.IsImpounded(); }
    } callback;
    return ForAllCareerRecordsSum(callback);
}

// PC 005906B0 | PS2 GetNumCareerCarsWithARecord__13FEPlayerCarDB
unsigned int FEPlayerCarDB::GetNumCareerCarsWithARecord()
{
    class NumCars : public MyCallback
    {
    public:
        unsigned int Callback(const FECareerRecord& record ) const  { return 1; }
    } callback;
    return ForAllCareerRecordsSum(callback);
}

// PC 005903B0 | PS2 GetNumInfraction__13FEPlayerCarDBQ218GInfractionManager14InfractionTypeb
unsigned short FEPlayerCarDB::GetNumInfraction(GInfractionManager::InfractionType type, bool unserved)
{
    class NumInfraction : public MyCallback
    {
    public:
        GInfractionManager::InfractionType type;
        bool get_unserved;
        NumInfraction(GInfractionManager::InfractionType t, bool u) : type(t), get_unserved(u) {}
        unsigned int Callback(const FECareerRecord& record) const 
        { return record.GetNumInfraction(type, get_unserved); }
    };
    unsigned short sold;
    if (unserved) sold=SoldHistoryUnservedInfractions.GetValue(type);
    else sold=SoldHistoryServedInfractions.GetValue(type);
    NumInfraction callback(type, unserved);
    return static_cast<unsigned short>(sold + ForAllCareerRecordsSum(callback));
}

// PC 00590430 | PS2 GetTotalNumInfractions__13FEPlayerCarDBb
unsigned int FEPlayerCarDB::GetTotalNumInfractions(bool unserved)
{
    class TotalNumInfractions : public MyCallback
    {
    public:
        bool get_unserved;
        TotalNumInfractions(bool u) : get_unserved(u) {}
        unsigned int Callback(const FECareerRecord& record) const 
        { return record.GetInfractions(get_unserved).NumInfractions(); }
    };
    unsigned short sold = (unserved ? SoldHistoryUnservedInfractions : SoldHistoryServedInfractions).NumInfractions();
    TotalNumInfractions callback(unserved);
    return ForAllCareerRecordsSum(callback) + sold;
}

// PC 00590630 | PS2 GetTotalFines__13FEPlayerCarDBb
unsigned int FEPlayerCarDB::GetTotalFines(bool unserved)
{
    class Fines : public MyCallback
    {
    public:
        bool get_unserved;
        Fines(bool u) : get_unserved(u) {}
        unsigned int Callback(const FECareerRecord& record) const 
        { return record.GetInfractions(get_unserved).GetFineValue(); }
    };
    Fines callback(unserved);
    return ForAllCareerRecordsSum(callback);
}

// PC 005821E0 | PS2 AdjustHeatOnBodyKitApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnBodyKitApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewBodyKit();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582030 | PS2 AdjustHeatOnDecalApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnDecalApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewDecal();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582270 | PS2 AdjustHeatOnHoodApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnHoodApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewHood();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582300 | PS2 AdjustHeatOnNumbersApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnNumbersApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewNumbers();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 005820C0 | PS2 AdjustHeatOnPaintApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnPaintApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewPaint();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582390 | PS2 AdjustHeatOnRimApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnRimApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewRim();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582420 | PS2 AdjustHeatOnRimPaintApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnRimPaintApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewRimPaint();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 005824B0 | PS2 AdjustHeatOnRoofScoopApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnRoofScoopApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewRoofScoop();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582540 | PS2 AdjustHeatOnSpoilerApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnSpoilerApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewSpoiler();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00582150 | PS2 AdjustHeatOnVinylApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnVinylApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewVinyl();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 005825D0 | PS2 AdjustHeatOnWindowTintApplied__14FECareerRecordf
void FECareerRecord::AdjustHeatOnWindowTintApplied(float extraAdjust)
{
    Attrib::Gen::fecooling cooling(0xEEC2271Au, 0, 0);
    const float factor = cooling.NewWindowTint();
    VehicleHeat = (factor * VehicleHeat) * extraAdjust;
}

// PC 00581CB0 | PS2 GetFineValue__C17FEInfractionsData
#pragma optimize("s", on)
unsigned int FEInfractionsData::GetFineValue() const
{
    if (!NumInfractions()) return 0;
    unsigned int fines = 0;
    Attrib::Gen::infractions AssaultFine(Attrib::StringToKey("assault"), 0, 0);
    if (AssaultFine.IsValid()) fines = Assault * AssaultFine.amount();
    Attrib::Gen::infractions DamageFine(Attrib::StringToKey("damage"), 0, 0);
    if (DamageFine.IsValid()) fines += Damage * DamageFine.amount();
    Attrib::Gen::infractions HitAndRunFine(Attrib::StringToKey("hit_and_run"), 0, 0);
    if (HitAndRunFine.IsValid()) fines += HitAndRun * HitAndRunFine.amount();
    Attrib::Gen::infractions OffRoadFine(Attrib::StringToKey("off_road"), 0, 0);
    if (OffRoadFine.IsValid()) fines += OffRoad * OffRoadFine.amount();
    Attrib::Gen::infractions RacingFine(Attrib::StringToKey("racing"), 0, 0);
    if (RacingFine.IsValid()) fines += Racing * RacingFine.amount();
    Attrib::Gen::infractions RecklessFine(Attrib::StringToKey("reckless_driving"), 0, 0);
    if (RecklessFine.IsValid()) fines += Reckless * RecklessFine.amount();
    Attrib::Gen::infractions ResistFine(Attrib::StringToKey("resisting_arrest"), 0, 0);
    if (ResistFine.IsValid()) fines += Resist * ResistFine.amount();
    Attrib::Gen::infractions SpeedingFine(Attrib::StringToKey("speeding"), 0, 0);
    if (SpeedingFine.IsValid()) fines += Speeding * SpeedingFine.amount();
    return fines;
}
#pragma optimize("", on)

// PC 005815B0 | PS2 Default__11FECarRecord
void FECarRecord::Default()
{
    Customization = 0xFF;
    CareerHandle = 0xFF;
    FilterBits = 0;
    if (!IsValid()) return;
    Attrib::Gen::pvehicle car(VehicleKey, 0, 0);
    Attrib::Gen::frontend fe(FEKey, 0, 0);
    switch (fe.region())
    {
    case 0: FilterBits |= 0x10000; break;
    case 1: FilterBits |= 0x20000; break;
    case 2: FilterBits |= 0x40000; break;
    case 3: FilterBits |= 0x80000; break;
    }
    if (fe.region() == 3 || !fe.IsCustomizable()) FilterBits |= 0x20;
    else FilterBits |= 1;
}

// PC 005816B0 | PS2 GetType__11FECarRecord
CarType FECarRecord::GetType()
{
    Attrib::Gen::pvehicle car(VehicleKey, 0, 0);
    return CarPartDB.GetCarType(bStringHash(car.MODEL().GetString()));
}

// PC 00581730 | PS2 GetCost__11FECarRecord
unsigned int FECarRecord::GetCost()
{
    Attrib::Gen::frontend car(FEKey, 0, 0);
    return car.Cost();
}

// PC 00581760 | PS2 GetReleaseFromImpoundCost__11FECarRecord
unsigned int FECarRecord::GetReleaseFromImpoundCost()
{
    float cost = static_cast<float>(GetCost());
    return static_cast<unsigned int>(g_fImpoundPercentageOfOriginalCost * cost);
}

// PC 00581790 | PS2 GetManufacturerName__11FECarRecord
const char* FECarRecord::GetManufacturerName()
{
    Attrib::Gen::frontend fe(FEKey, 0, 0);
    switch (static_cast<unsigned char>(fe.manufacturer()))
    {
    case 0: return "";
    case 1: return "BMW";
    case 2: return "FORD";
    case 3: return "SUBARU";
    case 4: return "PORSCHE";
    case 5: return "AUDI";
    case 6: return "MAZDA";
    case 7: return "GENERAL_MOTORS";
    case 8: return "DODGE";
    case 9: return "TOYOTA";
    case 10: return "MITSUBISHI";
    case 11: return "MCLAREN";
    case 12: return "MERCEDES";
    case 13: return "NISSAN";
    case 14: return "LOTUS";
    case 15: return "LAMBORGHINI";
    case 16: return "RENAULT";
    case 17: return "LEXUS";
    case 18: return "PONTIAC";
    case 19: return "CHEVROLET";
    case 20: return "VAUXHALL";
    case 21: return "ASTONMARTIN";
    case 22: return "VOLKSWAGEN";
    case 23: return "FIAT";
    case 24: return "CADILLAC";
    case 25: return "CORVETTE";
    default: return "";
    }
}

// PC 00581BF0 | PS2 GetDebugName__11FECarRecord
const char* FECarRecord::GetDebugName()
{
    Attrib::Gen::pvehicle car(VehicleKey, 0, 0);
    return car.CollectionName();
}

// PC 00591160 | PS2 GetNameHash__11FECarRecord
unsigned int FECarRecord::GetNameHash()
{
    const char* manufacturer = GetManufacturerName();
    if (bStrCmp(manufacturer, ""))
    {
        char buffer[128];
        Attrib::Gen::frontend car(FEKey, 0, 0);
        FEngSNPrintf(buffer, 128, "CARNAME_%s_%s", manufacturer, car.CollectionName());
        unsigned int hash = FEHashUpper(buffer);
        if (DoesStringExist(hash)) return hash;
    }
    return 0x9BB9CCC3u;
}

// PC 00591240 | PS2 GetLogoHash__11FECarRecord
unsigned int FECarRecord::GetLogoHash()
{
    if (bStrCmp(GetManufacturerName(), ""))
    {
        char buffer[128];
        Attrib::Gen::frontend car(FEKey, 0, 0);
        FEngSNPrintf(buffer, 128, "SECONDARY_LOGO_%s", car.CollectionName());
        unsigned int hash = FEHashUpper(buffer);
        if (GetTextureInfo(hash, 0, 0)) return hash;
    }
    return FEHashUpper("GENERIC_LOGO_256");
}

// PC 00591330 | PS2 GetManuLogoHash__11FECarRecord
unsigned int FECarRecord::GetManuLogoHash()
{
    const char* manufacturer = GetManufacturerName();
    if (bStrCmp(manufacturer, ""))
    {
        char buffer[128];
        FEngSNPrintf(buffer, 128, "CARSELECT_MANUFACTURER_%s", manufacturer);
        unsigned int hash = FEHashUpper(buffer);
        if (GetTextureInfo(hash, 0, 0)) return hash;
    }
    return FEHashUpper("GENERIC_LOGO_128");
}

// PC 00590BD0 | PS2 CreateCar__13FEPlayerCarDBUii
FECarRecord* FEPlayerCarDB::CreateCar(unsigned int handle, int filter)
{
    FECarRecord* source = GetCarRecordByHandle(handle);
    if (!source) return 0;
    FECarRecord* car = CreateNewCarRecord();
    if (!car) return 0;
    *car = *source;
    FECustomizationRecord* customization = CreateNewCustomizationRecord();
    if (!customization)
    {
        car->Handle = 0xFFFFFFFFu;
        return 0;
    }
    car->Customization = customization->Handle;
    car->FilterBits = (car->FilterBits & 0xFFFF0000u) | filter;
    RideInfo ride;
    ride.Init(car->GetType(), static_cast<CarRenderUsage>(0), 0, 0);
    ride.SetRandomPaint();
    ride.SetStockParts();
    customization->WriteRideIntoRecord(&ride);
    return car;
}

// PC 00599CF0 | PS2 CreateNewCustomCar__13FEPlayerCarDBUi
FECarRecord* FEPlayerCarDB::CreateNewCustomCar(unsigned int handle)
{
    if (GetNumCars(0xF0004) >= 20) return 0;
    return CreateCar(handle, 0xF0004);
}

// PC 00599D20 | PS2 CreateNewCareerCar__13FEPlayerCarDBUi
FECarRecord* FEPlayerCarDB::CreateNewCareerCar(unsigned int handle)
{
    if (GetNumCars(0xF0002) >= 25) return 0;
    FECarRecord* car = CreateCar(handle, 0xF0002);
    if (car)
    {
        FECareerRecord* career = CreateNewCareerRecord();
        if (!career)
        {
            GetCustomizationRecordByHandle(car->Customization)->Handle = 0xFF;
            car->Handle = 0xFFFFFFFFu;
            return 0;
        }
        car->CareerHandle = career->Handle;
    }
    return car;
}

// PC 00590A20 | PS2 CreateNewPresetCar__13FEPlayerCarDBPCc
#pragma optimize("s", on)
FECarRecord* FEPlayerCarDB::CreateNewPresetCar(const char* name)
{
    unsigned int handle = FEHashUpper(name);
    PresetCar* preset = FindFEPresetCar(handle);
    Attrib::Gen::pvehicle vehicle(static_cast<unsigned int>(preset->VehicleKey), 0, 0);
    if (!vehicle.IsValid()) return 0;
    FECarRecord* car = CreateNewCarRecord();
    if (!car) return 0;
    car->Handle = handle;
    FECustomizationRecord* customization = CreateNewCustomizationRecord();
    if (!customization)
    {
        car->Handle = 0xFFFFFFFFu;
        return 0;
    }
    car->Customization = customization->Handle;
    SetCarToPreset(car->Handle, preset);
    Attrib::Gen::presetride settings(Attrib::StringToLowerCaseKey(preset->PresetName), 0, 0);
    if (settings.IsValid())
    {
        Attrib::Gen::pvehicle upgraded(vehicle);
        if (Physics::Upgrades::ApplyPreset(upgraded, settings)) customization->WritePhysicsIntoRecord(upgraded);
        Physics::Upgrades::Clear(upgraded);
    }
    car->FilterBits = 0xF0010;
    return car;
}
#pragma optimize("", on)

// PC 005902E0 | PS2 __13FEPlayerCarDB
FEPlayerCarDB::FEPlayerCarDB() throw()
{}

// PC 0056F010 | PS2 IsBonusCar__13FEPlayerCarDBPCc
bool FEPlayerCarDB::IsBonusCar(const char* name)
{
    switch (FEHashUpper(name)) {
    case 0x965Fu:
    case 0x9660u:
    case 0x9661u:
    case 0x9662u:
    case 0x9663u:
    case 0x9664u:
    case 0x9665u:
    case 0x9666u:
    case 0x13624Eu:
    case 0x13624Fu:
    case 0x136250u:
    case 0x136251u:
    case 0x136252u:
    case 0x136253u:
    case 0x3A94520u:
    case 0x2CF370F0u:
    case 0x2CF385B2u:
    case 0x34498EB2u:
    case 0xCB6AAF2Fu:
        return true;
    default:
        return false;
    }
}

int g_MaximumMaximumTimesBusted=5;


bool FEImpoundData::CanAddMaxBusted()
{ if (static_cast<int>(MaxBusted)<g_MaximumMaximumTimesBusted && ImpoundedState==0) return true;
    return false; }


void FEImpoundData::AddMaxBusted()
{
    MaxBusted=static_cast<unsigned char>(MaxBusted+1);
    if(static_cast<int>(MaxBusted)>g_MaximumMaximumTimesBusted)
        MaxBusted=static_cast<unsigned char>(g_MaximumMaximumTimesBusted);
}

#include "../database/FEDatabase.hpp"
#include "../../generated/attribsys/classes/pursuitlevels.h"
#include "../../Gameplay/GManager.h"


POVTypes GetPOVTypeFromPlayerCamera(ePlayerSettingsCameras camera)
{ return static_cast<POVTypes>(static_cast<unsigned int>(camera)<=6?static_cast<int>(camera):2); }


ePlayerSettingsCameras GetPlayerCameraFromPOVType(POVTypes camera)
{ return static_cast<ePlayerSettingsCameras>(static_cast<unsigned int>(camera)<=6?static_cast<int>(camera):2); }


void FECareerRecord::AdjustHeatOnEventWin()
{
    Attrib::Gen::pursuitlevels levels(0xEEC2271Au,0,0);
    VehicleHeat=levels.EventWinHeatAdjust()*VehicleHeat;
}


void FECareerRecord::AdjustHeatOnMilestoneComplete()
{
    Attrib::Gen::pursuitlevels levels(0xEEC2271Au,0,0);
    VehicleHeat=levels.MilestoneCompleteHeatAdjust()*VehicleHeat;
}


void FECareerRecord::AdjustHeatOnEvadePursuit()
{
    Attrib::Gen::pursuitlevels levels(0xEEC2271Au,0,0);
    VehicleHeat=levels.EvadeSuccessHeatAdjust()*VehicleHeat;
}


void AdjustStableHeat_EvadePursuit(int player)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(player);
    for(int i=0;i<200;++i) {
        FECarRecord* car=stable->GetCarByIndex(i);
        FECareerRecord* career=stable->GetCareerRecordByHandle(car->CareerHandle);
        if(career) career->AdjustHeatOnEvadePursuit();
    }
}


void AdjustStableHeat_MilestoneComplete(int player)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(player);
    for(int i=0;i<200;++i) {
        FECarRecord* car=stable->GetCarByIndex(i);
        FECareerRecord* career=stable->GetCareerRecordByHandle(car->CareerHandle);
        if(career) career->AdjustHeatOnMilestoneComplete();
    }
}


void AdjustStableHeat_EventWin(int player)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(player);
    for(int i=0;i<200;++i) {
        FECarRecord* car=stable->GetCarByIndex(i);
        FECareerRecord* career=stable->GetCareerRecordByHandle(car->CareerHandle);
        if(career) career->AdjustHeatOnEventWin();
    }
}


void AdjustStableImpound_EventWin(int player)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(player);
    for(int i=0;i<200;++i) {
        FECarRecord* car=stable->GetCarByIndex(i);
        FECareerRecord* career=stable->GetCareerRecordByHandle(car->CareerHandle);
        if(career && career->TheImpoundData.NotifyWin()) GManager::Get().AddSMS(120);
    }
}


void AdjustStableImpound_EvadePursuit(int player)
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(player);
    for(int i=0;i<200;++i) {
        FECarRecord* car=stable->GetCarByIndex(i);
        FECareerRecord* career=stable->GetCareerRecordByHandle(car->CareerHandle);
        if(career) career->TheImpoundData.NotifyEvade();
    }
}

#include "../../misc/EasterEggs.hpp"


unsigned int FEPlayerCarDB::GetPreferedCarName()
{
    unsigned int highestTimes=0,highestCar=0;
    for(int i=0;i<200;++i)
    {
        FECarRecord* fe_car=GetCarByIndex(i);
        if(!fe_car->IsValid()||!fe_car->MatchesFilter(0xF0002))continue;
        FECareerRecord* record=GetCareerRecordByHandle(fe_car->CareerHandle);
        if(record)
        {
            unsigned int times=record->GetNumBustedPursuits()+record->GetNumEvadedPursuits();
            if(times>highestTimes){highestTimes=times;highestCar=fe_car->GetNameHash();}
        }
    }
    return highestCar;
}


void FEPlayerCarDB::BuildRideForPlayer(unsigned int car,int player ,RideInfo* ride)
{
    FECarRecord* car_record=GetCarRecordByHandle(car);
    ride->Init(car_record->GetType(),static_cast<CarRenderUsage>(0),0,0);
    FECustomizationRecord* pCustomization=GetCustomizationRecordByHandle(car_record->Customization);
    if(pCustomization)pCustomization->WriteRecordIntoRide(ride);
    else{ride->SetRandomPaint();ride->SetStockParts();}
}


void FEPlayerCarDB::AwardBonusCars()
{
    if(gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_CASTROL))
    {
        UserProfile* profile = FEDatabase->CurrentUserProfiles[0];
        if (!profile->GetCareer()->PcHasCastrolCar())
            profile->GetCareer()->SpecialFlags |= 0x40000u;
    }
}

#include "../careers/UnlockSystem.hpp"
// The retail loader reads this byte at 0x009260B2.
__declspec(align(2)) bool gVerboseTesterOutput;
bool pcIncludeAllPresetCars;
bool pcIncludeNonPlayerVehicles;
void PcCollectAttribGarbage();
int GetNumPresetCars();
PresetCar* GetPresetCarAt(int);

void FEPlayerCarDB::Default()
{
    DeleteAllCars();
    DeleteAllCustomizations();
    DeleteAllCareerRecords();
    FECarRecord* intro = CreateNewPresetCar("M3GTRCAREERSTART");
    intro->Handle = 0x12345678u;
    intro->FilterBits = 0xF0020u;
    for (int i = 0; i < GetNumPresetCars(); ++i)
    {
        const char* name = GetPresetCarAt(i)->PresetName;
        if (UnlockSystem::IsBonusCarCEOnly(FEHashUpper(name)) || IsBonusCar(name))
        {
            FECarRecord* record = CreateNewPresetCar(name);
            if (record) record->FilterBits = 0xF0008u;
        }
        else if (!bStrICmp(name, "M3GTRCAREERSTART") || pcIncludeAllPresetCars)
            CreateNewPresetCar(name);
        PcCollectAttribGarbage();
    }
    const Attrib::Class* vehicleClass = Attrib::Database::Get()->GetClass(0x4A97EC8Fu);
    unsigned int key = vehicleClass->GetFirstCollection();
    while (key)
    {
        Attrib::Gen::pvehicle car(key, 0, 0);
        if (!car.IsDynamic())
        {
            Attrib::Gen::frontend frontend(car.frontend(), 0, 0);
            const char* model = car.MODEL().mString;
            if ((car.PlayerUsable() || pcIncludeNonPlayerVehicles) &&
                model && *model && !car.IsDynamic())
            {
                FECarRecord* record = CreateNewCarRecord();
                if (record)
                {
                    record->FEKey = frontend.GetCollection();
                    record->VehicleKey = car.GetCollection();
                    record->Default();
                }
            }
            PcCollectAttribGarbage();
        }
        key = vehicleClass->GetNextCollection(key);
    }
    SoldHistoryBounty = 0;
    SoldHistoryNumEvadedPursuits = 0;
    SoldHistoryNumBustedPursuits = 0;
    SoldHistoryUnservedInfractions = FEInfractionsData();
    SoldHistoryServedInfractions = FEInfractionsData();
}

#pragma data_seg(push, ".data$X71")
static unsigned int careerBountyScale=5;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$X72")
unsigned int* bountyDivisor=&careerBountyScale;
#pragma data_seg(pop)
