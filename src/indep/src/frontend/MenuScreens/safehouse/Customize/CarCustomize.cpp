#include "../../../../Identifiers/AsciiCodes.hpp"
#include "../../../../Identifiers/InterfaceValues.hpp"
#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Vehicles.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include "../Customize/CarCustomize.hpp"
#include <cstdint>
#include <new>
#include <utility>
#include <cstring>
#include "../../../MemoryCard/MemoryCard.hpp"
#include "../../../RaceStarter.hpp"
#include "../../../../Generated/attribsys/classes/frontend.h"
#include "CustomizeManager.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageManager.hpp"
#include <cstdarg>
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include "../../../../feng/FEImage.h"
#include "../../../../feng/FEString.h"
namespace
{
template<class T, class A0>
T* AllocateCustomizationOption(A0 constructorArg1)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(constructorArg1); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A0, class A1, class A2>
T* AllocateCustomizationOption(A0 constructorArg1, A1 constructorArg2, A2 constructorArg3)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(constructorArg1, constructorArg2, constructorArg3); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A0, class A1, class A2, class A3, class A4>
T* AllocateCustomizationOption(A0 constructorArg1, A1 constructorArg2, A2 constructorArg3, A3 constructorArg4, A4 constructorArg5)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(constructorArg1, constructorArg2, constructorArg3, constructorArg4, constructorArg5); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
T* AllocateCustomizationOption(CarPart* carPart, A1 constructorArg2, A2 constructorArg3, A3 constructorArg4, A4 constructorArg5, A5 constructorArg6, A6 constructorArg7, A7 constructorArg8)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(carPart, constructorArg2, constructorArg3, constructorArg4, constructorArg5, constructorArg6, constructorArg7, constructorArg8); }
    catch (...) { ::operator delete[](memory); throw; }
}
void ClearFirstNumberCartState(bTList<SelectablePart>& parts, unsigned int mask)
{
    for (SelectablePart* part = parts.GetHead(); part != parts.EndOfList(); part = part->GetNext())
    {
        if (part->IsInCart())
        {
            part->SetPartState(static_cast<unsigned int>(part->GetPartState()) & mask);
            break;
        }
    }
}

}

enum eLanguages;
eLanguages GetCurrentLanguage();
char* GetLocalizedString(unsigned int string_label);
bool DoesStringExist(unsigned int label);
int FEngMapJoyParamToJoyport(int feng_param);

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

CustomizeMeter::CustomizeMeter()
    : Min(0.0f), Max(1.0f), Current(0.0f), Preview(0.0f), PreviousPreview(0.0f),
      NumStages(5), pMultiplier(0), pMeterGroup(0)
{
    for (int i = 0; i < 10; ++i) pBases[i] = 0;
}

void CustomizeMeter::SetCurrent(float current)
{
    const float lower = Min;
    const float clamped = current > lower ? current : lower;
    const float upper = Max;
    Current = clamped < upper ? clamped : upper;
}

void CustomizeMeter::SetPreview(float preview)
{
    PreviousPreview = Preview;
    const float lower = Min;
    const float clamped = preview > lower ? preview : lower;
    const float upper = Max;
    Preview = clamped < upper ? clamped : upper;
}

void CustomizeMeter::Init(const char* pkg_name, const char* name , float min, float max, float current, float preview)
{
    Min = min;
    Max = max;
    SetCurrent(current);
    SetPreview(preview);
    pMultiplier = FEngFindImage(pkg_name, FE_CUSTOM_HEAT_MULTIPLIER);
    pMultiplierZoom = FEngFindImage(pkg_name, FE_CUSTOM_MULTIPLIER_ZOOM);
    pMeterGroup = FEngFindObject(pkg_name, FE_CUSTOM_METER_GROUP);
    for (int i = 0; i < 10; ++i)
        pBases[i] = FEngFindImage(pkg_name, FEngHashString("HEAT_BASE_LED_%d", i + 1));
}

void CustomizeMeter::Draw()
{
    float multiplier = 1.0f;
    float stageBottom = Min;
    while (Preview - stageBottom >= 1.0f)
    {
        stageBottom += 1.0f;
        multiplier += 1.0f;
    }
    multiplier = multiplier < 5.0f ? multiplier : 5.0f;
    FEngSetTextureHash(pMultiplier, FEngHashString("HEAT_X%.0f", multiplier));
    FEngSetTextureHash(pMultiplierZoom, FEngHashString("HEAT_X%.0f", multiplier));
    if (PreviousPreview != Preview) FEngSetScript(pMultiplierZoom, FE_KEY_ZOOM, true);
    float value = stageBottom + 1.0f;
    int segment = 10;
    while (value >= stageBottom && segment >= 0)
    {
        --segment;
        value -= 0.1f;
        unsigned int script;
        if (value + 0.0005f >= Current) script = FE_KEY_OFF;
        else if (value + 0.0005f >= Preview) script = FE_KEY_COOL;
        else script = FE_KEY_ON;
        FEngSetScript(pBases[segment], script, true);
    }
}

void CustomizeMeter::SetVisibility(bool visible)
{
    if (visible) FEngSetVisible(pMeterGroup);
    else FEngSetInvisible(pMeterGroup);
}

CustomizationScreenHelper::CustomizationScreenHelper(const char* pkg_name)
    : pPackageName(pkg_name), TitleHash(0), bUnlockOverlayShowing(false), bInitComplete(false), HeatMeter()
{
    const FECarRecord* tuningCar=gCarCustomizeManager.GetTuningCar();
    FECareerRecord* tuningCareer=tuningCar?FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(tuningCar->CareerHandle):0;
    float current = tuningCareer?tuningCareer->GetVehicleHeat():-1.0f;
    float preview = gCarCustomizeManager.GetCartHeat();
    HeatMeter.Init(pPackageName, "HEAT_METER", 1.0f, 5.0f, current, preview);
}

void CustomizationScreenHelper::DrawTitle()
{
    char title[64];
    bSNPrintf(title, 64, "%s", GetLocalizedString(TitleHash));
    eLanguages language = GetCurrentLanguage();
    if (static_cast<int>(language) != 2 && static_cast<int>(language) != 13)
        if (title[0]) {
            char* titleCursor=title;
            do {
                char ch=*titleCursor;
                if (ch>='A' && ch<='Z') ch=static_cast<char>(ch|ASCII_LOWERCASE_BIT);
                *titleCursor++=ch;
            } while (*titleCursor);
        }
    FEPrintf(pPackageName, FE_KEY_TITLE_GROUP, "%s", title);
}

void CustomizationScreenHelper::SetCareerStatusIcon(eCustomizePartState state)
{
    switch (state)
    {
    case CPS_NEW:
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_GROUP));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_STATUS_GROUP), FE_CUSTOM_STATUS_GROUP);
        if (FEngGetScript(GetPackageName(), FE_CUSTOM_STATUS_GROUP, FE_KEY_BLINK))
            FEngSetScript(GetPackageName(), FE_CUSTOM_STATUS_GROUP, FE_KEY_BLINK, true);
        break;
    case CPS_LOCKED:
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_GROUP));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_STATUS_GROUP), FE_TEXTURE_GENERIC_LOCK_ITEM);
        if (FEngGetScript(GetPackageName(), FE_CUSTOM_STATUS_GROUP, FE_KEY_APPEAR))
            FEngSetScript(GetPackageName(), FE_CUSTOM_STATUS_GROUP, FE_KEY_APPEAR, true);
        break;
    case CPS_AVAILABLE:
        FEngSetScript(GetPackageName(), FE_CUSTOM_STATUS_GROUP, FE_KEY_HIDE, true);
        break;
    }
}

void CustomizationScreenHelper::SetPlayerCarStatusIcon(eCustomizePartState state)
{
    switch (state)
    {
    case CPS_IN_CART:
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_ICON));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_STATUS_ICON), FE_TEXTURE_GENERIC_CART);
        break;
    case CPS_INSTALLED:
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_ICON));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_STATUS_ICON), FE_TEXTURE_GENERIC_CHECK);
        break;
    case CPS_AVAILABLE:
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_ICON));
        break;
    }
}

void CustomizationScreenHelper::SetCashVisibility(bool visible)
{
    const char* package = pPackageName;
    if (visible) FEngSetVisible(FEngFindObject(package, FE_CUSTOM_STATUS_DETAIL));
    else FEngSetInvisible(FEngFindObject(package, FE_CUSTOM_STATUS_DETAIL));
}

void CustomizationScreenHelper::SetUnlockOverlayState(bool show, unsigned int blurb_hash)
{
    unsigned int script = FE_KEY_APPEAR;
    bUnlockOverlayShowing = show;
    if (show) FEngSetLanguageHash(pPackageName, FE_CUSTOM_DESCRIPTION, blurb_hash);
    else script = FE_KEY_LEAVE;
    FEngSetScript(pPackageName, FE_CUSTOM_DESCRIPTION_SCRIPT, script, true);
}

void CustomizationScreenHelper::FlashStatusIcon(eCustomizePartState state, bool play_sound)
{
    unsigned int object_hash = 0;
    switch (state)
    {
    case CPS_LOCKED: object_hash = FE_CUSTOM_STATUS_GROUP; break;
    case CPS_INSTALLED:
    case CPS_IN_CART: object_hash = FE_CUSTOM_STATUS_ICON; break;
    }
    FEngSetScript(pPackageName, object_hash, FE_KEY_BLINK, true);
    if (play_sound) g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
}

void CustomizationScreenHelper::SetPartStatus(SelectablePart* part, unsigned int unlock_blurb, int part_num, int max_parts)
{
    if (part)
    {
        unsigned int playerState = part->GetPartState() & CPS_PLAYER_STATE_MASK;
        if (playerState == CPS_INSTALLED) SetPlayerCarStatusIcon(CPS_INSTALLED);
        else if (playerState == CPS_IN_CART) SetPlayerCarStatusIcon(CPS_IN_CART);
        else SetPlayerCarStatusIcon(CPS_AVAILABLE);
        if ((part->GetPartState() & CPS_GAME_STATE_MASK) == CPS_LOCKED && unlock_blurb)
        {
            if (bInitComplete) SetUnlockOverlayState(true, unlock_blurb);
            SetCareerStatusIcon(CPS_LOCKED);
        }
        else
        {
            if (bUnlockOverlayShowing) SetUnlockOverlayState(false, 0);
            if ((part->GetPartState() & CPS_GAME_STATE_MASK) == CPS_NEW) SetCareerStatusIcon(CPS_NEW);
            else SetCareerStatusIcon(CPS_AVAILABLE);
        }
    }
    FEPrintf(pPackageName, FE_KEY_NUMBER, "%$d", part_num);
    FEPrintf(pPackageName, FE_CUSTOM_MAXIMUM, "%$d", max_parts);
}

#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"

void FEShoppingCartItem::Show()
{
    FEStatWidget::Show();
    FEngSetVisible(pTradeInPrice);
    FEngSetVisible(pCheckIcon);
}

void FEShoppingCartItem::Hide()
{
    FEStatWidget::Hide();
    FEngSetInvisible(pTradeInPrice);
    FEngSetInvisible(pCheckIcon);
}

void FEShoppingCartItem::Position()
{
    FEngSetTopLeft(pCheckIcon, GetTopLeftX(), GetTopLeftY() - 4.0f);
    FEngSetTopLeft(GetTitleObject(), GetTopLeftX() + 36.0f, GetTopLeftY());
    float x, y;
    float top = GetTopLeftY();
    FEngGetTopLeft(pTradeInPrice, x, y);
    FEngSetTopLeft(pTradeInPrice, x, top);
    float dataX = GetDataPosX();
    FEngGetBottomRight(pTradeInPrice, x, y);
    FEngSetBottomRight(pTradeInPrice, dataX + 16.0f, y);
    top = GetTopLeftY();
    FEngGetTopLeft(GetDataObject(), x, y);
    FEngSetTopLeft(GetDataObject(), x, top);
    dataX = GetDataPosX();
    FEngGetBottomRight(GetDataObject(), x, y);
    FEngSetBottomRight(GetDataObject(), dataX + 104.0f, y);
    if (GetBacking()) FEngSetTopLeft(GetBacking(), GetTopLeftX() - GetBackingOffsetX(), GetTopLeftY() - GetBackingOffsetY());
}

void FEShoppingCartItem::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), FE_KEY_HIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_HIGHLIGHT, true);
    FEngSetScript(pTradeInPrice, FE_KEY_HIGHLIGHT, true);
    if (GetBacking())
    {
        FEngSetVisible(GetBacking());
        FEngSetScript(GetBacking(), FE_KEY_HIGHLIGHT, true);
    }
}

void FEShoppingCartItem::UnsetFocus()
{
    unsigned int script = FE_KEY_UNHIGHLIGHT;
    if (!TheItem->IsActive()) script = FE_KEY_GREY;
    FEngSetScript(GetTitleObject(), script, true);
    FEngSetScript(GetDataObject(), script, true);
    FEngSetScript(pTradeInPrice, script, true);
    if (GetBacking())
    {
        FEngSetInvisible(GetBacking());
        FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
    }
}

void FEShoppingCartItem::SetCheckScripts()
{
    if (TheItem->IsActive()) FEngSetScript(pCheckIcon, FE_KEY_CHECKED, true);
    else FEngSetScript(pCheckIcon, FE_KEY_UNCHECKED, true);
}

void FEShoppingCartItem::SetActiveScripts()
{
    if (!TheItem->IsActive()) FEngSetScript(pCheckIcon, FE_KEY_GREY, true);
}

unsigned int FEShoppingCartItem::GetPerfPkgLevelHash(int level)
{
    switch (level)
    {
    case 1: return FE_TEXT_STREET;
    case 2: return FE_TEXT_SUPER_STREET;
    case 3: return FE_TEXT_RACE;
    case 4: return FE_TEXT_PRO;
    case 5: return FE_TEXT_SUPER_PRO;
    case 6: return FE_TEXT_ULTIMATE;
    default: return FE_TEXT_STOCK;
    }
}

unsigned int FEShoppingCartItem::GetCarPartCatHash(unsigned int slot_id)
{
    switch (slot_id)
    {
    case 23: return FE_TEXT_BODY_KITS;
    case 44: return FE_TEXT_SPOILERS;
    case 62: return FE_TEXT_ROOF_SCOOPS;
    case 63: return FE_TEXT_HOODS;
    case 66: return FE_TEXT_RIMS;
    case 76: return FE_TEXT_PAINT;
    case 77: return FE_TEXT_VINYLS;
    case 78: return FE_TEXT_RIM_PAINT;
    case 83: return FE_TEXT_WINDSHIELD;
    case 91: return FE_TEXT_REAR_WINDOW;
    case 99: case 100: case 101: case 102: case 103: case 104: return FE_TEXT_LEFT_DOOR;
    case 107: case 108: case 109: case 110: case 111: case 112: return FE_TEXT_RIGHT_DOOR;
    case 113: return FE_TEXT_NUMBERS;
    case 115: return FE_TEXT_LEFT_QUARTER_PANEL;
    case 123: return FE_TEXT_RIGHT_QUARTER_PANEL;
    case 131: return FE_TEXT_WINDOW_TINT;
    case 132: return FE_TEXT_CUSTOM_GAUGES;
    default: return 0;
    }
}

unsigned int FEShoppingCartItem::GetPerfPkgCatHash(Physics::Upgrades::Type phys_type)
{
    switch (phys_type)
    {
    case static_cast<Physics::Upgrades::Type>(0): return FE_TEXT_TIRES;
    case static_cast<Physics::Upgrades::Type>(1): return FE_TEXT_CAR_CUSTOMIZE_BRAKES;
    case static_cast<Physics::Upgrades::Type>(2): return FE_TEXT_SUSPENSION;
    case static_cast<Physics::Upgrades::Type>(3): return FE_TEXT_TRANSMISSION;
    case static_cast<Physics::Upgrades::Type>(4): return FE_TEXT_ENGINE;
    case static_cast<Physics::Upgrades::Type>(5): return gCarCustomizeManager.IsTurbo() ? FE_TEXT_CAR_CUSTOMIZE_TURBO : FE_TEXT_CAR_CUSTOMIZE_SUPERCHARGER;
    case static_cast<Physics::Upgrades::Type>(6): return FE_TEXT_CAR_CUSTOMIZE_NITROUS;
    default: return 0;
    }
}

bool CustomizeShoppingCart::IsSlotIDNumberDecal(int slotID)
{
    if (slotID == 113 || slotID == 114 || slotID == 105 || slotID == 106)
        return true;
    return false;
}

CustomizeMainOption* CustomizeSub::FindInCartOption()
{
    return InCartPartOptionIndex ? static_cast<CustomizeMainOption*>(Options.GetOption(InCartPartOptionIndex)) : 0;
}

int CustomizeSub::GetVinylGroupIndex(int group)
{
    switch (group)
    {
    case 0: return 2;
    case 1: return 3;
    case 2: return 4;
    case 3: return 5;
    case 4: return 6;
    case 5: return 7;
    case 6: return 8;
    case 7: return 9;
    default: return 1;
    }
}

void CustomizeShoppingCart::ToggleAllNumberDecals()
{
    int count = gCarCustomizeManager.GetNumCartItems();
    for (int i = 0; i < count; ++i)
    {
        ShoppingCartItem* item = gCarCustomizeManager.GetCartItem(i);
        if (item && item->GetBuyingPart() && IsSlotIDNumberDecal(item->GetBuyingPart()->GetSlotID())) item->ToggleActive();
    }
}

void CustomizeShoppingCart::ToggleChecked()
{
    if (!GetCurrentItem()) return;
    ShoppingCartItem* item = GetCurrentItem()->GetItem();
    if (item)
    {
        item->ToggleActive();
        if (item->GetBuyingPart() && IsSlotIDNumberDecal(item->GetBuyingPart()->GetSlotID()))
        {
            ToggleAllNumberDecals();
            item->ToggleActive();
        }
    }
    GetCurrentItem()->SetCheckScripts();
    GetCurrentItem()->Draw();
}

void CustomizeShoppingCart::UncheckAllItems()
{
    for (ShoppingCartItem* item = gCarCustomizeManager.GetFirstCartItem();
         item != gCarCustomizeManager.GetLastCartItem()->GetNext(); item = item->GetNext())
        if (item->IsActive()) item->ToggleActive();
    for (FEWidget* widget = Options.GetHead(); widget != Options.EndOfList(); widget = widget->GetNext())
    {
        static_cast<FEShoppingCartItem*>(widget)->SetCheckScripts();
        widget->Draw();
    }
}

bool CustomizeShoppingCart::CanCheckout()
{
    if (((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) && !gCarCustomizeManager.IsInBackRoom())
    {
        int cash = FEDatabase->GetUserProfile(0)->GetCareer()->GetCash();
        return gCarCustomizeManager.GetCartTotal(CCT_TOTAL) <= cash;
    }
    return true;
}

int CustomizeShoppingCart::GetNumMarkersSpending(unsigned int slot_id)
{
    ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(slot_id);
    return item && item->IsActive() ? 1 : 0;
}

void CustomizeShoppingCart::SetMarkerData(int number, ShoppingCartItem* item , int num_markers)
{
    FEngSetScript(GetPackageName(), FEngHashString("MARKER_GROUP_%d", number), num_markers ? FE_KEY_NORMAL : FE_KEY_GREY, true);
    FEPrintf(GetPackageName(), FEngHashString("MARKER_NUM_%d", number), "%$d", num_markers);
    FEPrintf(GetPackageName(), FEngHashString("MARKER_BLOOM_%d", number), "%$d", num_markers);
}

void FEShoppingCartItem::Draw()
{
    FEngSetTextureHash(pCheckIcon, TheItem->IsActive() ? FE_TEXTURE_GENERIC_CHECK : FE_TEXTURE_GENERIC_UNCHECK);
    DrawPartName();
    if (TheItem->GetTradeInPart() && ((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) && !gCarCustomizeManager.IsInBackRoom())
        FEPrintf(pTradeInPrice, "%$d", TheItem->GetTradeInPrice());
    else FEPrintf(pTradeInPrice, "");
    if (((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) && !gCarCustomizeManager.IsInBackRoom())
        FEPrintf(GetDataObject(), "%$d", TheItem->GetPartPrice());
    else FEPrintf(GetDataObject(), "");
}

unsigned int TranslateCustomizeCatToMarker(eCustomizeCategory category)
{
    switch (category)
    {
    case static_cast<eCustomizeCategory>(MW_CC_BODY_KIT): return static_cast<FEMarkerManager::ePossibleMarker>(8);
    case static_cast<eCustomizeCategory>(MW_CC_SPOILERS): return static_cast<FEMarkerManager::ePossibleMarker>(10);
    case static_cast<eCustomizeCategory>(MW_CC_RIM_BRANDS): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_5_ZIGEN): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ADR): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_BBS): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ENKEI): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_KONIG): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_LOWENHART): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_RACING_HART): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_OZ): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_VOLK): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ROJA): return static_cast<FEMarkerManager::ePossibleMarker>(11);
    case static_cast<eCustomizeCategory>(MW_CC_HOODS): return static_cast<FEMarkerManager::ePossibleMarker>(9);
    case static_cast<eCustomizeCategory>(MW_CC_ROOF_SCOOPS): return static_cast<FEMarkerManager::ePossibleMarker>(12);
    case static_cast<eCustomizeCategory>(MW_CC_TRANSMISSION): return static_cast<FEMarkerManager::ePossibleMarker>(7);
    case static_cast<eCustomizeCategory>(MW_CC_SUSPENSION): return static_cast<FEMarkerManager::ePossibleMarker>(5);
    case static_cast<eCustomizeCategory>(MW_CC_NITROUS): return static_cast<FEMarkerManager::ePossibleMarker>(3);
    case static_cast<eCustomizeCategory>(MW_CC_TIRES): return static_cast<FEMarkerManager::ePossibleMarker>(6);
    case static_cast<eCustomizeCategory>(MW_CC_BRAKES): return static_cast<FEMarkerManager::ePossibleMarker>(1);
    case static_cast<eCustomizeCategory>(MW_CC_FORCED_INDUCTION): return static_cast<FEMarkerManager::ePossibleMarker>(4);
    case static_cast<eCustomizeCategory>(MW_CC_VINYL_TYPES): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_FLAME): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_TRIBAL): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_STRIPE): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_RACING_FLAG): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_NATIONAL_FLAG): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_BODY): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_UNIQUE): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_CONTEST): return static_cast<FEMarkerManager::ePossibleMarker>(14);
    case static_cast<eCustomizeCategory>(MW_CC_RIM_PAINT): case static_cast<eCustomizeCategory>(MW_CC_PAINT): return static_cast<FEMarkerManager::ePossibleMarker>(16);
    case static_cast<eCustomizeCategory>(MW_CC_DECAL_LOCATION): case static_cast<eCustomizeCategory>(MW_CC_DECAL_WINDSHIELD): case static_cast<eCustomizeCategory>(MW_CC_DECAL_REAR_WINDOW): case static_cast<eCustomizeCategory>(MW_CC_DECAL_LEFT_DOOR): case static_cast<eCustomizeCategory>(MW_CC_DECAL_RIGHT_DOOR): case static_cast<eCustomizeCategory>(MW_CC_DECAL_LEFT_QP): case static_cast<eCustomizeCategory>(MW_CC_DECAL_RIGHT_QP): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_1): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_2): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_3): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_4): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_5): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_6): return static_cast<FEMarkerManager::ePossibleMarker>(15);
    case static_cast<eCustomizeCategory>(MW_CC_CUSTOM_HUD): return static_cast<FEMarkerManager::ePossibleMarker>(13);
    case static_cast<eCustomizeCategory>(MW_CC_ENGINE): return static_cast<FEMarkerManager::ePossibleMarker>(2);
    default: return static_cast<FEMarkerManager::ePossibleMarker>(0);
    }
}

