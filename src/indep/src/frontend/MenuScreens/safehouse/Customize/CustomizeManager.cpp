#include "CustomizeManager.hpp"
#include <new>
#include <utility>
#include <cstdint>
#include "../../../../../../pc/src/LoadingEncodedIntegers.h"
#include "../../../../ecstasy/eStreamingPack.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../ecstasy/Ecstasy.hpp"
#include "../../../../../../pc/src/GraphicsEncodedIntegers.h"
#include "../../../database/FEDatabase.hpp"
#include "../../../../misc/EasterEggs.hpp"

// Whole native constructor007B57C0..007B5818: only the attribute, record
// and list members are initialized. Scalar members remain untouched.
CarCustomizeManager::CarCustomizeManager()
    : ThePVehicle(static_cast<const Attrib::Collection*>(0),0,0),PreviewRecord(),ShoppingCart()
{
    static_assert(sizeof(CarCustomizeManager)==0x1C4,"Native customization manager extent");
    static_assert(offsetof(CarCustomizeManager,ThePVehicle)==8 && offsetof(CarCustomizeManager,PreviewRecord)==0x1C,"Native manager attribute/record");
    static_assert(offsetof(CarCustomizeManager,ShoppingCart)==0x1B4 && offsetof(CarCustomizeManager,NumPartsInCart)==0x1BC && offsetof(CarCustomizeManager,TheTempColoredPart)==0x1C0,"Native manager cart/temp ownership");
}

// Original static constructor88DAC0 and destructor88F130 own this object.
CarCustomizeManager gCarCustomizeManager;
bool g_bCustomizeManagerHasControl=false; //009B9E8C, own01A69DF8
bool g_bTestCareerCustomization=false;    //009B9E8D, own01A69E04

void CarCustomizeManager::ClearTempColoredPart()
{
    delete TheTempColoredPart;
    TheTempColoredPart = 0;
}

CarPart* CarCustomizeManager::GetStockCarPart(unsigned int slot)
{
    RideInfo ride;
    FEDatabase->GetPlayerCarStable(0)->BuildRideForPlayer(TuningCar->Handle, 0, &ride);
    ride.SetStockParts();
    return ride.GetPart(slot);
}

CarPart* CarCustomizeManager::GetInstalledCarPart(int slot_id)
{
    FEPlayerCarDB* cars = &FEDatabase->CurrentUserProfiles[0]->PlayersCarStable;
    FECustomizationRecord* actual_record = cars->GetCustomizationRecordByHandle(TuningCar->Customization);
    return actual_record->GetInstalledPart(TuningCar->GetType(), slot_id);
}

void CarCustomizeManager::PreviewPerfPkg(Physics::Upgrades::Type type, int level)
{
    if (level == 7) PreviewRecord.SetInstalledJunkman(type, true);
    else PreviewRecord.SetInstalledPhysics(type, level);
    PreviewRecord.WriteRecordIntoPhysics(ThePVehicle);
}

#pragma inline_depth(0)
void CarCustomizeManager::InstallPerfPkg(Physics::Upgrades::Type type, int level)
{
    FECustomizationRecord* record = FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(TuningCar->Customization);
    if (level == 7)
    {
        record->SetInstalledJunkman(type, true);
        if (!record->WriteRecordIntoPhysics(ThePVehicle))
        {
            record->SetInstalledJunkman(type, false);
            record->WriteRecordIntoPhysics(ThePVehicle);
        }
    }
    else
    {
        record->SetInstalledPhysics(type, level);
        if (!record->WriteRecordIntoPhysics(ThePVehicle))
        {
            record->SetInstalledPhysics(type, 0);
            record->WriteRecordIntoPhysics(ThePVehicle);
        }
    }
    PreviewPerfPkg(type, level);
}
#pragma inline_depth()

bool CarCustomizeManager::IsJunkmanInstalled(Physics::Upgrades::Type type)
{
    if (!(FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(TuningCar->Customization)->GetInstalledJunkman(type))) return false;
    return true;
}

// Definition compiled in pc/src/FrontendAliasDefinitions.cpp with its isolated alias mode.


int CarCustomizeManager::GetNumPackages(Physics::Upgrades::Type type)
{
    return Physics::Upgrades::GetMaxLevel(ThePVehicle, type);
}

eUnlockFilters CarCustomizeManager::GetUnlockFilter()
{
    if (FEDatabase->IsCareerMode())
        return CustomizeIsInBackRoom() ? UNLOCK_BACKROOM : UNLOCK_CAREER_MODE;
    if (FEDatabase->GetGameMode() & eFE_GAME_MODE_ONLINE)
        if (FEDatabase->GetGameMode() & eFE_GAME_MODE_CUSTOMIZE) return UNLOCK_ONLINE;
    return UNLOCK_QUICK_RACE;
}

bool CarCustomizeManager::IsPartInstalled(SelectablePart* part)
{
    if (part)
    {
        if (part->IsPerformancePkg())
        {
            if (part->IsJunkmanPart()) return IsJunkmanInstalled(part->GetPhysicsType());
            const unsigned int level = static_cast<unsigned int>(GetInstalledPerfPkg(part->GetPhysicsType()));
            if (part->GetUpgradeLevel() == level) return true;
        }
        else
        {
            CarPart* installed = GetInstalledCarPart(part->GetSlotID());
            if (installed == part->GetPart()) return true;
        }
    }
    return false;
}

int CarCustomizeManager::GetOuterRadius()
{
    CarTypeInfo* info = CarTypeInfoArray + TuningCar->GetType();
    return info ? static_cast<signed char>(info->WheelOuterRadius) : 0;
}

int CarCustomizeManager::GetMinInnerRadius()
{
    CarTypeInfo* info = CarTypeInfoArray + TuningCar->GetType();
    return info ? static_cast<signed char>(info->WheelInnerRadiusMin) : 0;
}

