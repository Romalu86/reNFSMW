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
T* AllocateCustomizationOption(A0 a0)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(a0); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A0, class A1, class A2>
T* AllocateCustomizationOption(A0 a0, A1 a1, A2 a2)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(a0, a1, a2); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A0, class A1, class A2, class A3, class A4>
T* AllocateCustomizationOption(A0 a0, A1 a1, A2 a2, A3 a3, A4 a4)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(a0, a1, a2, a3, a4); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
T* AllocateCustomizationOption(CarPart* a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(a0, a1, a2, a3, a4, a5, a6, a7); }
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
char* GetLocalizedString(unsigned int);
bool DoesStringExist(unsigned int);
int FEngMapJoyParamToJoyport(int);

// Original DialogInterface is CPP-local; identical existing declaration, no new header owner.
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

void CustomizeMeter::Init(const char* package, const char* name , float min, float max, float current, float preview)
{
    Min = min;
    Max = max;
    SetCurrent(current);
    SetPreview(preview);
    pMultiplier = FEngFindImage(package, 0x5FFEE1D8u);
    pMultiplierZoom = FEngFindImage(package, 0xE637955Cu);
    pMeterGroup = FEngFindObject(package, 0xF2492598u);
    for (int i = 0; i < 10; ++i)
        pBases[i] = FEngFindImage(package, FEngHashString("HEAT_BASE_LED_%d", i + 1));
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
    if (PreviousPreview != Preview) FEngSetScript(pMultiplierZoom, 0x00209C24u, true);
    float value = stageBottom + 1.0f;
    int segment = 10;
    while (value >= stageBottom && segment >= 0)
    {
        --segment;
        value -= 0.1f;
        unsigned int script;
        if (value + 0.0005f >= Current) script = 0x0000CCFAu;
        else if (value + 0.0005f >= Preview) script = 0x0013FF6Cu;
        else script = 0x0000063Cu;
        FEngSetScript(pBases[segment], script, true);
    }
}

void CustomizeMeter::SetVisibility(bool visible)
{
    if (visible) FEngSetVisible(pMeterGroup);
    else FEngSetInvisible(pMeterGroup);
}

CustomizationScreenHelper::CustomizationScreenHelper(const char* package)
    : pPackageName(package), TitleHash(0), bUnlockOverlayShowing(false), bInitComplete(false), HeatMeter()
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
            char* p=title;
            do {
                char ch=*p;
                if (ch>='A' && ch<='Z') ch=static_cast<char>(ch|0x20);
                *p++=ch;
            } while (*p);
        }
    FEPrintf(pPackageName, 0xB71B576Du, "%s", title);
}

void CustomizationScreenHelper::SetCareerStatusIcon(eCustomizePartState state)
{
    switch (state)
    {
    case CPS_NEW:
        FEngSetVisible(FEngFindObject(GetPackageName(), 0xCFFB7033u));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xCFFB7033u), 0xCFFB7033u);
        if (FEngGetScript(GetPackageName(), 0xCFFB7033u, 0x0280164Fu))
            FEngSetScript(GetPackageName(), 0xCFFB7033u, 0x0280164Fu, true);
        break;
    case CPS_LOCKED:
        FEngSetVisible(FEngFindObject(GetPackageName(), 0xCFFB7033u));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xCFFB7033u), 0xF0574BB2u);
        if (FEngGetScript(GetPackageName(), 0xCFFB7033u, 0x5079C8F8u))
            FEngSetScript(GetPackageName(), 0xCFFB7033u, 0x5079C8F8u, true);
        break;
    case CPS_AVAILABLE:
        FEngSetScript(GetPackageName(), 0xCFFB7033u, 0x0016A259u, true);
        break;
    }
}

void CustomizationScreenHelper::SetPlayerCarStatusIcon(eCustomizePartState state)
{
    switch (state)
    {
    case CPS_IN_CART:
        FEngSetVisible(FEngFindObject(GetPackageName(), 0xD0582FEBu));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xD0582FEBu), 0x1A777E25u);
        break;
    case CPS_INSTALLED:
        FEngSetVisible(FEngFindObject(GetPackageName(), 0xD0582FEBu));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xD0582FEBu), 0x696AE039u);
        break;
    case CPS_AVAILABLE:
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0xD0582FEBu));
        break;
    }
}

void CustomizationScreenHelper::SetCashVisibility(bool visible)
{
    const char* package = pPackageName;
    if (visible) FEngSetVisible(FEngFindObject(package, 0x8D1559A4u));
    else FEngSetInvisible(FEngFindObject(package, 0x8D1559A4u));
}

void CustomizationScreenHelper::SetUnlockOverlayState(bool show, unsigned int blurb)
{
    unsigned int script = 0x5079C8F8u;
    bUnlockOverlayShowing = show;
    if (show) FEngSetLanguageHash(pPackageName, 0xA6298E25u, blurb);
    else script = 0x033113ACu;
    FEngSetScript(pPackageName, 0xEBC3E6B7u, script, true);
}

void CustomizationScreenHelper::FlashStatusIcon(eCustomizePartState state, bool play_sound)
{
    unsigned int object_hash = 0;
    switch (state)
    {
    case CPS_LOCKED: object_hash = 0xCFFB7033u; break;
    case CPS_INSTALLED:
    case CPS_IN_CART: object_hash = 0xD0582FEBu; break;
    }
    FEngSetScript(pPackageName, object_hash, 0x0280164Fu, true);
    if (play_sound) g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(7));
}

