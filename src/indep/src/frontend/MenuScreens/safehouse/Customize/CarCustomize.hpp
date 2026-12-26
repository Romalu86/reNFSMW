#pragma once
#include "../../../../Identifiers/Menus.hpp"
#include "FECustomize.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../menuscreens/common/FEIconScrollerMenu.hpp"
#include "../../../menuscreens/common/feUIWidgetMenu.hpp"
#include "../../../menuscreens/common/feArrayScrollerMenu.hpp"
#include "../../../../misc/Timer.hpp"

enum eCustomizeMeterConstants { CM_STAGE_1 = 0, CM_STAGE_2 = 1, CM_STAGE_3 = 2, CM_STAGE_4 = 3, CM_STAGE_5 = 4, NUM_SLIDER_STAGES = 5, NUM_STAGE_SEGMENTS = 10 };

class CustomizeMeter
{
public:
    CustomizeMeter();
    virtual ~CustomizeMeter();
    void Init(const char *pkg_name, const char *name, float min, float max, float current, float preview);
    void SetCurrent(float current);
    void SetPreview(float preview);
    void Draw();
    void SetVisibility(bool b);
private:
    float Min;
    float Max;
    float Current;
    float Preview;
    float PreviousPreview;
    int NumStages;
    FEImage *pMultiplier;
    FEImage *pMultiplierZoom;
    FEImage *pBases[NUM_STAGE_SEGMENTS];
    FEObject *pMeterGroup;
};

class FEShoppingCartItem : public FEStatWidget
{
public:
    FEShoppingCartItem(ShoppingCartItem *item);
    ~FEShoppingCartItem() ;
    void Show() ;
    void Hide() ;
    void Draw() ;
    void Position() ;
    void SetFocus(const char *parent_pkg) ;
    void UnsetFocus() ;
    void SetCheckScripts();
    void SetActiveScripts();
    void SetCheckIcon(FEImage *img);
    void SetTradeInString(FEString *string);
    ShoppingCartItem *GetItem();
private:
    void DrawPartName();
    unsigned int GetPerfPkgCatHash(Physics::Upgrades::Type phys_type);
    unsigned int GetPerfPkgLevelHash(int level);
    unsigned int GetCarPartCatHash(unsigned int slot_id);
    FEImage *pCheckIcon;
    FEString *pTradeInPrice;
    ShoppingCartItem *TheItem;
};

class CustomizeShoppingCart : public UIWidgetMenu
{
public:
    CustomizeShoppingCart(ScreenConstructorData *sd);
    ~CustomizeShoppingCart() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    static void ShowShoppingCart(const char *parent_pkg);
    FEShoppingCartItem *GetCurrentItem();
    void ToggleChecked();
    bool CanCheckout();
private:
    void SetMarkerBloomScript(unsigned int group, unsigned int bloom, ShoppingCartItem *item);
    void SetMarkerData(int num, ShoppingCartItem *item, int num_markers);
    int GetNumMarkersSpending(unsigned int slot_id);
    void SetMarkerAmounts();
    void RefreshHeader();
    void AddItem(ShoppingCartItem *item);
    void ClearUncheckedItems();
    void UncheckAllItems();
    void SetMarkerImages();
    void Setup() ;
    bool IsSlotIDNumberDecal(int slotID);
    void ToggleAllNumberDecals();
    static const char *pParentPkg;
    CustomizeMeter HeatMeter;
};

class CustomizeMainOption : public IconOption
{
public:
    CustomizeMainOption(const char *to_pkg, unsigned int tex_hash, unsigned int name_hash, unsigned int to_cat, unsigned int from_cat);
    ~CustomizeMainOption() ;
    void React(const char *pkg_name, unsigned int data, FEObject *obj, unsigned int param1, unsigned int param2) ;

    virtual bool IsStockOption() { return false; }
    const char *ToPkg;
    unsigned int Category;
    eCustomizePartState UnlockStatus;
};