int CarCustomizeManager::GetMaxInnerRadius()
{
    CarTypeInfo* info = CarTypeInfoArray + TuningCar->GetType();
    return info ? static_cast<signed char>(info->WheelInnerRadiusMax) : 0;
}

float CarCustomizeManager::GetActualHeat()
{
    if (TuningCar)
    {
        FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
        FECareerRecord* record = cars->GetCareerRecordByHandle(TuningCar->CareerHandle);
        if (record) return record->GetVehicleHeat();
    }
    return -1.0f;
}

int CarCustomizeManager::GetNumCustomizeMarkers()
{
    return g_bTestCareerCustomization ? 1 : TheFEMarkerManager.GetNumCustomizeMarkers();
}

bool CarCustomizeManager::IsCastrolCar()
{
    if (TuningCar->GetType() != static_cast<CarType>(52)) return false;
    return gEasterEggs.IsEasterEggUnlocked(static_cast<EasterEggsSpecial>(4));
}

bool CarCustomizeManager::IsRotaryCar()
{
    CarType type = TuningCar->GetType();
    if (type == static_cast<CarType>(5) || type == static_cast<CarType>(56)) return true;
    return false;
}


ShoppingCartItem* CarCustomizeManager::IsPartInCart(SelectablePart* part)
{
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        SelectablePart* buying = item->GetBuyingPart();
        if (part->IsPerformancePkg())
        {
            if (buying->GetPhysicsType() == part->GetPhysicsType() && buying->GetUpgradeLevel() == part->GetUpgradeLevel()) return item;
        }
        else if (buying->GetPart() == part->GetPart() && buying->GetSlotID() == part->GetSlotID()) return item;
    }
    return 0;
}

#pragma inline_depth(1)
CarPart* CarCustomizeManager::GetActivePartFromSlot(unsigned int slot)
{
    ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(slot);
    if (item) return item->GetBuyingPart()->GetPart();
    return gCarCustomizeManager.GetInstalledCarPart(slot);
}
#pragma inline_depth()


#include "../../../../physics/PhysicsInfo.hpp"

ShoppingCartItem* CarCustomizeManager::IsPartTypeInCart(SelectablePart* part)
{
    if (!part) return 0;
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        SelectablePart* buying = item->GetBuyingPart();
        if (part->IsPerformancePkg())
        {
            if (buying->GetPhysicsType() == part->GetPhysicsType()) return item;
        }
        else if (buying->GetSlotID() == part->GetSlotID()) return item;
    }
    return 0;
}