void CustomizationScreenHelper::SetPartStatus(SelectablePart* part, unsigned int blurb, int number, int maximum)
{
    if (part)
    {
        unsigned int playerState = part->GetPartState() & CPS_PLAYER_STATE_MASK;
        if (playerState == CPS_INSTALLED) SetPlayerCarStatusIcon(CPS_INSTALLED);
        else if (playerState == CPS_IN_CART) SetPlayerCarStatusIcon(CPS_IN_CART);
        else SetPlayerCarStatusIcon(CPS_AVAILABLE);
        if ((part->GetPartState() & CPS_GAME_STATE_MASK) == CPS_LOCKED && blurb)
        {
            if (bInitComplete) SetUnlockOverlayState(true, blurb);
            SetCareerStatusIcon(CPS_LOCKED);
        }
        else
        {
            if (bUnlockOverlayShowing) SetUnlockOverlayState(false, 0);
            if ((part->GetPartState() & CPS_GAME_STATE_MASK) == CPS_NEW) SetCareerStatusIcon(CPS_NEW);
            else SetCareerStatusIcon(CPS_AVAILABLE);
        }
    }
    FEPrintf(pPackageName, 0x6F25A248u, "%$d", number);
    FEPrintf(pPackageName, 0xB2037BDCu, "%$d", maximum);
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

void FEShoppingCartItem::SetFocus(const char* package)
{
    FEngSetCurrentButton(package, GetTitleObject());
    FEngSetScript(GetTitleObject(), 0x249DB7B7u, true);
    FEngSetScript(GetDataObject(), 0x249DB7B7u, true);
    FEngSetScript(pTradeInPrice, 0x249DB7B7u, true);
    if (GetBacking())
    {
        FEngSetVisible(GetBacking());
        FEngSetScript(GetBacking(), 0x249DB7B7u, true);
    }
}

void FEShoppingCartItem::UnsetFocus()
{
    unsigned int script = 0x7AB5521Au;
    if (!TheItem->IsActive()) script = 0x00163C76u;
    FEngSetScript(GetTitleObject(), script, true);
    FEngSetScript(GetDataObject(), script, true);
    FEngSetScript(pTradeInPrice, script, true);
    if (GetBacking())
    {
        FEngSetInvisible(GetBacking());
        FEngSetScript(GetBacking(), 0x7AB5521Au, true);
    }
}

void FEShoppingCartItem::SetCheckScripts()
{
    if (TheItem->IsActive()) FEngSetScript(pCheckIcon, 0xE6361F46u, true);
    else FEngSetScript(pCheckIcon, 0x77CDC4E9u, true);
}

void FEShoppingCartItem::SetActiveScripts()
{
    if (!TheItem->IsActive()) FEngSetScript(pCheckIcon, 0x00163C76u, true);
}

unsigned int FEShoppingCartItem::GetPerfPkgLevelHash(int level)
{
    switch (level)
    {
    case 1: return 0x69C270C4u;
    case 2: return 0x69C270C5u;
    case 3: return 0x69C270C6u;
    case 4: return 0x69C270C7u;
    case 5: return 0x69C270C8u;
    case 6: return 0x69C270C9u;
    default: return 0x69C270C3u;
    }
}

unsigned int FEShoppingCartItem::GetCarPartCatHash(unsigned int slot)
{
    switch (slot)
    {
    case 23: return 0x6134C218u;
    case 44: return 0x94E73021u;
    case 62: return 0x61E8F83Cu;
    case 63: return 0x04D4A88Du;
    case 66: return 0xF868EB0Bu;
    case 76: return 0x055DA70Cu;
    case 77: return 0xBFA52C55u;
    case 78: return 0xE126FF53u;
    case 83: return 0x301DEDD3u;
    case 91: return 0x48E6CA49u;
    case 99: case 100: case 101: case 102: case 103: case 104: return 0x34367C86u;
    case 107: case 108: case 109: case 110: case 111: case 112: return 0xDDF80259u;
    case 113: return 0x6857E5ACu;
    case 115: return 0x8A7697D6u;
    case 123: return 0xB1F9B0C9u;
    case 131: return 0xD32729A6u;
    case 132: return 0x78980A6Bu;
    default: return 0;
    }
}

unsigned int FEShoppingCartItem::GetPerfPkgCatHash(Physics::Upgrades::Type type)
{
    switch (type)
    {
    case static_cast<Physics::Upgrades::Type>(0): return 0x05AA9137u;
    case static_cast<Physics::Upgrades::Type>(1): return 0x91997EE8u;
    case static_cast<Physics::Upgrades::Type>(2): return 0x6E101AA7u;
    case static_cast<Physics::Upgrades::Type>(3): return 0x29AA74BAu;
    case static_cast<Physics::Upgrades::Type>(4): return 0x9853D9A6u;
    case static_cast<Physics::Upgrades::Type>(5): return gCarCustomizeManager.IsTurbo() ? 0x05B1255Cu : 0xBB6812BBu;
    case static_cast<Physics::Upgrades::Type>(6): return 0x4CE19AA4u;
    default: return 0;
    }
}

bool CustomizeShoppingCart::IsSlotIDNumberDecal(int slot)
{
    if (slot == 113 || slot == 114 || slot == 105 || slot == 106)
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

int CustomizeShoppingCart::GetNumMarkersSpending(unsigned int slot)
{
    ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(slot);
    return item && item->IsActive() ? 1 : 0;
}

void CustomizeShoppingCart::SetMarkerData(int number, ShoppingCartItem* item , int count)
{
    FEngSetScript(GetPackageName(), FEngHashString("MARKER_GROUP_%d", number), count ? 0x6EBBFB68u : 0x00163C76u, true);
    FEPrintf(GetPackageName(), FEngHashString("MARKER_NUM_%d", number), "%$d", count);
    FEPrintf(GetPackageName(), FEngHashString("MARKER_BLOOM_%d", number), "%$d", count);
}

void FEShoppingCartItem::Draw()
{
    FEngSetTextureHash(pCheckIcon, TheItem->IsActive() ? 0x696AE039u : 0xE719881Cu);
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
    case static_cast<eCustomizeCategory>(0x101): return static_cast<FEMarkerManager::ePossibleMarker>(8);
    case static_cast<eCustomizeCategory>(0x102): return static_cast<FEMarkerManager::ePossibleMarker>(10);
    case static_cast<eCustomizeCategory>(0x103): case static_cast<eCustomizeCategory>(0x702): case static_cast<eCustomizeCategory>(0x703): case static_cast<eCustomizeCategory>(0x704): case static_cast<eCustomizeCategory>(0x705): case static_cast<eCustomizeCategory>(0x706): case static_cast<eCustomizeCategory>(0x707): case static_cast<eCustomizeCategory>(0x708): case static_cast<eCustomizeCategory>(0x709): case static_cast<eCustomizeCategory>(0x70A): case static_cast<eCustomizeCategory>(0x70B): return static_cast<FEMarkerManager::ePossibleMarker>(11);
    case static_cast<eCustomizeCategory>(0x104): return static_cast<FEMarkerManager::ePossibleMarker>(9);
    case static_cast<eCustomizeCategory>(0x105): return static_cast<FEMarkerManager::ePossibleMarker>(12);
    case static_cast<eCustomizeCategory>(0x202): return static_cast<FEMarkerManager::ePossibleMarker>(7);
    case static_cast<eCustomizeCategory>(0x203): return static_cast<FEMarkerManager::ePossibleMarker>(5);
    case static_cast<eCustomizeCategory>(0x204): return static_cast<FEMarkerManager::ePossibleMarker>(3);
    case static_cast<eCustomizeCategory>(0x205): return static_cast<FEMarkerManager::ePossibleMarker>(6);
    case static_cast<eCustomizeCategory>(0x206): return static_cast<FEMarkerManager::ePossibleMarker>(1);
    case static_cast<eCustomizeCategory>(0x207): return static_cast<FEMarkerManager::ePossibleMarker>(4);
    case static_cast<eCustomizeCategory>(0x302): case static_cast<eCustomizeCategory>(0x402): case static_cast<eCustomizeCategory>(0x403): case static_cast<eCustomizeCategory>(0x404): case static_cast<eCustomizeCategory>(0x405): case static_cast<eCustomizeCategory>(0x406): case static_cast<eCustomizeCategory>(0x407): case static_cast<eCustomizeCategory>(0x408): case static_cast<eCustomizeCategory>(0x409): return static_cast<FEMarkerManager::ePossibleMarker>(14);
    case static_cast<eCustomizeCategory>(0x303): case static_cast<eCustomizeCategory>(0x301): return static_cast<FEMarkerManager::ePossibleMarker>(16);
    case static_cast<eCustomizeCategory>(0x305): case static_cast<eCustomizeCategory>(0x501): case static_cast<eCustomizeCategory>(0x502): case static_cast<eCustomizeCategory>(0x503): case static_cast<eCustomizeCategory>(0x504): case static_cast<eCustomizeCategory>(0x505): case static_cast<eCustomizeCategory>(0x506): case static_cast<eCustomizeCategory>(0x601): case static_cast<eCustomizeCategory>(0x602): case static_cast<eCustomizeCategory>(0x603): case static_cast<eCustomizeCategory>(0x604): case static_cast<eCustomizeCategory>(0x605): case static_cast<eCustomizeCategory>(0x606): return static_cast<FEMarkerManager::ePossibleMarker>(15);
    case static_cast<eCustomizeCategory>(0x307): return static_cast<FEMarkerManager::ePossibleMarker>(13);
    case static_cast<eCustomizeCategory>(0x201): return static_cast<FEMarkerManager::ePossibleMarker>(2);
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

void CustomizeShoppingCart::ShowShoppingCart(const char* parent)
{
    pParentPkg = parent;
    cFEng::Get()->QueuePackagePush(g_pCustomizeShoppingCartPkg, 0, 0, false);
}

unsigned int GetMarkerNameFromCategory(eCustomizeCategory category)
{
    switch (category)
    {
    case static_cast<eCustomizeCategory>(0x101): return 0x7C50498Cu;
    case static_cast<eCustomizeCategory>(0x102): return 0x52012995u;
    case static_cast<eCustomizeCategory>(0x103): case static_cast<eCustomizeCategory>(0x702): case static_cast<eCustomizeCategory>(0x703): case static_cast<eCustomizeCategory>(0x704): case static_cast<eCustomizeCategory>(0x705): case static_cast<eCustomizeCategory>(0x706): case static_cast<eCustomizeCategory>(0x707): case static_cast<eCustomizeCategory>(0x708): case static_cast<eCustomizeCategory>(0x709): case static_cast<eCustomizeCategory>(0x70A): case static_cast<eCustomizeCategory>(0x70B): return 0x8A4BFBF2u;
    case static_cast<eCustomizeCategory>(0x104): return 0x8A4699E1u;
    case static_cast<eCustomizeCategory>(0x105): return 0x830100F0u;
    case static_cast<eCustomizeCategory>(0x202): return 0xD1E77CA1u;
    case static_cast<eCustomizeCategory>(0x203): return 0xB7CBFCCEu;
    case static_cast<eCustomizeCategory>(0x204): return 0xC129562Bu;
    case static_cast<eCustomizeCategory>(0x205): return 0xD3EFBEFEu;
    case static_cast<eCustomizeCategory>(0x206): return 0x2884658Fu;
    case static_cast<eCustomizeCategory>(0x201): return 0x2F3EC04Du;
    case static_cast<eCustomizeCategory>(0x301): return 0xD3A2D4D3u;
    case static_cast<eCustomizeCategory>(0x302): case static_cast<eCustomizeCategory>(0x402): case static_cast<eCustomizeCategory>(0x403): case static_cast<eCustomizeCategory>(0x404): case static_cast<eCustomizeCategory>(0x405): case static_cast<eCustomizeCategory>(0x406): case static_cast<eCustomizeCategory>(0x407): case static_cast<eCustomizeCategory>(0x408): case static_cast<eCustomizeCategory>(0x409): return 0xD413E189u;
    case static_cast<eCustomizeCategory>(0x305): case static_cast<eCustomizeCategory>(0x501): case static_cast<eCustomizeCategory>(0x502): case static_cast<eCustomizeCategory>(0x503): case static_cast<eCustomizeCategory>(0x504): case static_cast<eCustomizeCategory>(0x505): case static_cast<eCustomizeCategory>(0x506): case static_cast<eCustomizeCategory>(0x601): case static_cast<eCustomizeCategory>(0x602): case static_cast<eCustomizeCategory>(0x603): case static_cast<eCustomizeCategory>(0x604): case static_cast<eCustomizeCategory>(0x605): case static_cast<eCustomizeCategory>(0x606): return 0xD2CBC510u;
    case static_cast<eCustomizeCategory>(0x307): return 0xC253EC92u;
    case static_cast<eCustomizeCategory>(0x801): return 0xD3A2FBE1u;
    case static_cast<eCustomizeCategory>(0x802): return 0x3C27A989u;
    case static_cast<eCustomizeCategory>(0x803): return 0x5692BE6Bu;
    case static_cast<eCustomizeCategory>(0x207): return gCarCustomizeManager.IsTurbo() ? 0xD3F65323u : 0x63A51AA2u;
    default: return 0;
    }
}

void CustomizationScreenHelper::SetCareerStuff(SelectablePart* part, unsigned int category, unsigned int tradeInValue)
{
    if (((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization))
    {
        if (gCarCustomizeManager.IsInBackRoom())
        {
            FEngSetLanguageHash(pPackageName, 0x63CA8308u, GetMarkerNameFromCategory(static_cast<eCustomizeCategory>(category)));
            FEPrintf(pPackageName, 0x23D918FEu, "1");
            FEPrintf(pPackageName, 0x83E3CD39u, "%$d", GetNumMarkersFromCategory(static_cast<eCustomizeCategory>(category)));
        }
        else
        {
            if (part) FEPrintf(pPackageName, 0xDBB80EDDu, "%$d", part->GetPrice());
            else if (gCarCustomizeManager.GetTempColoredPart()) FEPrintf(pPackageName, 0xDBB80EDDu, "%$d", gCarCustomizeManager.GetTempColoredPart()->GetPrice());
            else FEPrintf(pPackageName, 0xDBB80EDDu, "-1");
            FEPrintf(pPackageName, 0xC60ADCFDu, "%$d", FEDatabase->GetUserProfile(0)->GetCareer()->GetCash());
            FEPrintf(pPackageName, 0x7A6D2F71u, "%$d", gCarCustomizeManager.GetCartTotal(CCT_TOTAL));
            FEPrintf(pPackageName, 0xA91EDA8Au, "%$d", tradeInValue);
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
        FEngSetInvisible(FEngFindObject(pPackageName, 0x24C6BFADu));
        FEngSetInvisible(FEngFindObject(pPackageName, 0xEA903012u));
    }
}

SelectablePart* CustomizationScreen::FindInCartPart()
{
    for (IconOption* option = Options.GetHead(); !Options.IsEndOfList(option); option = option->GetNext())
    {
        SelectablePart* part = static_cast<CustomizePartOption*>(option)->GetPart();
        if (part && (static_cast<unsigned int>(part->GetPartState()) & 0xF0) == CPS_IN_CART) return part;
    }
    return 0;
}

CustomizePartOption* CustomizationScreen::FindMatchingOption(SelectablePart* toFind)
{
    for (IconOption* option = Options.GetHead(); !Options.IsEndOfList(option); option = option->GetNext())
    {
        SelectablePart* part = static_cast<CustomizePartOption*>(option)->GetPart();
        if (toFind->IsPerformancePkg())
        {
            if (part->GetPhysicsType() == toFind->GetPhysicsType() && part->GetUpgradeLevel() == toFind->GetUpgradeLevel()) return static_cast<CustomizePartOption*>(option);
        }
        else if (part->GetPart() == toFind->GetPart()) return static_cast<CustomizePartOption*>(option);
    }
    return 0;
}

SelectablePart* CustomizePaint::FindInCartPart()
{
    int count = ThePaints.GetNumDatum();
    for (int i = 0; i < count; ++i)
    {
        CustomizePaintDatum* datum = static_cast<CustomizePaintDatum*>(ThePaints.GetDatumAt(i));
        if ((static_cast<unsigned int>(datum->ThePart->GetPartState()) & 0xF0) == CPS_IN_CART) return datum->ThePart;
    }
    return 0;
}

CustomizePartOption* CustomizePaint::FindMatchingOption(SelectablePart* toFind)
{
    int count = ThePaints.GetNumDatum();
    for (int i = 0; i < count; ++i)
    {
        CustomizePaintDatum* datum = static_cast<CustomizePaintDatum*>(ThePaints.GetDatumAt(i));
        if (datum->ThePart->GetPart() == toFind->GetPart())
        {
            MatchingPaint.SetPart(datum->ThePart);
            return &MatchingPaint;
        }
    }
    return 0;
}

#include "../../../../ecstasy/Texture.hpp"
// Original arrays01AD329C/01AD32A8, independently cleared as11/220 PC bytes.
bool CustomizeHUDTexPackResources[11]={};
unsigned int CustomizeHUDTexTextureResources[11][5]={};
#pragma bss_seg(push, ".bss$W90")
bool CustomizeParts::TexturePackLoaded;
#pragma bss_seg(pop)
bool CustomizeNumbers::bShowcaseOn=false;
#pragma data_seg(push, ".data$953")
unsigned int CustomizeDecals::CurrentDecalLocation=0x501u;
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
        cFEng::Get()->QueuePackageMessage(0x8CB81F09u, GetPackageName(), 0);
    }
    else LoadNextHudTexturePack();
}

void CustomizeParts::ShowHudObjects()
{
    FEngSetScript(GetPackageName(), 0xDEE8632Bu, 0x5079C8F8u, true);
    FEngSetVisible(FEngFindObject(GetPackageName(), 0xDEE8632Bu));
}

void CustomizeParts::SetHUDTextures()
{
    int hud = GetSelectedPart()->GetPart()->GetAppliedAttributeIParam(FEngHashString("HUDINDEX"), 0);
    FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xC0721EB9u), FEngHashString("%0.4d_LINES_%2.2d", TachRPM, hud));
    FEngSetTextureHash(FEngFindImage(GetPackageName(), 0x05D19F25u), FEngHashString("TACH_FILL_%2.2d", hud));
    FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xD312F0CBu), FEngHashString("TACH_NEEDLE_%2.2d", hud));
    if (gCarCustomizeManager.IsTurbo())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xC62AD685u), FEngHashString("TURBO_LINES_%2.2d", hud));
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0x8FE2A217u), FEngHashString("TURBO_NEEDLE_%2.2d", hud));
        FEngSetVisible(FEngFindObject(GetPackageName(), 0xC5D551B7u));
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(), 0xC5D551B7u));
}

int CustomizeSub::GetRimBrandIndex(unsigned int brand)
{
    switch (brand)
    {
    case 0x00000648u: return 9;
    case 0x00009136u: return 3;
    case 0x00009536u: return 4;
    case 0x001C386Bu: return 11;
    case 0x001E6A3Bu: return 10;
    case 0x02B77FEBu: return 5;
    case 0x0324AC97u: return 6;
    case 0x352D08D1u: return 2;
    case 0x48E25793u: return 7;
    case 0xDD544A02u: return 8;
    default: return 1;
    }
}

unsigned int CustomizeRims::GetCategoryBrandHash()
{
    switch (Category)
    {
    case 0x702: return 0x352D08D1u;
    case 0x703: return 0x00009136u;
    case 0x704: return 0x00009536u;
    case 0x705: return 0x02B77FEBu;
    case 0x706: return 0x0324AC97u;
    case 0x707: return 0x48E25793u;
    case 0x708: return 0xDD544A02u;
    case 0x709: return 0x00000648u;
    case 0x70A: return 0x001E6A3Bu;
    case 0x70B: return 0x001C386Bu;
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

HUDLayerOption::HUDLayerOption(unsigned int layer, unsigned int icon, unsigned int name)
: CustomizePartOption(0, icon, name, 0, 0), HUDLayer(layer), SelectedPart(0)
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
        bSNPrintf(sztemp,64,"%s",GetLocalizedString(0x92FCDBF0u));
    else
        bSNPrintf(sztemp,64,"%s",GetLocalizedString(0x1F242E03u));
    eLanguages cLang=GetCurrentLanguage();
    if(static_cast<int>(cLang)!=2 && static_cast<int>(cLang)!=13)
        for (int n=0; sztemp[n]; ++n) {
            char c=sztemp[n];
            if (c>='A' && c<='Z') c=static_cast<char>(c|0x20);
            sztemp[n]=c;
        }
    FEPrintf(GetPackageName(),0xB71B576Du,"%s",sztemp);
}


void CustomizeMain::BuildOptionsList()
{
    bool special=const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()==static_cast<CarType>(41);
    bool backroom=CustomizeIsInBackRoom();
    if(!backroom) {
        if(!special) {
            AddCustomOption(g_pCustomizeSubPkg,0x6E0CA66Cu,0x055DCE1Au,0x801);
            iPerfIndex=AddCustomOption(g_pCustomizeSubPkg,0x3987D054u,0xBAEF8282u,0x802);
        }
        AddCustomOption(g_pCustomizeSubPkg,0x3E31BA56u,0xBFA7D7C4u,0x803);
    } else {
        if(!special) {
            AddCustomOption(g_pCustomizeSubPkg,0x73272ED2u,0x055DCE1Au,0x801);
            AddCustomOption(g_pCustomizeSubPkg,0xC61C8D3Au,0xBAEF8282u,0x802);
        }
        AddCustomOption(g_pCustomizeSubPkg,0xE69D4F7Cu,0xBFA7D7C4u,0x803);
    }
}


void CustomizeMain::RefreshHeader()
{
    CustomizeCategoryScreen::RefreshHeader();
    if(((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) &&
       const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()!=static_cast<CarType>(41) &&
       !CustomizeIsInBackRoom() && (g_bTestCareerCustomization||TheFEMarkerManager.GetNumCustomizeMarkers()>0))
        FEngSetVisible(FEngFindObject(GetPackageName(),0xDC6EE739u));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),0xDC6EE739u));
    CustomizeMainOption* option=static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
    if(option) gCarCustomizeManager.IsCategoryNew(option->Category&0xFFFFu);
}


