#pragma once
#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../database/VehicleDB.hpp"

enum eCustomizeCategory { CC_TO_CAT_MASK = 65535, CC_FROM_CAT_MASK = FE_CAR_CATEGORY_MASK, CC_SCREEN_ID_MAIN = 2048, CC_SCREEN_ID_PARTS = 256, CC_SCREEN_ID_PERFORMANCE = 512, CC_SCREEN_ID_VISUAL = 768, CC_SCREEN_ID_VINYL_TYPES = 1024, CC_SCREEN_ID_DECAL_LOCATION = 1280, CC_SCREEN_ID_DECAL_POSITION = 1536, CC_SCREEN_ID_RIM_BRANDS = 1792, CC_ID_MASK = 65280, CC_NO_CATEGORY = 0, CC_PARTS = 2049, CC_PERFORMANCE = 2050, CC_VISUAL = 2051, CC_BODY_KIT = 257, CC_SPOILERS = 258, CC_RIM_BRANDS = 259, CC_HOODS = 260, CC_ROOF_SCOOPS = 261, CC_ENGINE = 513, CC_TRANSMISSION = 514, CC_SUSPENSION = 515, CC_NITROUS = 516, CC_TIRES = 517, CC_BRAKES = 518, CC_FORCED_INDUCTION = 519, CC_PAINT = 769, CC_VINYL_TYPES = 770, CC_RIM_PAINT = 771, CC_WINDOW_TINT = 772, CC_DECAL_LOCATION = 773, CC_NUMBERS = 774, CC_CUSTOM_HUD = 775, CC_VINYL_GROUP_STOCK = 1025, CC_VINYL_GROUP_FLAME = 1026, CC_VINYL_GROUP_TRIBAL = 1027, CC_VINYL_GROUP_STRIPE = 1028, CC_VINYL_GROUP_RACING_FLAG = 1029, CC_VINYL_GROUP_NATIONAL_FLAG = 1030, CC_VINYL_GROUP_BODY = 1031, CC_VINYL_GROUP_UNIQUE = 1032, CC_VINYL_GROUP_CONTEST = 1033, CC_RIM_BRAND_STOCK = 1793, CC_RIM_BRAND_5_ZIGEN = 1794, CC_RIM_BRAND_ADR = 1795, CC_RIM_BRAND_BBS = 1796, CC_RIM_BRAND_ENKEI = 1797, CC_RIM_BRAND_KONIG = 1798, CC_RIM_BRAND_LOWENHART = 1799, CC_RIM_BRAND_RACING_HART = 1800, CC_RIM_BRAND_OZ = 1801, CC_RIM_BRAND_VOLK = 1802, CC_RIM_BRAND_ROJA = 1803, CC_DECAL_WINDSHIELD = 1281, CC_DECAL_REAR_WINDOW = 1282, CC_DECAL_LEFT_DOOR = 1283, CC_DECAL_RIGHT_DOOR = 1284, CC_DECAL_LEFT_QP = 1285, CC_DECAL_RIGHT_QP = 1286, CC_DECAL_SLOT_1 = 1537, CC_DECAL_SLOT_2 = 1538, CC_DECAL_SLOT_3 = 1539, CC_DECAL_SLOT_4 = 1540, CC_DECAL_SLOT_5 = 1541, CC_DECAL_SLOT_6 = 1542 };
enum eCustomizeEntryPoint { CEP_GAMEPLAY = 0, CEP_MAIN_MENU = 1, CEP_ONLINE_MENU = 2 };
enum eCustomizePartState { CPS_AVAILABLE = 1, CPS_LOCKED = 2, CPS_NEW = 3, CPS_INSTALLED = 16, CPS_IN_CART = 32, CPS_GAME_STATE_MASK = 15, CPS_PLAYER_STATE_MASK = 240 };
enum eCustomizeCartTotals { CCT_PART_PRICES = 0, CCT_TRADE_IN = 1, CCT_TOTAL = 2 };

class SelectablePart : public bTNode<SelectablePart>
{
public:
    SelectablePart(SelectablePart* part);
    SelectablePart(CarPart* part, int slot, unsigned int level, Physics::Upgrades::Type type, bool performance, eCustomizePartState state, int price, bool junkman);
    virtual ~SelectablePart();
    CarPart* GetPart();
    int GetSlotID();
    unsigned int GetUpgradeLevel();
    Physics::Upgrades::Type GetPhysicsType();
    bool IsPerformancePkg();
    eCustomizePartState GetPartState();
    int GetPrice();
    bool IsJunkmanPart();
    void SetSlotID(unsigned int slot) { CarSlotID=static_cast<int>(slot); }
    bool IsAvailable();
    bool IsLocked();
    bool IsNew();
    bool IsInstalled();
    bool IsInCart();
    void SetPartState(unsigned int state);
    void SetInCart();
    void SetInstalled();
    void UnSetInCart();
    void SetPrice(int price);
protected:
    CarPart* ThePart;
    int CarSlotID;
    unsigned int UpgradeLevel;
    Physics::Upgrades::Type PhysicsType;
    bool PerformancePkg;
    eCustomizePartState PartState;
    int Price;
    bool JunkmanPart;
};
class ShoppingCartItem : public bTNode<ShoppingCartItem>
{
public:
    ShoppingCartItem(SelectablePart* toBuy, SelectablePart* tradeIn);
    virtual ~ShoppingCartItem();
    SelectablePart* GetBuyingPart();
    SelectablePart* GetTradeInPart();
    int GetPartPrice();
    int GetTradeInPrice();
    void ToggleActive();
    bool IsActive();
private:
    SelectablePart* ToBuy;
    SelectablePart* TradeIn;
    bool bActive;
};
extern bool g_bCustomizeInBackRoom, g_bCustomizeInPerformance, g_bCustomizeInParts;
extern eCustomizeEntryPoint g_TheCustomizeEntryPoint;
extern FECarRecord* g_pCustomizeCarRecordToUse;
void BeginCarCustomize(eCustomizeEntryPoint entry_point, FECarRecord* theCustomCar);
bool CustomizeIsInBackRoom();
void CustomizeSetInBackRoom(bool value);
bool CustomizeIsInPerformance();
void CustomizeSetInPerformance(bool value);
bool CustomizeIsInParts();
void CustomizeSetInParts(bool value);