ShoppingCartItem* CarCustomizeManager::IsPartTypeInCart(unsigned int slot)
{
    SelectablePart part(0, slot, 0, Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    return IsPartTypeInCart(&part);
}

ShoppingCartItem* CarCustomizeManager::IsPartTypeInCart(Physics::Upgrades::Type type)
{
    SelectablePart part(0, 0, 0, type, true, CPS_AVAILABLE, 0, false);
    return IsPartTypeInCart(&part);
}

#pragma optimize("s", on)
#pragma inline_depth(0)
int CarCustomizeManager::GetMaxPackages(Physics::Upgrades::Type type)
{
    switch (type)
    {
    case Physics::Upgrades::PUT_TIRES:
    case Physics::Upgrades::PUT_CHASSIS:
    case Physics::Upgrades::PUT_INDUCTION:
    case Physics::Upgrades::PUT_NOS: return 3;
    case Physics::Upgrades::PUT_BRAKES:
    case Physics::Upgrades::PUT_TRANSMISSION:
    case Physics::Upgrades::PUT_ENGINE: return 4;
    default: return -1;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

int CarCustomizeManager::GetCartTotal(eCustomizeCartTotals type)
{
    int total = 0;
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        if (!item->IsActive()) continue;
        if (type == CCT_PART_PRICES || type == CCT_TOTAL)
        {
            SelectablePart* part = item->GetBuyingPart();
            if (part->IsPerformancePkg()) total += IsInBackRoom() ? 1 : item->GetPartPrice();
            else
            {
                switch (part->GetSlotID())
                {
                case 79: case 80: case 81: case 82: case 114: case 133: case 134: case 135: break;
                default: total += IsInBackRoom() ? 1 : item->GetPartPrice(); break;
                }
            }
        }
        if (type == CCT_TRADE_IN || (type == CCT_TOTAL && !IsInBackRoom()))
            total -= item->GetTradeInPrice();
    }
    return total;
}

bool CarCustomizeManager::DoesCartHaveActiveParts()
{
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        SelectablePart* part = item->GetBuyingPart();
        if (part && !part->IsPerformancePkg())
        {
            switch (part->GetSlotID())
            {
            case 79: case 80: case 81: case 82: case 133: case 134: case 135: continue;
            }
        }
        if (item->IsActive()) return true;
    }
    return false;
}

#pragma optimize("s", on)
#pragma auto_inline(off)
int CarCustomizeManager::GetPartPrice(SelectablePart* part)
{
    if (!part || IsInBackRoom()) return 0;
    if (part->IsPerformancePkg())
    {
        Physics::Upgrades::Type type = part->GetPhysicsType();
        int maxLevel = GetNumPackages(type);
        int level = part->GetUpgradeLevel() - maxLevel + GetMaxPackages(type);
        return UnlockSystem::GetPerfPackageCost(GetUnlockFilter(), type, level, 0);
    }
    int slot = part->GetSlotID();
    switch (slot)
    {
    case 79: case 80: case 81: case 82: case 133: case 134: case 135: return 0;
    }
    return UnlockSystem::GetCarPartCost(GetUnlockFilter(), slot, part->GetPart(), 0);
}
#pragma auto_inline(on)
#pragma optimize("", on)

bool CarCustomizeManager::IsCareerMode()
{
    return FEDatabase->IsCareerMode() || g_bTestCareerCustomization;
}

bool CarCustomizeManager::IsTurbo()
{
    Attrib::Gen::pvehicle vehicle(TuningCar->VehicleKey, 0, 0);
    Physics::Upgrades::SetLevel(vehicle, Physics::Upgrades::PUT_INDUCTION, 1);
    return Physics::Info::InductionType(vehicle) == Physics::Info::INDUCTION_TURBO_CHARGER;
}

float CarCustomizeManager::GetPerformanceRating(ePerformanceRatingType type, bool preview)
{
    Physics::Info::Performance performance;
    if (preview) Physics::Info::EstimatePerformance(ThePVehicle, performance);
    else
    {
        Attrib::Gen::pvehicle vehicle(TuningCar->VehicleKey, 0, 0);
        FEDatabase->GetPlayerCarStable(0)->WriteRecordIntoPhysics(TuningCar->Handle, vehicle);
        Physics::Info::EstimatePerformance(vehicle, performance);
    }
    switch (type)
    {
    case PRT_TOP_SPEED: return performance.TopSpeed;
    case PRT_HANDLING: return performance.Handling;
    case PRT_ACCELERATION: return performance.Acceleration;
    default: return 0.0f;
    }
}

void CarCustomizeManager::UpdateHeatOnVehicle(SelectablePart* part, FECareerRecord* record)
{
    if (!part || !record || part->IsPerformancePkg() || !IsCareerMode()) return;
    float adjust = IsInBackRoom() ? 0.75f : 1.0f;
    switch (part->GetSlotID())
    {
    case 23: case 105: record->AdjustHeatOnBodyKitApplied(adjust); break;
    case 44: record->AdjustHeatOnSpoilerApplied(adjust); break;
    case 62: record->AdjustHeatOnRoofScoopApplied(adjust); break;
    case 63: record->AdjustHeatOnHoodApplied(adjust); break;
    case 66: record->AdjustHeatOnRimApplied(adjust); break;
    case 76: record->AdjustHeatOnPaintApplied(adjust); break;
    case 77: record->AdjustHeatOnVinylApplied(adjust); break;
    case 78: record->AdjustHeatOnRimPaintApplied(adjust); break;
    case 131: record->AdjustHeatOnWindowTintApplied(adjust); break;
    case 83: case 91: case 99: case 100: case 101: case 102: case 103: case 104:
    case 107: case 108: case 109: case 110: case 111: case 112: case 115: case 123:
        record->AdjustHeatOnDecalApplied(adjust); break;
    }

}

bool CarCustomizeManager::IsPartLocked(SelectablePart* part, int performanceLevel)
{
    if (part->IsPerformancePkg())
    {
        Physics::Upgrades::Type type = part->GetPhysicsType();
        eUnlockFilters filter = GetUnlockFilter();
        return !UnlockSystem::IsPerfPackageUnlocked(filter, type, performanceLevel, 0, IsInBackRoom());
    }
    int slot = part->GetSlotID();
    switch (slot)
    {
    case 83: case 91:
    {
        return !UnlockSystem::IsUnlockableUnlocked(GetUnlockFilter(), static_cast<eUnlockableEntity>(44), 1, 0, IsInBackRoom());
    }
    case 99: case 100: case 101: case 102: case 103: case 104:
    case 107: case 108: case 109: case 110: case 111: case 112:
    {
        return !UnlockSystem::IsUnlockableUnlocked(GetUnlockFilter(), static_cast<eUnlockableEntity>(46), 2, 0, IsInBackRoom());
    }
    case 115: case 123:
    {
        return !UnlockSystem::IsUnlockableUnlocked(GetUnlockFilter(), static_cast<eUnlockableEntity>(48), 3, 0, IsInBackRoom());
    }
    }
    CarPart* carPart = part->GetPart();
    eUnlockFilters filter = GetUnlockFilter();
    return !UnlockSystem::IsCarPartUnlocked(filter, slot, carPart, 0, IsInBackRoom());
}

bool CarCustomizeManager::IsPartNew(SelectablePart* part, int performanceLevel)
{
    if (part->IsPerformancePkg())
    {
        eUnlockableEntity entity = MapPerfPkgToUnlockable(part->GetPhysicsType());
        return UnlockSystem::IsUnlockableNew(GetUnlockFilter(), entity, performanceLevel);
    }
    eUnlockableEntity entity = MapCarPartToUnlockable(part->GetSlotID(), part->GetPart());
    unsigned int level = part->GetUpgradeLevel();
    return UnlockSystem::IsUnlockableNew(GetUnlockFilter(), entity, level);
}

float CarCustomizeManager::GetPreviewHeat(SelectablePart* part)
{
    if (!TuningCar) return 0.0f;
    FECareerRecord preview;
    FECareerRecord* actual = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(TuningCar->CareerHandle);
    if (!actual) return -1.0f;
    preview.SetVehicleHeat(actual->GetVehicleHeat());
    if (part && part->GetPart() != GetInstalledCarPart(part->GetSlotID()))
        UpdateHeatOnVehicle(part, &preview);
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        if (part)
        {
            SelectablePart* buying = item->GetBuyingPart();
            if (part->GetSlotID() != buying->GetSlotID() && item->IsActive()) UpdateHeatOnVehicle(buying, &preview);
        }
        else if (item->IsActive()) UpdateHeatOnVehicle(item->GetBuyingPart(), &preview);
    }
    return preview.GetVehicleHeat();
}

float CarCustomizeManager::GetCartHeat()
{
    if (DoesCartHaveActiveParts() && IsCareerMode())
    {
        FECareerRecord preview;
        FECareerRecord* actual = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(TuningCar->CareerHandle);
        if (!actual) return -1.0f;
        preview.SetVehicleHeat(actual->GetVehicleHeat());
        for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
            if (item->IsActive()) UpdateHeatOnVehicle(item->GetBuyingPart(), &preview);
        return preview.GetVehicleHeat();
    }
    return GetActualHeat();
}