void CustomizeMain::Setup()
{
    unsigned int mode=FEDatabase->GetGameMode();
    BackToPkg=(mode&0x48u)?gOnlineMainMenu:"MyCarsManager.fng";
    SetTitle(CustomizeIsInBackRoom());SetScreenNames();
    CustomizeSetInPerformance(false);CustomizeSetInParts(false);
    Category=0;BuildOptionsList();
    SetInitialOption(static_cast<int>(FromCategory&0xFFFF00FFu));
    RefreshHeader();
}


void CustomizeMain::SwitchRooms()
{
    bool backroom=!CustomizeIsInBackRoom();
    CustomizeSetInBackRoom(backroom);SetTitle(backroom);
    int selected=Options.GetCurrentIndex();
    if (backroom) {
        cFEng::Get()->QueuePackageMessage(0xA1CAFF8Du,GetPackageName(),0);
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(4));
    } else {
        cFEng::Get()->QueuePackageMessage(0x005C01C5u,GetPackageName(),0);
        FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
    }
    SetScreenNames();Options.RemoveAll();Options.AddInitialBookEnds();BuildOptionsList();
    SetInitialOption(selected);RefreshHeader();
}


CustomizeCategoryScreen::CustomizeCategoryScreen(ScreenConstructorData* sd)
: IconScrollerMenu(sd), bBackingOut(false), BackToPkg(0), HeatMeter()
{
    Category=static_cast<unsigned int>(sd->Arg)&0xFFFFu;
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
    case 0x103: SetupRimBrands();break;case 0x302: SetupVinylGroups();break;
    case 0x305: SetupDecalLocations();break;
    case 0x501:case 0x502:case 0x503:case 0x504:case 0x505:case 0x506:SetupDecalPositions();break;
    case 0x801:SetupParts();break;case 0x802:SetupPerformance();break;case 0x803:SetupVisual();break;
    default:break;
    }
    RefreshHeader();
}


CustomizationScreen::CustomizationScreen(ScreenConstructorData* sd)
: IconScrollerMenu(sd), pReplacingOption(0), DisplayHelper(sd->PackageFilename), lastScrollTick_(0)
{
    Options.DelayUpdate();bFadeInIconsImmediately=false;
    Category=static_cast<unsigned int>(sd->Arg)&0xFFFFu;
    FromCategory=static_cast<unsigned int>(static_cast<short>(sd->Arg>>16));
    GarageMainScreen* garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    if(Category>=0x601u && Category<=0x606u)
        garage->SetCustomizationCategory(static_cast<int>(CustomizeDecals::CurrentDecalLocation));
    else garage->SetCustomizationCategory(static_cast<int>(Category));
}


CustomizationScreen::~CustomizationScreen()
{ static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->SetCustomizationCategory(-1); }


CustomizeParts::CustomizeParts(ScreenConstructorData* sd)
: CustomizationScreen(sd), bTexturesNeedUnload(false)
{
    if(Category==0x307u) {
        if(!TexturePackLoaded) {
            std::memset(CustomizeHUDTexTextureResources,0,220);
            std::memset(CustomizeHUDTexPackResources,0,11);
        }
        TachRPM=static_cast<int>(gCarCustomizeManager.GetMaxRPM());
        if(TachRPM>9500) TachRPM=10000;
        else if(TachRPM>8500) TachRPM=9000;
        else TachRPM=TachRPM>7500?8000:7000;
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xDEE8632Bu));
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
{ Cursor=FEngFindObject(GetPackageName(),0xB893252Au);Setup(); }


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
    Category=static_cast<unsigned int>(sd->Arg)&0xFFFFu;
    FromCategory=static_cast<unsigned int>(static_cast<short>(sd->Arg>>16));
    Setup();
}


CustomizePerformance::CustomizePerformance(ScreenConstructorData* sd)
: CustomizationScreen(sd) { Setup(); }


unsigned int CustomizePaint::CalcBrandHash(CarPart* part)
{
    switch (Category) {
    case 0x301u:break;
    case 0x303u:return 0xDA27u;
    default:return 0x03E871F1u;
    }
    switch(TheFilter) {
    case 0:return 0x02DAAB07u;case 1:return 0x03437A52u;case 2:return 0x03797533u;
    default:return part->GetAppliedAttributeUParam(0xEBB03E66u,0);
    }
}


void CustomizePaint::SetupBasePaint() { BuildSwatchList(76); }


void CustomizePaint::SetupRimPaint()
{
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x2C3CC2D3u));
    FEngSetInvisible(FEngFindObject(GetPackageName(),0x53639A10u));
    BuildSwatchList(78);
}


void SetStockPartOption::React(const char* pkg_name ,unsigned int data ,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if((StockPart->GetPartState()&0xF0)!=0x10) {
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
        FEngSetVisible(FEngFindObject(GetPackageName(),0xCFFB7033u));
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xCFFB7033u),0xF0574BB2u);
        FEngSetScript(GetPackageName(),0xCFFB7033u,0x5079C8F8u,true);
    } else if(state==CPS_NEW) {
        FEngSetVisible(FEngFindObject(GetPackageName(),0xCFFB7033u));
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xCFFB7033u),0xCFFB7033u);
        FEngSetScript(GetPackageName(),0xCFFB7033u,0x5079C8F8u,true);
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),0xCFFB7033u));
    if((FEDatabase->GetGameMode()&1u)||g_bTestCareerCustomization) {
        HeatMeter.SetCurrent(gCarCustomizeManager.GetActualHeat());
        HeatMeter.SetPreview(gCarCustomizeManager.GetCartHeat());HeatMeter.Draw();
        bool backroom=CustomizeIsInBackRoom();
        const char* package=GetPackageName();
        if(backroom) {
            unsigned int marker=GetMarkerNameFromCategory(static_cast<eCustomizeCategory>(Category));
            FEngSetLanguageHash(package,0x63CA8308u,marker);
            package=GetPackageName();
            int count=GetNumMarkersFromCategory(static_cast<eCustomizeCategory>(Category));
            FEPrintf(package,0x83E3CD39u,"%$d",count);
            package=GetPackageName();count=TheFEMarkerManager.GetNumCustomizeMarkers();
            FEPrintf(package,0x23D918FEu,"%$d",count);
        } else {
            int total=gCarCustomizeManager.GetCartTotal(CCT_TOTAL);
            FEPrintf(package,0x7A6D2F71u,"%$d",total);
            int cash=FEDatabase->GetUserProfile(0)->GetCareer()->GetCash();
            FEPrintf(GetPackageName(),0xC60ADCFDu,"%$d",cash);
        }
    } else {
        HeatMeter.SetVisibility(false);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x8D1559A4u));
    }
}


void CustomizeSub::RefreshHeader()
{
    CustomizeCategoryScreen::RefreshHeader();
    char text[64];bSNPrintf(text,64,"%s",GetLocalizedString(TitleHash));
    int language=static_cast<int>(GetCurrentLanguage());
    if(language!=2 && language!=13) if (text[0]) {
            char* p=text;
            do {
                char ch=*p;
                if (ch>='A' && ch<='Z') ch=static_cast<char>(ch|0x20);
                *p++=ch;
            } while (*p);
        }
    FEPrintf(GetPackageName(),0xB71B576Du,"%s",text);
    if(Category==0x103u || Category==0x302u) {
        int index=Options.GetCurrentIndex();
        if(index==InCartPartOptionIndex) {
            FEngSetVisible(FEngFindObject(GetPackageName(),0xD0582FEBu));
            FEngSetTextureHash(FEngFindImage(GetPackageName(),0xD0582FEBu),0x1A777E25u);
        } else if(index==InstalledPartOptionIndex) {
            FEngSetVisible(FEngFindObject(GetPackageName(),0xD0582FEBu));
            FEngSetTextureHash(FEngFindImage(GetPackageName(),0xD0582FEBu),0x696AE039u);
        } else FEngSetInvisible(FEngFindObject(GetPackageName(),0xD0582FEBu));
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),0xD0582FEBu));
    if(!(FEDatabase->GetGameMode()&1u)&&!g_bTestCareerCustomization&&Category==0x802u)
        FEngSetVisible(FEngFindObject(GetPackageName(),0x8805E665u));
    else FEngSetInvisible(FEngFindObject(GetPackageName(),0x8805E665u));
}


unsigned int CustomizeRims::GetCategoryLanguageHash()
{
    switch(Category) {
    case 0x702:return 0x56B51A0Eu;case 0x703:return 0xF93F2D34u;
    case 0x704:return 0xF93F3134u;case 0x705:return 0x460D1369u;
    case 0x706:return 0x467A4015u;case 0x707:return 0x9BB17A11u;
    case 0x708:return 0xCCA3063Fu;case 0x709:return 0xC1BC1A86u;
    case 0x70A:return 0x213085F9u;case 0x70B:return 0x212E5429u;
    default:return 0;
    }
}


void CustomizeParts::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x8D1559A4u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x5E7B09C9u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xF2492598u));return;
    }
    SelectablePart* part=GetSelectedPart();
    if(part->GetPart()->HasAppliedAttribute(0x6212682Bu)) {
        unsigned int value=part->GetPart()->GetAppliedAttributeUParam(0x6212682Bu,0);
        FEngSetLanguageHash(GetPackageName(),0xB94139F4u,value?0x8098A54Cu:0x649F4A65u);
    }
    if(Category==0x307u) { SetHUDTextures();SetHUDColors(); }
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
        FEngSetLanguageHash(package,0x5E7B09C9u,value);
    } else FEPrintf(package,0x5E7B09C9u,"%s",part->GetPart()->GetName());
}


void CustomizeSpoiler::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x8D1559A4u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x5E7B09C9u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xF2492598u));return;
    }
    switch(TheFilter) {
    case 0:FEngSetLanguageHash(GetPackageName(),0x78008599u,0x01F0E2B2u);break;
    case 1:FEngSetLanguageHash(GetPackageName(),0x78008599u,0x0205B328u);break;
    case 2:FEngSetLanguageHash(GetPackageName(),0x78008599u,0x09912746u);break;
    case 3:FEngSetLanguageHash(GetPackageName(),0x78008599u,0x0E7416FCu);break;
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
        FEngSetLanguageHash(package,0x5E7B09C9u,value);
    } else FEPrintf(package,0x5E7B09C9u,"%s",part->GetPart()->GetName());
}


void CustomizeRims::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(Options.CountElements()==0) {
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x8D1559A4u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x5E7B09C9u));
        FEngSetInvisible(FEngFindObject(GetPackageName(),0xF2492598u));return;
    }
    SelectablePart* part=GetSelectedPart();
    gCarCustomizeManager.PreviewPart(part->GetSlotID(),part->GetPart());
    FEPrintf(GetPackageName(),0xE6782841u,"%$d\"",InnerRadius);
    char name[64];bSNPrintf(name,64,"%s",part->GetPart()->GetName());
    int length=bStrLen(name);
    for(int i=length;i>=length-6;--i) name[i]=0;
    FEPrintf(GetPackageName(),0x5E7B09C9u,"%s",name);
}


void CustomizeDecals::RefreshHeader()
{
    CustomizationScreen::RefreshHeader();
    if(GetSelectedPart()->GetPart()) {
        CarPart* part=GetSelectedPart()->GetPart();
        const char* package=GetPackageName();
        FEPrintf(package,0x5E7B09C9u,"%s",part->GetName());
    } else {
        unsigned int hash=GetSelectedOption()->GetName();
        FEngSetLanguageHash(GetPackageName(),0x5E7B09C9u,hash);
    }
    FEngSetLanguageHash(GetPackageName(),0x889BACB6u,bIsBlack?0x41F0A3A5u:0x436A98E9u);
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
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0xC0721EB9u),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0xC62AD685u),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0xB8F1F802u),color);
        break;
    case 134:
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0xD312F0CBu),color);
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0x8FE2A217u),color);
        break;
    case 133:
        color=SelectedColor->color;FEngSetColor(FEngFindObject(GetPackageName(),0x05D19F25u),color);
        break;
    }
}