int GetNumMarkersFromCategory(eCustomizeCategory category)
{
    int count = 0;
    switch (category)
    {
    case CC_PARTS:
        count += GetNumMarkersFromCategory(CC_BODY_KIT);
        count += GetNumMarkersFromCategory(CC_SPOILERS);
        count += GetNumMarkersFromCategory(CC_RIM_BRANDS);
        count += GetNumMarkersFromCategory(CC_HOODS);
        count += GetNumMarkersFromCategory(CC_ROOF_SCOOPS);
        count += GetNumMarkersFromCategory(CC_CUSTOM_HUD);
        return count;
    case CC_PERFORMANCE:
        count += GetNumMarkersFromCategory(CC_ENGINE);
        count += GetNumMarkersFromCategory(CC_TRANSMISSION);
        count += GetNumMarkersFromCategory(CC_SUSPENSION);
        count += GetNumMarkersFromCategory(CC_NITROUS);
        count += GetNumMarkersFromCategory(CC_TIRES);
        count += GetNumMarkersFromCategory(CC_BRAKES);
        count += GetNumMarkersFromCategory(CC_FORCED_INDUCTION);
        return count;
    case CC_VISUAL:
        count += GetNumMarkersFromCategory(CC_PAINT);
        count += GetNumMarkersFromCategory(CC_VINYL_TYPES);
        count += GetNumMarkersFromCategory(CC_DECAL_LOCATION);
        return count;
    default: return TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(TranslateCustomizeCatToMarker(category)), 0);
    }
}

extern const char* g_pCustomizeShoppingCartPkg;

void CustomizeShoppingCart::ShowShoppingCart(const char* parent_pkg)
{
    pParentPkg = parent_pkg;
    cFEng::Get()->QueuePackagePush(g_pCustomizeShoppingCartPkg, 0, 0, false);
}

unsigned int GetMarkerNameFromCategory(eCustomizeCategory category)
{
    switch (category)
    {
    case static_cast<eCustomizeCategory>(MW_CC_BODY_KIT): return FE_TEXT_BODY_KIT_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_SPOILERS): return FE_TEXT_SPOILER_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_RIM_BRANDS): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_5_ZIGEN): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ADR): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_BBS): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ENKEI): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_KONIG): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_LOWENHART): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_RACING_HART): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_OZ): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_VOLK): case static_cast<eCustomizeCategory>(MW_CC_RIM_BRAND_ROJA): return FE_TEXT_RIMS_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_HOODS): return FE_TEXT_HOOD_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_ROOF_SCOOPS): return FE_TEXT_ROOF_SCOOP_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_TRANSMISSION): return FE_TEXT_TRANSMISSION_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_SUSPENSION): return FE_TEXT_SUSPENSION_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_NITROUS): return FE_TEXT_NITROUS_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_TIRES): return FE_TEXT_TIRE_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_BRAKES): return FE_TEXT_BRAKE_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_ENGINE): return FE_TEXT_ENGINE_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_PAINT): return FE_TEXT_PAINT_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_VINYL_TYPES): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_FLAME): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_TRIBAL): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_STRIPE): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_RACING_FLAG): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_NATIONAL_FLAG): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_BODY): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_UNIQUE): case static_cast<eCustomizeCategory>(MW_CC_VINYL_GROUP_CONTEST): return FE_TEXT_VINYL_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_DECAL_LOCATION): case static_cast<eCustomizeCategory>(MW_CC_DECAL_WINDSHIELD): case static_cast<eCustomizeCategory>(MW_CC_DECAL_REAR_WINDOW): case static_cast<eCustomizeCategory>(MW_CC_DECAL_LEFT_DOOR): case static_cast<eCustomizeCategory>(MW_CC_DECAL_RIGHT_DOOR): case static_cast<eCustomizeCategory>(MW_CC_DECAL_LEFT_QP): case static_cast<eCustomizeCategory>(MW_CC_DECAL_RIGHT_QP): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_1): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_2): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_3): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_4): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_5): case static_cast<eCustomizeCategory>(MW_CC_DECAL_SLOT_6): return FE_TEXT_DECAL_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_CUSTOM_HUD): return FE_TEXT_CUSTOM_GAUGE_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_PARTS): return FE_TEXT_PARTS_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_PERFORMANCE): return FE_TEXT_PERFORMANCE_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_VISUAL): return FE_TEXT_VISUAL_MARKERS;
    case static_cast<eCustomizeCategory>(MW_CC_FORCED_INDUCTION): return gCarCustomizeManager.IsTurbo() ? FE_TEXT_TURBO_MARKERS : FE_TEXT_SUPERCHARGER_MARKERS;
    default: return 0;
    }
}

void CustomizationScreenHelper::SetCareerStuff(SelectablePart* part, unsigned int category, unsigned int tradeInValue)
{
    if (((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization))
    {
        if (gCarCustomizeManager.IsInBackRoom())
        {
            FEngSetLanguageHash(pPackageName, FE_CUSTOM_MARKER_NAME, GetMarkerNameFromCategory(static_cast<eCustomizeCategory>(category)));
            FEPrintf(pPackageName, FE_CUSTOM_MARKER_PRICE, "1");
            FEPrintf(pPackageName, FE_CUSTOM_MARKER_COUNT, "%$d", GetNumMarkersFromCategory(static_cast<eCustomizeCategory>(category)));
        }
        else
        {
            if (part) FEPrintf(pPackageName, FE_CUSTOM_PART_PRICE, "%$d", part->GetPrice());
            else if (gCarCustomizeManager.GetTempColoredPart()) FEPrintf(pPackageName, FE_CUSTOM_PART_PRICE, "%$d", gCarCustomizeManager.GetTempColoredPart()->GetPrice());
            else FEPrintf(pPackageName, FE_CUSTOM_PART_PRICE, "-1");
            FEPrintf(pPackageName, FE_CUSTOM_AVAILABLE_CASH, "%$d", FEDatabase->GetUserProfile(0)->GetCareer()->GetCash());
            FEPrintf(pPackageName, FE_CUSTOM_CART_COST, "%$d", gCarCustomizeManager.GetCartTotal(CCT_TOTAL));
            FEPrintf(pPackageName, FE_CUSTOM_TRADE_VALUE, "%$d", tradeInValue);
        }
        const FECarRecord* tuningCar=gCarCustomizeManager.GetTuningCar();
        FECareerRecord* tuningCareer=tuningCar?FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(tuningCar->CareerHandle):0;
        HeatMeter.SetCurrent(tuningCareer?tuningCareer->GetVehicleHeat():-1.0f);
        HeatMeter.SetPreview(gCarCustomizeManager.GetPreviewHeat(part));
        HeatMeter.Draw();
    }
    else
    {
        SetCareerStatusIcon(CPS_AVAILABLE);
        SetCashVisibility(false);
        HeatMeter.SetVisibility(false);
        FEngSetInvisible(FEngFindObject(pPackageName, FE_CUSTOM_HEAT_GROUP));
        FEngSetInvisible(FEngFindObject(pPackageName, FE_KEY_REPUTATION_GROUP));
    }
}

SelectablePart* CustomizationScreen::FindInCartPart()
{
    for (IconOption* option = Options.GetHead(); !Options.IsEndOfList(option); option = option->GetNext())
    {
        SelectablePart* part = static_cast<CustomizePartOption*>(option)->GetPart();
        if (part && (static_cast<unsigned int>(part->GetPartState()) & MW_CPS_PLAYER_STATE_MASK_INT) == CPS_IN_CART) return part;
    }
    return 0;
}

CustomizePartOption* CustomizationScreen::FindMatchingOption(SelectablePart* to_find)
{
    for (IconOption* option = Options.GetHead(); !Options.IsEndOfList(option); option = option->GetNext())
    {
        SelectablePart* part = static_cast<CustomizePartOption*>(option)->GetPart();
        if (to_find->IsPerformancePkg())
        {
            if (part->GetPhysicsType() == to_find->GetPhysicsType() && part->GetUpgradeLevel() == to_find->GetUpgradeLevel()) return static_cast<CustomizePartOption*>(option);
        }
        else if (part->GetPart() == to_find->GetPart()) return static_cast<CustomizePartOption*>(option);
    }
    return 0;
}

SelectablePart* CustomizePaint::FindInCartPart()
{
    int count = ThePaints.GetNumDatum();
    for (int i = 0; i < count; ++i)
    {
        CustomizePaintDatum* datum = static_cast<CustomizePaintDatum*>(ThePaints.GetDatumAt(i));
        if ((static_cast<unsigned int>(datum->ThePart->GetPartState()) & MW_CPS_PLAYER_STATE_MASK_INT) == CPS_IN_CART) return datum->ThePart;
    }
    return 0;
}

CustomizePartOption* CustomizePaint::FindMatchingOption(SelectablePart* to_find)
{
    int count = ThePaints.GetNumDatum();
    for (int i = 0; i < count; ++i)
    {
        CustomizePaintDatum* datum = static_cast<CustomizePaintDatum*>(ThePaints.GetDatumAt(i));
        if (datum->ThePart->GetPart() == to_find->GetPart())
        {
            MatchingPaint.SetPart(datum->ThePart);
            return &MatchingPaint;
        }
    }
    return 0;
}

#include "../../../../ecstasy/Texture.hpp"

bool CustomizeHUDTexPackResources[11]={};
unsigned int CustomizeHUDTexTextureResources[11][5]={};
#pragma bss_seg(push, ".bss$W90")
bool CustomizeParts::TexturePackLoaded;
#pragma bss_seg(pop)
bool CustomizeNumbers::bShowcaseOn=false;
#pragma data_seg(push, ".data$953")
unsigned int CustomizeDecals::CurrentDecalLocation=MW_CC_DECAL_WINDSHIELD_UINT;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$952")
const char* CustomizeShoppingCart::pParentPkg="";
#pragma data_seg(pop)

void CustomizeParts::LoadNextHudTexturePack()
{
    char filename[64];
    bSPrintf(filename, "GLOBAL\\HUDS_Custom_%2.2d.bin", PacksLoadedCount);
    CustomizeHUDTexPackResources[PacksLoadedCount] = eLoadStreamingTexturePack(filename, TexturePackLoadedCallbackAccessor, reinterpret_cast<unsigned int>(this), 0) != 0;
}

void CustomizeParts::LoadHudTextures()
{
    PacksLoadedCount = 0;
    LoadNextHudTexturePack();
}

void CustomizeParts::TexturePackLoadedCallback()
{
    ++PacksLoadedCount;
    int hud = PacksLoadedCount - 1;
    CustomizeHUDTexTextureResources[hud][0] = FEngHashString("TACH_FILL_%2.2d", hud);
    CustomizeHUDTexTextureResources[hud][1] = FEngHashString("%0.4d_LINES_%2.2d", TachRPM, hud);
    CustomizeHUDTexTextureResources[hud][2] = FEngHashString("TURBO_LINES_%2.2d", hud);
    CustomizeHUDTexTextureResources[hud][3] = FEngHashString("TACH_NEEDLE_%2.2d", hud);
    CustomizeHUDTexTextureResources[hud][4] = FEngHashString("TURBO_NEEDLE_%2.2d", hud);
    eLoadStreamingTexture(CustomizeHUDTexTextureResources[hud], 5, TextureLoadedCallbackAccessor, reinterpret_cast<unsigned int>(this), 0);
}

void CustomizeParts::TextureLoadedCallback()
{
    if (PacksLoadedCount >= 11)
    {
        TexturePackLoaded = true;
        cFEng::Get()->MakeLoadedPackagesDirty();
        ShowHudObjects();
        RefreshHeader();
        cFEng::Get()->QueuePackageMessage(FE_MSG_EMPTY_KEYBOARD_TEXT, GetPackageName(), 0);
    }
    else LoadNextHudTexturePack();
}

void CustomizeParts::ShowHudObjects()
{
    FEngSetScript(GetPackageName(), FE_CUSTOM_HEADER_ANIMATION, FE_KEY_APPEAR, true);
    FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_HEADER_ANIMATION));
}

void CustomizeParts::SetHUDTextures()
{
    int hud = GetSelectedPart()->GetPart()->GetAppliedAttributeIParam(FEngHashString("HUDINDEX"), 0);
    FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_DIAL_LINES), FEngHashString("%0.4d_LINES_%2.2d", TachRPM, hud));
    FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_HUD_DIAL_COLOR), FEngHashString("TACH_FILL_%2.2d", hud));
    FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_TACH_NEEDLE), FEngHashString("TACH_NEEDLE_%2.2d", hud));
    if (gCarCustomizeManager.IsTurbo())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_KEY_TURBO_LINES), FEngHashString("TURBO_LINES_%2.2d", hud));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_TURBO_NEEDLE), FEngHashString("TURBO_NEEDLE_%2.2d", hud));
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_KEY_TURBO_GROUP));
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(), FE_KEY_TURBO_GROUP));
}

int CustomizeSub::GetRimBrandIndex(unsigned int brand)
{
    switch (brand)
    {
    case FE_KEY_OZ: return 9;
    case FE_KEY_ADR: return 3;
    case FE_KEY_BBS: return 4;
    case FE_KEY_ROJA: return 11;
    case FE_KEY_VOLK: return 10;
    case FE_KEY_ENKEI: return 5;
    case FE_KEY_KONIG: return 6;
    case FE_KEY_RIM_BRAND_FIVE_ZIGEN: return 2;
    case FE_KEY_LOWENHART: return 7;
    case FE_KEY_RIM_BRAND_RACING_HART: return 8;
    default: return 1;
    }
}

unsigned int CustomizeRims::GetCategoryBrandHash()
{
    switch (Category)
    {
    case MW_CC_RIM_BRAND_5_ZIGEN: return FE_KEY_RIM_BRAND_FIVE_ZIGEN;
    case MW_CC_RIM_BRAND_ADR: return FE_KEY_ADR;
    case MW_CC_RIM_BRAND_BBS: return FE_KEY_BBS;
    case MW_CC_RIM_BRAND_ENKEI: return FE_KEY_ENKEI;
    case MW_CC_RIM_BRAND_KONIG: return FE_KEY_KONIG;
    case MW_CC_RIM_BRAND_LOWENHART: return FE_KEY_LOWENHART;
    case MW_CC_RIM_BRAND_RACING_HART: return FE_KEY_RIM_BRAND_RACING_HART;
    case MW_CC_RIM_BRAND_OZ: return FE_KEY_OZ;
    case MW_CC_RIM_BRAND_VOLK: return FE_KEY_VOLK;
    case MW_CC_RIM_BRAND_ROJA: return FE_KEY_ROJA;
    default: return 0;
    }
}

unsigned int CustomizeDecals::GetSlotIDFromCategory()
{
    switch (CurrentDecalLocation)
    {
    case CC_DECAL_REAR_WINDOW: return 91;
    case CC_DECAL_LEFT_DOOR:
        if (Category >= CC_DECAL_SLOT_1 && Category <= CC_DECAL_SLOT_6) return 99 + Category - CC_DECAL_SLOT_1;

    case CC_DECAL_RIGHT_DOOR:
        if (Category >= CC_DECAL_SLOT_1 && Category <= CC_DECAL_SLOT_6) return 107 + Category - CC_DECAL_SLOT_1;

    case CC_DECAL_LEFT_QP: return 115;
    case CC_DECAL_RIGHT_QP: return 123;
    default: return 83;
    }
}

HUDLayerOption::HUDLayerOption(unsigned int layer, unsigned int icon_hash, unsigned int name_hash)
: CustomizePartOption(0, icon_hash, name_hash, 0, 0), HUDLayer(layer), SelectedPart(0)
{ gCarCustomizeManager.GetCarPartList(HUDLayer, TheColors, 0); }

#include "../FEPkg_GarageMain.hpp"
#include "../../../FEManager.hpp"
#include <cstring>
#include "../../../MemoryCard/MemoryCard.hpp"
#include "../../../RaceStarter.hpp"
extern const char* const gOnlineMainMenu;
void UnLoadCustomHUDPacksAndTextures();
const char* g_pCustomizeSubPkg="CustomizeCategory.fng";
const char* g_pCustomizeSubTopPkg="CustomizeGenericTop.fng";
const char* g_pCustomizePartsPkg="CustomizeParts.fng";
const char* g_pCustomizePerfPkg="CustomizePerformance.fng";
const char* g_pCustomizeDecalsPkg="Decals.fng";
const char* g_pCustomizePaintPkg="Paint.fng";
const char* g_pCustomizeRimsPkg="Rims.fng";
const char* g_pCustomizeHudPkg="CustomHUD.fng";
const char* g_pCustomizeHudColorPkg="CustomHUDColor.fng";
const char* g_pCustomizeSpoilerPkg="Spoilers.fng";
const char* g_pCustomizeShoppingCartPkg="ShoppingCart.fng";

void CustomizeMain::SetScreenNames()
{
    if(CustomizeIsInBackRoom()) {
        g_pCustomizeSubPkg="CustomizeCategory_BACKROOM.fng";
        g_pCustomizeSubTopPkg="CustomizeGenericTop_BACKROOM.fng";
        g_pCustomizePartsPkg="CustomizeParts_BACKROOM.fng";
        g_pCustomizePerfPkg="CustomizePerformance_BACKROOM.fng";
        g_pCustomizeDecalsPkg="Decals_BACKROOM.fng";
        g_pCustomizePaintPkg="Paint_BACKROOM.fng";
        g_pCustomizeRimsPkg="Rims_BACKROOM.fng";
        g_pCustomizeHudColorPkg="CustomHUDColor_BACKROOM.fng";
        g_pCustomizeShoppingCartPkg="ShoppingCart_BACKROOM.fng";
        g_pCustomizeHudPkg="CustomHUD_BACKROOM.fng";
        g_pCustomizeSpoilerPkg="Spoilers_BACKROOM.fng";
    } else {
        cFrontendDatabase* database=FEDatabase;
        g_pCustomizeSubPkg="CustomizeCategory.fng";
        g_pCustomizeSubTopPkg="CustomizeGenericTop.fng";
        g_pCustomizePartsPkg="CustomizeParts.fng";
        g_pCustomizePerfPkg="CustomizePerformance.fng";
        g_pCustomizeDecalsPkg="Decals.fng";
        g_pCustomizePaintPkg="Paint.fng";
        g_pCustomizeRimsPkg="Rims.fng";
        g_pCustomizeHudColorPkg="CustomHUDColor.fng";
        g_pCustomizeShoppingCartPkg=((database->GetGameMode()&1u)||g_bTestCareerCustomization)?"ShoppingCart.fng":"ShoppingCart_QR.fng";
        g_pCustomizeHudPkg="CustomHUD.fng";
        g_pCustomizeSpoilerPkg="Spoilers.fng";
    }
}

void CustomizeMain::SetTitle(bool isInBackroom)
{
    char sztemp[64];
    if (isInBackroom)
        bSNPrintf(sztemp,64,"%s",GetLocalizedString(FE_TEXT_BACKROOM_MAIN));
    else
        bSNPrintf(sztemp,64,"%s",GetLocalizedString(FE_KEY_TITLE_CUSTOMIZE));
    eLanguages cLang=GetCurrentLanguage();
    if(static_cast<int>(cLang)!=2 && static_cast<int>(cLang)!=13)
        for (int n=0; sztemp[n]; ++n) {
            char c=sztemp[n];
            if (c>='A' && c<='Z') c=static_cast<char>(c|ASCII_LOWERCASE_BIT);
            sztemp[n]=c;
        }
    FEPrintf(GetPackageName(),FE_KEY_TITLE_GROUP,"%s",sztemp);
}

void CustomizeMain::BuildOptionsList()
{
    bool special=const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()==static_cast<CarType>(41);
    bool backroom=CustomizeIsInBackRoom();
    if(!backroom) {
        if(!special) {
            AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_BROWSER_PARTS,FE_TEXT_PARTS,MW_CC_PARTS);
            iPerfIndex=AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_BROWSER_PERFORMANCE,FE_TEXT_PERFORMANCE,MW_CC_PERFORMANCE);
        }
        AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_BROWSER_VISUAL,FE_TEXT_VISUAL,MW_CC_VISUAL);
    } else {
        if(!special) {
            AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_MARKER_ICON_PARTS,FE_TEXT_PARTS,MW_CC_PARTS);
            AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_MARKER_ICON_PERFORMANCE,FE_TEXT_PERFORMANCE,MW_CC_PERFORMANCE);
        }
        AddCustomOption(g_pCustomizeSubPkg,FE_TEXTURE_MARKER_ICON_VISUAL,FE_TEXT_VISUAL,MW_CC_VISUAL);
    }
}

void CustomizeMain::RefreshHeader()
{
    CustomizeCategoryScreen::RefreshHeader();
    if(((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) &&
       const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()!=static_cast<CarType>(41) &&
       !CustomizeIsInBackRoom() && (g_bTestCareerCustomization||TheFEMarkerManager.GetNumCustomizeMarkers()>0))
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_BACKROOM_GROUP));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_BACKROOM_GROUP));
    CustomizeMainOption* option=static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
    if(option) gCarCustomizeManager.IsCategoryNew(option->Category&FE_CUSTOM_CATEGORY_MASK);
}

void CustomizeMain::Setup()
{
    unsigned int mode=FEDatabase->GetGameMode();
    BackToPkg=(mode&FE_GAME_MODE_ONLINE_OR_LAN)?gOnlineMainMenu:"MyCarsManager.fng";
    SetTitle(CustomizeIsInBackRoom());SetScreenNames();
    CustomizeSetInPerformance(false);CustomizeSetInParts(false);
    Category=0;BuildOptionsList();
    SetInitialOption(static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));
    RefreshHeader();
}

void CustomizeMain::SwitchRooms()
{
    bool backroom=!CustomizeIsInBackRoom();
    CustomizeSetInBackRoom(backroom);SetTitle(backroom);
    int selected=Options.GetCurrentIndex();
    if (backroom) {
        cFEng::Get()->QueuePackageMessage(FE_KEY_BACKROOM,GetPackageName(),0);
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(4));
    } else {
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_CUSTOMIZE_RETURN,GetPackageName(),0);
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
    }
    SetScreenNames();Options.RemoveAll();Options.AddInitialBookEnds();BuildOptionsList();
    SetInitialOption(selected);RefreshHeader();
}

CustomizeCategoryScreen::CustomizeCategoryScreen(ScreenConstructorData* sd)
: IconScrollerMenu(sd), bBackingOut(false), BackToPkg(0), HeatMeter()
{
    Category=static_cast<unsigned int>(sd->Arg)&FE_CUSTOM_CATEGORY_MASK;
    FromCategory=static_cast<unsigned int>(static_cast<short>(sd->Arg>>16));
    if(Category!=0 || !CustomizeIsInBackRoom())
        static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->SetCustomizationCategory(static_cast<int>(Category));
    float heat=gCarCustomizeManager.GetActualHeat();
    const char* package=GetPackageName();
    float preview=gCarCustomizeManager.GetCartHeat();
    HeatMeter.Init(package,"HEAT_METER",1.0f,5.0f,heat,preview);
}

CustomizeCategoryScreen::~CustomizeCategoryScreen() {}

CustomizeSub::CustomizeSub(ScreenConstructorData* sd)
: CustomizeCategoryScreen(sd), InstalledPartOptionIndex(0), InCartPartOptionIndex(0), TitleHash(0)
{ Setup();gCarCustomizeManager.ResetPreview(); }

void CustomizeSub::Setup()
{
    switch(Category) {
    case MW_CC_RIM_BRANDS: SetupRimBrands();break;case MW_CC_VINYL_TYPES: SetupVinylGroups();break;
    case MW_CC_DECAL_LOCATION: SetupDecalLocations();break;
    case MW_CC_DECAL_WINDSHIELD:case MW_CC_DECAL_REAR_WINDOW:case MW_CC_DECAL_LEFT_DOOR:case MW_CC_DECAL_RIGHT_DOOR:case MW_CC_DECAL_LEFT_QP:case MW_CC_DECAL_RIGHT_QP:SetupDecalPositions();break;
    case MW_CC_PARTS:SetupParts();break;case MW_CC_PERFORMANCE:SetupPerformance();break;case MW_CC_VISUAL:SetupVisual();break;
    default:break;
    }
    RefreshHeader();
}