#include "../FEPkg_GarageMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageManager.hpp"
extern RideInfo TopOrFullScreenRide;
extern eSetRideInfoReasons TopOrFullScreenLoadingReason;
bool DoesStringExist(unsigned int);
unsigned int GetVinylLayerHash(CarPart*, CarType, int);


// Definition compiled in pc/src/FrontendAliasDefinitions.cpp with its isolated alias mode.



#pragma optimize("y", off)
#pragma inline_depth(0)
void CarCustomizeManager::PreviewPart(int slot,CarPart* part)
{
    PreviewRecord.SetInstalledPart(slot,part);
    RideInfo ride;
    unsigned int handle=TuningCar->Handle;
    FEDatabase->GetPlayerCarStable(0)->BuildRideForPlayer(handle,0,&ride);
    PreviewRecord.WriteRecordIntoRide(&ride);
    GarageMainScreen* garage=0;
    if(cFEng::Get()->IsPackagePushed("GarageMain.fng")) garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    TopOrFullScreenRide=ride;
    TopOrFullScreenLoadingReason=SET_RIDE_INFO_REASON_LOAD_CAR;
    if(garage) garage->SetRideInfo(&TopOrFullScreenRide,SET_RIDE_INFO_REASON_LOAD_CAR);
}
#pragma inline_depth()
#pragma optimize("", on)


void CarCustomizeManager::ResetToStockCarParts()
{
    RideInfo ride;
    unsigned int handle=TuningCar->Handle;
    FEDatabase->GetPlayerCarStable(0)->BuildRideForPlayer(handle,0,&ride);
    ride.SetStockParts();PreviewRecord.WriteRideIntoRecord(&ride);
    GarageMainScreen* garage=0;
    if(cFEng::Get()->IsPackagePushed("GarageMain.fng")) garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    TopOrFullScreenRide=ride;
    TopOrFullScreenLoadingReason=SET_RIDE_INFO_REASON_LOAD_CAR;
    if(garage) garage->SetRideInfo(&TopOrFullScreenRide,SET_RIDE_INFO_REASON_LOAD_CAR);
}


void CarCustomizeManager::ResetPreview()
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    FECustomizationRecord* record=stable->GetCustomizationRecordByHandle(TuningCar->Customization);
    PreviewRecord=*record;
    RideInfo ride;
    stable->BuildRideForPlayer(TuningCar->Handle,0,&ride);
    PreviewRecord.WriteRecordIntoRide(&ride);
    GarageMainScreen* garage=0;
    if(cFEng::Get()->IsPackagePushed("GarageMain.fng")) garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    TopOrFullScreenRide=ride;
    TopOrFullScreenLoadingReason=SET_RIDE_INFO_REASON_LOAD_CAR;
    if(garage) garage->SetRideInfo(&TopOrFullScreenRide,SET_RIDE_INFO_REASON_LOAD_CAR);
    for(ShoppingCartItem* item=ShoppingCart.GetHead();item!=ShoppingCart.EndOfList();item=item->GetNext()) {
        SelectablePart* part=item->GetBuyingPart();
        if(part->IsPerformancePkg()) PreviewPerfPkg(part->GetPhysicsType(),part->GetUpgradeLevel());
        else PreviewPart(part->GetSlotID(),part->GetPart());
    }
}


unsigned int CarCustomizeManager::GetUnlockHash(eCustomizeCategory category,int level)
{
    const char* type;
    switch(category) {
    case CC_BODY_KIT:type="PARTS_BODYKITS";break;case CC_SPOILERS:type="PARTS_SPOILERS";break;
    case CC_HOODS:type="PARTS_HOODS";break;case CC_ROOF_SCOOPS:type="PARTS_ROOFSCOOPS";break;
    case CC_ENGINE:type="PERF_ENGINE";break;case CC_TRANSMISSION:type="PERF_TRANSMISSION";break;
    case CC_SUSPENSION:type="PERF_SUSPENSION";break;case CC_NITROUS:type="PERF_NITROUS";break;
    case CC_TIRES:type="PERF_TIRES";break;case CC_BRAKES:type="PERF_BRAKES";break;
    case CC_FORCED_INDUCTION:type=IsTurbo()?"PERF_TURBO":"PERF_SUPERCHARGER";break;
    case CC_PAINT:type="VISUAL_PAINT";break;case CC_RIM_PAINT:type="VISUAL_RIMPAINT";break;
    case CC_WINDOW_TINT:type="VISUAL_WINDOWTINT";break;case CC_NUMBERS:type="VISUAL_NUMBERS";break;
    case CC_CUSTOM_HUD:type="VISUAL_HUDS";break;
    default:
        if(category>=CC_VINYL_GROUP_FLAME&&category<=CC_VINYL_GROUP_CONTEST) type="VISUAL_VINYLS";
        else if((category>=CC_DECAL_WINDSHIELD&&category<=CC_DECAL_RIGHT_QP)||(category>=CC_DECAL_SLOT_1&&category<=CC_DECAL_SLOT_6)) type="VISUAL_DECALS";
        else if(category>=CC_RIM_BRAND_STOCK&&category<=CC_RIM_BRAND_ROJA) type="PARTS_RIMS";
        else return 0x9BB9CCC3u;
        break;
    }
    if(level==0) return 0x9BB9CCC3u;
    char name[100];FEngSNPrintf(name,100,"CUSTOMIZATION_%s_%d",type,level);
    unsigned int hash=FEngHashString(name);
    return DoesStringExist(hash)==true?hash:0x9BB9CCC3u;
}