class CustomizeCategoryScreen : public IconScrollerMenu
{
public:
    CustomizeCategoryScreen(ScreenConstructorData *sd);
    ~CustomizeCategoryScreen() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
protected:
    void RefreshHeader() ;
    int AddCustomOption(const char *to_pkg, unsigned int tex_hash, unsigned int name_hash, unsigned int to_cat);
    void Setup() ;
    bool bBackingOut;
    const char *BackToPkg;
    unsigned int Category;
    unsigned int FromCategory;
    CustomizeMeter HeatMeter;
};

class SetStockPartOption : public CustomizeMainOption
{
public:
    SetStockPartOption(SelectablePart *part, unsigned int icon, unsigned int to_cat);
    ~SetStockPartOption() ;
    void React(const char *pkg_name, unsigned int data, FEObject *obj, unsigned int param1, unsigned int param2) ;
    bool IsStockOption()  { return true; }
    SelectablePart* StockPart;
};

class CustomizeSub : public CustomizeCategoryScreen
{
public:
    CustomizeSub(ScreenConstructorData *sd);
    ~CustomizeSub() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
private:
    void RefreshHeader() ;
    void RemoveCarPart();
    void AddRemovalPart(unsigned int slot_id);
    CustomizeMainOption *FindInCartOption();
    void Setup() ;
    void SetupParts();
    void SetupPerformance();
    void SetupVisual();
    int GetRimBrandIndex(unsigned int brand);
    int GetVinylGroupIndex(int group);
    void SetupRimBrands();
    void SetupVinylGroups();
    void SetupDecalLocations();
    void SetupDecalPositions();
    int InstalledPartOptionIndex;
    int InCartPartOptionIndex;
    unsigned int TitleHash;
};

class CustomizeMain : public CustomizeCategoryScreen
{
public:
    CustomizeMain(ScreenConstructorData *sd);
    ~CustomizeMain() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
protected:
    void SetScreenNames();
    void RefreshHeader() ;
    void Setup() ;
    void BuildOptionsList();
private:
    void SwitchRooms();
    void SetTitle(bool isInBackroom);
protected:
    int iPerfIndex;
    int unusableMarkerCount_;
};

class CustomizePartOption : public IconOption
{
public:
    CustomizePartOption(SelectablePart *part, unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash, unsigned int unlock_blurb);
    ~CustomizePartOption() ;
    void React(const char *pkg_name, unsigned int data, FEObject *obj, unsigned int param1, unsigned int param2) ;
    void SetPart(SelectablePart *part);
    SelectablePart *GetPart();
    unsigned int GetUnlockBlurb() { return UnlockBlurb; }
protected:
    SelectablePart *ThePart;
    unsigned int UnlockBlurb;
};

class CustomizationScreenHelper
{
public:
    CustomizationScreenHelper(const char *pkg_name);
    virtual ~CustomizationScreenHelper();
    const char *GetPackageName();
    void DrawTitle();
    void SetTitleHash(unsigned int hash);
    unsigned int GetTitleHash();
    void SetInitComplete(bool b) { bInitComplete=b; }
    bool IsInitComplete();
    void SetCareerStatusIcon(eCustomizePartState state);
    void SetPlayerCarStatusIcon(eCustomizePartState state);
    void SetCashVisibility(bool visible);
    void SetUnlockOverlayState(bool show, unsigned int blurb_hash);
    void SetCareerStuff(SelectablePart *part, unsigned int cat, unsigned int tradeInValue);
    void SetPartStatus(SelectablePart *part, unsigned int unlock_blurb, int part_num, int max_parts);
    void FlashStatusIcon(eCustomizePartState state, bool play_sound);
    void PlayLocked();
    void PlayInCart();
    void PlayInstalled();
    void DrawMeters();
    void SetHeatValue(float f);
    void SetHeatPreview(float f);
private:
    const char *pPackageName;
    unsigned int TitleHash;
    bool bUnlockOverlayShowing;
    bool bInitComplete;
    CustomizeMeter HeatMeter;
};

