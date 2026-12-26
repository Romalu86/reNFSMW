#pragma once
#include "../Customize/FECustomize.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
enum ePerformanceRatingType { PRT_TOP_SPEED = 0, PRT_HANDLING = 1, PRT_ACCELERATION = 2 };

class CarCustomizeManager
{
    friend class CustomizeMain;
    friend class CustomizePerformance;
public:
    CarCustomizeManager();
    void TakeControl(eCustomizeEntryPoint entry_point, FECarRecord* tuning_car);
    void RelinquishControl();
    void AddToCart(SelectablePart* part);
    bool RemoveFromCart(ShoppingCartItem* item);
    void AddRemovalCarPart(unsigned int slot_id);
    ShoppingCartItem* IsPartTypeInCart(SelectablePart* part);
    ShoppingCartItem* IsPartTypeInCart(unsigned int slot);
    ShoppingCartItem* IsPartTypeInCart(Physics::Upgrades::Type type);
    ShoppingCartItem* IsPartInCart(SelectablePart* to_find);
    CarPart* GetActivePartFromSlot(unsigned int slot_id);
    ShoppingCartItem* GetFirstCartItem();
    ShoppingCartItem* GetLastCartItem();
    int GetNumCartItems();
    ShoppingCartItem* GetCartItem(int index);
    int GetCartTotal(eCustomizeCartTotals type);
    void Checkout();
    void EmptyCart();
    bool DoesCartHaveActiveParts();
    int GetPartPrice(SelectablePart* part);
    SelectablePart* GetTempColoredPart();
    void SetTempColoredPart(SelectablePart* part);
    void ClearTempColoredPart();
    CarPart* GetStockCarPart(unsigned int slot_id);
    void ResetToStockCarParts();
    void ResetToStockPerformance();
    void ResetPreview();
    void PreviewPart(int slot, CarPart* part);
    void InstallPart(int slot, CarPart* part);
    CarPart* GetInstalledCarPart(int slot_id);
    void PreviewPerfPkg(Physics::Upgrades::Type part_type, int level);
    void InstallPerfPkg(Physics::Upgrades::Type part_type, int level);
    int GetInstalledPerfPkg(Physics::Upgrades::Type type);
    bool IsJunkmanInstalled(Physics::Upgrades::Type type);
    int GetMaxPackages(Physics::Upgrades::Type type);
    int GetNumPackages(Physics::Upgrades::Type type);
    void MaxOutPerformance();
    float GetPerformanceRating(ePerformanceRatingType type, bool preview);
    void UpdateHeatOnVehicle(SelectablePart* part, FECareerRecord* record);
    eUnlockFilters GetUnlockFilter();
    unsigned int GetUnlockHash(eCustomizeCategory cat, int upgrade_lvl);
    bool IsPartInstalled(SelectablePart* part);
    bool IsPartLocked(SelectablePart* part, int performanceLevel);
    bool IsPartNew(SelectablePart* part, int performanceLevel);
    bool IsCategoryNew(unsigned int cat);
    bool IsCategoryLocked(unsigned int category, bool backroom);
    int GetOuterRadius();
    int GetMinInnerRadius();
    int GetMaxInnerRadius();
    void GetCarPartList(int slot, bTList<SelectablePart>& parts, unsigned int filter);
    void GetPerformancePartsList(Physics::Upgrades::Type type, bTList<SelectablePart>& the_list);
    CarType GetTuningCarType();
    void SetInBackRoom(bool in_back);
    bool IsInBackRoom();
    bool IsCareerMode();
    float GetMaxRPM();
    bool IsTurbo();
    void SetInPerformance(bool b);
    bool IsInPerformance();
    void SetInParts(bool b);
    bool IsInParts();
    float GetActualHeat();
    float GetActualRep();
    float GetPreviewHeat(SelectablePart* part);
    float GetPreviewRep();
    float GetCartHeat();
    const FECustomizationRecord* GetPreviewRecord();
    const FECarRecord* GetTuningCar();
    int GetNumCustomizeMarkers();
    bool IsCastrolCar();
    bool IsRotaryCar();
private:
    float GetCartRep();
    eCustomizeEntryPoint EntryPoint;
    FECarRecord* TuningCar;
    Attrib::Gen::pvehicle ThePVehicle;
    FECustomizationRecord PreviewRecord;
    bTList<ShoppingCartItem> ShoppingCart;
    int NumPartsInCart;
    SelectablePart* TheTempColoredPart;
};
extern CarCustomizeManager gCarCustomizeManager;
extern bool g_bTestCareerCustomization;
inline void CarCustomizeManager::SetInBackRoom(bool in_back) { CustomizeSetInBackRoom(in_back); }
inline void CarCustomizeManager::SetInPerformance(bool value) { CustomizeSetInPerformance(value); }
inline void CarCustomizeManager::SetInParts(bool value) { CustomizeSetInParts(value); }
inline bool CarCustomizeManager::IsInBackRoom() { return CustomizeIsInBackRoom(); }
inline bool CarCustomizeManager::IsInPerformance() { return CustomizeIsInPerformance(); }
inline bool CarCustomizeManager::IsInParts() { return CustomizeIsInParts(); }
inline const FECustomizationRecord* CarCustomizeManager::GetPreviewRecord() { return &PreviewRecord; }
inline void CarCustomizeManager::SetTempColoredPart(SelectablePart* part) { delete TheTempColoredPart; TheTempColoredPart = part; }
inline void CarCustomizeManager::EmptyCart() { ShoppingCart.DeleteAllElements(); ResetPreview(); }

inline float CarCustomizeManager::GetMaxRPM() { return Physics::Info::Redline(ThePVehicle); }

inline const FECarRecord* CarCustomizeManager::GetTuningCar() { return TuningCar; }

inline SelectablePart* CarCustomizeManager::GetTempColoredPart() { return TheTempColoredPart; }

inline int CarCustomizeManager::GetNumCartItems() { return ShoppingCart.CountElements(); }

inline ShoppingCartItem* CarCustomizeManager::GetFirstCartItem() { return ShoppingCart.GetHead(); }

inline ShoppingCartItem* CarCustomizeManager::GetLastCartItem() { return ShoppingCart.GetTail(); }

inline ShoppingCartItem* CarCustomizeManager::GetCartItem(int index) { return static_cast<ShoppingCartItem*>(ShoppingCart.GetNode(index)); }

inline bool CarCustomizeManager::RemoveFromCart(ShoppingCartItem* item)
{
    if (item)
    {
        item->Remove();
        delete item;
        --NumPartsInCart;
        return true;
    }
    return false;
}