void CustomizePerformance::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(Options.CountElements()==0 && message==0x406415E3u) return;
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0xE1FDE1D1u:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case 0x911AB364u:cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);break;
    case 0x5A928018u: {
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
    Showcase(ScreenConstructorData*);~Showcase() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
    TitleHash=CustomizeIsInBackRoom()?0x5D285AE7u:0x055DCE1Au;
    CustomizeSetInParts(true);BackToPkg=g_pCustomizeMainPkg;
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePartsPkg,0x028C24F6u,0x6134C218u,CC_BODY_KIT);
        AddCustomOption(g_pCustomizeSpoilerPkg,0xBB034EA6u,0x94E73021u,CC_SPOILERS);
        AddCustomOption(g_pCustomizeSubTopPkg,0x0294D2A3u,0xF868EB0Bu,CC_RIM_BRANDS);
        AddCustomOption(g_pCustomizePartsPkg,0x028F7092u,0x04D4A88Du,CC_HOODS);
        AddCustomOption(g_pCustomizePartsPkg,0x79165861u,0x61E8F83Cu,CC_ROOF_SCOOPS);
    } else {
        AddCustomOption(g_pCustomizePartsPkg,0xAF393DBAu,0x6134C218u,CC_BODY_KIT);
        AddCustomOption(g_pCustomizeSpoilerPkg,0xC51A4F62u,0x94E73021u,CC_SPOILERS);
        AddCustomOption(g_pCustomizeSubTopPkg,0xC19491CCu,0xF868EB0Bu,CC_RIM_BRANDS);
        AddCustomOption(g_pCustomizePartsPkg,0xF375276Eu,0x04D4A88Du,CC_HOODS);
        AddCustomOption(g_pCustomizePartsPkg,0x25A4375Eu,0x61E8F83Cu,CC_ROOF_SCOOPS);
    }
    SetInitialOption(static_cast<int>(FromCategory&0xFFFF00FFu));
}


void CustomizeSub::SetupPerformance()
{
    TitleHash=CustomizeIsInBackRoom()?0xBFD5B50Fu:0xBAEF8282u;
    BackToPkg=g_pCustomizeMainPkg;CustomizeSetInPerformance(true);
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePerfPkg,0xC15C94E6u,0x9853D9A6u,CC_ENGINE);
        AddCustomOption(g_pCustomizePerfPkg,0x01A29FFAu,0x29AA74BAu,CC_TRANSMISSION);
        AddCustomOption(g_pCustomizePerfPkg,0x178475E7u,0x6E101AA7u,CC_SUSPENSION);
        AddCustomOption(g_pCustomizePerfPkg,0x9701BDE4u,0x4CE19AA4u,CC_NITROUS);
        AddCustomOption(g_pCustomizePerfPkg,0x06E8E477u,0x05AA9137u,CC_TIRES);
        AddCustomOption(g_pCustomizePerfPkg,0xBAA23A28u,0x91997EE8u,CC_BRAKES);
        if(gCarCustomizeManager.IsTurbo()) AddCustomOption(g_pCustomizePerfPkg,0x06EF789Cu,0x05B1255Cu,CC_FORCED_INDUCTION);
        else AddCustomOption(g_pCustomizePerfPkg,0x93603DFBu,0xBB6812BBu,CC_FORCED_INDUCTION);
    } else {
        AddCustomOption(g_pCustomizePerfPkg,0x4F424E0Fu,0x9853D9A6u,CC_ENGINE);
        AddCustomOption(g_pCustomizePerfPkg,0xD142D3E3u,0x29AA74BAu,CC_TRANSMISSION);
        AddCustomOption(g_pCustomizePerfPkg,0x00190EB6u,0x6E101AA7u,CC_SUSPENSION);
        AddCustomOption(g_pCustomizePerfPkg,0x6FEA04C8u,0x4CE19AA4u,CC_NITROUS);
        AddCustomOption(g_pCustomizePerfPkg,0x7373F1EFu,0x05AA9137u,CC_TIRES);
        AddCustomOption(g_pCustomizePerfPkg,0x4887F351u,0x91997EE8u,CC_BRAKES);
        if(gCarCustomizeManager.IsTurbo()) AddCustomOption(g_pCustomizePerfPkg,0x12FE30A5u,0x05B1255Cu,CC_FORCED_INDUCTION);
        else AddCustomOption(g_pCustomizePerfPkg,0x630071E4u,0xBB6812BBu,CC_FORCED_INDUCTION);
    }
    SetInitialOption(static_cast<int>(FromCategory&0xFFFF00FFu));
}


void CustomizeSub::SetupVisual()
{
    TitleHash=CustomizeIsInBackRoom()?0x10C3FE31u:0xBFA7D7C4u;BackToPkg=g_pCustomizeMainPkg;
    if(!CustomizeIsInBackRoom()) {
        AddCustomOption(g_pCustomizePaintPkg,0xA3B76154u,0x055DA70Cu,CC_PAINT);
        AddCustomOption(g_pCustomizeSubTopPkg,0x55778E5Au,0xBFA52C55u,CC_VINYL_TYPES);
        if(const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType()!=static_cast<CarType>(41))
            AddCustomOption(g_pCustomizePaintPkg,0xD223F84Au,0xE126FF53u,CC_RIM_PAINT);
        AddCustomOption(g_pCustomizePartsPkg,0x3F23165Cu,0xD32729A6u,CC_WINDOW_TINT);
        AddCustomOption(g_pCustomizeSubTopPkg,0xDA1DAE54u,0x955980BCu,CC_DECAL_LOCATION);
        AddCustomOption("Numbers.fng",0x45A1C644u,0x6857E5ACu,CC_NUMBERS);
        AddCustomOption(g_pCustomizeHudPkg,0x028F88BCu,0x78980A6Bu,CC_CUSTOM_HUD);
    } else {
        AddCustomOption(g_pCustomizePaintPkg,0x0DB89E17u,0x055DA70Cu,CC_PAINT);
        AddCustomOption(g_pCustomizeSubTopPkg,0xD35F04C0u,0xBFA52C55u,CC_VINYL_TYPES);
        AddCustomOption(g_pCustomizeSubTopPkg,0xA9135927u,0x955980BCu,CC_DECAL_LOCATION);
        AddCustomOption(g_pCustomizeHudPkg,0x8BA602FCu,0x78980A6Bu,CC_CUSTOM_HUD);
    }
    SetInitialOption(static_cast<int>(FromCategory&0xFFFF00FFu));
}


void CustomizeSub::SetupDecalLocations()
{
    TitleHash=0x9DE6E6E1u;BackToPkg=g_pCustomizeSubPkg;
    AddCustomOption(g_pCustomizeDecalsPkg,0x52DED91Du,0x301DEDD3u,CC_DECAL_WINDSHIELD);
    AddCustomOption(g_pCustomizeDecalsPkg,0xAC7937B4u,0x48E6CA49u,CC_DECAL_REAR_WINDOW);
    AddCustomOption(g_pCustomizeSubTopPkg,0xDA88B711u,0x34367C86u,CC_DECAL_LEFT_DOOR);
    AddCustomOption(g_pCustomizeSubTopPkg,0xC9A967C4u,0xDDF80259u,CC_DECAL_RIGHT_DOOR);
    AddCustomOption(g_pCustomizeDecalsPkg,0x2C710C4Du,0x8A7697D6u,CC_DECAL_LEFT_QP);
    AddCustomOption(g_pCustomizeDecalsPkg,0xFFA7D360u,0xB1F9B0C9u,CC_DECAL_RIGHT_QP);
    SetInitialOption(FromCategory==CC_VISUAL?1:static_cast<int>(FromCategory&0xFFFF00FFu));
    if(FromCategory>=CC_DECAL_WINDSHIELD&&FromCategory<=CC_DECAL_RIGHT_QP) FromCategory=CC_VISUAL;
}


void CustomizeSub::SetupDecalPositions()
{
    TitleHash=0x74D1887Du;BackToPkg=g_pCustomizeSubTopPkg;
    switch(Category) {
    case CC_DECAL_RIGHT_DOOR:
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EADBu,0x7D212CFAu,CC_DECAL_SLOT_1);
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EADCu,0x7D212CFBu,CC_DECAL_SLOT_2);
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EADDu,0x7D212CFCu,CC_DECAL_SLOT_3);
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EADEu,0x7D212CFDu,CC_DECAL_SLOT_4);
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EADFu,0x7D212CFEu,CC_DECAL_SLOT_5);
        AddCustomOption(g_pCustomizeDecalsPkg,0x2E40EAE0u,0x7D212CFFu,CC_DECAL_SLOT_6);
        break;
    case CC_DECAL_LEFT_DOOR:
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F48u,0x7D212CFAu,CC_DECAL_SLOT_1);
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F49u,0x7D212CFBu,CC_DECAL_SLOT_2);
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F4Au,0x7D212CFCu,CC_DECAL_SLOT_3);
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F4Bu,0x7D212CFDu,CC_DECAL_SLOT_4);
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F4Cu,0x7D212CFEu,CC_DECAL_SLOT_5);
        AddCustomOption(g_pCustomizeDecalsPkg,0xFE957F4Du,0x7D212CFFu,CC_DECAL_SLOT_6);
        break;
    }
    if(FromCategory==CC_DECAL_LOCATION) SetInitialOption(1);
    else {SetInitialOption(static_cast<int>(FromCategory&0xFFFF00FFu));FromCategory=CC_DECAL_LOCATION;}
}


void CustomizeSpoiler::Setup()
{
    SetTitleHash(0x94E73021u);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x091C4A50u),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x2D145BE3u),0x682u);
    CarPart* installed_part=gCarCustomizeManager.GetActivePartFromSlot(44);
    if(Showcase::FromFilter!=-1) {TheFilter=Showcase::FromFilter;Showcase::FromFilter=-1;}
    else if(installed_part && installed_part->GetGroupNumber()!=4)
        TheFilter=installed_part->GetGroupNumber();
    BuildPartOptionListFromFilter(installed_part);RefreshHeader();
}


void CustomizeRims::Setup()
{
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x091C4A50u),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x2D145BE3u),0x682u);
    SetTitleHash(0xE167F7C8u);
    InnerRadius=gCarCustomizeManager.GetMinInnerRadius();MinRadius=InnerRadius;
    MaxRadius=gCarCustomizeManager.GetMaxInnerRadius();
    CarPart* installed=gCarCustomizeManager.GetActivePartFromSlot(66);
    if(Showcase::FromFilter!=-1) {InnerRadius=Showcase::FromFilter;Showcase::FromFilter=-1;}
    else if(installed) InnerRadius=static_cast<signed char>(installed->GetAppliedAttributeIParam(0xEB0101E2u,0));
    BuildRimsList(-1);RefreshHeader();
}


void CustomizeHUDColor::Setup()
{
    SetTitleHash(0xB1B0E8AFu);
    AddLayerOption(134,0x70F56628u,0xE18DDCE1u);
    AddLayerOption(135,0xBF6682C9u,0xE18DDCE0u);
    AddLayerOption(133,0xCC9E1CE4u,0xE18DDCDFu);
    if(Showcase::FromIndex) {SetInitialOption(static_cast<int>(Showcase::FromIndex));Showcase::FromIndex=0;}
    else SetInitialOption(1);
    BuildColorOptions();SetHUDTextures();SetInitialColors();RefreshHeader();
}

#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"


void CustomizeSpoiler::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0x911AB364u:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case 0x5A928018u: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case 0x5073EF13u:ScrollFilters(static_cast<eScrollDir>(-1));break;
    case 0xD9FEEC59u:ScrollFilters(static_cast<eScrollDir>(1));break;
    case 0xC519BFBFu:Showcase::FromFilter=TheFilter;break;
    case 0x9120409Eu:case 0xB5971BF1u: {
        int index=Options.GetCurrentIndex();SelectedIndex[TheFilter]=static_cast<unsigned int>(index);break;
    }
    default:break;
    }
}


void CustomizeRims::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0x5A928018u: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case 0x5073EF13u:ScrollRimSizes(static_cast<eScrollDir>(-1));break;
    case 0xD9FEEC59u:ScrollRimSizes(static_cast<eScrollDir>(1));break;
    case 0x911AB364u:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubTopPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case 0xC519BFBFu:Showcase::FromFilter=InnerRadius;break;
    default:break;
    }
}


void CustomizeDecals::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0x5A928018u: {
        SelectablePart* part=FindInCartPart();
        if(part&&!gCarCustomizeManager.IsPartInCart(part)) {part->UnSetInCart();RefreshHeader();}break;
    }
    case 0x911AB364u:cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubTopPkg,static_cast<int>((Category<<16)|FromCategory),0,false);break;
    case 0x5073EF13u:case 0xD9FEEC59u:
        bIsBlack=!bIsBlack;
        if(GetSelectedPart()->GetPart()) BuildDecalList(GetSelectedPart()->GetPart()->GetAppliedAttributeUParam(0xEBB03E66u,0));
        else BuildDecalList(0);
        RefreshHeader();break;
    case 0xC519BFBFu:Showcase::FromFilter=bIsBlack;break;
    default:break;
    }
}