class CustomizationScreen : public IconScrollerMenu
{
protected:
    void Setup()  = 0;
public:
    CustomizationScreen(ScreenConstructorData *sd);
    ~CustomizationScreen() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
protected:
    void RefreshHeader() ;
    void SetCareerStatusIcon(eCustomizePartState state);
    void SetPlayerCarStatusIcon(eCustomizePartState state);
    void AddPartOption(SelectablePart *part, unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash, unsigned int unlock_hash, bool locked);
    CustomizePartOption *GetSelectedOption();
    virtual SelectablePart *GetSelectedPart();
    virtual SelectablePart *FindInCartPart();
    void SetTitleHash(unsigned int title_hash);
    unsigned int GetCategory();
    unsigned int GetFromCategory();
    void SetCashVisibility(bool visible);
    void SetUnlockOverlayState(bool show, unsigned int blurb_hash);
    void PlayLocked();
    void PlayInCart();
    void PlayInstalled();
    virtual CustomizePartOption *FindMatchingOption(SelectablePart *to_find);
    unsigned int Category;
    unsigned int FromCategory;
    CustomizePartOption *pReplacingOption;
    CustomizationScreenHelper DisplayHelper;
    bool previewRefreshPending_;
    int lastScrollTick_;
};

enum eCustomizeHUDTextures { CHT_TACH_FILL = 0, CHT_TACH_LINES = 1, CHT_TURBO_LINES = 2, CHT_TACH_NEEDLE = 3, CHT_TURBO_NEEDLE = 4, CHT_NUM_TEXTURES = 5, CHT_DEFAULT_FILL_COLOR = 0xffffc373u, CHT_DEFAULT_NEEDLE_COLOR = 0xffffae40u, CHT_DEFAULT_LINE_COLOR = 0xffffffffu };

class CustomizeParts : public CustomizationScreen
{
public:
    CustomizeParts(ScreenConstructorData *sd);
    ~CustomizeParts() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    static bool TexturePackLoaded;
private:
    void RefreshHeader() ;
    void Setup() ;
    void LoadHudTextures();
    void LoadNextHudTexturePack();
    void TexturePackLoadedCallback();
    void TextureLoadedCallback();
    static void TexturePackLoadedCallbackAccessor(unsigned int parts_screen);
    static void TextureLoadedCallbackAccessor(unsigned int parts_screen);
    void ShowHudObjects();
    void SetHUDTextures();
    void SetHUDColors();
    int PacksLoadedCount;
    int TexturesLoadedCount;
    int TachRPM;
    bool bTexturesNeedUnload;
};

enum eCustomizeSpoilerFilter { CSF_NO_FILTER = -1, CSF_SPORT = 0, CSF_TUNER = 1, CSF_SPORT_CARBON = 2, CSF_TUNER_CARBON = 3, CSF_NUM_FILTERS = 4 };

class CustomizeSpoiler : public CustomizationScreen
{
public:
    CustomizeSpoiler(ScreenConstructorData *sd);
    ~CustomizeSpoiler() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
private:
    void RefreshHeader() ;
    void Setup() ;
    void BuildPartOptionListFromFilter(CarPart *installed);
    void ScrollFilters(eScrollDir dir);
    int TheFilter;
    unsigned int SelectedIndex[4];
};

class HUDLayerOption : public CustomizePartOption
{
public:
    HUDLayerOption(unsigned int layer, unsigned int icon_hash, unsigned int name_hash);
    ~HUDLayerOption() ;
    void React(const char *parent_pkg, unsigned int data, FEObject *obj, unsigned int param1, unsigned int param2) ;
    unsigned int GetLayer();
    unsigned int HUDLayer;
    bTList<SelectablePart> TheColors;
    SelectablePart *SelectedPart;
};

class HUDColorOption : public IconOption
{
public:
    HUDColorOption(SelectablePart *part);
    ~HUDColorOption() ;
    void React(const char *parent_pkg, unsigned int data, FEObject *obj, unsigned int param1, unsigned int param2) ;
    SelectablePart *ThePart;
    unsigned int color;
};