CustomizationScreen::CustomizationScreen(ScreenConstructorData* sd)
: IconScrollerMenu(sd), pReplacingOption(0), DisplayHelper(sd->PackageFilename), lastScrollTick_(0)
{
    Options.DelayUpdate();bFadeInIconsImmediately=false;
    Category=static_cast<unsigned int>(sd->Arg)&FE_CUSTOM_CATEGORY_MASK;
    FromCategory=static_cast<unsigned int>(static_cast<short>(sd->Arg>>16));
    GarageMainScreen* garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    if(Category>=MW_CC_DECAL_SLOT_1_UINT && Category<=MW_CC_DECAL_SLOT_6_UINT)
        garage->SetCustomizationCategory(static_cast<int>(CustomizeDecals::CurrentDecalLocation));
    else garage->SetCustomizationCategory(static_cast<int>(Category));
}

CustomizationScreen::~CustomizationScreen()
{ static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->SetCustomizationCategory(-1); }

CustomizeParts::CustomizeParts(ScreenConstructorData* sd)
: CustomizationScreen(sd), bTexturesNeedUnload(false)
{
    if(Category==MW_CC_CUSTOM_HUD_UINT) {
        if(!TexturePackLoaded) {
            std::memset(CustomizeHUDTexTextureResources,0,220);
            std::memset(CustomizeHUDTexPackResources,0,11);
        }
        TachRPM=static_cast<int>(gCarCustomizeManager.GetMaxRPM());
        if(TachRPM>9500) TachRPM=10000;
        else if(TachRPM>8500) TachRPM=9000;
        else TachRPM=TachRPM>7500?8000:7000;
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_HEADER_ANIMATION));
    }
    Setup();
}

CustomizeParts::~CustomizeParts()
{ if(TexturePackLoaded && bTexturesNeedUnload) UnLoadCustomHUDPacksAndTextures(); }

CustomizeSpoiler::CustomizeSpoiler(ScreenConstructorData* sd)
: CustomizationScreen(sd),TheFilter(0)
{
    for (int index=0;index<4;++index) SelectedIndex[index]=1;
    Setup();
}

void CustomizeSpoiler::ScrollFilters(eScrollDir dir)
{
    int filter=TheFilter;
    if(dir==eSD_PREV) { if(--filter<0) filter=3; }
    else if(dir==eSD_NEXT) { if(++filter>3) filter=0; }
    if(filter!=TheFilter) { TheFilter=filter;BuildPartOptionListFromFilter(0);RefreshHeader(); }
}

CustomizeHUDColor::CustomizeHUDColor(ScreenConstructorData* sd)
: CustomizationScreen(sd),SelectedColor(0),Cursor(0),bTexturesNeedUnload(false)
{ Cursor=FEngFindObject(GetPackageName(),FE_CUSTOM_COLOUR_HIGHLIGHT);Setup(); }

CustomizeRims::CustomizeRims(ScreenConstructorData* sd)
: CustomizationScreen(sd),InnerRadius(15),MinRadius(15),MaxRadius(15)
{ Setup(); }

void CustomizeRims::ScrollRimSizes(eScrollDir dir)
{
    int radius=InnerRadius;
    if(dir==eSD_PREV) { if(--radius<MinRadius) radius=MaxRadius; }
    else if(dir==eSD_NEXT) { if(++radius>MaxRadius) radius=MinRadius; }
    if(radius!=InnerRadius) { InnerRadius=radius;BuildRimsList(Options.GetCurrentIndex());RefreshHeader(); }
}

CustomizeDecals::CustomizeDecals(ScreenConstructorData* sd)
: CustomizationScreen(sd),bIsBlack(true) { Setup(); }

CustomizeNumbers::CustomizeNumbers(ScreenConstructorData* sd)
: MenuScreen(sd),TheLeftNumber(0),TheRightNumber(0),LeftDisplayValue(-1),RightDisplayValue(-1),bLeft(true),DisplayHelper(sd->PackageFilename)
{
    Category=static_cast<unsigned int>(sd->Arg)&FE_CUSTOM_CATEGORY_MASK;
    FromCategory=static_cast<unsigned int>(static_cast<short>(sd->Arg>>16));
    Setup();
}

CustomizePerformance::CustomizePerformance(ScreenConstructorData* sd)
: CustomizationScreen(sd) { Setup(); }

unsigned int CustomizePaint::CalcBrandHash(CarPart* part)
{
    switch (Category) {
    case MW_CC_PAINT_UINT:break;
    case MW_CC_RIM_PAINT_UINT:return FE_CUSTOM_RIM_PAINT_MATERIAL;
    default:return FE_KEY_VINYL;
    }
    switch(TheFilter) {
    case 0:return CAR_PART_KEY_GLOSS;case 1:return CAR_PART_KEY_METAL;case 2:return CAR_PART_KEY_PEARL;
    default:return part->GetAppliedAttributeUParam(CAR_PART_KEY_BRAND_NAME,0);
    }
}

void CustomizePaint::SetupBasePaint() { BuildSwatchList(76); }

void CustomizePaint::SetupRimPaint()
{
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_COLOR_PRIMARY));
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_COLOR_SECONDARY));
    BuildSwatchList(78);
}

void SetStockPartOption::React(const char* pkg_name ,unsigned int data ,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if((StockPart->GetPartState()&MW_CPS_PLAYER_STATE_MASK_INT)!=MW_CPS_INSTALLED) {
        gCarCustomizeManager.AddToCart(StockPart);
        StockPart->SetInCart();
    }
}

CustomizeShoppingCart::CustomizeShoppingCart(ScreenConstructorData* sd)
: UIWidgetMenu(sd),HeatMeter()
{
    bScrollWrapped=false;
    iMaxWidgetsOnScreen=((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization)?4:6;
    Setup();
}

CustomizeMain::CustomizeMain(ScreenConstructorData* sd)
: CustomizeCategoryScreen(sd),iPerfIndex(0),unusableMarkerCount_(0)
{
    if(g_TheCustomizeEntryPoint==CEP_GAMEPLAY) g_bCustomizeManagerHasControl=false;
    gCarCustomizeManager.TakeControl(g_TheCustomizeEntryPoint,g_pCustomizeCarRecordToUse);
    for(int i=0;i<57;++i) MarkUnlockableThingSeen(static_cast<eUnlockableEntity>(i),gCarCustomizeManager.GetUnlockFilter());
    Setup();
    if((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) FEDatabase->BackupCarStable();
}

void CustomizeCategoryScreen::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    eCustomizePartState state=static_cast<CustomizeMainOption*>(Options.GetCurrentOption())->UnlockStatus;
    if(state==CPS_LOCKED) {
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_GROUP));
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_CUSTOM_STATUS_GROUP),FE_TEXTURE_GENERIC_LOCK_ITEM);
        FEngSetScript(GetPackageName(),FE_CUSTOM_STATUS_GROUP,FE_KEY_APPEAR,true);
    } else if(state==CPS_NEW) {
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_GROUP));
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_CUSTOM_STATUS_GROUP),FE_CUSTOM_STATUS_GROUP);
        FEngSetScript(GetPackageName(),FE_CUSTOM_STATUS_GROUP,FE_KEY_APPEAR,true);
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_GROUP));
    if((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) {
        HeatMeter.SetCurrent(gCarCustomizeManager.GetActualHeat());
        HeatMeter.SetPreview(gCarCustomizeManager.GetCartHeat());HeatMeter.Draw();
        bool backroom=CustomizeIsInBackRoom();
        const char* package=GetPackageName();
        if(backroom) {
            unsigned int marker=GetMarkerNameFromCategory(static_cast<eCustomizeCategory>(Category));
            FEngSetLanguageHash(package,FE_CUSTOM_MARKER_NAME,marker);
            package=GetPackageName();
            int count=GetNumMarkersFromCategory(static_cast<eCustomizeCategory>(Category));
            FEPrintf(package,FE_CUSTOM_MARKER_COUNT,"%$d",count);
            package=GetPackageName();count=TheFEMarkerManager.GetNumCustomizeMarkers();
            FEPrintf(package,FE_CUSTOM_MARKER_PRICE,"%$d",count);
        } else {
            int total=gCarCustomizeManager.GetCartTotal(CCT_TOTAL);
            FEPrintf(package,FE_CUSTOM_CART_COST,"%$d",total);
            int cash=FEDatabase->GetUserProfile(0)->GetCareer()->GetCash();
            FEPrintf(GetPackageName(),FE_CUSTOM_AVAILABLE_CASH,"%$d",cash);
        }
    } else {
        HeatMeter.SetVisibility(false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_DETAIL));
    }
}

void CustomizeSub::RefreshHeader()
{
    CustomizeCategoryScreen::RefreshHeader();
    char text[64];bSNPrintf(text,64,"%s",GetLocalizedString(TitleHash));
    int language=static_cast<int>(GetCurrentLanguage());
    if(language!=2 && language!=13) if (text[0]) {
            char* textCursor=text;
            do {
                char ch=*textCursor;
                if (ch>='A' && ch<='Z') ch=static_cast<char>(ch|ASCII_LOWERCASE_BIT);
                *textCursor++=ch;
            } while (*textCursor);
        }
    FEPrintf(GetPackageName(),FE_KEY_TITLE_GROUP,"%s",text);
    if(Category==MW_CC_RIM_BRANDS_UINT || Category==MW_CC_VINYL_TYPES_UINT) {
        int index=Options.GetCurrentIndex();
        if(index==InCartPartOptionIndex) {
            FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_ICON));
            FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_CUSTOM_STATUS_ICON),FE_TEXTURE_GENERIC_CART);
        } else if(index==InstalledPartOptionIndex) {
            FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_ICON));
            FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_CUSTOM_STATUS_ICON),FE_TEXTURE_GENERIC_CHECK);
        } else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_ICON));
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_ICON));
    if(!(FEDatabase->GetGameMode()&1u)&&!g_bTestCareerCustomization&&Category==MW_CC_PERFORMANCE_UINT)
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_CUSTOM_COLOR_PREVIEW));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_COLOR_PREVIEW));
}

unsigned int CustomizeRims::GetCategoryLanguageHash()
{
    switch(Category) {
    case MW_CC_RIM_BRAND_5_ZIGEN:return FE_TEXT_LABEL5_ZIGEN;case MW_CC_RIM_BRAND_ADR:return FE_TEXT_ADR;
    case MW_CC_RIM_BRAND_BBS:return FE_TEXT_BBS;case MW_CC_RIM_BRAND_ENKEI:return FE_TEXT_ENKEI;
    case MW_CC_RIM_BRAND_KONIG:return FE_TEXT_KONIG;case MW_CC_RIM_BRAND_LOWENHART:return FE_TEXT_LOWENHART;
    case MW_CC_RIM_BRAND_RACING_HART:return FE_TEXT_RACING_HART;case MW_CC_RIM_BRAND_OZ:return FE_TEXT_OZ;
    case MW_CC_RIM_BRAND_VOLK:return FE_TEXT_VOLK;case MW_CC_RIM_BRAND_ROJA:return FE_TEXT_RO_JA;
    default:return 0;
    }
}

void CustomizeParts::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_DETAIL));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_ICON_TITLE));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_METER_GROUP));return;
    }
    SelectablePart* part=GetSelectedPart();
    if(part->GetPart()->HasAppliedAttribute(FE_CUSTOM_COLOR_ATTRIBUTE)) {
        unsigned int value=part->GetPart()->GetAppliedAttributeUParam(FE_CUSTOM_COLOR_ATTRIBUTE,0);
        FEngSetLanguageHash(GetPackageName(),FE_CUSTOM_CART_ACTION,value?FE_KEY_COMMON_CONTINUE:FE_TEXT_ADD_CART);
    }
    if(Category==MW_CC_CUSTOM_HUD_UINT) { SetHUDTextures();SetHUDColors(); }
    else {
        int ticks=static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(lastScrollTick_));
        if(ticks*0.00025f>0.3f) gCarCustomizeManager.PreviewPart(part->GetSlotID(),part->GetPart());
        else previewRefreshPending_=true;
    }
    CarPart* carPart=part->GetPart();
    unsigned int languageHash=bStringHash("LANGUAGEHASH");
    bool hasLanguage=carPart->HasAppliedAttribute(languageHash)!=0;
    const char* package=GetPackageName();
    if(hasLanguage) {
        carPart=part->GetPart();languageHash=bStringHash("LANGUAGEHASH");
        unsigned int value=carPart->GetAppliedAttributeUParam(languageHash,0);
        FEngSetLanguageHash(package,FE_KEY_ICON_TITLE,value);
    } else FEPrintf(package,FE_KEY_ICON_TITLE,"%s",part->GetPart()->GetName());
}

void CustomizeSpoiler::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_DETAIL));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_ICON_TITLE));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_METER_GROUP));return;
    }
    switch(TheFilter) {
    case 0:FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RACE_EVENT_TITLE,FE_KEY_CSF_SPORT);break;
    case 1:FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RACE_EVENT_TITLE,FE_KEY_CSF_TUNER);break;
    case 2:FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RACE_EVENT_TITLE,FE_KEY_CSF_SPORT_CARBON);break;
    case 3:FEngSetLanguageHash(GetPackageName(),FE_REP_SHEET_RACE_EVENT_TITLE,FE_KEY_CSF_TUNER_CARBON);break;
    default:break;
    }
    SelectablePart* part=GetSelectedPart();
    int previous=lastScrollTick_;
    int ticks=static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(previous));
    if(ticks>1200) gCarCustomizeManager.PreviewPart(part->GetSlotID(),part->GetPart());
    else previewRefreshPending_=true;
    CarPart* carPart=part->GetPart();
    unsigned int languageHash=bStringHash("LANGUAGEHASH");
    bool hasLanguage=carPart->HasAppliedAttribute(languageHash)!=0;
    const char* package=GetPackageName();
    if(hasLanguage) {
        carPart=part->GetPart();languageHash=bStringHash("LANGUAGEHASH");
        unsigned int value=carPart->GetAppliedAttributeUParam(languageHash,0);
        FEngSetLanguageHash(package,FE_KEY_ICON_TITLE,value);
    } else FEPrintf(package,FE_KEY_ICON_TITLE,"%s",part->GetPart()->GetName());
}

void CustomizeRims::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_STATUS_DETAIL));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_ICON_TITLE));
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_CUSTOM_METER_GROUP));return;
    }
    SelectablePart* part=GetSelectedPart();
    gCarCustomizeManager.PreviewPart(part->GetSlotID(),part->GetPart());
    FEPrintf(GetPackageName(),FE_KEY_RIM_SIZE,"%$d\"",InnerRadius);
    char name[64];bSNPrintf(name,64,"%s",part->GetPart()->GetName());
    int length=bStrLen(name);
    for(int i=length;i>=length-6;--i) name[i]=0;
    FEPrintf(GetPackageName(),FE_KEY_ICON_TITLE,"%s",name);
}

void CustomizeDecals::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(GetSelectedPart()->GetPart()) {
        CarPart* part=GetSelectedPart()->GetPart();
        const char* package=GetPackageName();
        FEPrintf(package,FE_KEY_ICON_TITLE,"%s",part->GetName());
    } else {
        unsigned int hash=GetSelectedOption()->GetName();
        FEngSetLanguageHash(GetPackageName(),FE_KEY_ICON_TITLE,hash);
    }
    FEngSetLanguageHash(GetPackageName(),FE_CUSTOM_DECAL_COLOR,bIsBlack?FE_TEXT_BLACK:FE_TEXT_WHITE);
    int previous=lastScrollTick_;
    int ticks=static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-static_cast<unsigned int>(previous));
    if(ticks*0.00025f>0.3f) {
        CarPart* part=GetSelectedPart()->GetPart();
        unsigned int slot=GetSlotIDFromCategory();
        gCarCustomizeManager.PreviewPart(slot,part);
    } else previewRefreshPending_=true;
}

void CustomizeHUDColor::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    int slot=SelectedColor->ThePart->GetSlotID();
    unsigned int color;
    switch(slot) {
    case 135:
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_DIAL_LINES),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TURBO_LINES),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_SPEED_UNITS),color);
        break;
    case 134:
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TACH_NEEDLE),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_TURBO_NEEDLE),color);
        break;
    case 133:
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_HUD_DIAL_COLOR),color);
        break;
    }
}

void CustomizePerformance::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(Options.CountElements()==0 && message==FE_MSG_PAD_ACCEPT) return;
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FE_KEY_EXIT_COMPLETE:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);break;
    case FEMSG_BACK_OUT: {
        SelectablePart* part=FindInCartPart();
        if(part && !gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}
        break;
    }
    default:break;
    }
}

#include "../career/uiRepSheetRivalStreamer.hpp"
class Showcase : public MenuScreen
{
public:
    Showcase(ScreenConstructorData* sd);~Showcase() ;
    void NotificationMessage(unsigned int message,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    static const char* FromPackage;
    static unsigned int FromArgs,FromIndex,FromCarHandle,BlackListNumber;
    static int FromFilter;
private:
    FECarRecord* car;FEImage* pTagImg;uiRepSheetRivalStreamer RivalStreamer;
};

#pragma data_seg(push, ".data$951")
const char* g_pCustomizeMainPkg="CustomizeMain.fng";
#pragma data_seg(pop)

void CustomizeSub::SetupParts()
{
    TitleHash=CustomizeIsInBackRoom()?FE_TEXT_BACKROOM_PARTS:FE_TEXT_PARTS;
    CustomizeSetInParts(true);BackToPkg=g_pCustomizeMainPkg;
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePartsPkg,FE_TEXTURE_VISUAL_PART_BODY,FE_TEXT_BODY_KITS,CC_BODY_KIT);
        AddCustomOption(g_pCustomizeSpoilerPkg,FE_TEXTURE_VISUAL_PART_SPOILER,FE_TEXT_SPOILERS,CC_SPOILERS);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_VISUAL_PART_RIMS,FE_TEXT_RIMS,CC_RIM_BRANDS);
        AddCustomOption(g_pCustomizePartsPkg,FE_TEXTURE_VISUAL_PART_HOOD,FE_TEXT_HOODS,CC_HOODS);
        AddCustomOption(g_pCustomizePartsPkg,FE_TEXTURE_VISUAL_PART_ROOF_SCOOP,FE_TEXT_ROOF_SCOOPS,CC_ROOF_SCOOPS);
    } else {
        AddCustomOption(g_pCustomizePartsPkg,FE_MARKER_BODY_KIT,FE_TEXT_BODY_KITS,CC_BODY_KIT);
        AddCustomOption(g_pCustomizeSpoilerPkg,FE_MARKER_SPOILER,FE_TEXT_SPOILERS,CC_SPOILERS);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_MARKER_ICON_PARTS_RIMS,FE_TEXT_RIMS,CC_RIM_BRANDS);
        AddCustomOption(g_pCustomizePartsPkg,FE_TEXTURE_MARKER_ICON_PARTS_HOODS,FE_TEXT_HOODS,CC_HOODS);
        AddCustomOption(g_pCustomizePartsPkg,FE_MARKER_ROOF_SCOOP,FE_TEXT_ROOF_SCOOPS,CC_ROOF_SCOOPS);
    }
    SetInitialOption(static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));
}

void CustomizeSub::SetupPerformance()
{
    TitleHash=CustomizeIsInBackRoom()?FE_TEXT_BACKROOM_PERFORMANCE:FE_TEXT_PERFORMANCE;
    BackToPkg=g_pCustomizeMainPkg;CustomizeSetInPerformance(true);
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_ENGINE,FE_TEXT_ENGINE,CC_ENGINE);
        AddCustomOption(g_pCustomizePerfPkg,FE_CUSTOM_TRANSMISSION_ICON,FE_TEXT_TRANSMISSION,CC_TRANSMISSION);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_SUSPENSION,FE_TEXT_SUSPENSION,CC_SUSPENSION);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_NITROUS,FE_TEXT_CAR_CUSTOMIZE_NITROUS,CC_NITROUS);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_TIRES,FE_TEXT_TIRES,CC_TIRES);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_BRAKES,FE_TEXT_CAR_CUSTOMIZE_BRAKES,CC_BRAKES);
        if(gCarCustomizeManager.IsTurbo()) AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_PERFORMANCE_TURBO,FE_TEXT_CAR_CUSTOMIZE_TURBO,CC_FORCED_INDUCTION);
        else AddCustomOption(g_pCustomizePerfPkg,FE_CUSTOM_SUPERCHARGER_ICON,FE_TEXT_CAR_CUSTOMIZE_SUPERCHARGER,CC_FORCED_INDUCTION);
    } else {
        AddCustomOption(g_pCustomizePerfPkg,FE_MARKER_ENGINE,FE_TEXT_ENGINE,CC_ENGINE);
        AddCustomOption(g_pCustomizePerfPkg,FE_MARKER_TRANSMISSION,FE_TEXT_TRANSMISSION,CC_TRANSMISSION);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_MARKER_ICON_CHASSIS,FE_TEXT_SUSPENSION,CC_SUSPENSION);
        AddCustomOption(g_pCustomizePerfPkg,FE_MARKER_NITROUS,FE_TEXT_CAR_CUSTOMIZE_NITROUS,CC_NITROUS);
        AddCustomOption(g_pCustomizePerfPkg,FE_TEXTURE_MARKER_ICON_TIRES,FE_TEXT_TIRES,CC_TIRES);
        AddCustomOption(g_pCustomizePerfPkg,FE_MARKER_BRAKES,FE_TEXT_CAR_CUSTOMIZE_BRAKES,CC_BRAKES);
        if(gCarCustomizeManager.IsTurbo()) AddCustomOption(g_pCustomizePerfPkg,FE_CUSTOM_TURBO_ICON,FE_TEXT_CAR_CUSTOMIZE_TURBO,CC_FORCED_INDUCTION);
        else AddCustomOption(g_pCustomizePerfPkg,FE_CUSTOM_FORCED_INDUCTION_ICON,FE_TEXT_CAR_CUSTOMIZE_SUPERCHARGER,CC_FORCED_INDUCTION);
    }
    SetInitialOption(static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));
}

void CustomizeSub::SetupVisual()
{
    TitleHash=CustomizeIsInBackRoom()?FE_TEXT_BACKROOM_VISUALS:FE_TEXT_VISUAL;BackToPkg=g_pCustomizeMainPkg;
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePaintPkg,FE_TEXTURE_PAINT_MOD_BASE,FE_TEXT_PAINT,CC_PAINT);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_VISUAL_PART_VINYL,FE_TEXT_VINYLS,CC_VINYL_TYPES);
        if(const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()!=static_cast<CarType>(41))
            AddCustomOption(g_pCustomizePaintPkg,FE_TEXTURE_PAINT_MOD_PART_RIMS,FE_TEXT_RIM_PAINT,CC_RIM_PAINT);
        AddCustomOption(g_pCustomizePartsPkg,FE_CUSTOM_WINDOW_TINT_ICON,FE_TEXT_WINDOW_TINT,CC_WINDOW_TINT);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_VISUAL_PART_DECALS,FE_TEXT_DECALS,CC_DECAL_LOCATION);
        AddCustomOption("Numbers.fng",FE_TEXTURE_VISUAL_PART_NUMBERS,FE_TEXT_NUMBERS,CC_NUMBERS);
        AddCustomOption(g_pCustomizeHudPkg,FE_TEXTURE_VISUAL_PART_HUDS,FE_TEXT_CUSTOM_GAUGES,CC_CUSTOM_HUD);
    } else {
        AddCustomOption(g_pCustomizePaintPkg,FE_MARKER_PAINT,FE_TEXT_PAINT,CC_PAINT);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_MARKER_VINYL,FE_TEXT_VINYLS,CC_VINYL_TYPES);
        AddCustomOption(g_pCustomizeSubTopPkg,FE_MARKER_DECAL,FE_TEXT_DECALS,CC_DECAL_LOCATION);
        AddCustomOption(g_pCustomizeHudPkg,FE_TEXTURE_MARKER_ICON_VISUAL_HUD,FE_TEXT_CUSTOM_GAUGES,CC_CUSTOM_HUD);
    }
    SetInitialOption(static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));
}

