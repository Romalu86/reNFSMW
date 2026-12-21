#pragma once
#include "../Customize/FECustomize.hpp"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
enum ePerformanceRatingType { PRT_TOP_SPEED = 0, PRT_HANDLING = 1, PRT_ACCELERATION = 2 };

// Full named PC object: 0x1C4 bytes, no virtual table. Dependencies can remain partial.
class CarCustomizeManager
{
    friend class CustomizeMain;
    friend class CustomizePerformance;
public:
    CarCustomizeManager();
    void TakeControl(eCustomizeEntryPoint, FECarRecord*);
    void RelinquishControl();
    void AddToCart(SelectablePart*);
    bool RemoveFromCart(ShoppingCartItem*);
    void AddRemovalCarPart(unsigned int);
    ShoppingCartItem* IsPartTypeInCart(SelectablePart*);
    ShoppingCartItem* IsPartTypeInCart(unsigned int);
    ShoppingCartItem* IsPartTypeInCart(Physics::Upgrades::Type);
    ShoppingCartItem* IsPartInCart(SelectablePart*);
    CarPart* GetActivePartFromSlot(unsigned int);
    ShoppingCartItem* GetFirstCartItem();
    ShoppingCartItem* GetLastCartItem();
    int GetNumCartItems();
    ShoppingCartItem* GetCartItem(int);
    int GetCartTotal(eCustomizeCartTotals);
    void Checkout();
    void EmptyCart();
    bool DoesCartHaveActiveParts();
    int GetPartPrice(SelectablePart*);
    SelectablePart* GetTempColoredPart();
    void SetTempColoredPart(SelectablePart*);
    void ClearTempColoredPart();
    CarPart* GetStockCarPart(unsigned int);
    void ResetToStockCarParts();
    void ResetToStockPerformance();
    void ResetPreview();
    void PreviewPart(int, CarPart*);
    void InstallPart(int, CarPart*);
    CarPart* GetInstalledCarPart(int);
    void PreviewPerfPkg(Physics::Upgrades::Type, int);
    void InstallPerfPkg(Physics::Upgrades::Type, int);
    int GetInstalledPerfPkg(Physics::Upgrades::Type);
    bool IsJunkmanInstalled(Physics::Upgrades::Type);
    int GetMaxPackages(Physics::Upgrades::Type);
    int GetNumPackages(Physics::Upgrades::Type);
    void MaxOutPerformance();
    float GetPerformanceRating(ePerformanceRatingType, bool);
    void UpdateHeatOnVehicle(SelectablePart*, FECareerRecord*);
    eUnlockFilters GetUnlockFilter();
    unsigned int GetUnlockHash(eCustomizeCategory, int);
    bool IsPartInstalled(SelectablePart*);
    bool IsPartLocked(SelectablePart*, int);
    bool IsPartNew(SelectablePart*, int);
    bool IsCategoryNew(unsigned int);
    bool IsCategoryLocked(unsigned int, bool);
    int GetOuterRadius();
    int GetMinInnerRadius();
    int GetMaxInnerRadius();
    void GetCarPartList(int, bTList<SelectablePart>&, unsigned int);
    void GetPerformancePartsList(Physics::Upgrades::Type, bTList<SelectablePart>&);
    CarType GetTuningCarType();
    void SetInBackRoom(bool);
    bool IsInBackRoom();
    bool IsCareerMode();
    float GetMaxRPM();
    bool IsTurbo();
    void SetInPerformance(bool);
    bool IsInPerformance();
    void SetInParts(bool);
    bool IsInParts();
    float GetActualHeat();
    float GetActualRep();
    float GetPreviewHeat(SelectablePart*);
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
inline void CarCustomizeManager::SetInBackRoom(bool value) { CustomizeSetInBackRoom(value); }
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