class CustomizeHUDColor : public CustomizationScreen
{
public:
    CustomizeHUDColor(ScreenConstructorData *sd);
    ~CustomizeHUDColor() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
private:
    void ScrollColors(eScrollDir dir);
    void AddLayerOption(unsigned int layer, unsigned int icon_hash, unsigned int name_hash);
    void Setup() ;
    void SetInitialColors();
    void SetHUDTextures();
    void RefreshHeader() ;
    void BuildColorOptions();
    bTList<HUDColorOption> ColorOptions;
    HUDColorOption *SelectedColor;
    FEObject *Cursor;
    bool bTexturesNeedUnload;
};

class CustomizeRims : public CustomizationScreen
{
public:
    CustomizeRims(ScreenConstructorData *sd);
    ~CustomizeRims() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
private:
    void ScrollRimSizes(eScrollDir dir);
    void Setup() ;
    void BuildRimsList(int selected_index);
    void RefreshHeader() ;
    unsigned int GetCategoryLanguageHash();
    unsigned int GetCategoryBrandHash();
    int InnerRadius;
    int MinRadius;
    int MaxRadius;
};

enum eCustomizePaintConstants { CP_NUM_PAINT_SWATCHES = 80, CP_RIM_PAINT_FILTER = 0, CP_BASE_PAINT_FILTER_GLOSS = 0, CP_BASE_PAINT_FILTER_METALLIC = 1, CP_BASE_PAINT_FILTER_PEARL = 2, CP_NUM_BASE_PAINT_FILTERS = 3, CP_FIRST_BASE_PAINT_FILTERS = 0, CP_LAST_BASE_PAINT_FILTERS = 2, CP_VINYL_PAINT_LAYER_1 = 0, CP_VINYL_PAINT_LAYER_2 = 1, CP_VINYL_PAINT_LAYER_3 = 2, CP_VINYL_NUM_COLORS = 3 };

class CustomizePaintDatum : public ArrayDatum
{
public:
    CustomizePaintDatum(SelectablePart *part, unsigned int unlock_blurb);
    ~CustomizePaintDatum() ;
    SelectablePart *ThePart;
    unsigned int UnlockBlurb;
};

class CustomizePaint : public CustomizationScreen
{
public:
    CustomizePaint(ScreenConstructorData *sd);
    ~CustomizePaint() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe) ;
private:
    unsigned int GetUnlockBlurb();
    SelectablePart *GetSelectedPart() ;
    SelectablePart *FindInCartPart() ;
    CustomizePartOption *FindMatchingOption(SelectablePart *to_find) ;
    void AddVinylAndColorsToCart();
    void ScrollFilters(eScrollDir dir);
    void RefreshHeader() ;
    void Setup() ;
    void SetupBasePaint();
    void SetupRimPaint();
    void SetupVinylColor();
    unsigned int CalcBrandHash(CarPart *part);
    void BuildSwatchList(unsigned int slot_id);
    int TheFilter;
    int SelectedIndex[CP_NUM_BASE_PAINT_FILTERS];
    CustomizePartOption MatchingPaint;
    ArrayScroller ThePaints;
    SelectablePart *VinylColors[CP_VINYL_NUM_COLORS];
    int NumRemapColors;
};

class CustomizeDecals : public CustomizationScreen
{
public:
    CustomizeDecals(ScreenConstructorData *sd);
    ~CustomizeDecals() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    static unsigned int CurrentDecalLocation;
private:
    unsigned int GetSlotIDFromCategory();
    void RefreshHeader() ;
    void BuildDecalList(unsigned int selected_name_hash);
    void Setup() ;
    bool bIsBlack;
};

class CustomizeNumbers : public MenuScreen
{
public:
    CustomizeNumbers(ScreenConstructorData *sd);
    ~CustomizeNumbers() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    unsigned int GetCategory();
    unsigned int GetFromCategory();
private:
    void ScrollNumbers(eScrollDir dir);
    void RefreshHeader();
    void Setup();
    bTList<SelectablePart> LeftNumberList;
    bTList<SelectablePart> RightNumberList;
    SelectablePart *TheLeftNumber;
    SelectablePart *TheRightNumber;
    unsigned int Category;
    unsigned int FromCategory;
    short LeftDisplayValue;
    short RightDisplayValue;
    bool bLeft;
    static bool bShowcaseOn;
    CustomizationScreenHelper DisplayHelper;
};