void CustomizeSub::SetupDecalLocations()
{
    TitleHash=FE_TEXT_DECAL_LOCATION;BackToPkg=g_pCustomizeSubPkg;
    AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_ZONE_WINDSHIELD,FE_TEXT_WINDSHIELD,CC_DECAL_WINDSHIELD);
    AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_ZONE_REARWINDOW,FE_TEXT_REAR_WINDOW,CC_DECAL_REAR_WINDOW);
    AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_DECAL_ZONE_LEFTDOOR,FE_TEXT_LEFT_DOOR,CC_DECAL_LEFT_DOOR);
    AddCustomOption(g_pCustomizeSubTopPkg,FE_TEXTURE_DECAL_ZONE_RIGHTDOOR,FE_TEXT_RIGHT_DOOR,CC_DECAL_RIGHT_DOOR);
    AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_ZONE_LEFTPANEL,FE_TEXT_LEFT_QUARTER_PANEL,CC_DECAL_LEFT_QP);
    AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_ZONE_RIGHTPANEL,FE_TEXT_RIGHT_QUARTER_PANEL,CC_DECAL_RIGHT_QP);
    SetInitialOption(FromCategory==CC_VISUAL?1:static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));
    if(FromCategory>=CC_DECAL_WINDSHIELD&&FromCategory<=CC_DECAL_RIGHT_QP) FromCategory=CC_VISUAL;
}

void CustomizeSub::SetupDecalPositions()
{
    TitleHash=FE_TEXT_DECAL_POSITION;BackToPkg=g_pCustomizeSubTopPkg;
    switch(Category) {
    case CC_DECAL_RIGHT_DOOR:
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT1,FE_TEXT_SLOT1,CC_DECAL_SLOT_1);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT2,FE_TEXT_SLOT2,CC_DECAL_SLOT_2);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT3,FE_TEXT_SLOT3,CC_DECAL_SLOT_3);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT4,FE_TEXT_SLOT4,CC_DECAL_SLOT_4);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT5,FE_TEXT_SLOT5,CC_DECAL_SLOT_5);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_RIGHTDOOR_SLOT6,FE_TEXT_SLOT6,CC_DECAL_SLOT_6);
        break;
    case CC_DECAL_LEFT_DOOR:
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT1,FE_TEXT_SLOT1,CC_DECAL_SLOT_1);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT2,FE_TEXT_SLOT2,CC_DECAL_SLOT_2);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT3,FE_TEXT_SLOT3,CC_DECAL_SLOT_3);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT4,FE_TEXT_SLOT4,CC_DECAL_SLOT_4);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT5,FE_TEXT_SLOT5,CC_DECAL_SLOT_5);
        AddCustomOption(g_pCustomizeDecalsPkg,FE_TEXTURE_DECAL_LEFTDOOR_SLOT6,FE_TEXT_SLOT6,CC_DECAL_SLOT_6);
        break;
    }
    if(FromCategory==CC_DECAL_LOCATION) SetInitialOption(1);
    else {SetInitialOption(static_cast<int>(FromCategory&FE_CUSTOM_CATEGORY_OPTION_MASK));FromCategory=CC_DECAL_LOCATION;}
}

void CustomizeSpoiler::Setup()
{
    SetTitleHash(FE_TEXT_SPOILERS);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_LEFT),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_RIGHT),FE_KEY_RIGHT_SHOULDER_BUTTON);
    CarPart* installed_part=gCarCustomizeManager.GetActivePartFromSlot(44);
    if(Showcase::FromFilter!=-1) {TheFilter=Showcase::FromFilter;Showcase::FromFilter=-1;}
    else if(installed_part && installed_part->GetGroupNumber()!=4)
        TheFilter=installed_part->GetGroupNumber();
    BuildPartOptionListFromFilter(installed_part);RefreshHeader();
}

void CustomizeRims::Setup()
{
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_LEFT),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_RIGHT),FE_KEY_RIGHT_SHOULDER_BUTTON);
    SetTitleHash(FE_TEXT_RIM_STYLE);
    InnerRadius=gCarCustomizeManager.GetMinInnerRadius();MinRadius=InnerRadius;
    MaxRadius=gCarCustomizeManager.GetMaxInnerRadius();
    CarPart* installed=gCarCustomizeManager.GetActivePartFromSlot(66);
    if(Showcase::FromFilter!=-1) {InnerRadius=Showcase::FromFilter;Showcase::FromFilter=-1;}
    else if(installed) InnerRadius=static_cast<signed char>(installed->GetAppliedAttributeIParam(FE_KEY_INNER_RADIUS,0));
    BuildRimsList(-1);RefreshHeader();
}

void CustomizeHUDColor::Setup()
{
    SetTitleHash(FE_TEXT_GAUGE_COLOR);
    AddLayerOption(134,FE_TEXTURE_VISUAL_PART_HUDS_NEEDLE,FE_TEXT_NEEDLE_COLOR);
    AddLayerOption(135,FE_CUSTOM_LETTERING_ICON,FE_TEXT_LETTERING_COLOR);
    AddLayerOption(133,FE_TEXTURE_VISUAL_PART_HUDS_GAUGE,FE_TEXT_GAUGE_FACE_COLOR);
    if(Showcase::FromIndex) {SetInitialOption(static_cast<int>(Showcase::FromIndex));Showcase::FromIndex=0;}
    else SetInitialOption(1);
    BuildColorOptions();SetHUDTextures();SetInitialColors();RefreshHeader();
}

#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"

void CustomizeSpoiler::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case FEMSG_BACK_OUT: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case FE_KEY_PAD_LTRIGGER:ScrollFilters(static_cast<eScrollDir>(-1));break;
    case FE_KEY_PAD_RTRIGGER:ScrollFilters(static_cast<eScrollDir>(1));break;
    case FE_MSG_PAD_BUTTON0:Showcase::FromFilter=TheFilter;break;
    case FE_MSG_PAD_LEFT:case FE_MSG_PAD_RIGHT: {
        int index=Options.GetCurrentIndex();SelectedIndex[TheFilter]=static_cast<unsigned int>(index);break;
    }
    default:break;
    }
}

void CustomizeRims::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FEMSG_BACK_OUT: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case FE_KEY_PAD_LTRIGGER:ScrollRimSizes(static_cast<eScrollDir>(-1));break;
    case FE_KEY_PAD_RTRIGGER:ScrollRimSizes(static_cast<eScrollDir>(1));break;
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubTopPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case FE_MSG_PAD_BUTTON0:Showcase::FromFilter=InnerRadius;break;
    default:break;
    }
}

void CustomizeDecals::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FEMSG_BACK_OUT: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubTopPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case FE_KEY_PAD_LTRIGGER:case FE_KEY_PAD_RTRIGGER:
        bIsBlack=!bIsBlack;
        if(GetSelectedPart()->GetPart()) BuildDecalList(GetSelectedPart()->GetPart()->GetAppliedAttributeUParam(CAR_PART_KEY_BRAND_NAME,0));
        else BuildDecalList(0);
        RefreshHeader();break;
    case FE_MSG_PAD_BUTTON0:Showcase::FromFilter=bIsBlack;break;
    default:break;
    }
}

void CustomizeHUDColor::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(message==FE_MSG_PAD_LEFT||message==FE_MSG_PAD_RIGHT) {
        HUDColorOption* color=SelectedColor;
        HUDLayerOption* layer=static_cast<HUDLayerOption*>(Options.GetCurrentOption());
        layer->SelectedPart=color->ThePart;
    }
    if(message!=FEMSG_ADD_TO_CART) CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FE_KEY_PAD_DOWN:ScrollColors(static_cast<eScrollDir>(1));break;
    case FE_KEY_PAD_UP:ScrollColors(static_cast<eScrollDir>(-1));break;
    case FE_KEY_PAD_BACK:
        gCarCustomizeManager.ClearTempColoredPart();
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeHudPkg,static_cast<int>((FromCategory<<16)|Category),0,false);break;
    case FEMSG_FROM_CART:gCarCustomizeManager.ClearTempColoredPart();bTexturesNeedUnload=true;break;
    case FE_MSG_PAD_LEFT:case FE_MSG_PAD_RIGHT:BuildColorOptions();RefreshHeader();break;
    case FEMSG_ADD_TO_CART: {
        ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(132u);
        if(cart && gCarCustomizeManager.GetTempColoredPart()->GetPart()!=cart->GetBuyingPart()->GetPart()) {
            for(int slot=133;slot<=135;++slot) {
                ShoppingCartItem* item=gCarCustomizeManager.IsPartTypeInCart(slot);
                if(item) gCarCustomizeManager.RemoveFromCart(item);
            }
        }
        gCarCustomizeManager.AddToCart(gCarCustomizeManager.GetTempColoredPart());
        gCarCustomizeManager.ClearTempColoredPart();
        for(IconOption* option=Options.GetHead();!Options.IsEndOfList(option);option=option->GetNext()) {
            SelectablePart* part=static_cast<HUDLayerOption*>(option)->SelectedPart;
            if(part) gCarCustomizeManager.AddToCart(part);
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeHudPkg,static_cast<int>((FromCategory<<16)|Category),0,false);break;
    }
    default:break;
    }
}

CustomizePaint::CustomizePaint(ScreenConstructorData* sd)
: CustomizationScreen(sd),TheFilter(-1),MatchingPaint(0,0,0,0,0),
  ThePaints(sd->PackageFilename,20,4,true),NumRemapColors(0)
{
    VinylColors[0]=0;VinylColors[1]=0;VinylColors[2]=0;
    ThePaints.SetMouseDownMsg(FE_MSG_PAD_ACCEPT);Setup();
}

void CustomizeDecals::Setup()
{
    unsigned int slot=GetSlotIDFromCategory();
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_LEFT),FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),FE_CUSTOM_HELP_BUTTON_RIGHT),FE_KEY_RIGHT_SHOULDER_BUTTON);
    unsigned int title=0;
    switch(Category) {
    case MW_CC_DECAL_WINDSHIELD:title=FE_TEXT_WINDSHIELD;break;case MW_CC_DECAL_REAR_WINDOW:title=FE_TEXT_REAR_WINDOW;break;
    case MW_CC_DECAL_LEFT_QP:title=FE_TEXT_LEFT_QUARTER_PANEL;break;case MW_CC_DECAL_RIGHT_QP:title=FE_TEXT_RIGHT_QUARTER_PANEL;break;
    case MW_CC_DECAL_SLOT_1:title=FE_TEXT_SLOT1;break;case MW_CC_DECAL_SLOT_2:title=FE_TEXT_SLOT2;break;
    case MW_CC_DECAL_SLOT_3:title=FE_TEXT_SLOT3;break;case MW_CC_DECAL_SLOT_4:title=FE_TEXT_SLOT4;break;
    case MW_CC_DECAL_SLOT_5:title=FE_TEXT_SLOT5;break;case MW_CC_DECAL_SLOT_6:title=FE_TEXT_SLOT6;break;
    default:break;
    }
    SetTitleHash(title);
    unsigned int selected=0;
    ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(slot);
    CarPart* part=cart?cart->GetBuyingPart()->GetPart():0;
    if(!part) {
        FECustomizationRecord* installedRecord=FEDatabase->GetPlayerCarStable(0)->GetCustomizationRecordByHandle(gCarCustomizeManager.GetTuningCar()->Customization);
        part=installedRecord->GetInstalledPart(const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType(),static_cast<int>(slot));
    }
    if(part) {
        selected=part->GetAppliedAttributeUParam(CAR_PART_KEY_BRAND_NAME,0);
        unsigned int nameHash=bStringHash("NAME");
        bIsBlack=selected==part->GetAppliedAttributeUParam(nameHash,0);
        selected=part->GetAppliedAttributeUParam(CAR_PART_KEY_BRAND_NAME,0);
    }
    if(Showcase::FromFilter!=-1) {bIsBlack=Showcase::FromFilter!=0;Showcase::FromFilter=-1;}
    BuildDecalList(selected);RefreshHeader();
}

void CustomizeHUDColor::ScrollColors(eScrollDir direction)
{
    HUDColorOption* previous=SelectedColor;
    if(direction==static_cast<eScrollDir>(-1)) {
        HUDColorOption* option=static_cast<HUDColorOption*>(SelectedColor->Prev);
        if(option==ColorOptions.EndOfList()) option=ColorOptions.GetTail();
        SelectedColor=option;
    } else if(direction==static_cast<eScrollDir>(1)) {
        HUDColorOption* option=static_cast<HUDColorOption*>(SelectedColor->GetNext());
        if(option==ColorOptions.EndOfList()) option=ColorOptions.GetHead();
        SelectedColor=option;
    }
    if(SelectedColor!=previous) {
        static_cast<HUDLayerOption*>(Options.GetCurrentOption())->SelectedPart=SelectedColor->ThePart;
        FEngSetScript(previous->FEngObject,FE_KEY_UNHIGHLIGHT,true);
        FEngSetScript(SelectedColor->FEngObject,FE_KEY_HIGHLIGHT,true);
        float firstX,firstY,secondX,secondY;
        FEngGetTopLeft(SelectedColor->FEngObject,firstX,firstY);
        FEngGetTopLeft(SelectedColor->FEngObject,secondX,secondY);
        FEngSetTopLeft(Cursor,secondX+69.0f,firstY+56.0f);
        RefreshHeader();
    }
}

void CustomizeHUDColor::SetHUDTextures()
{
    int rpm=static_cast<int>(gCarCustomizeManager.GetMaxRPM());
    if(rpm>9500) rpm=10000;else if(rpm>8500) rpm=9000;else rpm=rpm>7500?8000:7000;
    CarPart* part=gCarCustomizeManager.GetTempColoredPart()->GetPart();
    int index=part->GetAppliedAttributeIParam(FEngHashString("HUDINDEX"),0);
    const char* package=GetPackageName();unsigned int hash=FEngHashString("%d_LINES_%2.2d",rpm,index);
    FEngSetTextureHash(FEngFindImage(package,FE_CUSTOM_DIAL_LINES),hash);
    package=GetPackageName();hash=FEngHashString("TACH_FILL_%2.2d",index);
    FEngSetTextureHash(FEngFindImage(package,FE_KEY_HUD_DIAL_COLOR),hash);
    package=GetPackageName();hash=FEngHashString("TACH_NEEDLE_%2.2d",index);
    FEngSetTextureHash(FEngFindImage(package,FE_KEY_TACH_NEEDLE),hash);
    if(gCarCustomizeManager.IsTurbo()) {
        package=GetPackageName();hash=FEngHashString("TURBO_LINES_%2.2d",index);
        FEngSetTextureHash(FEngFindImage(package,FE_KEY_TURBO_LINES),hash);
        package=GetPackageName();hash=FEngHashString("TURBO_NEEDLE_%2.2d",index);
        FEngSetTextureHash(FEngFindImage(package,FE_CUSTOM_TURBO_NEEDLE),hash);
        FEngSetVisible(FEngFindObject(GetPackageName(),FE_KEY_TURBO_GROUP));
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_TURBO_GROUP));
}

void CustomizeParts::SetHUDColors()
{
    ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(132u);
    CarPart* installed=gCarCustomizeManager.GetInstalledCarPart(132);
    if(GetSelectedPart()->GetPart()!=installed && (!cart || GetSelectedPart()->GetPart()!=cart->GetBuyingPart()->GetPart())) {
        FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_HUD_DIAL_COLOR),FE_CUSTOM_DIAL_DEFAULT_COLOR);
        FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_DIAL_LINES),CHT_DEFAULT_LINE_COLOR);
        FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TURBO_LINES),CHT_DEFAULT_LINE_COLOR);
        FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_SPEED_UNITS),CHT_DEFAULT_LINE_COLOR);
        FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TACH_NEEDLE),FE_CUSTOM_NEEDLE_DEFAULT_COLOR);
        FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_TURBO_NEEDLE),FE_CUSTOM_NEEDLE_DEFAULT_COLOR);return;
    }
    unsigned int colors[3];
    for(unsigned int i=0;i<3;++i) {
        ShoppingCartItem* item=gCarCustomizeManager.IsPartTypeInCart(133u+i);
        CarPart* part;
        if(item&&cart&&GetSelectedPart()->GetPart()==cart->GetBuyingPart()->GetPart()) part=item->GetBuyingPart()->GetPart();
        else part=gCarCustomizeManager.GetInstalledCarPart(static_cast<int>(133u+i));
        unsigned char red=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
        unsigned char green=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
        unsigned char blue=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
        colors[i]=FE_COLOR_OPAQUE_ALPHA|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
    }
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_HUD_DIAL_COLOR),colors[0]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_DIAL_LINES),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TURBO_LINES),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_SPEED_UNITS),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TACH_NEEDLE),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_TURBO_NEEDLE),colors[1]);
}

void CustomizeHUDColor::SetInitialColors()
{
    ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(132u);
    CarPart* installed=gCarCustomizeManager.GetInstalledCarPart(132);
    SelectablePart* temporary=gCarCustomizeManager.GetTempColoredPart();
    unsigned int colors[3]={FE_CUSTOM_DIAL_DEFAULT_COLOR,FE_CUSTOM_NEEDLE_DEFAULT_COLOR,CHT_DEFAULT_LINE_COLOR};
    if(cart&&temporary->GetPart()==cart->GetBuyingPart()->GetPart()) {
        for(unsigned int i=0;i<3;++i) {
            ShoppingCartItem* item=gCarCustomizeManager.IsPartTypeInCart(133u+i);
            if(item) {
                CarPart* part=item->GetBuyingPart()->GetPart();
                unsigned char red=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
                unsigned char green=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
                unsigned char blue=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
                colors[i]=FE_COLOR_OPAQUE_ALPHA|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
            }
        }
    } else if(temporary->GetPart()==installed) {
        for(unsigned int i=0;i<3;++i) {
            CarPart* part=gCarCustomizeManager.GetInstalledCarPart(static_cast<int>(133u+i));
            if(part) {
                unsigned char red=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
                unsigned char green=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
                unsigned char blue=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
                colors[i]=FE_COLOR_OPAQUE_ALPHA|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
            }
        }
    }
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_HUD_DIAL_COLOR),colors[0]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TACH_NEEDLE),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_TURBO_NEEDLE),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_CUSTOM_DIAL_LINES),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_TURBO_LINES),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),FE_KEY_SPEED_UNITS),colors[2]);
}

#pragma optimize("s", on)
void CustomizeSpoiler::BuildPartOptionListFromFilter(CarPart* installed)
{
    Options.RemoveAll();Options.AddInitialBookEnds();
    bTList<SelectablePart> part_list;
    gCarCustomizeManager.GetCarPartList(44,part_list,0);
    unsigned int current_part_index=1;
    while(!part_list.IsEmpty()) {
        SelectablePart* part=static_cast<SelectablePart*>(part_list.RemoveHead());
        if(part->GetPart()->GetGroupNumber()!=TheFilter && part->GetPart()->GetGroupNumber()!=4) {delete part;continue;}
        unsigned int unlock_hash=gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category),static_cast<int>(part->GetUpgradeLevel()));
        unsigned int icon=CustomizeIsInBackRoom()?FE_MARKER_SPOILER:FE_TEXTURE_VISUAL_PART_SPOILER;
        CarPart* carPart=part->GetPart();
        if(carPart->GetAppliedAttributeIParam(bStringHash("CARBONFIBRE"),0)) icon=CustomizeIsInBackRoom()?FE_CUSTOM_CARBON_SPOILER_BACKROOM:FE_CUSTOM_VISUAL_PART_SPOILER_CARBON;
        unsigned int level=part->GetPart()->GetUpgradeLevel();
        bool locked=gCarCustomizeManager.IsPartLocked(part,0);
        AddPartOption(part,icon,level,0,unlock_hash,locked);
        if(SelectedIndex[TheFilter]==1) {
            if(installed && part->GetPart()==installed) SelectedIndex[TheFilter]=current_part_index;
            ++current_part_index;
        }
    }
    if(Showcase::FromIndex) {SelectedIndex[TheFilter]=Showcase::FromIndex;SetInitialOption(static_cast<int>(Showcase::FromIndex));Showcase::FromIndex=0;}
    else SetInitialOption(static_cast<int>(SelectedIndex[TheFilter]));
}
#pragma optimize("", on)

void CustomizeShoppingCart::Setup()
{
    const FECarRecord* tuningCar=gCarCustomizeManager.GetTuningCar();
    FECareerRecord* tuningCareer=tuningCar?FEDatabase->GetPlayerCarStable(0)->GetCareerRecordByHandle(tuningCar->CareerHandle):0;
    float heat=tuningCareer?tuningCareer->GetVehicleHeat():-1.0f;
    const char* package=GetPackageName();float cartHeat=gCarCustomizeManager.GetCartHeat();
    HeatMeter.Init(package,"HEAT_METER",1.0f,5.0f,heat,cartHeat);
    for(ShoppingCartItem* item=gCarCustomizeManager.GetFirstCartItem();item!=gCarCustomizeManager.GetLastCartItem()->GetNext();item=item->GetNext()) {
        switch(item->GetBuyingPart()->GetSlotID()) {
        case 79:case 80:case 81:case 82:case 105:case 106:case 114:case 133:case 134:case 135:break;
        default:AddItem(item);break;
        }
    }
    if(CustomizeIsInBackRoom()) SetMarkerImages();
    SetInitialOption(0);
    for(FEWidget* widget=Options.GetHead();widget!=Options.EndOfList();widget=widget->GetNext()) {
        FEShoppingCartItem* item=static_cast<FEShoppingCartItem*>(widget);
        item->SetCheckScripts();item->SetActiveScripts();
    }
    RefreshHeader();
}

void CustomizeShoppingCart::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch(msg) {
    case FE_KEY_PAD_BACK:
        ClearUncheckedItems();cFEng::Get()->QueueGameMessage(FEMSG_BACK_OUT,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);break;
    case FE_MSG_PAD_ACCEPT:
        if(!gCarCustomizeManager.DoesCartHaveActiveParts()) {
            gCarCustomizeManager.EmptyCart();gCarCustomizeManager.ResetPreview();
            cFEng::Get()->QueueGameMessage(FEMSG_FROM_CART,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);
        } else if(CanCheckout()) {
            unsigned int blurb_hash=FE_TEXT_CONFIRM_APPLY_ITEMS;
            if(gCarCustomizeManager.IsCareerMode()) blurb_hash=CustomizeIsInBackRoom()?FE_TEXT_CONFIRM_PURCHASE_WITH_MARKERS:FE_TEXT_CONFIRM_PURCHASE_ITEMS;
            DialogInterface::ShowTwoButtons(GetPackageName(),"",static_cast<eDialogTitle>(1),FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,static_cast<eDialogFirstButtons>(1),blurb_hash);
        } else DialogInterface::ShowOk(GetPackageName(),"",static_cast<eDialogTitle>(1),FE_TEXT_INSUFFICIENT_CASH_FOR_CART);
        break;
    case dialog_message_yes:
        gCarCustomizeManager.Checkout();cFEng::Get()->QueueGameMessage(FEMSG_FROM_CART,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);break;
    case FE_MSG_PAD_BUTTON5:UncheckAllItems();RefreshHeader();break;
    case FE_MSG_PAD_BUTTON4:ToggleChecked();RefreshHeader();break;
    case FE_KEY_PAD_DOWN:case FE_KEY_PAD_UP:RefreshHeader();break;
    default:break;
    }
}