void CustomizeHUDColor::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(message==0x9120409Eu||message==0xB5971BF1u) {
        HUDColorOption* color=SelectedColor;
        HUDLayerOption* layer=static_cast<HUDLayerOption*>(Options.GetCurrentOption());
        layer->SelectedPart=color->ThePart;
    }
    if(message!=0x91DFDF84u) CustomizationScreen::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case 0x911C0A4Bu:ScrollColors(static_cast<eScrollDir>(1));break;
    case 0x72619778u:ScrollColors(static_cast<eScrollDir>(-1));break;
    case 0x911AB364u:
        gCarCustomizeManager.ClearTempColoredPart();
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeHudPkg,static_cast<int>((FromCategory<<16)|Category),0,false);break;
    case 0xCF91AACDu:gCarCustomizeManager.ClearTempColoredPart();bTexturesNeedUnload=true;break;
    case 0x9120409Eu:case 0xB5971BF1u:BuildColorOptions();RefreshHeader();break;
    case 0x91DFDF84u: {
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
    ThePaints.SetMouseDownMsg(0x406415E3u);Setup();
}


void CustomizeDecals::Setup()
{
    unsigned int slot=GetSlotIDFromCategory();
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x091C4A50u),0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(),0x2D145BE3u),0x682u);
    unsigned int title=0;
    switch(Category) {
    case 0x501:title=0x301DEDD3u;break;case 0x502:title=0x48E6CA49u;break;
    case 0x505:title=0x8A7697D6u;break;case 0x506:title=0xB1F9B0C9u;break;
    case 0x601:title=0x7D212CFAu;break;case 0x602:title=0x7D212CFBu;break;
    case 0x603:title=0x7D212CFCu;break;case 0x604:title=0x7D212CFDu;break;
    case 0x605:title=0x7D212CFEu;break;case 0x606:title=0x7D212CFFu;break;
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
        selected=part->GetAppliedAttributeUParam(0xEBB03E66u,0);
        unsigned int nameHash=bStringHash("NAME");
        bIsBlack=selected==part->GetAppliedAttributeUParam(nameHash,0);
        selected=part->GetAppliedAttributeUParam(0xEBB03E66u,0);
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
        FEngSetScript(previous->FEngObject,0x7AB5521Au,true);
        FEngSetScript(SelectedColor->FEngObject,0x249DB7B7u,true);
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
    FEngSetTextureHash(FEngFindImage(package,0xC0721EB9u),hash);
    package=GetPackageName();hash=FEngHashString("TACH_FILL_%2.2d",index);
    FEngSetTextureHash(FEngFindImage(package,0x05D19F25u),hash);
    package=GetPackageName();hash=FEngHashString("TACH_NEEDLE_%2.2d",index);
    FEngSetTextureHash(FEngFindImage(package,0xD312F0CBu),hash);
    if(gCarCustomizeManager.IsTurbo()) {
        package=GetPackageName();hash=FEngHashString("TURBO_LINES_%2.2d",index);
        FEngSetTextureHash(FEngFindImage(package,0xC62AD685u),hash);
        package=GetPackageName();hash=FEngHashString("TURBO_NEEDLE_%2.2d",index);
        FEngSetTextureHash(FEngFindImage(package,0x8FE2A217u),hash);
        FEngSetVisible(FEngFindObject(GetPackageName(),0xC5D551B7u));
    } else FEngSetInvisible(FEngFindObject(GetPackageName(),0xC5D551B7u));
}


void CustomizeParts::SetHUDColors()
{
    ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(132u);
    CarPart* installed=gCarCustomizeManager.GetInstalledCarPart(132);
    if(GetSelectedPart()->GetPart()!=installed && (!cart || GetSelectedPart()->GetPart()!=cart->GetBuyingPart()->GetPart())) {
        FEngSetColor(FEngFindObject(GetPackageName(),0x05D19F25u),0xFFFFC373u);
        FEngSetColor(FEngFindObject(GetPackageName(),0xC0721EB9u),0xFFFFFFFFu);
        FEngSetColor(FEngFindObject(GetPackageName(),0xC62AD685u),0xFFFFFFFFu);
        FEngSetColor(FEngFindObject(GetPackageName(),0xB8F1F802u),0xFFFFFFFFu);
        FEngSetColor(FEngFindObject(GetPackageName(),0xD312F0CBu),0xFFFFAE40u);
        FEngSetColor(FEngFindObject(GetPackageName(),0x8FE2A217u),0xFFFFAE40u);return;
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
        colors[i]=0xFF000000u|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
    }
    FEngSetColor(FEngFindObject(GetPackageName(),0x05D19F25u),colors[0]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xC0721EB9u),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xC62AD685u),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xB8F1F802u),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xD312F0CBu),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),0x8FE2A217u),colors[1]);
}


void CustomizeHUDColor::SetInitialColors()
{
    ShoppingCartItem* cart=gCarCustomizeManager.IsPartTypeInCart(132u);
    CarPart* installed=gCarCustomizeManager.GetInstalledCarPart(132);
    SelectablePart* temporary=gCarCustomizeManager.GetTempColoredPart();
    unsigned int colors[3]={0xFFFFC373u,0xFFFFAE40u,0xFFFFFFFFu};
    if(cart&&temporary->GetPart()==cart->GetBuyingPart()->GetPart()) {
        for(unsigned int i=0;i<3;++i) {
            ShoppingCartItem* item=gCarCustomizeManager.IsPartTypeInCart(133u+i);
            if(item) {
                CarPart* part=item->GetBuyingPart()->GetPart();
                unsigned char red=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
                unsigned char green=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
                unsigned char blue=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
                colors[i]=0xFF000000u|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
            }
        }
    } else if(temporary->GetPart()==installed) {
        for(unsigned int i=0;i<3;++i) {
            CarPart* part=gCarCustomizeManager.GetInstalledCarPart(static_cast<int>(133u+i));
            if(part) {
                unsigned char red=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("RED"),0));
                unsigned char green=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("GREEN"),0));
                unsigned char blue=static_cast<unsigned char>(part->GetAppliedAttributeIParam(bStringHash("BLUE"),0));
                colors[i]=0xFF000000u|(static_cast<unsigned int>(red)<<16)|(static_cast<unsigned int>(green)<<8)|blue;
            }
        }
    }
    FEngSetColor(FEngFindObject(GetPackageName(),0x05D19F25u),colors[0]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xD312F0CBu),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),0x8FE2A217u),colors[1]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xC0721EB9u),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xC62AD685u),colors[2]);
    FEngSetColor(FEngFindObject(GetPackageName(),0xB8F1F802u),colors[2]);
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
        unsigned int icon=CustomizeIsInBackRoom()?0xC51A4F62u:0xBB034EA6u;
        CarPart* carPart=part->GetPart();
        if(carPart->GetAppliedAttributeIParam(bStringHash("CARBONFIBRE"),0)) icon=CustomizeIsInBackRoom()?0x611D142Au:0x4D1C18BAu;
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
    case 0x911AB364u:
        ClearUncheckedItems();cFEng::Get()->QueueGameMessage(0x5A928018u,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);break;
    case 0x406415E3u:
        if(!gCarCustomizeManager.DoesCartHaveActiveParts()) {
            gCarCustomizeManager.EmptyCart();gCarCustomizeManager.ResetPreview();
            cFEng::Get()->QueueGameMessage(0xCF91AACDu,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);
        } else if(CanCheckout()) {
            unsigned int blurb_hash=0x71D9E710u;
            if(gCarCustomizeManager.IsCareerMode()) blurb_hash=CustomizeIsInBackRoom()?0x04810898u:0x8EBAA44Bu;
            DialogInterface::ShowTwoButtons(GetPackageName(),"",static_cast<eDialogTitle>(1),0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,static_cast<eDialogFirstButtons>(1),blurb_hash);
        } else DialogInterface::ShowOk(GetPackageName(),"",static_cast<eDialogTitle>(1),0x0A984A42u);
        break;
    case 0xD05FC3A3u:
        gCarCustomizeManager.Checkout();cFEng::Get()->QueueGameMessage(0xCF91AACDu,pParentPkg,255);cFEng::Get()->QueuePackagePop(1);break;
    case 0xC519BFC4u:UncheckAllItems();RefreshHeader();break;
    case 0xC519BFC3u:ToggleChecked();RefreshHeader();break;
    case 0x911C0A4Bu:case 0x72619778u:RefreshHeader();break;
    default:break;
    }
}


void CustomizeCategoryScreen::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch(msg) {
    case 0xB4EDEB6Du:Options.SetReactToInput(true);break;
    case 0x911AB364u:
        if(Category>=0x801u&&Category<=0x803u) {
            if(gCarCustomizeManager.DoesCartHaveActiveParts()) {
                cFEng::Get()->QueueGameMessage(0x1720B124u,GetPackageName(),255);Options.SetReactToInput(true);break;
            }
            gCarCustomizeManager.EmptyCart();
        }
        bBackingOut=true;cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);break;
    case 0x7A318EE0u:
        gCarCustomizeManager.EmptyCart();cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);break;
    case 0x1720B124u:case 0xB5AF2461u:CustomizeShoppingCart::ShowShoppingCart(GetPackageName());break;
    case 0xE1FDE1D1u:
        if(bBackingOut) cFEng::Get()->QueuePackageSwitch(BackToPkg,static_cast<int>((Category<<16)|FromCategory),0,false);
        break;
    case 0xC519BFBFu:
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
        case 0:return 0xE5C1020Cu;case 1:return 0x927DB4FDu;case 2:return 0x8C96B853u;
        case 3:return 0x2F525E4Fu;case 4:return 0xE74DEDBBu;case 5:return turbo?0x5317EB31u:0x704A6D50u;
        case 6:return 0x9A0EF8F9u;default:return 0;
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

// Whole own destructor007BD780..007BD7F2. List and base lifetimes are the
// existing typed member/base destructors and execute after this own effect.
CustomizeHUDColor::~CustomizeHUDColor()
{ if (CustomizeParts::TexturePackLoaded && bTexturesNeedUnload) UnLoadCustomHUDPacksAndTextures(); }

// PC 007A61F0; literal category texture sets and hidden marker groups.
void CustomizeShoppingCart::SetMarkerImages()
{
    if (CustomizeIsInPerformance())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957471), 0x4887F351);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957472), 0x4F424E0F);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957473), 0x6FEA04C8);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957474), 0x8E284227);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957475), 0x00190EB6);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957476), 0x7373F1EF);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957477), 0xD142D3E3);
    }
    else if (CustomizeIsInParts())
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957471), 0xAF393DBA);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957472), 0xF375276E);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957473), 0xC51A4F62);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957474), 0xC19491CC);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957475), 0x25A4375E);
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E22));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E23));
    }
    else
    {
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957471), 0xD35F04C0);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957472), 0xA9135927);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957473), 0x0DB89E17);
        FEngSetTextureHash(FEngFindImage(GetPackageName(), 0xEB957474), 0x8BA602FC);
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E21));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E22));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E23));
    }
}

// PC 007B01F0; active-state reads precede marker queries, as in the native body.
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
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E22));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E23));
    }
    else
    {
        ShoppingCartItem* item = gCarCustomizeManager.IsPartTypeInCart(0x4Du);
        int num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_VINYL, 0) - num;
        SetMarkerData(1, item, num);

        num = GetNumMarkersSpending(0x53);
        num += GetNumMarkersSpending(0x5B);
        num += GetNumMarkersSpending(0x63);
        num += GetNumMarkersSpending(0x64);
        num += GetNumMarkersSpending(0x65);
        num += GetNumMarkersSpending(0x66);
        num += GetNumMarkersSpending(0x67);
        num += GetNumMarkersSpending(0x68);
        num += GetNumMarkersSpending(0x6B);
        num += GetNumMarkersSpending(0x6C);
        num += GetNumMarkersSpending(0x6D);
        num += GetNumMarkersSpending(0x6E);
        num += GetNumMarkersSpending(0x6F);
        num += GetNumMarkersSpending(0x70);
        num += GetNumMarkersSpending(0x73);
        num += GetNumMarkersSpending(0x7B);
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_DECAL, 0) - num;
        SetMarkerData(2, item, num);

        item = gCarCustomizeManager.IsPartTypeInCart(0x4Cu);
        num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_PAINT, 0) - num;
        SetMarkerData(3, item, num);

        item = gCarCustomizeManager.IsPartTypeInCart(0x84u);
        num = item && item->IsActive() ? 1 : 0;
        num = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_CUSTOM_HUD, 0) - num;
        SetMarkerData(4, item, num);
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E21));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E22));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x47DF0E23));
    }
}