class CustomizePerformance : public CustomizationScreen
{
public:
    CustomizePerformance(ScreenConstructorData *sd);
    ~CustomizePerformance() ;
    void NotificationMessage(unsigned int msg, FEObject *pobj, unsigned int param1, unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe) ;
private:
    unsigned int GetPerfPkgDesc(Physics::Upgrades::Type type, int level, int line, bool turbo);
    unsigned int GetPerfPkgBrand(Physics::Upgrades::Type type, int level, int line);
    void RefreshHeader() ;
    void Setup() ;
    FEString *DescLines[3];
    FEImage *DescBullets[3];
    TwoStageSlider AccelSlider;
    TwoStageSlider HandlingSlider;
    TwoStageSlider TopSpeedSlider;
};

extern bool g_bCustomizeManagerHasControl, g_bTestCareerCustomization;

inline CustomizeMeter::~CustomizeMeter() {}

inline CustomizationScreenHelper::~CustomizationScreenHelper() {}

inline void CustomizationScreenHelper::PlayLocked() { FlashStatusIcon(CPS_LOCKED, true); }

inline void CustomizationScreenHelper::PlayInCart() { FlashStatusIcon(CPS_IN_CART, true); }

inline void CustomizationScreenHelper::PlayInstalled() { FlashStatusIcon(CPS_INSTALLED, true); }

inline void CustomizationScreenHelper::DrawMeters() { HeatMeter.Draw(); }

inline void CustomizationScreenHelper::SetHeatValue(float value) { HeatMeter.SetCurrent(value); }

inline void CustomizationScreenHelper::SetHeatPreview(float value) { HeatMeter.SetPreview(value); }

inline const char* CustomizationScreenHelper::GetPackageName() { return pPackageName; }

inline bool CustomizationScreenHelper::IsInitComplete() { return bInitComplete; }

inline FEShoppingCartItem::FEShoppingCartItem(ShoppingCartItem* item) : FEStatWidget(true), TheItem(item) {}

inline FEShoppingCartItem::~FEShoppingCartItem() {  }

inline SetStockPartOption::~SetStockPartOption() { delete StockPart; }

inline CustomizePartOption::~CustomizePartOption() { delete ThePart; }

inline void CustomizePartOption::React(const char* pkg_name , unsigned int message , FEObject* object , unsigned int param1 , unsigned int param2 ) {  }

inline CustomizeMainOption::~CustomizeMainOption() {  }