void CustomizeCategoryScreen::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch(msg) {
    case dialog_message_cancelled:Options.SetReactToInput(true);break;
    case FE_KEY_PAD_BACK:
        if(Category>=MW_CC_PARTS_UINT&&Category<=MW_CC_VISUAL_UINT) {
            if(gCarCustomizeManager.DoesCartHaveActiveParts()) {
                cFEng::Get()->QueueGameMessage(FEMSG_EXIT_PURCHASE,GetPackageName(),255);Options.SetReactToInput(true);break;
            }
            gCarCustomizeManager.EmptyCart();
        }
        bBackingOut=true;cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);break;
    case FEMSG_EXIT_NO_PURCHASE:
        gCarCustomizeManager.EmptyCart();cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);break;
    case FEMSG_EXIT_PURCHASE:case FE_MSG_PAD_START:CustomizeShoppingCart::ShowShoppingCart(GetPackageName());break;
    case FE_KEY_EXIT_COMPLETE:
        if(bBackingOut) cFEng::Get()->QueuePackageSwitch(BackToPkg,static_cast<int>((Category<<16)|FromCategory),0,false);
        break;
    case FE_MSG_PAD_BUTTON0:
        Showcase::FromArgs=(static_cast<CustomizeMainOption*>(Options.GetCurrentOption())->Category<<16)|Category;
        Showcase::FromPackage=GetPackageName();
        cFEng::Get()->QueuePackageSwitch("Showcase.fng",static_cast<int>(reinterpret_cast<std::intptr_t>(gCarCustomizeManager.GetTuningCar())),0,false);break;
    default:break;
    }
}

unsigned int CustomizePerformance::GetPerfPkgDesc(Physics::Upgrades::Type type,int level,int line,bool turbo)
{
    if(level==0) {
        switch(static_cast<unsigned int>(type)) {
        case 0:return FE_TEXT_CUSTOM_RACING_TIRES;case 1:return FE_TEXT_CUSTOM_ROTORS_PADS;case 2:return FE_TEXT_CUSTOM_SWAY_BARS;
        case 3:return FE_TEXT_CUSTOM_CLUTCH_FLYWHEEL;case 4:return FE_TEXT_CUSTOM_INTAKE_EXHAUST;case 5:return turbo?FE_TEXT_CUSTOM_TURBO:FE_TEXT_CUSTOM_SUPERCHARGER;
        case 6:return FE_TEXT_CUSTOM_NITROUS_INJECTION;default:return 0;
        }
    }
    switch(static_cast<unsigned int>(type)) {
    case 0:return FEngHashString("PD_TIRES_%d_%d",level,line);
    case 1:return FEngHashString("PD_BRAKES_%d_%d",level,line);
    case 2:return FEngHashString("PD_CHASSIS_%d_%d",level,line);
    case 3:return FEngHashString("PD_TRANSMISSION_%d_%d",level,line);
    case 4:
        if(gCarCustomizeManager.IsCastrolCar()&&level==4&&line==3) return FEngHashString("PD_ENGINE_%d_%d_CASTROL",level,line);
        if(gCarCustomizeManager.IsRotaryCar()&&(level==2||level==4)&&line==1) return FEngHashString("PD_ENGINE_%d_%d_ROTARY",level,line);
        return FEngHashString("PD_ENGINE_%d_%d",level,line);
    case 5:return turbo?FEngHashString("PD_TURBO_%d_%d",level,line):FEngHashString("PD_SUPERCHARGER_%d_%d",level,line);
    case 6:return FEngHashString("PD_NITROUS_%d_%d",level,line);
    default:return 0;
    }
}

void CustomizeNumbers::ScrollNumbers(eScrollDir dir)
{
    if(LeftDisplayValue==-1||RightDisplayValue==-1) {
        LeftDisplayValue=0;RightDisplayValue=0;
        TheLeftNumber=LeftNumberList.GetHead();TheRightNumber=RightNumberList.GetHead();RefreshHeader();return;
    }
    const short left=LeftDisplayValue,right=RightDisplayValue;
    SelectablePart* new_part=bLeft?TheLeftNumber:TheRightNumber;
    if(dir==static_cast<eScrollDir>(-1)) {
        if(bLeft) {new_part=LeftNumberList.GetPrevCircular(new_part);LeftDisplayValue=static_cast<short>(left-1);if(LeftDisplayValue<0)LeftDisplayValue=9;}
        else {new_part=RightNumberList.GetPrevCircular(new_part);RightDisplayValue=static_cast<short>(right-1);if(RightDisplayValue<0)RightDisplayValue=9;}
    } else if(dir==static_cast<eScrollDir>(1)) {
        if(bLeft) {new_part=LeftNumberList.GetNextCircular(new_part);LeftDisplayValue=static_cast<short>(left+1);if(LeftDisplayValue>9)LeftDisplayValue=0;}
        else {new_part=RightNumberList.GetNextCircular(new_part);RightDisplayValue=static_cast<short>(right+1);if(RightDisplayValue>9)RightDisplayValue=0;}
    }
    if(new_part!=(bLeft?TheLeftNumber:TheRightNumber)) {
        if(bLeft)TheLeftNumber=new_part;else TheRightNumber=new_part;RefreshHeader();
    }
}

void UnLoadCustomHUDPacksAndTextures()
{
    for(int i=0;i<11;++i) {
        for(int j=0;j<5;++j) {
            if (CustomizeHUDTexTextureResources[i][j])
            {
                unsigned int hash=CustomizeHUDTexTextureResources[i][j];
                eUnloadStreamingTexture(&hash,1);
            }
            CustomizeHUDTexTextureResources[i][j]=0;
        }
        if(CustomizeHUDTexPackResources[i]) {
            char sztemp[64];bSPrintf(sztemp,"GLOBAL\\HUDS_Custom_%2.2d.bin",i);
            eUnloadStreamingTexturePack(sztemp);
        }
        CustomizeHUDTexPackResources[i]=false;
    }
    CustomizeParts::TexturePackLoaded=false;
}

CustomizeHUDColor::~CustomizeHUDColor()
{ if (CustomizeParts::TexturePackLoaded && bTexturesNeedUnload) UnLoadCustomHUDPacksAndTextures(); }

void CustomizeShoppingCart::SetMarkerImages()
{
    if (CustomizeIsInPerformance())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER1), FE_MARKER_BRAKES_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER2), FE_MARKER_ENGINE_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER3), FE_MARKER_NITROUS_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER4), FE_MARKER_SUPERCHARGER_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER5), FE_TEXTURE_MARKER_ICON_CHASSIS_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER6), FE_TEXTURE_MARKER_ICON_TIRES_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER7), FE_MARKER_TRANSMISSION_NATIVE);
    }
    else if (CustomizeIsInParts())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER1), FE_MARKER_BODY_KIT_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER2), FE_TEXTURE_MARKER_ICON_PARTS_HOODS_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER3), FE_MARKER_SPOILER_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER4), FE_TEXTURE_MARKER_ICON_PARTS_RIMS_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER5), FE_MARKER_ROOF_SCOOP_INT);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_SECONDARY));
    }
    else
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER1), FE_MARKER_VINYL_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER2), FE_MARKER_DECAL_NATIVE);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER3), FE_MARKER_PAINT_INT);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), FE_CUSTOM_MARKER4), FE_TEXTURE_MARKER_ICON_VISUAL_HUD_NATIVE);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CART_SUMMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_SECONDARY));
    }
}

void CustomizeShoppingCart::SetMarkerAmounts()
{
    if (CustomizeIsInPerformance())
    {
        static int phys_type[7] = {1, 4, 6, 5, 2, 0, 3};
        static int markers[7] = {1, 2, 3, 4, 5, 6, 7};
        for (int i = 0; i < 7; ++i)
        {
            ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(static_cast<Physics::Upgrades::Type>(phys_type[i]));
            int num = item && item->IsActive() ? 1 : 0;
            num = TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(markers[i]), 0) - num;
            SetMarkerData(i + 1, item, num);
        }
    }
    else if (CustomizeIsInParts())
    {
        static int slot_id[5] = {23, 63, 44, 66, 62};
        static int markers[5] = {8, 9, 10, 11, 12};
        for (int i = 0; i < 5; ++i)
        {
            ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(static_cast<unsigned int>(slot_id[i]));
            int num = item && item->IsActive() ? 1 : 0;
            num = TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(markers[i]), 0) - num;
            SetMarkerData(i + 1, item, num);
        }
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_SECONDARY));
    }
    else
    {
        ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(CARSLOTID_VINYL_LAYER0);
        int num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_VINYL, 0) - num;
        SetMarkerData(1, item, num);

        num = GetNumMarkersSpending(CARSLOTID_DECAL_FRONT_WINDOW_TEX0);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_REAR_WINDOW_TEX0);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX0);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX1);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX2);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX3);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX4);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_DOOR_TEX5);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX0);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX1);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX2);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX3);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX4);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_DOOR_TEX5);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_LEFT_QUARTER_TEX0);
        num += GetNumMarkersSpending(CARSLOTID_DECAL_RIGHT_QUARTER_TEX0);
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_DECAL, 0) - num;
        SetMarkerData(2, item, num);

        item = gCarCustomizeManager.IsPartTypeInCart(CARSLOTID_BASE_PAINT);
        num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_PAINT, 0) - num;
        SetMarkerData(3, item, num);

        item = gCarCustomizeManager.IsPartTypeInCart(CARSLOTID_CUSTOM_HUD);
        num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_CUSTOM_HUD, 0) - num;
        SetMarkerData(4, item, num);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CART_SUMMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_SHOPPING_SECONDARY));
    }
}

void CustomizePaint::RefreshHeader()
{
    DisplayHelper.DrawTitle();
    if (ThePaints.GetNumDatum() <= 0)
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_DETAIL_NATIVE));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_REP_SHEET_RACE_EVENT_TITLE_INT));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_METER_GROUP_NATIVE));
        return;
    }
    ThePaints.RefreshHeader();
    unsigned int filter_hash = 0;
    switch (TheFilter)
    {
    case CP_BASE_PAINT_FILTER_GLOSS:
        if (GetCategory() == CC_PAINT)
            filter_hash = FE_TEXT_GLOSS;
        else if (NumRemapColors == 2)
            filter_hash = FE_TEXT_COLOR12;
        else if (NumRemapColors == 3)
            filter_hash = FE_TEXT_COLOR13;
        else
            filter_hash = FE_TEXT_VINYL_COLOR;
        break;
    case CP_BASE_PAINT_FILTER_METALLIC:
        if (GetCategory() == CC_PAINT)
            filter_hash = FE_TEXT_METALLIC_INT;
        else if (NumRemapColors == 2)
            filter_hash = FE_TEXT_COLOR22;
        else if (NumRemapColors == 3)
            filter_hash = FE_TEXT_COLOR23;
        break;
    case CP_BASE_PAINT_FILTER_PEARL:
        if (GetCategory() == CC_PAINT)
            filter_hash = FE_TEXT_CUSTOM;
        else if (NumRemapColors == 3)
            filter_hash = FE_TEXT_COLOR33;
        break;
    }
    FEngSetLanguageHash(GetPackageName(), FE_REP_SHEET_RACE_EVENT_TITLE_INT, filter_hash);
    CarPart* selectedCarPart;
    switch (GetCategory())
    {
    case CC_PAINT:
        selectedCarPart = GetSelectedPart()->GetPart();
        gCarCustomizeManager.PreviewPart(GetSelectedPart()->GetSlotID(), selectedCarPart);
        break;
    case CC_RIM_PAINT:
        selectedCarPart = GetSelectedPart()->GetPart();
        gCarCustomizeManager.PreviewPart(GetSelectedPart()->GetSlotID(), selectedCarPart);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CART_DETAILS));
        FEngSetLanguageHash(GetPackageName(), FE_REP_SHEET_RACE_EVENT_TITLE_INT, FE_TEXT_POWDER_COAT_NATIVE);
        break;
    default:
        gCarCustomizeManager.PreviewPart(gCarCustomizeManager.GetTempColoredPart()->GetSlotID(), gCarCustomizeManager.GetTempColoredPart()->GetPart());
        if (NumRemapColors == 1)
            FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CART_DETAILS));
        for (int i = 0; i < CP_VINYL_NUM_COLORS; ++i)
            if (i < NumRemapColors && VinylColors[i])
                gCarCustomizeManager.PreviewPart(VinylColors[i]->GetSlotID(), VinylColors[i]->GetPart());
        selectedCarPart = GetSelectedPart()->GetPart();
        gCarCustomizeManager.PreviewPart(GetSelectedPart()->GetSlotID(), selectedCarPart);
        break;
    }
    unsigned int partCategory = GetCategory();
    DisplayHelper.SetCareerStuff(GetSelectedPart(), partCategory, 0);
    int currentDatum = ThePaints.GetCurrentDatumNum();
    unsigned int descriptionText = GetUnlockBlurb();
    int entryCount = ThePaints.GetNumDatum();
    DisplayHelper.SetPartStatus(GetSelectedPart(), descriptionText, currentDatum + 1, entryCount);
}

void CustomizeNumbers::RefreshHeader()
{
    DisplayHelper.DrawTitle();
    DisplayHelper.SetCareerStuff(TheLeftNumber, GetCategory(), 0);
    if (LeftDisplayValue != -1 && RightDisplayValue != -1)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_REMOVE_GROUP));
        SelectablePart part(TheLeftNumber);
        unsigned int status = CPS_AVAILABLE;
        if (TheLeftNumber->IsLocked() && TheRightNumber->IsLocked())
            status = CPS_LOCKED;
        else if (TheLeftNumber->IsNew() && TheRightNumber->IsNew())
            status = CPS_NEW;
        if ((TheLeftNumber->GetPartState() & CPS_INSTALLED) && (TheRightNumber->GetPartState() & CPS_INSTALLED))
            status |= CPS_INSTALLED;
        else if ((TheLeftNumber->GetPartState() & CPS_IN_CART) && (TheRightNumber->GetPartState() & CPS_IN_CART))
            status |= CPS_IN_CART;
        part.SetPartState(status);
        DisplayHelper.SetPartStatus(&part, gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(GetCategory()), 1), 0, 0);
        FEPrintf(GetPackageName(), FE_CUSTOM_LEFT_NUMBER, "%$d", LeftDisplayValue);
        FEPrintf(GetPackageName(), FE_CUSTOM_RIGHT_NUMBER, "%$d", RightDisplayValue);
        gCarCustomizeManager.PreviewPart(CARSLOTID_DECAL_RIGHT_DOOR_TEX6, TheLeftNumber->GetPart());
        gCarCustomizeManager.PreviewPart(CARSLOTID_DECAL_RIGHT_DOOR_TEX7, TheRightNumber->GetPart());
        gCarCustomizeManager.PreviewPart(CARSLOTID_DECAL_LEFT_DOOR_TEX6, TheLeftNumber->GetPart());
        gCarCustomizeManager.PreviewPart(CARSLOTID_DECAL_LEFT_DOOR_TEX7, TheRightNumber->GetPart());
    }
    else
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_REMOVE_GROUP));
        ShoppingCartItem* inCart = gCarCustomizeManager.IsPartTypeInCart(TheLeftNumber);
        if (!gCarCustomizeManager.GetInstalledCarPart(CARSLOTID_DECAL_RIGHT_DOOR_TEX6))
            DisplayHelper.SetPlayerCarStatusIcon(CPS_INSTALLED);
        else if (inCart && !inCart->GetBuyingPart()->GetPart())
            DisplayHelper.SetPlayerCarStatusIcon(CPS_IN_CART);
        else
            DisplayHelper.SetPlayerCarStatusIcon(CPS_AVAILABLE);
        FEPrintf(GetPackageName(), FE_CUSTOM_LEFT_NUMBER, "-");
        FEPrintf(GetPackageName(), FE_CUSTOM_RIGHT_NUMBER, "-");
        gCarCustomizeManager.ResetPreview();
    }
}