// PC 007B27E0; preserves the empty-list path and every repeated virtual query.
void CustomizePaint::RefreshHeader()
{
    DisplayHelper.DrawTitle();
    if (ThePaints.GetNumDatum() <= 0)
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x8D1559A4));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x78008599));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0xF2492598));
        return;
    }
    ThePaints.RefreshHeader();
    unsigned int filter_hash = 0;
    switch (TheFilter)
    {
    case CP_BASE_PAINT_FILTER_GLOSS:
        if (GetCategory() == CC_PAINT)
            filter_hash = 0xB6763CDE;
        else if (NumRemapColors == 2)
            filter_hash = 0x5198BA16;
        else if (NumRemapColors == 3)
            filter_hash = 0x5198BA17;
        else
            filter_hash = 0xD8EE1A80;
        break;
    case CP_BASE_PAINT_FILTER_METALLIC:
        if (GetCategory() == CC_PAINT)
            filter_hash = 0x452B5481;
        else if (NumRemapColors == 2)
            filter_hash = 0x5198BE57;
        else if (NumRemapColors == 3)
            filter_hash = 0x5198BE58;
        break;
    case CP_BASE_PAINT_FILTER_PEARL:
        if (GetCategory() == CC_PAINT)
            filter_hash = 0xB715070A;
        else if (NumRemapColors == 3)
            filter_hash = 0x5198C299;
        break;
    }
    FEngSetLanguageHash(GetPackageName(), 0x78008599, filter_hash);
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
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x2C526172));
        FEngSetLanguageHash(GetPackageName(), 0x78008599, 0xB3100A3E);
        break;
    default:
        gCarCustomizeManager.PreviewPart(gCarCustomizeManager.GetTempColoredPart()->GetSlotID(), gCarCustomizeManager.GetTempColoredPart()->GetPart());
        if (NumRemapColors == 1)
            FEngSetInvisible(FEngFindObject(GetPackageName(), 0x2C526172));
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

// PC 007B8870; native bit tests use the original public state getter.
void CustomizeNumbers::RefreshHeader()
{
    DisplayHelper.DrawTitle();
    DisplayHelper.SetCareerStuff(TheLeftNumber, GetCategory(), 0);
    if (LeftDisplayValue != -1 && RightDisplayValue != -1)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), 0x7A8355D9));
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
        FEPrintf(GetPackageName(), 0x2A08BA92, "%$d", LeftDisplayValue);
        FEPrintf(GetPackageName(), 0x1A88DC05, "%$d", RightDisplayValue);
        gCarCustomizeManager.PreviewPart(0x71, TheLeftNumber->GetPart());
        gCarCustomizeManager.PreviewPart(0x72, TheRightNumber->GetPart());
        gCarCustomizeManager.PreviewPart(0x69, TheLeftNumber->GetPart());
        gCarCustomizeManager.PreviewPart(0x6A, TheRightNumber->GetPart());
    }
    else
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x7A8355D9));
        ShoppingCartItem* inCart = gCarCustomizeManager.IsPartTypeInCart(TheLeftNumber);
        if (!gCarCustomizeManager.GetInstalledCarPart(0x71))
            DisplayHelper.SetPlayerCarStatusIcon(CPS_INSTALLED);
        else if (inCart && !inCart->GetBuyingPart()->GetPart())
            DisplayHelper.SetPlayerCarStatusIcon(CPS_IN_CART);
        else
            DisplayHelper.SetPlayerCarStatusIcon(CPS_AVAILABLE);
        FEPrintf(GetPackageName(), 0x2A08BA92, "-");
        FEPrintf(GetPackageName(), 0x1A88DC05, "-");
        gCarCustomizeManager.ResetPreview();
    }
}