namespace
{
template<class T, class A0>
T* AllocateCustomizationObject(A0 a0)
{
    void* memory = ::operator new[](sizeof(T));
    return memory ? ::new(memory) T(a0) : 0;
}
template<class T, class A0, class A1>
T* AllocateCustomizationObject(A0 a0, A1 a1)
{
    void* memory = ::operator new[](sizeof(T));
    return memory ? ::new(memory) T(a0, a1) : 0;
}
template<class T, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
T* AllocateCustomizationObject(CarPart* a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7)
{
    void* memory = ::operator new[](sizeof(T));
    return memory ? ::new(memory) T(a0, a1, a2, a3, a4, a5, a6, a7) : 0;
}

}

// The trade-in predicate excludes painted layers, decals and HUD parts.
bool CustomizationPartAllowsTradeIn(SelectablePart* part)
{
    if (part->IsPerformancePkg()) return false;
    switch (part->GetSlotID())
    {
    case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83:
    case 91: case 99: case 100: case 101: case 102: case 103: case 104:
    case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 123: case 131: case 132:
    case 133: case 134: case 135: return false;
    default: return true;
    }
}
namespace
{
int CustomizationCategoryUnlockEntity(unsigned int category)
{
    switch (category)
    {
    case CC_BODY_KIT: return 11; case CC_SPOILERS: return 12;
    case CC_HOODS: return 14; case CC_ROOF_SCOOPS: return 15;
    case CC_ENGINE: return 8; case CC_TRANSMISSION: return 7;
    case CC_SUSPENSION: return 6; case CC_NITROUS: return 10;
    case CC_TIRES: return 4; case CC_BRAKES: return 5;
    case CC_FORCED_INDUCTION: return 9;
    case CC_PAINT: return 23; case CC_RIM_PAINT: return 24;
    case CC_WINDOW_TINT: return 18; case CC_NUMBERS: return 43;
    case CC_CUSTOM_HUD: return 17;
    case CC_VINYL_GROUP_FLAME: return 35; case CC_VINYL_GROUP_TRIBAL: return 36;
    case CC_VINYL_GROUP_STRIPE: return 37; case CC_VINYL_GROUP_RACING_FLAG: return 38;
    case CC_VINYL_GROUP_NATIONAL_FLAG: return 39; case CC_VINYL_GROUP_BODY: return 40;
    case CC_VINYL_GROUP_UNIQUE: return 41; case CC_VINYL_GROUP_CONTEST: return 42;
    case CC_DECAL_WINDSHIELD: case CC_DECAL_REAR_WINDOW: return 44;
    case CC_DECAL_LEFT_DOOR: case CC_DECAL_RIGHT_DOOR:
    case CC_DECAL_SLOT_1: case CC_DECAL_SLOT_2: case CC_DECAL_SLOT_3:
    case CC_DECAL_SLOT_4: case CC_DECAL_SLOT_5: case CC_DECAL_SLOT_6: return 46;
    case CC_DECAL_LEFT_QP: case CC_DECAL_RIGHT_QP: return 48;
    case CC_RIM_BRAND_5_ZIGEN: return 25; case CC_RIM_BRAND_ADR: return 26;
    case CC_RIM_BRAND_BBS: return 27; case CC_RIM_BRAND_ENKEI: return 28;
    case CC_RIM_BRAND_KONIG: return 29; case CC_RIM_BRAND_LOWENHART: return 30;
    case CC_RIM_BRAND_RACING_HART: return 31; case CC_RIM_BRAND_OZ: return 32;
    case CC_RIM_BRAND_VOLK: return 33; case CC_RIM_BRAND_ROJA: return 34;
    default: return -1;
    }
}

unsigned int CustomizationRimBrandHash(unsigned int category)
{
    switch (category)
    {
    case CC_RIM_BRAND_5_ZIGEN: return 0x352D08D1u;
    case CC_RIM_BRAND_ADR: return 0x00009136u;
    case CC_RIM_BRAND_BBS: return 0x00009536u;
    case CC_RIM_BRAND_ENKEI: return 0x02B77FEBu;
    case CC_RIM_BRAND_KONIG: return 0x0324AC97u;
    case CC_RIM_BRAND_LOWENHART: return 0x48E25793u;
    case CC_RIM_BRAND_RACING_HART: return 0xDD544A02u;
    case CC_RIM_BRAND_OZ: return 0x00000648u;
    case CC_RIM_BRAND_VOLK: return 0x001E6A3Bu;
    case CC_RIM_BRAND_ROJA: return 0x001C386Bu;
    default: return 0;
    }
}

bool CustomizationRimCategoryLocked(CarCustomizeManager& manager, unsigned int category, bool backroom)
{
    const unsigned int brand = CustomizationRimBrandHash(category);
    bTList<SelectablePart> parts;
    manager.GetCarPartList(66, parts, brand);
    bool locked = true;
    for (SelectablePart* part = parts.GetHead(); part != parts.EndOfList(); part = part->GetNext())
    {
        if (part->GetPart()->GetBrandNameHash() == brand && !manager.IsPartLocked(part, 0))
        {
            locked = false;
            break;
        }
    }
    parts.DeleteAllElements();
    if (backroom && !locked)
        locked = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_RIMS, 0) <= 0;
    return locked;
}

bool CustomizationVinylCategoryLocked(CarCustomizeManager& manager, unsigned int category, bool backroom)
{
    const unsigned int group = category >= CC_VINYL_GROUP_FLAME && category <= CC_VINYL_GROUP_CONTEST
        ? category - CC_VINYL_GROUP_FLAME : 0;
    bTList<SelectablePart> parts;
    manager.GetCarPartList(77, parts, group);
    bool locked = true;
    for (SelectablePart* part = parts.GetHead(); part != parts.EndOfList(); part = part->GetNext())
    {
        if (static_cast<unsigned int>(part->GetPart()->GetGroupNumber()) == group && !manager.IsPartLocked(part, 0))
        {
            locked = false;
            break;
        }
    }
    parts.DeleteAllElements();
    if (backroom && !locked)
        locked = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_VINYL, 0) <= 0;
    return locked;
}

}