int CustomizeCategoryScreen::AddCustomOption(const char* to_pkg, unsigned int tex_hash, unsigned int name_hash, unsigned int to_cat)
{
    if ((FEDatabase->IsCareerMode() || g_bTestCareerCustomization) && CustomizeIsInBackRoom()
        && gCarCustomizeManager.IsCategoryLocked(to_cat, true)) return -1;
    CustomizeMainOption* option = ::new ("CustomizeMainOption",0) CustomizeMainOption(to_pkg,
        tex_hash, name_hash, to_cat, Category);
    AddOption(option);
    if (gCarCustomizeManager.IsCategoryLocked(to_cat, false)) option->UnlockStatus = CPS_LOCKED;
    else if (gCarCustomizeManager.IsCategoryNew(to_cat)) option->UnlockStatus = CPS_NEW;
    return Options.GetIndexToAdd() - 3;
}
void CustomizeSub::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    const unsigned int selectedCategory = static_cast<CustomizeMainOption*>(Options.GetCurrentOption())->Category & FE_CUSTOM_CATEGORY_MASK;
    if (!(Category == CC_VISUAL && selectedCategory == CC_RIM_PAINT && message == FE_KEY_BUTTON_PRESSED))
        CustomizeCategoryScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case FEMSG_MAX_OUT_PERFORMANCE:
        gCarCustomizeManager.MaxOutPerformance();
        RefreshHeader();
        return;
    case FEMSG_BACK_OUT:
        if (InCartPartOptionIndex)
        {
            CustomizeMainOption* option = static_cast<CustomizeMainOption*>(Options.GetOption(InCartPartOptionIndex));
            if (option && (option->Category == CC_RIM_BRANDS || option->Category == CC_VINYL_TYPES))
            {
                const unsigned int slot = option->Category == CC_RIM_BRANDS ? 66 : 77;
                if (!gCarCustomizeManager.IsPartTypeInCart(slot))
                {
                    InCartPartOptionIndex = 0;
                    RefreshHeader();
                }
            }
        }
        return;
    case FE_KEY_BUTTON_PRESSED:
    {
        if (selectedCategory >= CC_DECAL_WINDSHIELD && selectedCategory <= CC_DECAL_RIGHT_QP)
            CustomizeDecals::CurrentDecalLocation = selectedCategory;
        CustomizeMainOption* option = static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
        option->IsStockOption();
        if (option->IsStockOption()
            && static_cast<SetStockPartOption*>(option)->StockPart->IsInstalled() && InCartPartOptionIndex)
        {
            const unsigned int category = option->Category & FE_CUSTOM_CATEGORY_MASK;
            if (category == CC_VINYL_GROUP_STOCK || category == CC_RIM_BRAND_STOCK)
            {
                unsigned int slot = 66;
                if (category == CC_VINYL_GROUP_STOCK)
                {
                    slot = 77;
                    for (unsigned int color = 0; color != 3; ++color)
                    {
                        ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(color + 79);
                        if (item) gCarCustomizeManager.RemoveFromCart(item);
                    }
                }
                ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(slot);
                if (item)
                {
                    gCarCustomizeManager.RemoveFromCart(item);
                    InCartPartOptionIndex = 0;
                    RefreshHeader();
                }
            }
        }
        if (bStrICmp(GetPackageName(), g_pCustomizeSubTopPkg)
            && bStrICmp(GetPackageName(), g_pCustomizeSubPkg)) return;
        if (Category == CC_RIM_BRANDS)
        {
            if (Options.GetCurrentOption() && Options.GetCurrentIndex() == 1)
            {
                ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(66u);
                if (item) InCartPartOptionIndex = GetRimBrandIndex(item->GetBuyingPart()->GetPart()->GetBrandNameHash());
                CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(66);
                if (installed) InstalledPartOptionIndex = GetRimBrandIndex(installed->GetBrandNameHash());
                Options.SetReactToInput(true);
                RefreshHeader();
                return;
            }
        }
        else if (Category == CC_VINYL_TYPES)
        {
            if (Options.GetCurrentIndex() == 1)
            {
                ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(77u);
                if (item)
                {
                    CarPart* part = item->GetBuyingPart()->GetPart();
                    InCartPartOptionIndex = part ? GetVinylGroupIndex(part->GetGroupNumber()) : 1;
                }
                CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(77);
                InstalledPartOptionIndex = installed ? GetVinylGroupIndex(installed->GetGroupNumber()) : 1;
                Options.SetReactToInput(true);
                RefreshHeader();
                return;
            }
        }
        else if (Category == CC_VISUAL)
        {
            if (selectedCategory != CC_RIM_PAINT) return;
            CarPart* stock = gCarCustomizeManager.GetStockCarPart(66);
            CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(66);
            if (stock == installed)
            {
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok, dialog_message_cancelled, FE_TEXT_REQUIRE_AFTERMARKET_RIMS);
                return;
            }
            option = static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
            cFEng::Get()->QueuePackageSwitch(option->ToPkg, option->Category, 0, false);
        }
        cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        return;
    }
    case dialog_message_cancelled:
        Options.SetReactToInput(true);
        RefreshHeader();
        return;
    case FEMSG_FROM_CART:
        if (CustomizeIsInBackRoom())
        {
            CustomizeSetInBackRoom(false);
            FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeMainPkg, 0, 0, false);
        return;
    case FE_MSG_PAD_BUTTON4:
        if (FEDatabase->IsCareerMode() || g_bTestCareerCustomization || Category != CC_PERFORMANCE) return;
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, FE_KEY_COMMON_YES, FE_KEY_COMMON_NO,
            FEMSG_MAX_OUT_PERFORMANCE, dialog_message_cancelled, first_dialog_button1, FE_TEXT_CONFIRM_MAX_PERFORMANCE);
        RefreshHeader();
        return;
    default: return;
    }
}
void CustomizeMain::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (!gCarCustomizeManager.IsCareerMode() || message != FE_KEY_PAD_BACK)
        CustomizeCategoryScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case dialog_message_ok:
        if (gCarCustomizeManager.GetNumCustomizeMarkers() > unusableMarkerCount_) SwitchRooms();
        unusableMarkerCount_ = 0;
        break;
    case FE_MSG_UPDATE_GARAGE_CAMERA:
        static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->UpdateCurrentCameraView(false);
        cFEng::Get()->QueuePackageMessage(CustomizeIsInBackRoom() ? FE_KEY_BACKROOM : FE_CUSTOM_CUSTOMIZE_RETURN, GetPackageName(), 0);
        break;
    case FE_KEY_PAD_BACK:
        if (gCarCustomizeManager.IsCareerMode())
        {
            if (CustomizeIsInBackRoom()) { SwitchRooms(); return; }
            cFEng::Get()->QueuePackageMessage(FE_CUSTOM_QUIT_SCREEN, GetPackageName(), 0);
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->SetCustomizationCategory(-1);
            FEDatabase->SetPlayersJoystickPort(0, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
            if (!FEDatabase->IsCarStableDirty()) MemoryCard::GetInstance()->skipNextAutoSave_ = true;
            CarViewer::haveLoadedOnce = false;
            RaceStarter::StartCareerFreeRoam();
        }
        else cFEng::Get()->QueuePackageMessage(FE_CUSTOM_QUIT_SCREEN, GetPackageName(), 0);
        gCarCustomizeManager.RelinquishControl();
        break;
    case FE_MSG_PAD_BUTTON5:
        if (FEDatabase->IsCareerMode() && !g_bTestCareerCustomization
            && !TheFEMarkerManager.GetNumCustomizeMarkers()) return;
        if (!gCarCustomizeManager.IsCareerMode() || CustomizeIsInBackRoom()) return;
        if (const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType() == static_cast<CarType>(41)) return;
        unusableMarkerCount_ = 0;
        if (TheFEMarkerManager.IsMarkerAvailable(FEMarkerManager::MARKER_INDUCTION, 0)
            && !Physics::Upgrades::CanInstallJunkman(gCarCustomizeManager.ThePVehicle, Physics::Upgrades::PUT_INDUCTION))
            ++unusableMarkerCount_;
        if (TheFEMarkerManager.IsMarkerAvailable(FEMarkerManager::MARKER_NOS, 0)
            && !Physics::Upgrades::CanInstallJunkman(gCarCustomizeManager.ThePVehicle, Physics::Upgrades::PUT_NOS))
            ++unusableMarkerCount_;
        if (unusableMarkerCount_ > 0)
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_info, text_hash_ok, dialog_message_ok, FE_TEXT_FORCED_INDUCTION_MARKER_HELP);
        else SwitchRooms();
        break;
    default: break;
    }
}
void CustomizationScreen::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message == FE_KEY_INIT_COMPLETE)
    {
        DisplayHelper.SetInitComplete(true);
        RefreshHeader();
    }
    else if (message == FE_MSG_PAD_LEFT || message == FE_MSG_PAD_RIGHT)
        lastScrollTick_ = RealTimer.GetPackedTime();
    IconScrollerMenu::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case FEMSG_ADD_TO_CART:
        if (pReplacingOption)
        {
            pReplacingOption->GetPart()->UnSetInCart();
            pReplacingOption = 0;
        }
        gCarCustomizeManager.AddToCart(GetSelectedPart());
        GetSelectedPart()->SetInCart();
        RefreshHeader();
        break;
    case FEMSG_ICON_START:
        Options.StartFadeIn();
        break;
    case FE_MSG_PAD_ACCEPT:
    {
        if (!Options.CountElements()) return;
        SelectablePart* selected = GetSelectedPart();
        if (selected)
        {
            if (selected->IsLocked()) { PlayLocked(); return; }
            if (selected->IsInCart()) { PlayInCart(); return; }
            if (selected->IsInstalled())
            {
                ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(GetSelectedPart());
                if (item)
                {
                    gCarCustomizeManager.RemoveFromCart(item);
                    SelectablePart* inCart = FindInCartPart();
                    if (inCart) inCart->UnSetInCart();
                }
                PlayInstalled();
                return;
            }
        }
        ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(GetSelectedPart());
        if (item) pReplacingOption = FindMatchingOption(item->GetBuyingPart());
        cFEng::Get()->QueueGameMessage(FEMSG_ADD_TO_CART, GetPackageName(), FE_MSG_ALL_PLAYERS);
        break;
    }
    case FE_MSG_PAD_START:
        CustomizeShoppingCart::ShowShoppingCart(GetPackageName());
        break;
    case FEMSG_FROM_CART:
        if (CustomizeIsInBackRoom())
        {
            CustomizeSetInBackRoom(false);
            FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeMainPkg, 0, 0, false);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (previewRefreshPending_)
        {
            const int ticks = static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())
                - static_cast<unsigned int>(lastScrollTick_));
            if (static_cast<double>(ticks) * static_cast<double>(0.00025f) > static_cast<double>(0.3f))
            {
                previewRefreshPending_ = false;
                RefreshHeader();
            }
        }
        break;
    case FE_MSG_PAD_BUTTON0:
        if ((Category >= CC_ENGINE && Category <= CC_FORCED_INDUCTION) || Category == CC_CUSTOM_HUD) return;
        Showcase::FromIndex = Options.GetCurrentIndex();
        Showcase::FromArgs = (FromCategory << 16) | Category;
        Showcase::FromPackage = GetPackageName();
        cFEng::Get()->QueuePackageSwitch("Showcase.fng", reinterpret_cast<int>(gCarCustomizeManager.GetTuningCar()), 0, false);
        break;
    default: break;
    }
}
void CustomizationScreen::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    DisplayHelper.DrawTitle();
    if (!Options.CountElements()) return;
    unsigned int tradeIn = 0;
    if (gCarCustomizeManager.IsCareerMode() && !CustomizeIsInBackRoom())
    {
        SelectablePart* selected = GetSelectedPart();
        if (selected && CustomizationPartAllowsTradeIn(selected))
        {
            int price = 0;
            const int slot = selected->GetSlotID();
            CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(slot);
            if (installed)
                price = UnlockSystem::GetCarPartCost(gCarCustomizeManager.GetUnlockFilter(), slot, installed, 0);
            tradeIn = static_cast<unsigned int>(static_cast<int>(static_cast<double>(price) * 0.25));
        }
    }
    DisplayHelper.SetCareerStuff(GetSelectedPart(), Category, tradeIn);
    const int index = Options.GetCurrentIndex();
    const unsigned int unlock = GetSelectedOption()->GetUnlockBlurb();
    const int count = Options.CountElements();
    DisplayHelper.SetPartStatus(GetSelectedPart(), unlock, index, count);
}
void CustomizationScreen::AddPartOption(SelectablePart* part, unsigned int tex_hash, unsigned int name_hash,
    unsigned int desc_hash, unsigned int unlock_hash, bool locked)
{
    CustomizePartOption* option = ::new ("CustomizePartOption",0) CustomizePartOption(part,
        tex_hash, name_hash, desc_hash, unlock_hash);
    AddOption(option);
    option->SetLocked(locked);
}
void CustomizeParts::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message != FE_MSG_PAD_ACCEPT) CustomizationScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case FEMSG_BACK_OUT:
    {
        SelectablePart* inCart = FindInCartPart();
        if (inCart && !gCarCustomizeManager.IsPartInCart(inCart))
        {
            inCart->UnSetInCart();
            RefreshHeader();
        }
        break;
    }
    case FE_MSG_PAD_ACCEPT:
    {
        if (!Options.CountElements()) return;
        if (Category > CC_VINYL_GROUP_STOCK && Category <= CC_VINYL_GROUP_CONTEST)
        {
            SelectablePart* selected = GetSelectedPart();
            if (selected && selected->IsLocked()) { PlayLocked(); return; }
            if (selected->GetPart()->GetAppliedAttributeUParam(FE_CUSTOM_COLOR_ATTRIBUTE, 0))
            {
                gCarCustomizeManager.SetTempColoredPart(AllocateCustomizationOption<SelectablePart>(selected));
                cFEng::Get()->QueuePackageSwitch(g_pCustomizePaintPkg, static_cast<int>((FromCategory << 16) | Category), 0, false);
                return;
            }
        }
        else if (Category == CC_CUSTOM_HUD)
        {
            if (!TexturePackLoaded) return;
            SelectablePart* selected = GetSelectedPart();
            if (selected && selected->IsLocked()) { PlayLocked(); return; }
            if (gCarCustomizeManager.GetTempColoredPart()) gCarCustomizeManager.ClearTempColoredPart();
            gCarCustomizeManager.SetTempColoredPart(AllocateCustomizationOption<SelectablePart>(selected));
            cFEng::Get()->QueuePackageSwitch(g_pCustomizeHudColorPkg, static_cast<int>((FromCategory << 16) | Category), 0, false);
            return;
        }
        CustomizationScreen::NotificationMessage(message, object, param1, param2);
        break;
    }
    case FE_KEY_PAD_BACK:
        if (Category > CC_VINYL_GROUP_STOCK && Category <= CC_VINYL_GROUP_CONTEST)
        {
            gCarCustomizeManager.ClearTempColoredPart();
            cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubTopPkg, static_cast<int>((Category << 16) | FromCategory), 0, false);
        }
        else
        {
            if (Category == CC_CUSTOM_HUD)
            {
                if (!TexturePackLoaded) return;
                bTexturesNeedUnload = true;
            }
            cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg, static_cast<int>((Category << 16) | FromCategory), 0, false);
        }
        break;
    case FEMSG_FROM_CART:
        if (Category == CC_CUSTOM_HUD && TexturePackLoaded) bTexturesNeedUnload = true;
        break;
    default: break;
    }
}
void CustomizeParts::Setup()
{
    unsigned int slot = 0, icon = 0, group = 0;
    bool vinyl = false;
    bool useTemporary = false;
    CarPart* installed = 0;
    switch (Category)
    {
    case CC_BODY_KIT:
        DisplayHelper.SetTitleHash(FE_TEXT_BODY_KITS); slot = 23;
        icon = CustomizeIsInBackRoom() ? FE_MARKER_BODY_KIT : FE_TEXTURE_VISUAL_PART_BODY; break;
    case CC_HOODS:
        DisplayHelper.SetTitleHash(FE_TEXT_HOODS); slot = 63;
        icon = CustomizeIsInBackRoom() ? FE_TEXTURE_MARKER_ICON_PARTS_HOODS : FE_TEXTURE_VISUAL_PART_HOOD; break;
    case CC_ROOF_SCOOPS:
        DisplayHelper.SetTitleHash(FE_TEXT_ROOF_SCOOPS); slot = 62;
        icon = CustomizeIsInBackRoom() ? FE_MARKER_ROOF_SCOOP : FE_TEXTURE_VISUAL_PART_ROOF_SCOOP; break;
    case CC_WINDOW_TINT:
        DisplayHelper.SetTitleHash(FE_TEXT_WINDOW_TINT); slot = 131; icon = FE_CUSTOM_WINDOW_TINT_ICON; break;
    case CC_CUSTOM_HUD:
        if (!TexturePackLoaded)
        {
            cFEng::Get()->QueuePackageMessage(FE_CUSTOM_RESTORE_SCREEN, GetPackageName(), 0);
            LoadHudTextures();
        }
        else
        {
            ShowHudObjects();
            cFEng::Get()->QueuePackageMessage(FE_MSG_EMPTY_KEYBOARD_TEXT, GetPackageName(), 0);
        }
        if (gCarCustomizeManager.GetTempColoredPart())
        {
            useTemporary = true;
            installed = gCarCustomizeManager.GetTempColoredPart()->GetPart();
        }
        DisplayHelper.SetTitleHash(FE_TEXT_CUSTOM_GAUGES); slot = 132;
        icon = CustomizeIsInBackRoom() ? FE_TEXTURE_MARKER_ICON_VISUAL_HUD : FE_TEXTURE_VISUAL_PART_HUDS;
        break;
    case CC_VINYL_GROUP_FLAME: DisplayHelper.SetTitleHash(FE_TEXT_FLAME); icon = FE_TEXTURE_VINYL_GROUP_FLAMES; group = 0; vinyl = true; break;
    case CC_VINYL_GROUP_TRIBAL: DisplayHelper.SetTitleHash(FE_TEXT_TRIBAL); icon = FE_TEXTURE_VINYL_GROUP_TRIBAL; group = 1; vinyl = true; break;
    case CC_VINYL_GROUP_STRIPE: DisplayHelper.SetTitleHash(FE_TEXT_STRIPE); icon = FE_TEXTURE_VINYL_GROUP_STRIPES; group = 2; vinyl = true; break;
    case CC_VINYL_GROUP_RACING_FLAG: DisplayHelper.SetTitleHash(FE_TEXT_RACE_FLAG); icon = FE_TEXTURE_VINYL_GROUP_RACING_FLAG; group = 3; vinyl = true; break;
    case CC_VINYL_GROUP_NATIONAL_FLAG: DisplayHelper.SetTitleHash(FE_TEXT_NATIONAL_FLAG); icon = FE_CUSTOM_NATIONAL_FLAG_ICON; group = 4; vinyl = true; break;
    case CC_VINYL_GROUP_BODY: DisplayHelper.SetTitleHash(FE_TEXT_BODY); icon = FE_TEXTURE_VINYL_GROUP_BODY; group = 5; vinyl = true; break;
    case CC_VINYL_GROUP_UNIQUE: DisplayHelper.SetTitleHash(FE_TEXT_UNIQUE); icon = FE_TEXTURE_VINYL_GROUP_UNIQUE; group = 6; vinyl = true; break;
    case CC_VINYL_GROUP_CONTEST: DisplayHelper.SetTitleHash(FE_TEXT_CONTEST_WINNERS); icon = FE_TEXTURE_VINYL_GROUP_CONTEST; group = 7; vinyl = true; break;
    default: break;
    }
    if (vinyl)
    {
        slot = 77;
        if (gCarCustomizeManager.GetTempColoredPart())
        {
            installed = gCarCustomizeManager.GetTempColoredPart()->GetPart();
            useTemporary = true;
        }
    }
    if (!useTemporary) installed = gCarCustomizeManager.GetActivePartFromSlot(slot);
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(slot, parts, vinyl ? group : 0);
    const unsigned int baseIcon = icon;
    int installedIndex = 0;
    int index = 1;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = static_cast<SelectablePart*>(parts.RemoveHead());
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), part->GetUpgradeLevel());
        if (vinyl)
        {
            if (static_cast<unsigned int>(part->GetPart()->GetGroupNumber()) != group
                || !UnlockSystem::IsUnlockableAvailable(part->GetPart()->GetPartNameHash()))
            {
                delete part;
                continue;
            }
        }
        else
        {
            const bool carbon = part->GetPart()->HasAppliedAttribute(bStringHash("CARBONFIBRE"))
                && part->GetPart()->GetAppliedAttributeIParam(bStringHash("CARBONFIBRE"), 0);
            if (!carbon) icon = baseIcon;
            else if (Category == CC_HOODS)
                icon = CustomizeIsInBackRoom() ? FE_CUSTOM_BACKROOM_VINYL_ICON : FE_TEXTURE_VISUAL_PART_HOOD_CARBON;
            else if (Category == CC_ROOF_SCOOPS)
                icon = CustomizeIsInBackRoom() ? FE_CUSTOM_BACKROOM_PART_ICON : FE_CUSTOM_PART_ICON;
        }
        const int level = part->GetPart()->GetUpgradeLevel();
        const bool locked = gCarCustomizeManager.IsPartLocked(part, 0);
        AddPartOption(part, icon, level, 0, unlock, locked);
        if (installed && part->GetPart() == installed) installedIndex = index;
        ++index;
    }
    if (Showcase::FromIndex)
    {
        SetInitialOption(Showcase::FromIndex);
        Showcase::FromIndex = 0;
    }
    else SetInitialOption(installedIndex);
    RefreshHeader();
}
void CustomizeNumbers::Setup()
{
    DisplayHelper.SetTitleHash(FE_TEXT_NUMBERS);
    gCarCustomizeManager.GetCarPartList(113, LeftNumberList, 0);
    gCarCustomizeManager.GetCarPartList(114, RightNumberList, 0);
    CarPart* installed = gCarCustomizeManager.GetActivePartFromSlot(113);
    int index = 0;
    bool restored = false;
    for (SelectablePart* part = LeftNumberList.GetHead(); part != LeftNumberList.EndOfList(); )
    {
        SelectablePart* next = part->GetNext();
        const unsigned int brand = part->GetPart()->GetBrandNameHash();
        if (brand != bStringHash("NUMBER_LEFT"))
        {
            part->Remove(); delete part; part = next; continue;
        }
        if (!restored)
        {
            if (bShowcaseOn && Showcase::FromIndex == static_cast<unsigned int>(index))
            {
                TheLeftNumber = part;
                if (gCarCustomizeManager.IsPartInCart(part))
                    part->SetPartState(static_cast<unsigned int>(part->GetPartState()) | CPS_IN_CART);
                LeftDisplayValue = static_cast<short>(index);
                Showcase::FromIndex = 0;
                restored = true;
            }
            else if (part->GetPart() == installed)
            {
                TheLeftNumber = part;
                if (gCarCustomizeManager.IsPartInCart(part))
                    part->SetPartState(static_cast<unsigned int>(part->GetPartState()) | CPS_IN_CART);
                LeftDisplayValue = static_cast<short>(index);
            }
        }
        ++index;
        part = next;
    }
    if (!TheLeftNumber) { LeftDisplayValue = -1; TheLeftNumber = LeftNumberList.GetHead(); }
    installed = gCarCustomizeManager.GetActivePartFromSlot(114);
    index = 0;
    restored = false;
    for (SelectablePart* part = RightNumberList.GetHead(); part != RightNumberList.EndOfList(); )
    {
        SelectablePart* next = part->GetNext();
        const unsigned int brand = part->GetPart()->GetBrandNameHash();
        if (brand != bStringHash("NUMBER_RIGHT"))
        {
            part->Remove(); delete part; part = next; continue;
        }
        if (!restored)
        {
            if (bShowcaseOn && Showcase::FromFilter == index)
            {
                TheRightNumber = part;
                if (gCarCustomizeManager.IsPartInCart(part))
                    part->SetPartState(static_cast<unsigned int>(part->GetPartState()) | CPS_IN_CART);
                RightDisplayValue = static_cast<short>(index);
                Showcase::FromFilter = -1;
                restored = true;
            }
            else if (part->GetPart() == installed)
            {
                TheRightNumber = part;
                if (gCarCustomizeManager.IsPartInCart(part))
                    part->SetPartState(static_cast<unsigned int>(part->GetPartState()) | CPS_IN_CART);
                RightDisplayValue = static_cast<short>(index);
            }
        }
        ++index;
        part = next;
    }
    if (!TheRightNumber) { RightDisplayValue = -1; TheRightNumber = RightNumberList.GetHead(); }
    RefreshHeader();
}
void CustomizeNumbers::NotificationMessage(unsigned int message, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    switch (message)
    {
    case FEMSG_BACK_OUT:
        if (!gCarCustomizeManager.IsPartTypeInCart(105u) && !gCarCustomizeManager.IsPartTypeInCart(106u))
        {
            ClearFirstNumberCartState(LeftNumberList, MW_CPS_GAME_STATE_MASK);
            ClearFirstNumberCartState(RightNumberList, MW_CPS_GAME_STATE_MASK);
        }
        RefreshHeader();
        return;
    case FE_MSG_PAD_ACCEPT:
        if (LeftDisplayValue == -1 || RightDisplayValue == -1 || !TheLeftNumber || !TheRightNumber) return;
        if (TheLeftNumber->IsLocked() && TheRightNumber->IsLocked()) { DisplayHelper.PlayLocked(); return; }
        if ((TheLeftNumber->GetPartState() & CPS_IN_CART) && (TheRightNumber->GetPartState() & CPS_IN_CART))
        { DisplayHelper.PlayInCart(); return; }
        if ((TheLeftNumber->GetPartState() & CPS_INSTALLED) && (TheRightNumber->GetPartState() & CPS_INSTALLED))
        { DisplayHelper.PlayInstalled(); return; }
        cFEng::Get()->QueueGameMessage(FEMSG_ADD_TO_CART, GetPackageName(), FE_MSG_ALL_PLAYERS);
        return;
    case FE_KEY_INIT_COMPLETE:
        DisplayHelper.SetInitComplete(true);
        FEngSetCurrentButton(GetPackageName(), FE_CUSTOM_LEFT_NUMBER_UINT);
        return;
    case FE_KEY_PAD_UP: ScrollNumbers(eSD_NEXT); return;
    case FE_KEY_PAD_DOWN: ScrollNumbers(eSD_PREV); return;
    case FE_KEY_PAD_BACK:
        bShowcaseOn = false;
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg, static_cast<int>((Category << 16) | FromCategory), 0, false);
        return;
    case FE_MSG_PAD_START:
        CustomizeShoppingCart::ShowShoppingCart(GetPackageName());
        return;
    case FE_MSG_PAD_LEFT: case FE_MSG_PAD_RIGHT:
        bLeft = !bLeft;
        FEngSetCurrentButton(GetPackageName(), bLeft ? FE_CUSTOM_LEFT_NUMBER_UINT : FE_CUSTOM_RIGHT_NUMBER_UINT);
        RefreshHeader();
        return;
    case FEMSG_ADD_TO_CART:
    {
        ClearFirstNumberCartState(LeftNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
        ClearFirstNumberCartState(RightNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
        TheLeftNumber->SetPartState(static_cast<unsigned int>(TheLeftNumber->GetPartState()) | CPS_IN_CART);
        TheRightNumber->SetPartState(static_cast<unsigned int>(TheRightNumber->GetPartState()) | CPS_IN_CART);
        gCarCustomizeManager.AddToCart(TheLeftNumber);
        gCarCustomizeManager.AddToCart(TheRightNumber);
        SelectablePart* left = AllocateCustomizationOption<SelectablePart>(TheLeftNumber);
        SelectablePart* right = AllocateCustomizationOption<SelectablePart>(TheRightNumber);
        left->SetPrice(0); right->SetPrice(0);
        left->SetInCart(); right->SetInCart();
        left->SetSlotID(105); right->SetSlotID(106);
        gCarCustomizeManager.AddToCart(left);
        gCarCustomizeManager.AddToCart(right);
        delete left; delete right;
        RefreshHeader();
        return;
    }
    case FE_MSG_PAD_BUTTON0:
        Showcase::FromFilter = RightDisplayValue;
        Showcase::FromIndex = static_cast<unsigned int>(LeftDisplayValue);
        Showcase::FromArgs = (FromCategory << 16) | Category;
        Showcase::FromPackage = GetPackageName();
        bShowcaseOn = true;
        cFEng::Get()->QueuePackageSwitch("Showcase.fng", reinterpret_cast<int>(gCarCustomizeManager.GetTuningCar()), 0, false);
        return;
    case FEMSG_FROM_CART:
        for (SelectablePart* part = LeftNumberList.GetHead(); part != LeftNumberList.EndOfList(); part = part->GetNext())
        {
            CarPart* value = part->GetPart();
            if (value == gCarCustomizeManager.GetInstalledCarPart(105) || value == gCarCustomizeManager.GetInstalledCarPart(106)) part->SetInstalled();
        }
        for (SelectablePart* part = RightNumberList.GetHead(); part != RightNumberList.EndOfList(); part = part->GetNext())
        {
            CarPart* value = part->GetPart();
            if (value == gCarCustomizeManager.GetInstalledCarPart(113) || value == gCarCustomizeManager.GetInstalledCarPart(114)) part->SetInstalled();
        }
        if (CustomizeIsInBackRoom())
        {
            CustomizeSetInBackRoom(false);
            FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeMainPkg, 0, 0, false);
        return;
    case FE_MSG_PAD_BUTTON4:
        if (gCarCustomizeManager.GetInstalledCarPart(113))
        {
            ClearFirstNumberCartState(LeftNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
            ClearFirstNumberCartState(RightNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
            SelectablePart removal(0, 113, 0, Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
            gCarCustomizeManager.AddToCart(&removal);
            removal.SetSlotID(114); gCarCustomizeManager.AddToCart(&removal);
            removal.SetSlotID(105); gCarCustomizeManager.AddToCart(&removal);
            removal.SetSlotID(106); gCarCustomizeManager.AddToCart(&removal);
        }
        else if (TheLeftNumber->IsInCart() || TheRightNumber->IsInCart())
        {
            ClearFirstNumberCartState(LeftNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
            ClearFirstNumberCartState(RightNumberList, ~static_cast<unsigned int>(CPS_IN_CART));
            ShoppingCartItem* item = gCarCustomizeManager.GetFirstCartItem();
            ShoppingCartItem* last = gCarCustomizeManager.GetLastCartItem();
            while (item != last->GetNext())
            {
                ShoppingCartItem* next = item->GetNext();
                const int slot = item->GetBuyingPart()->GetSlotID();
                if (slot == 113 || slot == 114 || slot == 105 || slot == 106) gCarCustomizeManager.RemoveFromCart(item);
                if (item == last) break;
                item = next;
            }
        }
        LeftDisplayValue = RightDisplayValue = -1;
        TheLeftNumber = LeftNumberList.GetHead();
        TheRightNumber = RightNumberList.GetHead();
        RefreshHeader();
        return;
    default: return;
    }
}
void CustomizePerformance::Setup()
{
    if (!gCarCustomizeManager.IsCareerMode())
        cFEng::Get()->QueuePackageMessage(FE_KEY_QUICKRACE, GetPackageName(), 0);
    for (int line = 0; line != 3; ++line)
    {
        DescLines[line] = FEngFindString(GetPackageName(), FEngHashString("DETAIL_TEXT_LINE%d", line + 1));
        DescBullets[line] = FEngFindImage(GetPackageName(), FEngHashString("PERFORMANCE_DETAILS_ICON%d", line + 1));
    }
    float installed = gCarCustomizeManager.GetPerformanceRating(PRT_ACCELERATION, false);
    float preview = gCarCustomizeManager.GetPerformanceRating(PRT_ACCELERATION, true);
    AccelSlider.Init(GetPackageName(), "ACCELERATION", 0.0f, 1.0f, 0.0f, preview, installed, 160.0f);
    installed = gCarCustomizeManager.GetPerformanceRating(PRT_HANDLING, false);
    preview = gCarCustomizeManager.GetPerformanceRating(PRT_HANDLING, true);
    HandlingSlider.Init(GetPackageName(), "HANDLING", 0.0f, 1.0f, 0.0f, preview, installed, 160.0f);
    preview = gCarCustomizeManager.GetPerformanceRating(PRT_TOP_SPEED, true);
    installed = gCarCustomizeManager.GetPerformanceRating(PRT_TOP_SPEED, false);
    TopSpeedSlider.Init(GetPackageName(), "TOPSPEED", 0.0f, 1.0f, 0.0f, preview, installed, 160.0f);
    Physics::Upgrades::Type type = Physics::Upgrades::PUT_ENGINE;
    switch (Category)
    {
    case CC_ENGINE: type = Physics::Upgrades::PUT_ENGINE; DisplayHelper.SetTitleHash(FE_TEXT_ENGINE); break;
    case CC_TRANSMISSION: type = Physics::Upgrades::PUT_TRANSMISSION; DisplayHelper.SetTitleHash(FE_TEXT_TRANSMISSION); break;
    case CC_SUSPENSION: type = Physics::Upgrades::PUT_CHASSIS; DisplayHelper.SetTitleHash(FE_TEXT_SUSPENSION); break;
    case CC_NITROUS: type = Physics::Upgrades::PUT_NOS; DisplayHelper.SetTitleHash(FE_TEXT_CAR_CUSTOMIZE_NITROUS); break;
    case CC_TIRES: type = Physics::Upgrades::PUT_TIRES; DisplayHelper.SetTitleHash(FE_TEXT_TIRES); break;
    case CC_BRAKES: type = Physics::Upgrades::PUT_BRAKES; DisplayHelper.SetTitleHash(FE_TEXT_CAR_CUSTOMIZE_BRAKES); break;
    case CC_FORCED_INDUCTION:
        type = Physics::Upgrades::PUT_INDUCTION;
        DisplayHelper.SetTitleHash(gCarCustomizeManager.IsTurbo() ? FE_TEXT_CAR_CUSTOMIZE_TURBO : FE_TEXT_CAR_CUSTOMIZE_SUPERCHARGER);
        break;
    default: break;
    }
    bTList<SelectablePart> parts;
    if (CustomizeIsInBackRoom() && gCarCustomizeManager.IsCareerMode()
        && const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType() != static_cast<CarType>(41))
    {
        unsigned int unlock = 0;
        if (!CustomizeIsInBackRoom()) unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), 7);
        SelectablePart* part = AllocateCustomizationOption<SelectablePart>(0, 0, 7u, type, true, CPS_AVAILABLE, 0, true);
        AddPartOption(part, FE_CUSTOM_STOCK_PART_ICON, 7, 0, unlock, false);
        if (gCarCustomizeManager.IsPartInstalled(part)) part->SetInstalled();
        else if (gCarCustomizeManager.IsPartInCart(part)) part->SetInCart();
    }
    else gCarCustomizeManager.GetPerformancePartsList(type, parts);
    int index = 1;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = static_cast<SelectablePart*>(parts.RemoveHead());
        const int unlockLevel = part->GetUpgradeLevel() + gCarCustomizeManager.GetMaxPackages(type) - gCarCustomizeManager.GetNumPackages(type);
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), unlockLevel);
        const bool locked = gCarCustomizeManager.IsPartLocked(part, 0);
        AddPartOption(part, FE_CUSTOM_STOCK_PART_ICON, index++, 0, unlock, locked);
    }
    bool offerJunkman = (FEDatabase->GetCareerSettings()->SpecialFlags & CS_AWARDED_BK_REWARD) != 0 && !FEDatabase->IsCareerMode();
    if (!offerJunkman)
        offerJunkman = FEDatabase->GetUserProfile(0)->CareerModeHasBeenCompletedAtLeastOnce
            && const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType() != static_cast<CarType>(41);
    if (offerJunkman && Physics::Upgrades::CanInstallJunkman(gCarCustomizeManager.ThePVehicle, type))
    {
        SelectablePart* part = AllocateCustomizationOption<SelectablePart>(0, 0, 7u, type, true, CPS_AVAILABLE, 0, true);
        AddPartOption(part, FE_CUSTOM_STOCK_PART_ICON, 7, 0, 0, false);
        if (gCarCustomizeManager.IsPartInstalled(part)) part->SetInstalled();
        else if (gCarCustomizeManager.IsPartInCart(part)) part->SetInCart();
    }
    if (CustomizeIsInBackRoom() && gCarCustomizeManager.IsCareerMode()) SetInitialOption(1);
    else
    {
        int selected = gCarCustomizeManager.GetInstalledPerfPkg(type);
        ShoppingCartItem* cart = gCarCustomizeManager.IsPartTypeInCart(type);
        if (cart) selected = cart->GetBuyingPart()->GetUpgradeLevel();
        SetInitialOption(selected);
    }
    RefreshHeader();
}
void CustomizePerformance::RefreshHeader()
{
    if (!Options.CountElements())
    {
        AccelSlider.SetValue(0.5f);
        HandlingSlider.SetValue(0.33f);
        TopSpeedSlider.SetValue(0.17f);
        AccelSlider.Draw(); HandlingSlider.Draw(); TopSpeedSlider.Draw();
        for (int line = 0; line != 3; ++line)
        {
            FEngSetInvisible(DescLines[line]);
            FEngSetInvisible(DescBullets[line]);
            FEngSetInvisible(FEngFindObject(GetPackageName(), FEngHashString("BRAND_ICON_%d", line + 1)));
        }
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_STATUS_DETAIL));
        CustomizationScreen::RefreshHeader();
        FEngSetLanguageHash(pOptionName, FE_TEXT_STOCK);
        return;
    }
    const int selectedLevel = GetSelectedPart()->GetUpgradeLevel();
    const Physics::Upgrades::Type selectedType = GetSelectedPart()->GetPhysicsType();
    gCarCustomizeManager.PreviewPerfPkg(selectedType, selectedLevel);
    AccelSlider.SetValue(gCarCustomizeManager.GetPerformanceRating(PRT_ACCELERATION, true));
    HandlingSlider.SetValue(gCarCustomizeManager.GetPerformanceRating(PRT_HANDLING, true));
    TopSpeedSlider.SetValue(gCarCustomizeManager.GetPerformanceRating(PRT_TOP_SPEED, true));
    AccelSlider.Draw(); HandlingSlider.Draw(); TopSpeedSlider.Draw();
    const Physics::Upgrades::Type type = GetSelectedPart()->GetPhysicsType();
    const int level = GetSelectedPart()->GetUpgradeLevel();
    int descriptionCount = 3;
    int unlockLevel = gCarCustomizeManager.GetMaxPackages(type) + level - gCarCustomizeManager.GetNumPackages(type);
    if (CustomizeIsInBackRoom() || level == 7)
    {
        unlockLevel = 0;
        descriptionCount = 1;
    }
    int line = 0;
    for (; line < descriptionCount; ++line)
    {
        const unsigned int description = GetPerfPkgDesc(type, unlockLevel, line + 1, gCarCustomizeManager.IsTurbo());
        if (DoesStringExist(description))
        {
            FEngSetVisible(DescLines[line]);
            FEngSetVisible(DescBullets[line]);
            FEngSetLanguageHash(GetPackageName(), DescLines[line]->NameHash, description);
        }
        else
        {
            FEngSetInvisible(DescLines[line]);
            FEngSetInvisible(DescBullets[line]);
        }
        Attrib::Gen::frontend frontend(gCarCustomizeManager.GetTuningCar()->FEKey, 0, 0);
        const unsigned int brand = GetPerfPkgBrand(type, unlockLevel, line);
        const unsigned int imageHash = FEngHashString("BRAND_ICON_%d", line + 1);
        if (GetTextureInfo(brand, 0, 0))
        {
            FEngSetVisible(FEngFindObject(GetPackageName(), imageHash));
            FEngSetTextureHash(FEngFindImage(GetPackageName(), imageHash), brand);
        }
        else FEngSetInvisible(FEngFindObject(GetPackageName(), imageHash));
    }
    for (; line < 3; ++line)
    {
        FEngSetInvisible(DescLines[line]);
        FEngSetInvisible(DescBullets[line]);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FEngHashString("BRAND_ICON_%d", line + 1)));
    }
    CustomizationScreen::RefreshHeader();
    unsigned int name;
    if (GetSelectedPart()->GetUpgradeLevel() == 7) name = FE_TEXT_JUNKMAN;
    else name = FEngHashString("PN_LEVEL_%d", level + 6 - gCarCustomizeManager.GetNumPackages(type));
    FEngSetLanguageHash(pOptionName, name);
}
eMenuSoundTriggers CustomizePerformance::NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe)
{
    if(maybe!=static_cast<eMenuSoundTriggers>(4)) return maybe;
    switch(Category) {
    case CC_ENGINE: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_EXHAUST);
    case CC_TRANSMISSION: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_TRANSMISSION);
    case CC_SUSPENSION: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_GENERIC);
    case CC_NITROUS: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_NOS);
    case CC_TIRES: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_TIRES);
    case CC_BRAKES: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_GENERIC);
    case CC_FORCED_INDUCTION: return static_cast<eMenuSoundTriggers>(UISND_CUST_INST_TURBO);
    default: return maybe;
    }
}
unsigned int CustomizePerformance::GetPerfPkgBrand(Physics::Upgrades::Type type, int level, int line)
{
    Attrib::Gen::frontend frontend(gCarCustomizeManager.GetTuningCar()->FEKey, 0, 0);

    struct BrandKey { static unsigned int Read(const type_bStringHash& value) {
        unsigned int result;
        std::memcpy(&result, &value, sizeof(result));
        return result;
    } };
    switch (type)
    {
    case Physics::Upgrades::PUT_TIRES:
        switch (level)
        {
        case 0: return FE_CUSTOM_NO_BRAND_KEY;
        case 1: return BrandKey::Read(frontend.p_tires_1(line));
        case 2: return BrandKey::Read(frontend.p_tires_2(line));
        case 3: return BrandKey::Read(frontend.p_tires_3(line));
        case 4: return BrandKey::Read(frontend.p_tires_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_BRAKES:
        switch (level)
        {
        case 0: return FE_TEXTURE_DISTILLED_ICON;
        case 1: return BrandKey::Read(frontend.p_brakes_1(line));
        case 2: return BrandKey::Read(frontend.p_brakes_2(line));
        case 3: return BrandKey::Read(frontend.p_brakes_3(line));
        case 4: return BrandKey::Read(frontend.p_brakes_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_CHASSIS:
        switch (level)
        {
        case 0: return FE_TEXTURE_STRATO_ICON;
        case 1: return BrandKey::Read(frontend.p_suspension_1(line));
        case 2: return BrandKey::Read(frontend.p_suspension_2(line));
        case 3: return BrandKey::Read(frontend.p_suspension_3(line));
        case 4: return BrandKey::Read(frontend.p_suspension_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_TRANSMISSION:
        switch (level)
        {
        case 0: return FE_TEXTURE_KZR_ICON;
        case 1: return BrandKey::Read(frontend.p_transmission_1(line));
        case 2: return BrandKey::Read(frontend.p_transmission_2(line));
        case 3: return BrandKey::Read(frontend.p_transmission_3(line));
        case 4: return BrandKey::Read(frontend.p_transmission_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_ENGINE:
        if (gCarCustomizeManager.IsCastrolCar() && level == 4 && line == 2) return FE_TEXTURE_CASTROL_ICON;
        switch (level)
        {
        case 0: return FE_TEXTURE_ARAXIS_ICON;
        case 1: return BrandKey::Read(frontend.p_engine_1(line));
        case 2: return BrandKey::Read(frontend.p_engine_2(line));
        case 3: return BrandKey::Read(frontend.p_engine_3(line));
        case 4: return BrandKey::Read(frontend.p_engine_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_INDUCTION:
        switch (level)
        {
        case 0: return FE_TEXTURE_GENTERA_ICON;
        case 1: return BrandKey::Read(frontend.p_induction_1(line));
        case 2: return BrandKey::Read(frontend.p_induction_2(line));
        case 3: return BrandKey::Read(frontend.p_induction_3(line));
        case 4: return BrandKey::Read(frontend.p_induction_4(line));
        default: return 0;
        }
    case Physics::Upgrades::PUT_NOS:
        switch (level)
        {
        case 0: return FE_CUSTOM_NO_BRAND_KEY;
        case 1: return BrandKey::Read(frontend.p_nitrous_1(line));
        case 2: return BrandKey::Read(frontend.p_nitrous_2(line));
        case 3: return BrandKey::Read(frontend.p_nitrous_3(line));
        case 4: return BrandKey::Read(frontend.p_nitrous_4(line));
        default: return 0;
        }
    default: return 0;
    }
}
void CustomizePaint::Setup()
{
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), FE_CUSTOM_HELP_BUTTON_LEFT), FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), FE_CUSTOM_HELP_BUTTON_RIGHT), FE_KEY_RIGHT_SHOULDER_BUTTON);
    for (int index = 1; index <= CP_NUM_PAINT_SWATCHES; ++index)
    {
        ArraySlot* slot = ::new ("ArraySlot",0) ArraySlot(FEngFindImage(GetPackageName(), FEngHashString("COLOR_%d", index)));
        ThePaints.AddSlot(slot);
    }
    int clearIndex=-1;
    SelectedIndex[0]=clearIndex; SelectedIndex[1]=clearIndex; SelectedIndex[2]=clearIndex;
    if (Showcase::FromFilter != clearIndex) TheFilter = Showcase::FromFilter;
    switch (Category)
    {
    case CC_PAINT:
        cFEng::Get()->QueuePackageMessage(FE_KEY_TRIGGER, GetPackageName(), 0);
        DisplayHelper.SetTitleHash(FE_TEXT_PAINT);
        BuildSwatchList(76);
        break;
    case CC_RIM_PAINT:
        DisplayHelper.SetTitleHash(FE_TEXT_RIM_PAINT);
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_COLOR_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_COLOR_SECONDARY));
        BuildSwatchList(78);
        break;
    case CC_VINYL_GROUP_FLAME:
    case CC_VINYL_GROUP_TRIBAL:
    case CC_VINYL_GROUP_STRIPE:
    case CC_VINYL_GROUP_RACING_FLAG:
    case CC_VINYL_GROUP_NATIONAL_FLAG:
    case CC_VINYL_GROUP_BODY:
    case CC_VINYL_GROUP_UNIQUE:
    case CC_VINYL_GROUP_CONTEST:
        DisplayHelper.SetTitleHash(FE_TEXT_VINYL_COLOR_UINT);
        SetupVinylColor();
        break;
    }
    Showcase::FromFilter = clearIndex;
    Options.SetInitialized();
    RefreshHeader();
}
void CustomizePaint::BuildSwatchList(unsigned int slot_id)
{
    ThePaints.ClearData();
    CarPart* installed = 0;
    if (slot_id >= 79 && slot_id <= 81)
    {
        const unsigned int color = slot_id - 79;
        if (CustomizationTemporaryPaintAllocations[color] && !VinylColors[color])
            installed = CustomizationTemporaryPaintAllocations[color]->GetPart();
    }
    if (!installed) installed = gCarCustomizeManager.GetActivePartFromSlot(slot_id);
    const unsigned int brand = CalcBrandHash(installed);
    if (TheFilter == -1)
    {
        switch (brand)
        {
        case CAR_PART_KEY_METAL: TheFilter = CP_BASE_PAINT_FILTER_METALLIC; break;
        case CAR_PART_KEY_PEARL: TheFilter = CP_BASE_PAINT_FILTER_PEARL; break;
        default: TheFilter = CP_BASE_PAINT_FILTER_GLOSS; break;
        }
    }
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(slot_id, parts, 0);
    int index = 0;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = parts.GetHead();
        if (part->GetPart()->GetBrandNameHash() != brand)
        {
            part->Remove();
            delete part;
            continue;
        }
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), part->GetPart()->GetUpgradeLevel());

        void* memory = ::operator new[](sizeof(CustomizePaintDatum));
        CustomizePaintDatum* datum = 0;
        if (memory)
        {
            part->Remove();
            try { datum = ::new(memory) CustomizePaintDatum(part, unlock); }
            catch (...) { ::operator delete[](memory); throw; }
        }
        if (SelectedIndex[TheFilter] == -1 && datum->ThePart->GetPart() == installed)
            SelectedIndex[TheFilter] = index;
        ThePaints.AddDatum(datum);
        ArraySlot* swatch = ThePaints.GetSlotAt(index);
        if (swatch)
        {
            CarPart* color = datum->ThePart->GetPart();
            const unsigned char red = static_cast<unsigned char>(color->GetAppliedAttributeIParam(bStringHash("RED"), 0));
            color = datum->ThePart->GetPart();
            const unsigned char green = static_cast<unsigned char>(color->GetAppliedAttributeIParam(bStringHash("GREEN"), 0));
            color = datum->ThePart->GetPart();
            const unsigned char blue = static_cast<unsigned char>(color->GetAppliedAttributeIParam(bStringHash("BLUE"), 0));
            FEngSetColor(swatch->GetFEngObject(), FE_COLOR_OPAQUE_ALPHA | (static_cast<unsigned int>(red) << 16)
                | (static_cast<unsigned int>(green) << 8) | blue);
        }
        ++index;
    }
    if (Showcase::FromIndex)
    {
        SelectedIndex[TheFilter] = Showcase::FromIndex - 1;
        ThePaints.SetInitialPosition(Showcase::FromIndex - 1);
        Showcase::FromIndex = 0;
    }
    else
    {
        if (SelectedIndex[TheFilter] == -1) SelectedIndex[TheFilter] = 0;
        ThePaints.SetInitialPosition(SelectedIndex[TheFilter]);
    }
    RefreshHeader();
}
void CustomizePaint::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message == FE_MSG_PAD_ACCEPT)
    {
        if (ThePaints.GetNumDatum() <= 0) return;
        if (Category == CC_PAINT || Category == CC_RIM_PAINT)
            CustomizationScreen::NotificationMessage(message, object, param1, param2);
    }
    else if (message != FE_MSG_PAD_LEFT && message != FE_MSG_PAD_RIGHT)
        CustomizationScreen::NotificationMessage(message, object, param1, param2);
    ThePaints.NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case FE_KEY_PAD_LTRIGGER: ScrollFilters(eSD_PREV); break;
    case FE_KEY_PAD_RTRIGGER: ScrollFilters(eSD_NEXT); break;
    case FE_MSG_PAD_ACCEPT:
    {
        if (Category == CC_PAINT || Category == CC_RIM_PAINT) return;
        delete VinylColors[TheFilter];
        VinylColors[TheFilter] = AllocateCustomizationOption<SelectablePart>(GetSelectedPart());
        bool changed = gCarCustomizeManager.GetActivePartFromSlot(77) != gCarCustomizeManager.GetTempColoredPart()->GetPart();
        if (!changed)
        {
            for (int color = 0; color < NumRemapColors; ++color)
            {
                CarPart* active = gCarCustomizeManager.GetActivePartFromSlot(color + 79);
                if (VinylColors[color] && active != VinylColors[color]->GetPart()) { changed = true; break; }
            }
        }
        if (!changed) return;
        AddVinylAndColorsToCart();
        cFEng::Get()->QueuePackageSwitch(g_pCustomizePartsPkg, static_cast<int>((FromCategory << 16) | Category), 0, false);
        break;
    }
    case FEMSG_BACK_OUT:
    {
        SelectablePart* inCart = FindInCartPart();
        if (inCart && !gCarCustomizeManager.IsPartInCart(inCart))
        {
            inCart->UnSetInCart();
            RefreshHeader();
        }
        RefreshHeader();
        break;
    }
    case FE_KEY_PAD_BACK:
        if (Category == CC_PAINT || Category == CC_RIM_PAINT)
            cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg, static_cast<int>((Category << 16) | FromCategory), 0, false);
        else
        {
            for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
            {
                delete VinylColors[color];
                VinylColors[color] = 0;
                CustomizationTemporaryPaintAllocations[color] = 0;
            }
            gCarCustomizeManager.ResetPreview();
            cFEng::Get()->QueuePackageSwitch(g_pCustomizePartsPkg, static_cast<int>((FromCategory << 16) | Category), 0, false);
        }
        break;
    case FE_KEY_PAD_UP: case FE_KEY_PAD_DOWN: case FE_MSG_PAD_LEFT: case FE_MSG_PAD_RIGHT:
        RefreshHeader();
        break;
    case FE_MSG_PAD_BUTTON0:
        Showcase::FromFilter = TheFilter;
        Showcase::FromIndex = ThePaints.GetCurrentDatumNum() + 1;
        for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
            CustomizationTemporaryPaintAllocations[color] = VinylColors[color];
        break;
    case FEMSG_FROM_CART:
        for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
        {
            delete VinylColors[color];
            VinylColors[color] = 0;
        }
        break;
    default: break;
    }
}
eMenuSoundTriggers CustomizePaint::NotifySoundMessage(unsigned int message,eMenuSoundTriggers maybe)
{
    if(maybe==static_cast<eMenuSoundTriggers>(UISND_CUST_PAINT_TYPE_LEFT) || maybe==static_cast<eMenuSoundTriggers>(UISND_CUST_PAINT_TYPE_RIGHT)) {
        if(Category==CC_RIM_PAINT) return static_cast<eMenuSoundTriggers>(-1);
        SelectablePart* colored=gCarCustomizeManager.GetTempColoredPart();
        if(colored && colored->GetPart() &&
           colored->GetPart()->GetAppliedAttributeUParam(FE_CUSTOM_COLOR_ATTRIBUTE,0)<=1u)
            return static_cast<eMenuSoundTriggers>(-1);
    }
    return maybe;
}
void CustomizePaint::SetupVinylColor()
{
    unsigned int slot = 79;
    if (Showcase::FromFilter != -1)
    {
        switch (Showcase::FromFilter)
        {
        case 0: slot = 79; break;
        case 1: slot = 80; break;
        case 2: slot = 81; break;
        default: break;
        }
        Showcase::FromFilter = -1;
    }
    BuildSwatchList(slot);
    NumRemapColors = static_cast<int>(gCarCustomizeManager.GetTempColoredPart()->GetPart()->GetAppliedAttributeUParam(FE_CUSTOM_COLOR_ATTRIBUTE, 0));
    if (NumRemapColors <= 1)
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_COLOR_PRIMARY));
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_COLOR_SECONDARY));
    }
    else cFEng::Get()->QueuePackageMessage(FE_KEY_TRIGGER, GetPackageName(), 0);
    for (unsigned int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
    {
        if (CustomizationTemporaryPaintAllocations[color])
        {
            VinylColors[color] = CustomizationTemporaryPaintAllocations[color];
            CustomizationTemporaryPaintAllocations[color] = 0;
        }
        else
        {
            CarPart* installed = gCarCustomizeManager.GetActivePartFromSlot(color + 79);
            VinylColors[color] = installed ? AllocateCustomizationOption<SelectablePart>(installed,
                color + 79, static_cast<unsigned int>(installed->GetUpgradeLevel()),
                Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false) : 0;
        }
    }
}