inline SelectablePart::SelectablePart(SelectablePart* part)
    : ThePart(part->GetPart()), CarSlotID(part->GetSlotID()),
      UpgradeLevel(part->GetUpgradeLevel()), PhysicsType(part->GetPhysicsType()),
      PerformancePkg(part->IsPerformancePkg()), PartState(part->GetPartState()),
      Price(part->GetPrice()), JunkmanPart(part->IsJunkmanPart()) {}
inline SelectablePart::SelectablePart(CarPart* part, int slot, unsigned int level,
    Physics::Upgrades::Type type, bool performance, eCustomizePartState state, int price, bool junkman)
    : ThePart(part), CarSlotID(slot), UpgradeLevel(level), PhysicsType(type),
      PerformancePkg(performance), PartState(state), Price(price), JunkmanPart(junkman) {}
inline SelectablePart::~SelectablePart() {}
inline CarPart* SelectablePart::GetPart() { return ThePart; }
inline int SelectablePart::GetSlotID() { return CarSlotID; }
inline unsigned int SelectablePart::GetUpgradeLevel() { return UpgradeLevel; }
inline Physics::Upgrades::Type SelectablePart::GetPhysicsType() { return PhysicsType; }
inline bool SelectablePart::IsPerformancePkg() { return PerformancePkg; }
inline eCustomizePartState SelectablePart::GetPartState() { return PartState; }
inline int SelectablePart::GetPrice() { return Price; }
inline bool SelectablePart::IsJunkmanPart() { return JunkmanPart; }
inline SelectablePart* ShoppingCartItem::GetBuyingPart() { return ToBuy; }
inline SelectablePart* ShoppingCartItem::GetTradeInPart() { return TradeIn; }
inline int ShoppingCartItem::GetPartPrice() { return ToBuy->GetPrice(); }
inline int ShoppingCartItem::GetTradeInPrice() { return TradeIn ? static_cast<int>(static_cast<double>(TradeIn->GetPrice()) * 0.25) : 0; }
inline bool ShoppingCartItem::IsActive() { return bActive; }

inline void SelectablePart::SetPrice(int price) { Price = price; }

inline ShoppingCartItem::ShoppingCartItem(SelectablePart* toBuy, SelectablePart* tradeIn) : ToBuy(toBuy), TradeIn(tradeIn), bActive(true) {}

inline ShoppingCartItem::~ShoppingCartItem() { delete ToBuy; delete TradeIn; }

inline void ShoppingCartItem::ToggleActive() { bActive = !bActive; }

inline bool SelectablePart::IsLocked() { return (static_cast<unsigned int>(PartState)&MW_CPS_GAME_STATE_MASK)==2; }

inline bool SelectablePart::IsNew() { return (static_cast<unsigned int>(PartState)&MW_CPS_GAME_STATE_MASK)==3; }

inline bool SelectablePart::IsInstalled() { return (static_cast<unsigned int>(PartState)&MW_CPS_PLAYER_STATE_MASK)==MW_CPS_INSTALLED; }

inline bool SelectablePart::IsInCart() { return (static_cast<unsigned int>(PartState)&MW_CPS_PLAYER_STATE_MASK)==MW_CPS_IN_CART; }

inline void SelectablePart::SetInCart() { PartState=static_cast<eCustomizePartState>((static_cast<unsigned int>(PartState)&MW_CPS_GAME_STATE_MASK)|MW_CPS_IN_CART_UINT); }

inline void SelectablePart::SetInstalled() { PartState=static_cast<eCustomizePartState>((static_cast<unsigned int>(PartState)&MW_CPS_GAME_STATE_MASK)|MW_CPS_INSTALLED_UINT); }

inline void SelectablePart::UnSetInCart() { PartState=static_cast<eCustomizePartState>(static_cast<unsigned int>(PartState)&MW_CPS_GAME_STATE_MASK); }

inline void SelectablePart::SetPartState(unsigned int state)
{
    PartState = static_cast<eCustomizePartState>(state);
}

bool CustomizationPartAllowsTradeIn(SelectablePart* part);

extern "C" { extern SelectablePart* CustomizationTemporaryPaintAllocations[3]; }