inline void CustomizeMainOption::React(const char* pkg_name , unsigned int message, FEObject* object , unsigned int param1 , unsigned int param2 ) { if (message == FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackageSwitch(ToPkg, Category, 0, false); }

inline FEShoppingCartItem* CustomizeShoppingCart::GetCurrentItem() { return static_cast<FEShoppingCartItem*>(pCurrentOption); }

inline ShoppingCartItem* FEShoppingCartItem::GetItem() { return TheItem; }

inline void FEShoppingCartItem::SetCheckIcon(FEImage* image) { pCheckIcon = image; }

inline void FEShoppingCartItem::SetTradeInString(FEString* string) { pTradeInPrice = string; }

inline CustomizeMainOption::CustomizeMainOption(const char* toPkg, unsigned int texture, unsigned int name, unsigned int toCategory, unsigned int fromCategory)
: IconOption(texture, name, 0), ToPkg(toPkg), UnlockStatus(CPS_AVAILABLE)
{ Category=toCategory | (fromCategory << 16); }

inline SetStockPartOption::SetStockPartOption(SelectablePart* part, unsigned int icon, unsigned int toCategory)
: CustomizeMainOption("", icon, FE_TEXT_CAR_CUSTOMIZE_STOCK, toCategory, toCategory), StockPart(part) { SetReactImmediately(true); }

inline CustomizePartOption::CustomizePartOption(SelectablePart* part, unsigned int texture, unsigned int name, unsigned int description, unsigned int unlock)
: IconOption(texture, name, description), ThePart(part), UnlockBlurb(unlock) {}

inline SelectablePart* CustomizePartOption::GetPart()
{ return ThePart; }

inline void CustomizePartOption::SetPart(SelectablePart* part)
{ ThePart = part; }

inline void CustomizationScreen::PlayLocked() { DisplayHelper.PlayLocked(); }

inline void CustomizationScreen::PlayInCart() { DisplayHelper.PlayInCart(); }

inline void CustomizationScreen::PlayInstalled() { DisplayHelper.PlayInstalled(); }

inline CustomizePartOption* CustomizationScreen::GetSelectedOption() { return static_cast<CustomizePartOption*>(Options.GetCurrentOption()); }

inline SelectablePart* CustomizationScreen::GetSelectedPart() { return GetSelectedOption()->GetPart(); }

inline void CustomizeParts::TextureLoadedCallbackAccessor(unsigned int parts_screen) { reinterpret_cast<CustomizeParts*>(parts_screen)->TextureLoadedCallback(); }

inline void CustomizeParts::TexturePackLoadedCallbackAccessor(unsigned int parts_screen) { reinterpret_cast<CustomizeParts*>(parts_screen)->TexturePackLoadedCallback(); }

inline unsigned int CustomizationScreen::GetCategory() { return Category; }

inline unsigned int CustomizationScreen::GetFromCategory() { return FromCategory; }

inline unsigned int CustomizeNumbers::GetCategory() { return Category; }

inline unsigned int CustomizeNumbers::GetFromCategory() { return FromCategory; }

inline void HUDLayerOption::React(const char* parent_pkg , unsigned int data , FEObject* object , unsigned int param1 , unsigned int param2 ) {  }

inline HUDLayerOption::~HUDLayerOption() {  }

inline HUDColorOption::HUDColorOption(SelectablePart* part)
: IconOption(0, 0, 0), ThePart(part) {}

inline void HUDColorOption::React(const char* parent_pkg , unsigned int data , FEObject* object , unsigned int param1 , unsigned int param2 ) {  }

inline HUDColorOption::~HUDColorOption() {}

inline CustomizePaintDatum::CustomizePaintDatum(SelectablePart* part, unsigned int unlock)
: ArrayDatum(FE_TEXTURE_BASEPOLY, 0), ThePart(part), UnlockBlurb(unlock) {}

inline CustomizePaintDatum::~CustomizePaintDatum() { delete ThePart; }

inline SelectablePart* CustomizePaint::GetSelectedPart() { return static_cast<CustomizePaintDatum*>(ThePaints.GetCurrentDatum())->ThePart; }

inline CustomizePaint::~CustomizePaint() { MatchingPaint.SetPart(0); }

inline CustomizeShoppingCart::~CustomizeShoppingCart() {}
inline CustomizeSub::~CustomizeSub() {}
inline CustomizeMain::~CustomizeMain() {}
inline CustomizeSpoiler::~CustomizeSpoiler() {}
inline CustomizeRims::~CustomizeRims() {}
inline CustomizeDecals::~CustomizeDecals() {}
inline CustomizeNumbers::~CustomizeNumbers() {}
inline CustomizePerformance::~CustomizePerformance() {}

inline void CustomizationScreenHelper::SetTitleHash(unsigned int hash) { TitleHash=hash; }
inline void CustomizationScreen::SetTitleHash(unsigned int title_hash) { DisplayHelper.SetTitleHash(title_hash); }

inline void CustomizeCategoryScreen::Setup() {}

inline unsigned int CustomizePaint::GetUnlockBlurb()
{
    return static_cast<CustomizePaintDatum*>(ThePaints.GetCurrentDatum())->UnlockBlurb;
}