void CustomizePaint::AddVinylAndColorsToCart()
{
    gCarCustomizeManager.AddToCart(gCarCustomizeManager.GetTempColoredPart());
    for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
    {
        if (color < NumRemapColors && VinylColors[color])
            gCarCustomizeManager.AddToCart(VinylColors[color]);
        delete VinylColors[color];
        VinylColors[color] = 0;
        CustomizationTemporaryPaintAllocations[color] = 0;
    }
}

void CustomizePaint::ScrollFilters(eScrollDir direction)
{
    int lastFilter;
    if (Category == CC_PAINT) lastFilter = CP_LAST_BASE_PAINT_FILTERS;
    else if (Category == CC_RIM_PAINT) return;
    else
    {
        lastFilter = NumRemapColors - 1;
        if (lastFilter != 0 && GetSelectedPart() != VinylColors[TheFilter])
        {
            delete VinylColors[TheFilter];
            VinylColors[TheFilter] = AllocateCustomizationOption<SelectablePart>(GetSelectedPart());
        }
    }
    int filter = TheFilter;
    if (direction == eSD_PREV) { if (--filter < 0) filter = lastFilter; }
    else if (direction == eSD_NEXT) { if (++filter > lastFilter) filter = 0; }
    if (filter == TheFilter) return;
    SelectedIndex[TheFilter] = ThePaints.GetCurrentDatumNum();
    TheFilter = filter;
    const unsigned int slot = Category == CC_PAINT || Category == CC_RIM_PAINT
        ? GetSelectedPart()->GetSlotID() : static_cast<unsigned int>(TheFilter + 79);
    BuildSwatchList(slot);
    RefreshHeader();
}
__declspec(noinline) void CustomizeHUDColor::AddLayerOption(unsigned int layer, unsigned int icon_hash, unsigned int name_hash)
{
    AddOption(::new ("HUDLayerOption",0) HUDLayerOption(layer, icon_hash, name_hash));
}
void CustomizeHUDColor::BuildColorOptions()
{
    if (SelectedColor)
    {
        FEngSetScript(SelectedColor->FEngObject, FE_KEY_UNHIGHLIGHT, true);
        SelectedColor = 0;
    }
    HUDLayerOption* layer = static_cast<HUDLayerOption*>(Options.GetCurrentOption());
    if (!layer || layer->TheColors.IsEmpty()) return;
    ColorOptions.DeleteAllElements();
    ShoppingCartItem* cart = gCarCustomizeManager.IsPartTypeInCart(132u);
    CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(132);
    int index = 0;
    for (SelectablePart* part = layer->TheColors.GetHead(); part != layer->TheColors.EndOfList(); part = part->GetNext())
    {
        HUDColorOption* option = ::new ("HUDColorOption",0) HUDColorOption(part);
        FEImage* image = FEngFindImage(GetPackageName(), FEngHashString("COLOR_%d", ++index));
        option->SetFEngObject(image);
        ColorOptions.AddTail(option);
        const unsigned char red = static_cast<unsigned char>(part->GetPart()->GetAppliedAttributeIParam(bStringHash("RED"), 0));
        const unsigned char green = static_cast<unsigned char>(part->GetPart()->GetAppliedAttributeIParam(bStringHash("GREEN"), 0));
        const unsigned char blue = static_cast<unsigned char>(part->GetPart()->GetAppliedAttributeIParam(bStringHash("BLUE"), 0));
        option->color = FE_COLOR_OPAQUE_ALPHA | (static_cast<unsigned int>(red) << 16)
            | (static_cast<unsigned int>(green) << 8) | blue;
        FEngSetColor(image, option->color);
        if (!layer->SelectedPart)
        {
            bool matches = false;
            if (cart && gCarCustomizeManager.GetTempColoredPart()->GetPart() == cart->GetBuyingPart()->GetPart())
                matches = gCarCustomizeManager.IsPartInCart(part) != 0;
            else if (gCarCustomizeManager.GetTempColoredPart()->GetPart() == installed)
                matches = gCarCustomizeManager.IsPartInstalled(part);
            if (matches)
            {
                SelectedColor = option;
                layer->SelectedPart = part;
            }
        }
        else if (layer->SelectedPart == part) SelectedColor = option;
    }
    if (!SelectedColor) SelectedColor = ColorOptions.GetHead();
    float firstX, firstY, secondX, secondY;
    FEngGetTopLeft(SelectedColor->FEngObject, firstX, firstY);
    FEngGetTopLeft(SelectedColor->FEngObject, secondX, secondY);
    FEngSetTopLeft(Cursor, secondX + 69.0f, firstY + 56.0f);
}
void CustomizeDecals::BuildDecalList(unsigned int selected_name_hash)
{
    lastScrollTick_ = 0;
    previewRefreshPending_ = true;
    Options.RemoveAll();
    Options.AddInitialBookEnds();
    const unsigned int slot = GetSlotIDFromCategory();
    SelectablePart* stock = AllocateCustomizationOption<SelectablePart>(0, slot, 0u,
        Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    unsigned int state = CPS_AVAILABLE;
    if (gCarCustomizeManager.IsPartInstalled(stock)) state |= CPS_INSTALLED;
    else if (gCarCustomizeManager.IsPartInCart(stock)) state |= CPS_IN_CART;
    stock->SetPartState(state);
    AddPartOption(stock, FE_TEXTURE_GENERIC_DECAL, FE_TEXT_CAR_CUSTOMIZE_STOCK, 0, 0, false);
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(slot, parts, 0);
    int level = static_cast<int>(MapCarPartToUnlockable(slot, 0));
    switch (level)
    {
    case 44: level = 1; break;
    case 46: level = 2; break;
    case 48: level = 3; break;
    default: break;
    }
    int selectedIndex = 1;
    int index = 2;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = parts.GetHead();
        unsigned int name = part->GetPart()->GetBrandNameHash();
        if (!bIsBlack) name = bStringHash("_WHITE", static_cast<int>(name));
        const unsigned int decalName = part->GetPart()->GetAppliedAttributeUParam(bStringHash("NAME"), 0);
        if (name != decalName)
        {
            part->Remove();
            delete part;
            continue;
        }
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), level);
        part->Remove();
        const bool locked = gCarCustomizeManager.IsPartLocked(part, 0);
        AddPartOption(part, FE_TEXTURE_GENERIC_DECAL, name, 0, unlock, locked);
        if (part->GetPart()->GetBrandNameHash() == selected_name_hash) selectedIndex = index;
        ++index;
    }
    if (Showcase::FromIndex)
    {
        SetInitialOption(Showcase::FromIndex);
        Showcase::FromIndex = 0;
    }
    else SetInitialOption(selectedIndex);
}
void CustomizeRims::BuildRimsList(int selected_index)
{
    Options.RemoveAll();
    Options.AddInitialBookEnds();
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(66, parts, GetCategoryBrandHash());
    int installedIndex = 0;
    int index = 1;
    CarPart* installed = selected_index == -1 ? gCarCustomizeManager.GetActivePartFromSlot(66) : 0;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = static_cast<SelectablePart*>(parts.RemoveHead());
        const int radius = static_cast<signed char>(part->GetPart()->GetAppliedAttributeIParam(FE_KEY_INNER_RADIUS, 0));
        if (radius != InnerRadius) { delete part; continue; }
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), part->GetUpgradeLevel());
        const int level = part->GetPart()->GetUpgradeLevel();
        const bool locked = gCarCustomizeManager.IsPartLocked(part, 0);
        AddPartOption(part, FE_TEXTURE_VISUAL_PART_RIMS, level, 0, unlock, locked);
        if (installed && part->GetPart() == installed) installedIndex = index;
        ++index;
    }
    if (selected_index == -1) selected_index = installed ? installedIndex : 1;
    if (Showcase::FromIndex)
    {
        SetInitialOption(Showcase::FromIndex);
        Showcase::FromIndex = 0;
    }
    else SetInitialOption(selected_index);
}
void CustomizeSub::SetupRimBrands()
{
    TitleHash = FE_TEXT_RIM_BRAND;
    BackToPkg = g_pCustomizeSubPkg;
    CarPart* installedStock = gCarCustomizeManager.GetStockCarPart(66);
    SelectablePart* stock = AllocateCustomizationOption<SelectablePart>(installedStock, 66, 0u,
        Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    if (gCarCustomizeManager.IsPartInstalled(stock)) stock->SetPartState(CPS_INSTALLED);
    AddOption(::new ("SetStockPartOption",0) SetStockPartOption(stock, FE_TEXTURE_VISUAL_RIMS_BRAND_STOCK, CC_RIM_BRAND_STOCK));
    AddCustomOption(g_pCustomizeRimsPkg, FE_CUSTOM_FIVE_ZIGEN_ICON, FE_TEXT_LABEL5_ZIGEN, CC_RIM_BRAND_5_ZIGEN);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_ADR, FE_TEXT_ADR, CC_RIM_BRAND_ADR);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_BBS, FE_TEXT_BBS, CC_RIM_BRAND_BBS);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_ENKEI, FE_TEXT_ENKEI, CC_RIM_BRAND_ENKEI);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_KONIG, FE_TEXT_KONIG, CC_RIM_BRAND_KONIG);
    AddCustomOption(g_pCustomizeRimsPkg, FE_CUSTOM_LOWENHART_ICON, FE_TEXT_LOWENHART, CC_RIM_BRAND_LOWENHART);
    AddCustomOption(g_pCustomizeRimsPkg, FE_CUSTOM_RACING_HART_ICON, FE_TEXT_RACING_HART, CC_RIM_BRAND_RACING_HART);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_OZ, FE_TEXT_OZ, CC_RIM_BRAND_OZ);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_VOLK, FE_TEXT_VOLK, CC_RIM_BRAND_VOLK);
    AddCustomOption(g_pCustomizeRimsPkg, FE_TEXTURE_VISUAL_RIMS_BRAND_RAJA, FE_TEXT_RO_JA, CC_RIM_BRAND_ROJA);
    ShoppingCartItem* cart = gCarCustomizeManager.IsPartTypeInCart(66u);
    if (cart) InCartPartOptionIndex = GetRimBrandIndex(cart->GetBuyingPart()->GetPart()->GetBrandNameHash());
    CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(66);
    if (installed) InstalledPartOptionIndex = GetRimBrandIndex(installed->GetBrandNameHash());
    int selection;
    if (FromCategory == CC_PARTS)
        selection = InCartPartOptionIndex ? InCartPartOptionIndex : InstalledPartOptionIndex ? InstalledPartOptionIndex : 1;
    else selection = FromCategory & FE_CUSTOM_CATEGORY_OPTION_MASK;
    SetInitialOption(selection);
    if (FromCategory >= CC_RIM_BRAND_STOCK && FromCategory <= CC_RIM_BRAND_ROJA) FromCategory = CC_PARTS;
}
void CustomizeSub::SetupVinylGroups()
{
    TitleHash = FE_TEXT_VINYL_STYLE;
    BackToPkg = g_pCustomizeSubPkg;
    SelectablePart* stock = AllocateCustomizationOption<SelectablePart>(0, 77, 0u,
        Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    if (gCarCustomizeManager.IsPartInstalled(stock)) stock->SetPartState(CPS_INSTALLED);
    AddOption(::new ("SetStockPartOption",0) SetStockPartOption(stock, FE_TEXTURE_VINYL_STOCK, CC_VINYL_GROUP_STOCK));
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_FLAMES, FE_TEXT_FLAME, CC_VINYL_GROUP_FLAME);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_TRIBAL, FE_TEXT_TRIBAL, CC_VINYL_GROUP_TRIBAL);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_STRIPES, FE_TEXT_STRIPE, CC_VINYL_GROUP_STRIPE);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_RACING_FLAG, FE_TEXT_RACE_FLAG, CC_VINYL_GROUP_RACING_FLAG);
    AddCustomOption(g_pCustomizePartsPkg, FE_CUSTOM_NATIONAL_FLAG_ICON, FE_TEXT_NATIONAL_FLAG, CC_VINYL_GROUP_NATIONAL_FLAG);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_BODY, FE_TEXT_BODY, CC_VINYL_GROUP_BODY);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_UNIQUE, FE_TEXT_UNIQUE, CC_VINYL_GROUP_UNIQUE);
    AddCustomOption(g_pCustomizePartsPkg, FE_TEXTURE_VINYL_GROUP_CONTEST, FE_TEXT_CONTEST_WINNERS, CC_VINYL_GROUP_CONTEST);
    ShoppingCartItem* cart = gCarCustomizeManager.IsPartTypeInCart(77u);
    if (cart && cart->GetBuyingPart())
    {
        CarPart* part = cart->GetBuyingPart()->GetPart();
        InCartPartOptionIndex = part ? GetVinylGroupIndex(part->GetGroupNumber()) : 1;
    }
    CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(77);
    InstalledPartOptionIndex = installed ? GetVinylGroupIndex(installed->GetGroupNumber()) : 1;
    int selection;
    if (FromCategory == CC_VISUAL)
        selection = InCartPartOptionIndex ? InCartPartOptionIndex : InstalledPartOptionIndex ? InstalledPartOptionIndex : 1;
    else selection = FromCategory & FE_CUSTOM_CATEGORY_OPTION_MASK;
    SetInitialOption(selection);
    if (FromCategory >= CC_VINYL_GROUP_STOCK && FromCategory <= CC_VINYL_GROUP_CONTEST) FromCategory = CC_VISUAL;
}
void CustomizeShoppingCart::RefreshHeader()
{
    if (pCurrentOption)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CHECK_GROUP));
        const ShoppingCartItem* selected = static_cast<FEShoppingCartItem*>(pCurrentOption)->GetItem();
        FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_PURCHASE_LABEL,
            const_cast<ShoppingCartItem*>(selected)->IsActive() ? FE_KEY_UNCHECK : FE_KEY_CHECK);
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CHECK_GROUP));
    HeatMeter.SetCurrent(gCarCustomizeManager.GetActualHeat());
    HeatMeter.SetPreview(gCarCustomizeManager.GetCartHeat());
    HeatMeter.Draw();
    if (!gCarCustomizeManager.IsCareerMode())
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), FE_CUSTOM_CART_HIDDEN_PANEL));
        return;
    }
    if (CustomizeIsInBackRoom())
    {
        SetMarkerAmounts();
        int markers = 0;
        if (CustomizeIsInParts())
        {
            FEngSetLanguageHash(GetPackageName(), FE_KEY_ICON_LUA_Y_PARSER, FE_TEXT_PARTS_MARKERS_USED);
            FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_MARKERS_REMAINING, FE_TEXT_PARTS_MARKERS_REMAINING);
            for (int marker = FEMarkerManager::MARKER_BODY; marker <= FEMarkerManager::MARKER_ROOF_SCOOP; ++marker)
                markers += TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(marker), 0);
        }
        else if (CustomizeIsInPerformance())
        {
            FEngSetLanguageHash(GetPackageName(), FE_KEY_ICON_LUA_Y_PARSER, FE_TEXT_PERFORMANCE_MARKERS_USED);
            FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_MARKERS_REMAINING, FE_TEXT_PERFORMANCE_MARKERS_REMAINING);
            for (int marker = FEMarkerManager::MARKER_BRAKES; marker <= FEMarkerManager::MARKER_TRANSMISSION; ++marker)
                markers += TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(marker), 0);
        }
        else
        {
            FEngSetLanguageHash(GetPackageName(), FE_KEY_ICON_LUA_Y_PARSER, FE_TEXT_VISUAL_MARKERS_USED);
            FEngSetLanguageHash(GetPackageName(), FE_CUSTOM_MARKERS_REMAINING, FE_TEXT_VISUAL_MARKERS_REMAINING);
            markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_VINYL, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_DECAL, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_PAINT, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_CUSTOM_HUD, 0);
        }
        FEPrintf(GetPackageName(), FE_CUSTOM_CART_TOTAL, "%$d", gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
        FEPrintf(GetPackageName(), FE_CUSTOM_AVAILABLE_MARKERS, "%$d", markers - gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
        return;
    }
    FEPrintf(GetPackageName(), FE_CUSTOM_CART_TOTAL, "%$d", gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
    FEPrintf(GetPackageName(), FE_CUSTOM_TRADE_DATA, "%$d", gCarCustomizeManager.GetCartTotal(CCT_TRADE_IN));
    const int total = gCarCustomizeManager.GetCartTotal(CCT_TOTAL);
    FEPrintf(GetPackageName(), FE_CUSTOM_AVAILABLE_MARKERS, "%$d", total);
    const unsigned int remaining = FEDatabase->GetCareerSettings()->CurrentCash - static_cast<unsigned int>(total);
    FEPrintf(GetPackageName(), FE_CUSTOM_CASH_REMAINING, "%$d", static_cast<int>(remaining));
}
void CustomizeShoppingCart::AddItem(ShoppingCartItem* cartItem)
{
    FEShoppingCartItem* item = ::new ("FEShoppingCartItem",0) FEShoppingCartItem(cartItem);
    item->SetTitleObject(GetCurrentFEString("PART_NAME_"));
    item->SetDataObject(GetCurrentFEString("PRICE_"));
    item->SetBacking(GetCurrentFEObject(pBackingName));
    item->SetCheckIcon(GetCurrentFEImage("CHECK_ICON_"));
    item->SetTradeInString(GetCurrentFEString("TRADE_IN_"));
    item->SetTopLeft(vLastWidgetPos);
    item->SetMaxTitleSize(vMaxTitleSize);
    item->SetMaxDataSize(vMaxDataSize);
    item->SetDataPos(vDataPos);
    Options.AddTail(item);
    ++iIndexToAdd;
    IncrementStartPos();
    item->Show();
    item->Draw();
    item->Position();
    float x, y, width, height;
    FEngGetTopLeft(item->GetDataObject(), x, y);
    FEngGetSize(item->GetDataObject(), width, height);
    item->SetWidth(static_cast<float>(std::fabs(static_cast<double>(item->GetTopLeftX())
        - (static_cast<double>(x) + width))));
}
void CustomizeShoppingCart::ClearUncheckedItems()
{
    ShoppingCartItem* item = gCarCustomizeManager.GetFirstCartItem();
    while (item != gCarCustomizeManager.GetLastCartItem()->GetNext())
    {
        if (item->IsActive()) { item = item->GetNext(); continue; }
        if (item->GetBuyingPart()->GetSlotID() == 77)
        {
            ShoppingCartItem* color = gCarCustomizeManager.GetFirstCartItem();
            while (color != gCarCustomizeManager.GetLastCartItem()->GetNext())
            {
                const int slot = color->GetBuyingPart()->GetSlotID();
                ShoppingCartItem* next = color->GetNext();
                if (slot >= 79 && slot <= 82) gCarCustomizeManager.RemoveFromCart(color);
                color = next;
            }
        }
        ShoppingCartItem* next = item->GetNext();
        gCarCustomizeManager.RemoveFromCart(item);
        item = next;
    }
    gCarCustomizeManager.ResetPreview();
}
void FEShoppingCartItem::DrawPartName()
{
    SelectablePart* buying = TheItem->GetBuyingPart();
    if (buying->IsPerformancePkg())
    {
        const Physics::Upgrades::Type type = buying->GetPhysicsType();
        int level = static_cast<int>(buying->GetUpgradeLevel());
        if (level != 7) level = level - gCarCustomizeManager.GetNumPackages(type) + 6;
        const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
        const unsigned int levelHash = buying->GetUpgradeLevel() == 7 ? FE_TEXT_JUNKMAN : GetPerfPkgLevelHash(level);
        const char* levelName = GetLocalizedString(levelHash);
        const char* category = GetLocalizedString(GetPerfPkgCatHash(type));
        FEPrintf(GetTitleObject(), spaced ? "%s : %s" : "%s: %s", category, levelName);
        return;
    }
    const unsigned int slot = buying->GetSlotID();
    CarPart* part = buying->GetPart();
    if (slot == 113)
    {
        ShoppingCartItem* leftItem = gCarCustomizeManager.IsPartTypeInCart(113u);
        ShoppingCartItem* rightItem = gCarCustomizeManager.IsPartTypeInCart(114u);
        if (!leftItem || !rightItem) return;
        CarPart* left = leftItem->GetBuyingPart()->GetPart();
        CarPart* right = rightItem->GetBuyingPart()->GetPart();
        const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
        if (left && right)
        {
            const char* rightName = right->GetName();
            const char* leftName = left->GetName();
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            FEPrintf(GetTitleObject(), spaced ? "%s : %s%s" : "%s: %s%s", category, leftName, rightName);
        }
        else
        {
            const char* numberName = GetLocalizedString(FE_TEXT_REMOVE_NUMBERS);
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            FEPrintf(GetTitleObject(), spaced ? "%s : %s" : "%s: %s", category, numberName);
        }
        return;
    }
    switch (slot)
    {
    case 83: case 91: case 99: case 100: case 101: case 102: case 103: case 104:
    case 107: case 108: case 109: case 110: case 111: case 112: case 115: case 123:
    {
        if (!part)
        {
            const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
            const char* description = GetLocalizedString(FE_TEXT_REMOVE_DECAL);
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            const char* prefix = GetLocalizedString(FE_TEXT_DECALS);
            FEPrintf(GetTitleObject(), spaced ? "%s : %s - %s" : "%s: %s - %s", prefix, category, description);
            return;
        }
        part->GetBrandNameHash();
        part = buying->GetPart();
        part->GetAppliedAttributeUParam(bStringHash("NAME"), 0);
        const bool numbered = (slot >= 99 && slot <= 104) || (slot >= 107 && slot <= 112);
        const unsigned int number = slot >= 107 ? slot - 107 : slot - 99;
        const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
        const char* partName = buying->GetPart()->GetName();
        const char* numberName = numbered ? GetLocalizedString(FE_TEXT_SLOT1 + number) : 0;
        const char* category = GetLocalizedString(GetCarPartCatHash(slot));
        const char* prefix = GetLocalizedString(FE_TEXT_DECALS);
        if (numbered)
            FEPrintf(GetTitleObject(), spaced ? "%s : %s %s %s" : "%s: %s %s %s", prefix, category, numberName, partName);
        else FEPrintf(GetTitleObject(), spaced ? "%s : %s %s" : "%s: %s %s", prefix, category, partName);
        return;
    }
    case 66:
        if (part != gCarCustomizeManager.GetStockCarPart(66))
        {
            char name[64];
            bSNPrintf(name, sizeof(name), "%s", buying->GetPart()->GetName());
            const int length = bStrLen(name);
            if (length <= 0) return;
            for (int index = length; index >= length - 6; --index) name[index] = '\0';
            const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
            const int size = static_cast<signed char>(buying->GetPart()->GetAppliedAttributeIParam(FE_KEY_INNER_RADIUS, 0));
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            FEPrintf(GetTitleObject(), spaced ? "%s : %s %$d\"" : "%s: %s %$d\"", category, name, size);
            return;
        }
        break;
    case 76: case 78:
    {
        unsigned int material = FE_TEXT_POWDER_COAT;
        if (slot == 76)
        {
            switch (part->GetBrandNameHash())
            {
            case FE_CUSTOM_RIM_PAINT_MATERIAL: material = FE_TEXT_POWDER_COAT; break;
            case CAR_PART_KEY_GLOSS: material = FE_TEXT_GLOSS_UINT; break;
            case CAR_PART_KEY_METAL: material = FE_TEXT_METALLIC; break;
            case CAR_PART_KEY_PEARL: material = FE_TEXT_CUSTOM_UINT; break;
            default: material = FE_TEXT_METALLIC; break;
            }
        }
        const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
        const char* color = GetLocalizedString(part->GetAppliedAttributeUParam(bStringHash("SPEECHCOLOUR"), 0));
        const char* materialName = GetLocalizedString(material);
        const char* category = GetLocalizedString(GetCarPartCatHash(slot));
        FEPrintf(GetTitleObject(), spaced ? "%s : %s %s" : "%s: %s %s", category, materialName, color);
        return;
    }
    case 44: case 62: case 63:
        if (part->HasAppliedAttribute(bStringHash("CARBONFIBRE"))
            && buying->GetPart()->GetAppliedAttributeIParam(bStringHash("CARBONFIBRE"), 0))
        {
            const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
            const char* partName = GetLocalizedString(buying->GetPart()->GetAppliedAttributeUParam(bStringHash("LANGUAGEHASH"), 0));
            const char* material = GetLocalizedString(FE_KEY_CARBON);
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            FEPrintf(GetTitleObject(), spaced ? "%s : %s %s" : "%s: %s %s", category, material, partName);
            return;
        }
        break;
    default: break;
    }
    if (slot == 66 || (slot == 77 && !part))
    {
        const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
        const char* description = GetLocalizedString(FE_TEXT_CAR_CUSTOMIZE_STOCK);
        const char* category = GetLocalizedString(GetCarPartCatHash(slot));
        FEPrintf(GetTitleObject(), spaced ? "%s : %s" : "%s: %s", category, description);
        return;
    }
    const bool localized = part->HasAppliedAttribute(bStringHash("LANGUAGEHASH")) != 0;
    const bool spaced = static_cast<int>(GetCurrentLanguage()) == 1;
    const char* description;
    if (localized)
        description = GetLocalizedString(buying->GetPart()->GetAppliedAttributeUParam(bStringHash("LANGUAGEHASH"), 0));
    else description = buying->GetPart()->GetName();
    const char* category = GetLocalizedString(GetCarPartCatHash(slot));
    FEPrintf(GetTitleObject(), spaced ? "%s : %s" : "%s: %s", category, description);
}