// Original905E40 descriptor and905EA0 pointer. The observed four-word BSS
// fallback is independent of graphicsDeviceAllocation's existing owner.
namespace { unsigned int CustomizationInitialPerformanceData[4]={}; }
extern "C" {
SelectablePart* CustomizationTemporaryPaintAllocations[3]={}; //009B9E3C..009B9E48
unsigned int* CustomizationPerformanceAllocation=CustomizationInitialPerformanceData;
EncodedIntegerMutation CustomizationPerformanceMutation={
    {0x69241641u,0u},3u,0x20u,0x21u,0x22u,0u,0u,1u,0,4u,2u,1u
};
}

void CarCustomizeManager::RelinquishControl()
{
    FEDatabase->ClearGameMode(eFE_GAME_MODE_CUSTOMIZE);
    for (unsigned int index = 0; index != 3; ++index)
    {
        ::operator delete[](CustomizationTemporaryPaintAllocations[index]);
        CustomizationTemporaryPaintAllocations[index] = 0;
    }
    ClearTempColoredPart();
    g_bCustomizeManagerHasControl = false;
}
void CarCustomizeManager::AddToCart(SelectablePart* part)
{
    ShoppingCartItem* previous = IsPartTypeInCart(part);
    SelectablePart* tradeIn = 0;
    if (previous)
    {
        if (CustomizationPartAllowsTradeIn(part) && previous->GetTradeInPart())
            tradeIn = AllocateCustomizationObject<SelectablePart>(previous->GetTradeInPart());
        previous->Remove();
        delete previous;
        --NumPartsInCart;
    }
    else if (!part->IsPerformancePkg() && CustomizationPartAllowsTradeIn(part))
    {
        CarPart* installed = GetInstalledCarPart(part->GetSlotID());
        if (installed)
        {
            tradeIn = AllocateCustomizationObject<SelectablePart>(installed, part->GetSlotID(),
                static_cast<unsigned int>(installed->GetUpgradeLevel()), Physics::Upgrades::PUT_MAX,
                false, CPS_INSTALLED, 0, false);
            tradeIn->SetPrice(GetPartPrice(tradeIn));
        }
    }
    SelectablePart* buying = AllocateCustomizationObject<SelectablePart>(part);
    ShoppingCartItem* item = AllocateCustomizationObject<ShoppingCartItem>(buying, tradeIn);
    ShoppingCart.AddTail(item);
    ++NumPartsInCart;
}
bool CarCustomizeManager::IsCategoryNew(unsigned int category)
{
    unsigned int first = 0, last = 0;
    switch (category)
    {
    case CC_RIM_BRANDS: first = CC_RIM_BRAND_5_ZIGEN; last = CC_RIM_BRAND_ROJA; break;
    case CC_VINYL_TYPES: first = CC_VINYL_GROUP_FLAME; last = CC_VINYL_GROUP_CONTEST; break;
    case CC_PARTS: first = CC_BODY_KIT; last = CC_ROOF_SCOOPS; break;
    case CC_PERFORMANCE: first = CC_ENGINE; last = CC_FORCED_INDUCTION; break;
    case CC_VISUAL: first = CC_PAINT; last = CC_CUSTOM_HUD; break;
    case CC_DECAL_LOCATION:
        return IsCategoryNew(CC_DECAL_WINDSHIELD) || IsCategoryNew(CC_DECAL_LEFT_QP) || IsCategoryNew(CC_DECAL_LEFT_DOOR);
    default: break;
    }
    if (first)
    {
        for (unsigned int child = first; child <= last; ++child)
            if (IsCategoryNew(child)) return true;
        return false;
    }
    const int entity = CustomizationCategoryUnlockEntity(category);
    if (entity < 0) return true;
    return UnlockSystem::IsUnlockableNew(GetUnlockFilter(), static_cast<eUnlockableEntity>(entity), UNLOCK_LEVEL_ANY);
}
bool CarCustomizeManager::IsCategoryLocked(unsigned int category, bool backroom)
{
    if (category >= CC_RIM_BRAND_5_ZIGEN && category <= CC_RIM_BRAND_ROJA)
        return CustomizationRimCategoryLocked(*this, category, backroom);
    if (category >= CC_VINYL_GROUP_FLAME && category <= CC_VINYL_GROUP_CONTEST)
        return CustomizationVinylCategoryLocked(*this, category, backroom);
    unsigned int first = 0, last = 0;
    switch (category)
    {
    case CC_RIM_BRANDS: first = CC_RIM_BRAND_5_ZIGEN; last = CC_RIM_BRAND_ROJA; break;
    case CC_VINYL_TYPES: first = CC_VINYL_GROUP_FLAME; last = CC_VINYL_GROUP_CONTEST; break;
    case CC_PARTS: first = CC_BODY_KIT; last = CC_ROOF_SCOOPS; break;
    case CC_PERFORMANCE: first = CC_ENGINE; last = CC_FORCED_INDUCTION; break;
    case CC_VISUAL: first = CC_PAINT; last = CC_CUSTOM_HUD; break;
    case CC_DECAL_LOCATION:
        return IsCategoryLocked(CC_DECAL_WINDSHIELD, backroom)
            && IsCategoryLocked(CC_DECAL_LEFT_QP, backroom)
            && IsCategoryLocked(CC_DECAL_LEFT_DOOR, backroom);
    default: break;
    }
    if (first)
    {
        for (unsigned int child = first; child <= last; ++child)
            if (!IsCategoryLocked(child, backroom)) return false;
        return true;
    }
    if (backroom && category >= CC_ENGINE && category <= CC_FORCED_INDUCTION)
    {
        Physics::Upgrades::Type type;
        switch (category)
        {
        case CC_ENGINE: type = Physics::Upgrades::PUT_ENGINE; break;
        case CC_TRANSMISSION: type = Physics::Upgrades::PUT_TRANSMISSION; break;
        case CC_SUSPENSION: type = Physics::Upgrades::PUT_CHASSIS; break;
        case CC_NITROUS: type = Physics::Upgrades::PUT_NOS; break;
        case CC_TIRES: type = Physics::Upgrades::PUT_TIRES; break;
        case CC_BRAKES: type = Physics::Upgrades::PUT_BRAKES; break;
        default: type = Physics::Upgrades::PUT_INDUCTION; break;
        }
        if (!Physics::Upgrades::CanInstallJunkman(ThePVehicle, type)) return true;
    }
    const int entity = CustomizationCategoryUnlockEntity(category);
    if (entity < 0) return true;
    int level = 0;
    if (category == CC_DECAL_WINDSHIELD || category == CC_DECAL_REAR_WINDOW) level = 1;
    else if (category == CC_DECAL_LEFT_QP || category == CC_DECAL_RIGHT_QP) level = 3;
    else if ((category >= CC_DECAL_LEFT_DOOR && category <= CC_DECAL_RIGHT_DOOR)
        || (category >= CC_DECAL_SLOT_1 && category <= CC_DECAL_SLOT_6)) level = 2;
    if (backroom)
        return !UnlockSystem::IsBackroomAvailable(GetUnlockFilter(), static_cast<eUnlockableEntity>(entity), level);
    return !UnlockSystem::IsUnlockableUnlocked(GetUnlockFilter(), static_cast<eUnlockableEntity>(entity), level, 0, false);
}
void CarCustomizeManager::GetCarPartList(int slot, bTList<SelectablePart>& parts, unsigned int filter)
{
    const FECarRecord* tuning = gCarCustomizeManager.GetTuningCar();
    const CarType type = tuning ? const_cast<FECarRecord*>(tuning)->GetType() : static_cast<CarType>(-1);
    CarPart* carPart = CarPartDB.NewGetFirstCarPart(type, slot, 0, -1);
    const eUnlockableEntity entity = MapCarPartToUnlockable(slot, 0);
    while ((reinterpret_cast<std::uintptr_t>(carPart) & graphicsDeviceAllocation[3]) != 0)
    {
        bool include = true;
        if (slot == 77)
        {
            const bool available = StreamingTexturePackLoader.GetStreamingEntry(GetVinylLayerHash(carPart, type, 1)) != 0;
            const bool collectorsOnly = carPart->GetBrandNameHash() == bStringHash("CEO");
            include = available && static_cast<unsigned int>(carPart->GetGroupNumber()) == filter
                && (!collectorsOnly || GetIsCollectorsEdition());
        }
        else if (slot == 66 && filter)
            include = carPart->GetBrandNameHash() == filter;
        else if (slot == 23)
        {
            const unsigned int model = carPart->GetModelNameHash(0, 1);
            include = model != 0 && StreamingSolidPackLoader.GetStreamingEntry(model) != 0;
        }
        if (include)
        {
            unsigned int level = static_cast<unsigned int>(carPart->GetUpgradeLevel());
            if (static_cast<int>(entity) == 44 || static_cast<int>(entity) == 46 || static_cast<int>(entity) == 48)
            {
                level = static_cast<int>(entity) == 44 ? 1 : static_cast<int>(entity) == 46 ? 2 : 3;
                if (IsInBackRoom())
                    include = UnlockSystem::IsUnlockableUnlocked(UNLOCK_CAREER_MODE, entity, level, 0, true);
            }
            else if (IsInBackRoom())
                include = UnlockSystem::IsCarPartUnlocked(UNLOCK_CAREER_MODE, slot, carPart, 0, true);
            else if ((FEDatabase->GetCareerSettings()->SpecialFlags & 0x4000u) == 0)
                include = carPart->GetUpgradeLevel() != 7;
            if (include)
            {
                SelectablePart* part = AllocateCustomizationObject<SelectablePart>(carPart, slot,
                    level, Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
                unsigned int state = CPS_AVAILABLE;
                if (IsPartLocked(part, 0)) state = CPS_LOCKED;
                else if (IsPartNew(part, 0)) state = CPS_NEW;
                if (IsPartInstalled(part)) state |= CPS_INSTALLED;
                else if (IsPartInCart(part)) state |= CPS_IN_CART;
                part->SetPartState(state);
                part->SetPrice(gCarCustomizeManager.GetPartPrice(part));
                parts.AddTail(part);
            }
        }
        carPart = CarPartDB.NewGetNextCarPart(carPart, type, slot, 0, -1);
    }
}
void CarCustomizeManager::GetPerformancePartsList(Physics::Upgrades::Type type, bTList<SelectablePart>& parts)
{
    const int count = static_cast<int>(static_cast<unsigned int>(GetNumPackages(type)) * CustomizationPerformanceAllocation[2]);
    for (int index = 0; index < count; ++index)
    {
        SelectablePart* part = AllocateCustomizationObject<SelectablePart>(0, 0,
            static_cast<unsigned int>(index + 1), type, true, CPS_AVAILABLE, 0, false);
        const int unlockLevel = GetMaxPackages(type) + index - GetNumPackages(type) + 1;
        unsigned int state = CPS_AVAILABLE;
        if (IsPartLocked(part, unlockLevel)) state = CPS_LOCKED;
        else if (IsPartNew(part, unlockLevel)) state = CPS_NEW;
        if (IsPartInstalled(part)) state |= CPS_INSTALLED;
        else if (IsPartInCart(part)) state |= CPS_IN_CART;
        part->SetPartState(state);
        part->SetPrice(gCarCustomizeManager.GetPartPrice(part));
        parts.AddTail(part);
    }
}
void CarCustomizeManager::MaxOutPerformance()
{
    for (int typeIndex = 0; typeIndex != 7; ++typeIndex)
    {
        const Physics::Upgrades::Type type = static_cast<Physics::Upgrades::Type>(typeIndex);
        const int packageCount = GetNumPackages(type);
        int highestUnlocked = 0;
        for (int level = 1; level <= packageCount; ++level)
        {
            SelectablePart candidate(0, 0, level, type, true, CPS_AVAILABLE, 0, false);
            const int unlockLevel = GetMaxPackages(type) + level - GetNumPackages(type);
            if (!IsPartLocked(&candidate, unlockLevel)) highestUnlocked = level;
        }
        if (!highestUnlocked) continue;
        SelectablePart category(0, 0, 0, type, true, CPS_AVAILABLE, 0, false);
        ShoppingCartItem* previous = IsPartTypeInCart(&category);
        if (previous)
        {
            previous->Remove();
            delete previous;
            --NumPartsInCart;
        }
        SelectablePart* part = AllocateCustomizationObject<SelectablePart>(0, 0,
            static_cast<unsigned int>(highestUnlocked), type, true, CPS_AVAILABLE, 0, false);
        // The native second query uses the initial package count, not the chosen level.
        const int unlockLevel = GetMaxPackages(type) + packageCount - GetNumPackages(type) + 1;
        unsigned int state = CPS_AVAILABLE;
        if (IsPartLocked(part, unlockLevel)) state = CPS_LOCKED;
        else if (IsPartNew(part, unlockLevel)) state = CPS_NEW;
        if (IsPartInstalled(part)) state |= CPS_INSTALLED;
        else if (IsPartInCart(part)) state |= CPS_IN_CART;
        part->SetPartState(state);
        part->SetPrice(gCarCustomizeManager.GetPartPrice(part));
        AddToCart(part);
        delete part;
    }
}
void CarCustomizeManager::Checkout()
{
    FECareerRecord* career = FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(TuningCar->CareerHandle);
    for (ShoppingCartItem* item = ShoppingCart.GetHead(); item != ShoppingCart.EndOfList(); item = item->GetNext())
    {
        if (!item->IsActive()) continue;
        SelectablePart* buying = item->GetBuyingPart();
        if (IsCareerMode() && buying->GetSlotID() != 114)
        {
            if (!IsInBackRoom())
            {
                const int price = static_cast<int>(static_cast<unsigned int>(item->GetPartPrice())
                    - static_cast<unsigned int>(item->GetTradeInPrice()));
                if (price >= 0) FEDatabase->GetCareerSettings()->SpendCash(price);
                else FEDatabase->GetCareerSettings()->CurrentCash -= static_cast<unsigned int>(price);
            }
            else if (buying->IsPerformancePkg())
                TheFEMarkerManager.UtilizeMarker(buying->GetPhysicsType());
            else TheFEMarkerManager.UtilizeMarker(static_cast<unsigned int>(buying->GetSlotID()));
        }
        if (buying->IsPerformancePkg())
            InstallPerfPkg(buying->GetPhysicsType(), buying->GetUpgradeLevel());
        else
        {
            InstallPart(buying->GetSlotID(), buying->GetPart());
            UpdateHeatOnVehicle(buying, career);
        }
    }
    ShoppingCart.DeleteAllElements();
    ResetPreview();
}
void CarCustomizeManager::TakeControl(eCustomizeEntryPoint entry, FECarRecord* car)
{
    if (g_bCustomizeManagerHasControl) return;
    EncodedIntegerRegistration registration = {&CustomizationPerformanceMutation, &CustomizationPerformanceAllocation};
    const unsigned int registrationAddress = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(&registration));
    ApplyRegionStageCommand(0xCDA340F8u, EncodeRegionStagePointer(registrationAddress, registrationAddress));
    FEDatabase->SetGameMode(eFE_GAME_MODE_CUSTOMIZE);
    g_bCustomizeManagerHasControl = true;
    unsigned int index = 0x9B35FE3Au;
    while (LessEncodedRegionStages(index, 0xEFF164CBu) != 0x9B35FE3Au)
    {
        CustomizationTemporaryPaintAllocations[DecodeRegionStage(index, index)] = 0;
        index = AddEncodedRegionStages(index, 0x1974FF09u);
    }
    ApplyRegionStageCommand(0x6FE3E0FCu, EncodeRegionStagePointer(33u, 33u));
    const unsigned int completedIndex = MultiplyEncodedRegionStages(index, 0x1974FF09u);
    EntryPoint = entry;
    TheTempColoredPart = 0;
    TuningCar = car;
    FEPlayerCarDB* stable = FEDatabase->GetPlayerCarStable(0);
    PreviewRecord = *stable->GetCustomizationRecordByHandle(TuningCar->Customization);
    Attrib::Gen::pvehicle vehicle(TuningCar->VehicleKey, 0, 0);
    stable->WriteRecordIntoPhysics(TuningCar->Handle, vehicle);
    ThePVehicle = vehicle;
    RideInfo ride;
    stable->BuildRideForPlayer(TuningCar->Handle, 0, &ride);
    GarageMainScreen* garage = 0;
    if (cFEng::Get()->IsPackagePushed("GarageMain.fng"))
        garage = static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    TopOrFullScreenRide = ride;
    TopOrFullScreenLoadingReason = SET_RIDE_INFO_REASON_LOAD_CAR;
    if (garage) garage->SetRideInfo(&TopOrFullScreenRide, SET_RIDE_INFO_REASON_LOAD_CAR);
    NumPartsInCart = 0;
    AddEncodedRegionStages(completedIndex, 0x6FE3E0FCu);
    ApplyRegionStageCommand(0x98667B3Eu, EncodeRegionStagePointer(3u, 3u));
}