int CustomizeCategoryScreen::AddCustomOption(const char* package, unsigned int texture, unsigned int name, unsigned int category)
{
    if ((FEDatabase->IsCareerMode() || g_bTestCareerCustomization) && CustomizeIsInBackRoom()
        && gCarCustomizeManager.IsCategoryLocked(category, true)) return -1;
    CustomizeMainOption* option = ::new ("CustomizeMainOption",0) CustomizeMainOption(package,
        texture, name, category, Category);
    AddOption(option);
    if (gCarCustomizeManager.IsCategoryLocked(category, false)) option->UnlockStatus = CPS_LOCKED;
    else if (gCarCustomizeManager.IsCategoryNew(category)) option->UnlockStatus = CPS_NEW;
    return Options.GetIndexToAdd() - 3;
}
void CustomizeSub::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    const unsigned int selectedCategory = static_cast<CustomizeMainOption*>(Options.GetCurrentOption())->Category & 0xFFFFu;
    if (!(Category == CC_VISUAL && selectedCategory == CC_RIM_PAINT && message == 0x0C407210u))
        CustomizeCategoryScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x6820E23Eu:
        gCarCustomizeManager.MaxOutPerformance();
        RefreshHeader();
        return;
    case 0x5A928018u:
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
    case 0x0C407210u:
    {
        if (selectedCategory >= CC_DECAL_WINDSHIELD && selectedCategory <= CC_DECAL_RIGHT_QP)
            CustomizeDecals::CurrentDecalLocation = selectedCategory;
        CustomizeMainOption* option = static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
        option->IsStockOption();
        if (option->IsStockOption()
            && static_cast<SetStockPartOption*>(option)->StockPart->IsInstalled() && InCartPartOptionIndex)
        {
            const unsigned int category = option->Category & 0xFFFFu;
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
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u, 0xB4EDEB6Du, 0xBDB19A9Fu);
                return;
            }
            option = static_cast<CustomizeMainOption*>(Options.GetCurrentOption());
            cFEng::Get()->QueuePackageSwitch(option->ToPkg, option->Category, 0, false);
        }
        cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        return;
    }
    case 0xB4EDEB6Du:
        Options.SetReactToInput(true);
        RefreshHeader();
        return;
    case 0xCF91AACDu:
        if (CustomizeIsInBackRoom())
        {
            CustomizeSetInBackRoom(false);
            FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeMainPkg, 0, 0, false);
        return;
    case 0xC519BFC3u:
        if (FEDatabase->IsCareerMode() || g_bTestCareerCustomization || Category != CC_PERFORMANCE) return;
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_confirmation, 0x70E01038u, 0x417B25E4u,
            0x6820E23Eu, 0xB4EDEB6Du, first_dialog_button1, 0x892CB612u);
        RefreshHeader();
        return;
    default: return;
    }
}
void CustomizeMain::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (!gCarCustomizeManager.IsCareerMode() || message != 0x911AB364u)
        CustomizeCategoryScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x34DC1BECu:
        if (gCarCustomizeManager.GetNumCustomizeMarkers() > unusableMarkerCount_) SwitchRooms();
        unusableMarkerCount_ = 0;
        break;
    case 0x1265ECE9u:
        static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->UpdateCurrentCameraView(false);
        cFEng::Get()->QueuePackageMessage(CustomizeIsInBackRoom() ? 0xA1CAFF8Du : 0x005C01C5u, GetPackageName(), 0);
        break;
    case 0x911AB364u:
        if (gCarCustomizeManager.IsCareerMode())
        {
            if (CustomizeIsInBackRoom()) { SwitchRooms(); return; }
            cFEng::Get()->QueuePackageMessage(0x6D5D86A1u, GetPackageName(), 0);
            static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"))->SetCustomizationCategory(-1);
            FEDatabase->SetPlayersJoystickPort(0, static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
            if (!FEDatabase->IsCarStableDirty()) MemoryCard::GetInstance()->skipNextAutoSave_ = true;
            CarViewer::haveLoadedOnce = false;
            RaceStarter::StartCareerFreeRoam();
        }
        else cFEng::Get()->QueuePackageMessage(0x6D5D86A1u, GetPackageName(), 0);
        gCarCustomizeManager.RelinquishControl();
        break;
    case 0xC519BFC4u:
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
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_info, 0x417B2601u, 0x34DC1BECu, 0x003B3E83u);
        else SwitchRooms();
        break;
    default: break;
    }
}
void CustomizationScreen::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message == 0x35F8620Bu)
    {
        DisplayHelper.SetInitComplete(true);
        RefreshHeader();
    }
    else if (message == 0x9120409Eu || message == 0xB5971BF1u)
        lastScrollTick_ = RealTimer.GetPackedTime();
    IconScrollerMenu::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x91DFDF84u:
        if (pReplacingOption)
        {
            pReplacingOption->GetPart()->UnSetInCart();
            pReplacingOption = 0;
        }
        gCarCustomizeManager.AddToCart(GetSelectedPart());
        GetSelectedPart()->SetInCart();
        RefreshHeader();
        break;
    case 0x5E6EA975u:
        Options.StartFadeIn();
        break;
    case 0x406415E3u:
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
        cFEng::Get()->QueueGameMessage(0x91DFDF84u, GetPackageName(), 0xFF);
        break;
    }
    case 0xB5AF2461u:
        CustomizeShoppingCart::ShowShoppingCart(GetPackageName());
        break;
    case 0xCF91AACDu:
        if (CustomizeIsInBackRoom())
        {
            CustomizeSetInBackRoom(false);
            FEManager::Get()->SetGarageType(static_cast<eGarageType>(3));
        }
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeMainPkg, 0, 0, false);
        break;
    case 0xC98356BAu:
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
    case 0xC519BFBFu:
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
void CustomizationScreen::AddPartOption(SelectablePart* part, unsigned int texture, unsigned int name,
    unsigned int description, unsigned int unlock, bool locked)
{
    CustomizePartOption* option = ::new ("CustomizePartOption",0) CustomizePartOption(part,
        texture, name, description, unlock);
    AddOption(option);
    option->SetLocked(locked);
}
void CustomizeParts::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    if (message != 0x406415E3u) CustomizationScreen::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x5A928018u:
    {
        SelectablePart* inCart = FindInCartPart();
        if (inCart && !gCarCustomizeManager.IsPartInCart(inCart))
        {
            inCart->UnSetInCart();
            RefreshHeader();
        }
        break;
    }
    case 0x406415E3u:
    {
        if (!Options.CountElements()) return;
        if (Category > CC_VINYL_GROUP_STOCK && Category <= CC_VINYL_GROUP_CONTEST)
        {
            SelectablePart* selected = GetSelectedPart();
            if (selected && selected->IsLocked()) { PlayLocked(); return; }
            if (selected->GetPart()->GetAppliedAttributeUParam(0x6212682Bu, 0))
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
    case 0x911AB364u:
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
    case 0xCF91AACDu:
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
        DisplayHelper.SetTitleHash(0x6134C218u); slot = 23;
        icon = CustomizeIsInBackRoom() ? 0xAF393DBAu : 0x028C24F6u; break;
    case CC_HOODS:
        DisplayHelper.SetTitleHash(0x04D4A88Du); slot = 63;
        icon = CustomizeIsInBackRoom() ? 0xF375276Eu : 0x028F7092u; break;
    case CC_ROOF_SCOOPS:
        DisplayHelper.SetTitleHash(0x61E8F83Cu); slot = 62;
        icon = CustomizeIsInBackRoom() ? 0x25A4375Eu : 0x79165861u; break;
    case CC_WINDOW_TINT:
        DisplayHelper.SetTitleHash(0xD32729A6u); slot = 131; icon = 0x3F23165Cu; break;
    case CC_CUSTOM_HUD:
        if (!TexturePackLoaded)
        {
            cFEng::Get()->QueuePackageMessage(0x13FD3296u, GetPackageName(), 0);
            LoadHudTextures();
        }
        else
        {
            ShowHudObjects();
            cFEng::Get()->QueuePackageMessage(0x8CB81F09u, GetPackageName(), 0);
        }
        if (gCarCustomizeManager.GetTempColoredPart())
        {
            useTemporary = true;
            installed = gCarCustomizeManager.GetTempColoredPart()->GetPart();
        }
        DisplayHelper.SetTitleHash(0x78980A6Bu); slot = 132;
        icon = CustomizeIsInBackRoom() ? 0x8BA602FCu : 0x028F88BCu;
        break;
    case CC_VINYL_GROUP_FLAME: DisplayHelper.SetTitleHash(0xD9228FC6u); icon = 0xF8148554u; group = 0; vinyl = true; break;
    case CC_VINYL_GROUP_TRIBAL: DisplayHelper.SetTitleHash(0x1E8D885Fu); icon = 0x192D84DAu; group = 1; vinyl = true; break;
    case CC_VINYL_GROUP_STRIPE: DisplayHelper.SetTitleHash(0x1C619FD8u); icon = 0xF7352706u; group = 2; vinyl = true; break;
    case CC_VINYL_GROUP_RACING_FLAG: DisplayHelper.SetTitleHash(0x9C1B8935u); icon = 0x1223CC89u; group = 3; vinyl = true; break;
    case CC_VINYL_GROUP_NATIONAL_FLAG: DisplayHelper.SetTitleHash(0x7956F7B0u); icon = 0xBC44BBCBu; group = 4; vinyl = true; break;
    case CC_VINYL_GROUP_BODY: DisplayHelper.SetTitleHash(0x2D5BFF0Fu); icon = 0x694CA0CAu; group = 5; vinyl = true; break;
    case CC_VINYL_GROUP_UNIQUE: DisplayHelper.SetTitleHash(0x209A9158u); icon = 0x1B3A8DD3u; group = 6; vinyl = true; break;
    case CC_VINYL_GROUP_CONTEST: DisplayHelper.SetTitleHash(0xCD057D21u); icon = 0x1BA508FCu; group = 7; vinyl = true; break;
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
                icon = CustomizeIsInBackRoom() ? 0x2478E136u : 0x68495926u;
            else if (Category == CC_ROOF_SCOOPS)
                icon = CustomizeIsInBackRoom() ? 0xCD6B4E26u : 0xFC618215u;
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
    DisplayHelper.SetTitleHash(0x6857E5ACu);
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
void CustomizeNumbers::NotificationMessage(unsigned int message, FEObject*, unsigned int, unsigned int)
{
    switch (message)
    {
    case 0x5A928018u:
        if (!gCarCustomizeManager.IsPartTypeInCart(105u) && !gCarCustomizeManager.IsPartTypeInCart(106u))
        {
            ClearFirstNumberCartState(LeftNumberList, 0xFu);
            ClearFirstNumberCartState(RightNumberList, 0xFu);
        }
        RefreshHeader();
        return;
    case 0x406415E3u:
        if (LeftDisplayValue == -1 || RightDisplayValue == -1 || !TheLeftNumber || !TheRightNumber) return;
        if (TheLeftNumber->IsLocked() && TheRightNumber->IsLocked()) { DisplayHelper.PlayLocked(); return; }
        if ((TheLeftNumber->GetPartState() & CPS_IN_CART) && (TheRightNumber->GetPartState() & CPS_IN_CART))
        { DisplayHelper.PlayInCart(); return; }
        if ((TheLeftNumber->GetPartState() & CPS_INSTALLED) && (TheRightNumber->GetPartState() & CPS_INSTALLED))
        { DisplayHelper.PlayInstalled(); return; }
        cFEng::Get()->QueueGameMessage(0x91DFDF84u, GetPackageName(), 0xFF);
        return;
    case 0x35F8620Bu:
        DisplayHelper.SetInitComplete(true);
        FEngSetCurrentButton(GetPackageName(), 0x2A08BA92u);
        return;
    case 0x72619778u: ScrollNumbers(eSD_NEXT); return;
    case 0x911C0A4Bu: ScrollNumbers(eSD_PREV); return;
    case 0x911AB364u:
        bShowcaseOn = false;
        cFEng::Get()->QueuePackageSwitch(g_pCustomizeSubPkg, static_cast<int>((Category << 16) | FromCategory), 0, false);
        return;
    case 0xB5AF2461u:
        CustomizeShoppingCart::ShowShoppingCart(GetPackageName());
        return;
    case 0x9120409Eu: case 0xB5971BF1u:
        bLeft = !bLeft;
        FEngSetCurrentButton(GetPackageName(), bLeft ? 0x2A08BA92u : 0x1A88DC05u);
        RefreshHeader();
        return;
    case 0x91DFDF84u:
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
    case 0xC519BFBFu:
        Showcase::FromFilter = RightDisplayValue;
        Showcase::FromIndex = static_cast<unsigned int>(LeftDisplayValue);
        Showcase::FromArgs = (FromCategory << 16) | Category;
        Showcase::FromPackage = GetPackageName();
        bShowcaseOn = true;
        cFEng::Get()->QueuePackageSwitch("Showcase.fng", reinterpret_cast<int>(gCarCustomizeManager.GetTuningCar()), 0, false);
        return;
    case 0xCF91AACDu:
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
    case 0xC519BFC3u:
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
        cFEng::Get()->QueuePackageMessage(0xDE511657u, GetPackageName(), 0);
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
    case CC_ENGINE: type = Physics::Upgrades::PUT_ENGINE; DisplayHelper.SetTitleHash(0x9853D9A6u); break;
    case CC_TRANSMISSION: type = Physics::Upgrades::PUT_TRANSMISSION; DisplayHelper.SetTitleHash(0x29AA74BAu); break;
    case CC_SUSPENSION: type = Physics::Upgrades::PUT_CHASSIS; DisplayHelper.SetTitleHash(0x6E101AA7u); break;
    case CC_NITROUS: type = Physics::Upgrades::PUT_NOS; DisplayHelper.SetTitleHash(0x4CE19AA4u); break;
    case CC_TIRES: type = Physics::Upgrades::PUT_TIRES; DisplayHelper.SetTitleHash(0x05AA9137u); break;
    case CC_BRAKES: type = Physics::Upgrades::PUT_BRAKES; DisplayHelper.SetTitleHash(0x91997EE8u); break;
    case CC_FORCED_INDUCTION:
        type = Physics::Upgrades::PUT_INDUCTION;
        DisplayHelper.SetTitleHash(gCarCustomizeManager.IsTurbo() ? 0x05B1255Cu : 0xBB6812BBu);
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
        AddPartOption(part, 0xB8C8C0D4u, 7, 0, unlock, false);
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
        AddPartOption(part, 0xB8C8C0D4u, index++, 0, unlock, locked);
    }
    bool offerJunkman = (FEDatabase->GetCareerSettings()->SpecialFlags & 0x2000u) != 0 && !FEDatabase->IsCareerMode();
    if (!offerJunkman)
        offerJunkman = FEDatabase->GetUserProfile(0)->CareerModeHasBeenCompletedAtLeastOnce
            && const_cast<FECarRecord*>(gCarCustomizeManager.GetTuningCar())->GetType() != static_cast<CarType>(41);
    if (offerJunkman && Physics::Upgrades::CanInstallJunkman(gCarCustomizeManager.ThePVehicle, type))
    {
        SelectablePart* part = AllocateCustomizationOption<SelectablePart>(0, 0, 7u, type, true, CPS_AVAILABLE, 0, true);
        AddPartOption(part, 0xB8C8C0D4u, 7, 0, 0, false);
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
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x8D1559A4u));
        CustomizationScreen::RefreshHeader();
        FEngSetLanguageHash(pOptionName, 0x69C270C3u);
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
    if (GetSelectedPart()->GetUpgradeLevel() == 7) name = 0xEDD14807u;
    else name = FEngHashString("PN_LEVEL_%d", level + 6 - gCarCustomizeManager.GetNumPackages(type));
    FEngSetLanguageHash(pOptionName, name);
}
eMenuSoundTriggers CustomizePerformance::NotifySoundMessage(unsigned int,eMenuSoundTriggers maybe)
{
    if(maybe!=static_cast<eMenuSoundTriggers>(4)) return maybe;
    switch(Category) {
    case CC_ENGINE: return static_cast<eMenuSoundTriggers>(0x31);
    case CC_TRANSMISSION: return static_cast<eMenuSoundTriggers>(0x35);
    case CC_SUSPENSION: return static_cast<eMenuSoundTriggers>(0x32);
    case CC_NITROUS: return static_cast<eMenuSoundTriggers>(0x34);
    case CC_TIRES: return static_cast<eMenuSoundTriggers>(0x36);
    case CC_BRAKES: return static_cast<eMenuSoundTriggers>(0x32);
    case CC_FORCED_INDUCTION: return static_cast<eMenuSoundTriggers>(0x33);
    default: return maybe;
    }
}
unsigned int CustomizePerformance::GetPerfPkgBrand(Physics::Upgrades::Type type, int level, int item)
{
    Attrib::Gen::frontend frontend(gCarCustomizeManager.GetTuningCar()->FEKey, 0, 0);
    // These generated attributes expose a proven four-byte hash payload.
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
        case 0: return 0x00000000u;
        case 1: return BrandKey::Read(frontend.p_tires_1(item));
        case 2: return BrandKey::Read(frontend.p_tires_2(item));
        case 3: return BrandKey::Read(frontend.p_tires_3(item));
        case 4: return BrandKey::Read(frontend.p_tires_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_BRAKES:
        switch (level)
        {
        case 0: return 0xA1A5E9E5u;
        case 1: return BrandKey::Read(frontend.p_brakes_1(item));
        case 2: return BrandKey::Read(frontend.p_brakes_2(item));
        case 3: return BrandKey::Read(frontend.p_brakes_3(item));
        case 4: return BrandKey::Read(frontend.p_brakes_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_CHASSIS:
        switch (level)
        {
        case 0: return 0xAD6A0504u;
        case 1: return BrandKey::Read(frontend.p_suspension_1(item));
        case 2: return BrandKey::Read(frontend.p_suspension_2(item));
        case 3: return BrandKey::Read(frontend.p_suspension_3(item));
        case 4: return BrandKey::Read(frontend.p_suspension_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_TRANSMISSION:
        switch (level)
        {
        case 0: return 0x98ED935Eu;
        case 1: return BrandKey::Read(frontend.p_transmission_1(item));
        case 2: return BrandKey::Read(frontend.p_transmission_2(item));
        case 3: return BrandKey::Read(frontend.p_transmission_3(item));
        case 4: return BrandKey::Read(frontend.p_transmission_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_ENGINE:
        if (gCarCustomizeManager.IsCastrolCar() && level == 4 && item == 2) return 0x0B95D4DFu;
        switch (level)
        {
        case 0: return 0x7D0AC98Fu;
        case 1: return BrandKey::Read(frontend.p_engine_1(item));
        case 2: return BrandKey::Read(frontend.p_engine_2(item));
        case 3: return BrandKey::Read(frontend.p_engine_3(item));
        case 4: return BrandKey::Read(frontend.p_engine_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_INDUCTION:
        switch (level)
        {
        case 0: return 0x9E8F71ADu;
        case 1: return BrandKey::Read(frontend.p_induction_1(item));
        case 2: return BrandKey::Read(frontend.p_induction_2(item));
        case 3: return BrandKey::Read(frontend.p_induction_3(item));
        case 4: return BrandKey::Read(frontend.p_induction_4(item));
        default: return 0;
        }
    case Physics::Upgrades::PUT_NOS:
        switch (level)
        {
        case 0: return 0x00000000u;
        case 1: return BrandKey::Read(frontend.p_nitrous_1(item));
        case 2: return BrandKey::Read(frontend.p_nitrous_2(item));
        case 3: return BrandKey::Read(frontend.p_nitrous_3(item));
        case 4: return BrandKey::Read(frontend.p_nitrous_4(item));
        default: return 0;
        }
    default: return 0;
    }
}
void CustomizePaint::Setup()
{
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), 0x091C4A50u), 0x5BCu);
    FEngSetButtonTexture(FEngFindImage(GetPackageName(), 0x2D145BE3u), 0x682u);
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
        cFEng::Get()->QueuePackageMessage(0x1A7240F3u, GetPackageName(), 0);
        DisplayHelper.SetTitleHash(0x055DA70Cu);
        BuildSwatchList(76);
        break;
    case CC_RIM_PAINT:
        DisplayHelper.SetTitleHash(0xE126FF53u);
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x2C3CC2D3u));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x53639A10u));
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
        DisplayHelper.SetTitleHash(0xD8EE1A80u);
        SetupVinylColor();
        break;
    }
    Showcase::FromFilter = clearIndex;
    Options.SetInitialized();
    RefreshHeader();
}
void CustomizePaint::BuildSwatchList(unsigned int slot)
{
    ThePaints.ClearData();
    CarPart* installed = 0;
    if (slot >= 79 && slot <= 81)
    {
        const unsigned int color = slot - 79;
        if (CustomizationTemporaryPaintAllocations[color] && !VinylColors[color])
            installed = CustomizationTemporaryPaintAllocations[color]->GetPart();
    }
    if (!installed) installed = gCarCustomizeManager.GetActivePartFromSlot(slot);
    const unsigned int brand = CalcBrandHash(installed);
    if (TheFilter == -1)
    {
        switch (brand)
        {
        case 0x03437A52u: TheFilter = CP_BASE_PAINT_FILTER_METALLIC; break;
        case 0x03797533u: TheFilter = CP_BASE_PAINT_FILTER_PEARL; break;
        default: TheFilter = CP_BASE_PAINT_FILTER_GLOSS; break;
        }
    }
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(slot, parts, 0);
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
        // Ownership leaves the temporary list only after allocation succeeds.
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
            FEngSetColor(swatch->GetFEngObject(), 0xFF000000u | (static_cast<unsigned int>(red) << 16)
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
    if (message == 0x406415E3u)
    {
        if (ThePaints.GetNumDatum() <= 0) return;
        if (Category == CC_PAINT || Category == CC_RIM_PAINT)
            CustomizationScreen::NotificationMessage(message, object, param1, param2);
    }
    else if (message != 0x9120409Eu && message != 0xB5971BF1u)
        CustomizationScreen::NotificationMessage(message, object, param1, param2);
    ThePaints.NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x5073EF13u: ScrollFilters(eSD_PREV); break;
    case 0xD9FEEC59u: ScrollFilters(eSD_NEXT); break;
    case 0x406415E3u:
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
    case 0x5A928018u:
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
    case 0x911AB364u:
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
    case 0x72619778u: case 0x911C0A4Bu: case 0x9120409Eu: case 0xB5971BF1u:
        RefreshHeader();
        break;
    case 0xC519BFBFu:
        Showcase::FromFilter = TheFilter;
        Showcase::FromIndex = ThePaints.GetCurrentDatumNum() + 1;
        for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
            CustomizationTemporaryPaintAllocations[color] = VinylColors[color];
        break;
    case 0xCF91AACDu:
        for (int color = 0; color != CP_VINYL_NUM_COLORS; ++color)
        {
            delete VinylColors[color];
            VinylColors[color] = 0;
        }
        break;
    default: break;
    }
}
eMenuSoundTriggers CustomizePaint::NotifySoundMessage(unsigned int,eMenuSoundTriggers maybe)
{
    if(maybe==static_cast<eMenuSoundTriggers>(0x29) || maybe==static_cast<eMenuSoundTriggers>(0x2A)) {
        if(Category==CC_RIM_PAINT) return static_cast<eMenuSoundTriggers>(-1);
        SelectablePart* colored=gCarCustomizeManager.GetTempColoredPart();
        if(colored && colored->GetPart() &&
           colored->GetPart()->GetAppliedAttributeUParam(0x6212682Bu,0)<=1u)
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
    NumRemapColors = static_cast<int>(gCarCustomizeManager.GetTempColoredPart()->GetPart()->GetAppliedAttributeUParam(0x6212682Bu, 0));
    if (NumRemapColors <= 1)
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x2C3CC2D3u));
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x53639A10u));
    }
    else cFEng::Get()->QueuePackageMessage(0x1A7240F3u, GetPackageName(), 0);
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
// The cart operation transfers the vinyl and its selected color layers.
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
__declspec(noinline) void CustomizeHUDColor::AddLayerOption(unsigned int layer, unsigned int icon, unsigned int name)
{
    AddOption(::new ("HUDLayerOption",0) HUDLayerOption(layer, icon, name));
}
void CustomizeHUDColor::BuildColorOptions()
{
    if (SelectedColor)
    {
        FEngSetScript(SelectedColor->FEngObject, 0x7AB5521Au, true);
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
        option->color = 0xFF000000u | (static_cast<unsigned int>(red) << 16)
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
void CustomizeDecals::BuildDecalList(unsigned int selectedName)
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
    AddPartOption(stock, 0x697B4AD4u, 0x60A662F5u, 0, 0, false);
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
        AddPartOption(part, 0x697B4AD4u, name, 0, unlock, locked);
        if (part->GetPart()->GetBrandNameHash() == selectedName) selectedIndex = index;
        ++index;
    }
    if (Showcase::FromIndex)
    {
        SetInitialOption(Showcase::FromIndex);
        Showcase::FromIndex = 0;
    }
    else SetInitialOption(selectedIndex);
}
void CustomizeRims::BuildRimsList(int selectedIndex)
{
    Options.RemoveAll();
    Options.AddInitialBookEnds();
    bTList<SelectablePart> parts;
    gCarCustomizeManager.GetCarPartList(66, parts, GetCategoryBrandHash());
    int installedIndex = 0;
    int index = 1;
    CarPart* installed = selectedIndex == -1 ? gCarCustomizeManager.GetActivePartFromSlot(66) : 0;
    while (!parts.IsEmpty())
    {
        SelectablePart* part = static_cast<SelectablePart*>(parts.RemoveHead());
        const int radius = static_cast<signed char>(part->GetPart()->GetAppliedAttributeIParam(0xEB0101E2u, 0));
        if (radius != InnerRadius) { delete part; continue; }
        const unsigned int unlock = gCarCustomizeManager.GetUnlockHash(static_cast<eCustomizeCategory>(Category), part->GetUpgradeLevel());
        const int level = part->GetPart()->GetUpgradeLevel();
        const bool locked = gCarCustomizeManager.IsPartLocked(part, 0);
        AddPartOption(part, 0x0294D2A3u, level, 0, unlock, locked);
        if (installed && part->GetPart() == installed) installedIndex = index;
        ++index;
    }
    if (selectedIndex == -1) selectedIndex = installed ? installedIndex : 1;
    if (Showcase::FromIndex)
    {
        SetInitialOption(Showcase::FromIndex);
        Showcase::FromIndex = 0;
    }
    else SetInitialOption(selectedIndex);
}
void CustomizeSub::SetupRimBrands()
{
    TitleHash = 0xE032D89Eu;
    BackToPkg = g_pCustomizeSubPkg;
    CarPart* installedStock = gCarCustomizeManager.GetStockCarPart(66);
    SelectablePart* stock = AllocateCustomizationOption<SelectablePart>(installedStock, 66, 0u,
        Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    if (gCarCustomizeManager.IsPartInstalled(stock)) stock->SetPartState(CPS_INSTALLED);
    AddOption(::new ("SetStockPartOption",0) SetStockPartOption(stock, 0x0F3990B6u, CC_RIM_BRAND_STOCK));
    AddCustomOption(g_pCustomizeRimsPkg, 0xB0DA3DE4u, 0x56B51A0Eu, CC_RIM_BRAND_5_ZIGEN);
    AddCustomOption(g_pCustomizeRimsPkg, 0xF224A729u, 0xF93F2D34u, CC_RIM_BRAND_ADR);
    AddCustomOption(g_pCustomizeRimsPkg, 0xF224AB29u, 0xF93F3134u, CC_RIM_BRAND_BBS);
    AddCustomOption(g_pCustomizeRimsPkg, 0x0E38DE9Eu, 0x460D1369u, CC_RIM_BRAND_ENKEI);
    AddCustomOption(g_pCustomizeRimsPkg, 0x0EA60B4Au, 0x467A4015u, CC_RIM_BRAND_KONIG);
    AddCustomOption(g_pCustomizeRimsPkg, 0xAFC6B9CBu, 0x9BB17A11u, CC_RIM_BRAND_LOWENHART);
    AddCustomOption(g_pCustomizeRimsPkg, 0x27EBD095u, 0xCCA3063Fu, CC_RIM_BRAND_RACING_HART);
    AddCustomOption(g_pCustomizeRimsPkg, 0x6C2FA9DBu, 0xC1BC1A86u, CC_RIM_BRAND_OZ);
    AddCustomOption(g_pCustomizeRimsPkg, 0x36C53E8Eu, 0x213085F9u, CC_RIM_BRAND_VOLK);
    AddCustomOption(g_pCustomizeRimsPkg, 0x36C2D130u, 0x212E5429u, CC_RIM_BRAND_ROJA);
    ShoppingCartItem* cart = gCarCustomizeManager.IsPartTypeInCart(66u);
    if (cart) InCartPartOptionIndex = GetRimBrandIndex(cart->GetBuyingPart()->GetPart()->GetBrandNameHash());
    CarPart* installed = gCarCustomizeManager.GetInstalledCarPart(66);
    if (installed) InstalledPartOptionIndex = GetRimBrandIndex(installed->GetBrandNameHash());
    int selection;
    if (FromCategory == CC_PARTS)
        selection = InCartPartOptionIndex ? InCartPartOptionIndex : InstalledPartOptionIndex ? InstalledPartOptionIndex : 1;
    else selection = FromCategory & 0xFFFF00FFu;
    SetInitialOption(selection);
    if (FromCategory >= CC_RIM_BRAND_STOCK && FromCategory <= CC_RIM_BRAND_ROJA) FromCategory = CC_PARTS;
}
void CustomizeSub::SetupVinylGroups()
{
    TitleHash = 0xDA129752u;
    BackToPkg = g_pCustomizeSubPkg;
    SelectablePart* stock = AllocateCustomizationOption<SelectablePart>(0, 77, 0u,
        Physics::Upgrades::PUT_MAX, false, CPS_AVAILABLE, 0, false);
    if (gCarCustomizeManager.IsPartInstalled(stock)) stock->SetPartState(CPS_INSTALLED);
    AddOption(::new ("SetStockPartOption",0) SetStockPartOption(stock, 0x21F3D114u, CC_VINYL_GROUP_STOCK));
    AddCustomOption(g_pCustomizePartsPkg, 0xF8148554u, 0xD9228FC6u, CC_VINYL_GROUP_FLAME);
    AddCustomOption(g_pCustomizePartsPkg, 0x192D84DAu, 0x1E8D885Fu, CC_VINYL_GROUP_TRIBAL);
    AddCustomOption(g_pCustomizePartsPkg, 0xF7352706u, 0x1C619FD8u, CC_VINYL_GROUP_STRIPE);
    AddCustomOption(g_pCustomizePartsPkg, 0x1223CC89u, 0x9C1B8935u, CC_VINYL_GROUP_RACING_FLAG);
    AddCustomOption(g_pCustomizePartsPkg, 0xBC44BBCBu, 0x7956F7B0u, CC_VINYL_GROUP_NATIONAL_FLAG);
    AddCustomOption(g_pCustomizePartsPkg, 0x694CA0CAu, 0x2D5BFF0Fu, CC_VINYL_GROUP_BODY);
    AddCustomOption(g_pCustomizePartsPkg, 0x1B3A8DD3u, 0x209A9158u, CC_VINYL_GROUP_UNIQUE);
    AddCustomOption(g_pCustomizePartsPkg, 0x1BA508FCu, 0xCD057D21u, CC_VINYL_GROUP_CONTEST);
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
    else selection = FromCategory & 0xFFFF00FFu;
    SetInitialOption(selection);
    if (FromCategory >= CC_VINYL_GROUP_STOCK && FromCategory <= CC_VINYL_GROUP_CONTEST) FromCategory = CC_VISUAL;
}
void CustomizeShoppingCart::RefreshHeader()
{
    if (pCurrentOption)
    {
        FEngSetVisible(FEngFindObject(GetPackageName(), 0x842B0E89u));
        const ShoppingCartItem* selected = static_cast<FEShoppingCartItem*>(pCurrentOption)->GetItem();
        FEngSetLanguageHash(GetPackageName(), 0x062D74F3u,
            const_cast<ShoppingCartItem*>(selected)->IsActive() ? 0x5DABCBC0u : 0x028FEADDu);
    }
    else FEngSetInvisible(FEngFindObject(GetPackageName(), 0x842B0E89u));
    HeatMeter.SetCurrent(gCarCustomizeManager.GetActualHeat());
    HeatMeter.SetPreview(gCarCustomizeManager.GetCartHeat());
    HeatMeter.Draw();
    if (!gCarCustomizeManager.IsCareerMode())
    {
        FEngSetInvisible(FEngFindObject(GetPackageName(), 0x9EA22E0Bu));
        return;
    }
    if (CustomizeIsInBackRoom())
    {
        SetMarkerAmounts();
        int markers = 0;
        if (CustomizeIsInParts())
        {
            FEngSetLanguageHash(GetPackageName(), 0x8CDCB8EDu, 0xA03A752Fu);
            FEngSetLanguageHash(GetPackageName(), 0xD3D3B1F4u, 0x4AC68298u);
            for (int marker = FEMarkerManager::MARKER_BODY; marker <= FEMarkerManager::MARKER_ROOF_SCOOP; ++marker)
                markers += TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(marker), 0);
        }
        else if (CustomizeIsInPerformance())
        {
            FEngSetLanguageHash(GetPackageName(), 0x8CDCB8EDu, 0x358DB897u);
            FEngSetLanguageHash(GetPackageName(), 0xD3D3B1F4u, 0x68342700u);
            for (int marker = FEMarkerManager::MARKER_BRAKES; marker <= FEMarkerManager::MARKER_TRANSMISSION; ++marker)
                markers += TheFEMarkerManager.GetNumMarkers(static_cast<FEMarkerManager::ePossibleMarker>(marker), 0);
        }
        else
        {
            FEngSetLanguageHash(GetPackageName(), 0x8CDCB8EDu, 0x93296E59u);
            FEngSetLanguageHash(GetPackageName(), 0xD3D3B1F4u, 0x78F1C602u);
            markers = TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_VINYL, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_DECAL, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_PAINT, 0);
            markers += TheFEMarkerManager.GetNumMarkers(FEMarkerManager::MARKER_CUSTOM_HUD, 0);
        }
        FEPrintf(GetPackageName(), 0xD1497A06u, "%$d", gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
        FEPrintf(GetPackageName(), 0x18661565u, "%$d", markers - gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
        return;
    }
    FEPrintf(GetPackageName(), 0xD1497A06u, "%$d", gCarCustomizeManager.GetCartTotal(CCT_PART_PRICES));
    FEPrintf(GetPackageName(), 0x34F7C0E8u, "%$d", gCarCustomizeManager.GetCartTotal(CCT_TRADE_IN));
    const int total = gCarCustomizeManager.GetCartTotal(CCT_TOTAL);
    FEPrintf(GetPackageName(), 0x18661565u, "%$d", total);
    const unsigned int remaining = FEDatabase->GetCareerSettings()->CurrentCash - static_cast<unsigned int>(total);
    FEPrintf(GetPackageName(), 0x8531E22Eu, "%$d", static_cast<int>(remaining));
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
        const unsigned int levelHash = buying->GetUpgradeLevel() == 7 ? 0xEDD14807u : GetPerfPkgLevelHash(level);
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
            const char* numberName = GetLocalizedString(0xBE434A38u);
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
            const char* description = GetLocalizedString(0x7177DC17u);
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            const char* prefix = GetLocalizedString(0x955980BCu);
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
        const char* numberName = numbered ? GetLocalizedString(0x7D212CFAu + number) : 0;
        const char* category = GetLocalizedString(GetCarPartCatHash(slot));
        const char* prefix = GetLocalizedString(0x955980BCu);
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
            const int size = static_cast<signed char>(buying->GetPart()->GetAppliedAttributeIParam(0xEB0101E2u, 0));
            const char* category = GetLocalizedString(GetCarPartCatHash(slot));
            FEPrintf(GetTitleObject(), spaced ? "%s : %s %$d\"" : "%s: %s %$d\"", category, name, size);
            return;
        }
        break;
    case 76: case 78:
    {
        unsigned int material = 0xB3100A3Eu;
        if (slot == 76)
        {
            switch (part->GetBrandNameHash())
            {
            case 0x0000DA27u: material = 0xB3100A3Eu; break;
            case 0x02DAAB07u: material = 0xB6763CDEu; break;
            case 0x03437A52u: material = 0x452B5481u; break;
            case 0x03797533u: material = 0xB715070Au; break;
            default: material = 0x452B5481u; break;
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
            const char* material = GetLocalizedString(0x5415B874u);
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
        const char* description = GetLocalizedString(0x60A662F5u);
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
