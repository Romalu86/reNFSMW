#include "../../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../feng/FEString.h"
#include "../../../misc/Timer.hpp"
#include <cmath>
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "feUIWidgetMenu.hpp"
static bVector2 WidgetVector(float x, float y)
{
    const bVector2 result(x, y);
    return result;
}


unsigned int FEngHashString(const char* format, ...);

// PC 00593920 | PS2 __12UIWidgetMenuP21ScreenConstructorData
#pragma optimize("s", on)
UIWidgetMenu::UIWidgetMenu(ScreenConstructorData* data)
: MenuScreen(data), pCurrentOption(0), pViewTop(0), pTitleMaster(0),
  pDataMaster(0), pPrevButtonObj(0), pDone(0),
  ScrollBar(GetPackageName(), "scrollbar", true, false, false),
  pTitleName("OPTION_NAME_"), pDataName("OPTION_DATA_"), pDataImageName("OPTION_IMAGE_"),
  pBackingName("OPTION_BACKING_"), pLeftArrowName("LEFT_ARROW_"), pRightArrowName("RIGHT_ARROW_"),
  pSliderName("SLIDER_"), iIndexToAdd(1), iLastSelectedIndex(1),
  iMaxWidgetsOnScreen(7), iPrevButtonMessage(0), iPrevParam1(0), iPrevParam2(0),
  bScrollWrapped(true), bCurrentOptionSet(false), bHasScrollBar(true), bViewNeedsSync(false), bAllowScroll(true)
{
    vWidgetStartPos.x = 0.0f;
    vWidgetStartPos.y = 0.0f;
    vLastWidgetPos.x = 0.0f;
    vLastWidgetPos.y = 0.0f;
    vWidgetSize.x = 0.0f;
    vWidgetSize.y = 0.0f;
    vMaxTitleSize.x = 175.0f;
    vMaxTitleSize.y = 24.0f;
    vMaxDataSize.x = 175.0f;
    vMaxDataSize.y = 24.0f;
    vDataPos.x = 0.0f;
    vDataPos.y = 0.0f;
    vWidgetSpacing.x = 4.0f;
    vWidgetSpacing.y = 0.0f;
    pTitleMaster = FEngFindObject(GetPackageName(), 0xA753C46Cu);
    pDataMaster = FEngFindObject(GetPackageName(), 0xC128B184u);
    pCursor = FEngFindObject(GetPackageName(), 0x06745352u);
    pDoneText = FEngFindString(GetPackageName(), 0xF16CF3A9u);
    pDone = FEngFindObject(GetPackageName(), 0xD79B07A0u);
    if (pTitleMaster && pDataMaster)
    {
        SetInitialPositions();
        mPlaySound = false;
    }
}
#pragma optimize("", on)

// PC 00573C60 | PS2 NotifySoundMessage__12UIWidgetMenuUi18eMenuSoundTriggers
eMenuSoundTriggers UIWidgetMenu::NotifySoundMessage(unsigned int message, eMenuSoundTriggers maybe)
{
    if ((message == 0x48122792u || message == 0x4AC5E165u) && pCurrentOption && !pCurrentOption->MovedLastUpdate())
        return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

// PC 00573C90 | PS2 StorePrevNotification__12UIWidgetMenuUiP8FEObjectUiUi
void UIWidgetMenu::StorePrevNotification(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    iPrevButtonMessage = message;
    pPrevButtonObj = object;
    iPrevParam1 = param1;
    iPrevParam2 = param2;
}

// PC 00588280 | PS2 GetWidget__12UIWidgetMenuUi
FEWidget* UIWidgetMenu::GetWidget(unsigned int id)
{ return id ? static_cast<FEWidget*>(Options.GetNode(id - 1)) : 0; }

// PC 00573CC0 | PS2 GetCurrentFEString__12UIWidgetMenuPCc
FEString* UIWidgetMenu::GetCurrentFEString(const char* name)
{
    char format[32], objectName[32];
    bStrCat(format, name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    return FEngFindString(package, FEHashUpper(objectName));
}

// PC 00573D80 | PS2 GetCurrentFEObject__12UIWidgetMenuPCc
FEObject* UIWidgetMenu::GetCurrentFEObject(const char* name)
{
    char format[32], objectName[32];
    bStrCat(format, name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    return FEngFindObject(package, FEHashUpper(objectName));
}

// PC 00573D10 | PS2 GetCurrentFEImage__12UIWidgetMenuPCc
FEImage* UIWidgetMenu::GetCurrentFEImage(const char* name)
{
    char format[32], objectName[32];
    bStrCat(format, name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    FEImage* image = FEngFindImage(package, FEHashUpper(objectName));
    if (!image)
    {
        package = GetPackageName();
        image = FEngFindImage(package, FEngHashString("%s0", name));
    }
    return image;
}

// PC 00573DD0 | PS2 SetInitialPositions__12UIWidgetMenu
void UIWidgetMenu::SetInitialPositions()
{
    FEngGetTopLeft(pTitleMaster, vWidgetStartPos.x, vWidgetStartPos.y);
    vLastWidgetPos = vWidgetStartPos;
    FEngGetTopLeft(pDataMaster, vDataPos.x, vDataPos.y);
    FEngGetSize(pTitleMaster, vMaxTitleSize.x, vMaxTitleSize.y);
    FEngGetSize(pDataMaster, vMaxDataSize.x, vMaxDataSize.y);
    vWidgetSize.y = vMaxTitleSize.y;
    vWidgetSize.x = std::fabs(vWidgetStartPos.x - (vDataPos.x + vMaxDataSize.x));
}

// PC 00573E70 | PS2 IncrementStartPos__12UIWidgetMenu
void UIWidgetMenu::IncrementStartPos()
{ vLastWidgetPos.y = vLastWidgetPos.y + (vWidgetSpacing.y + vWidgetSize.y); vDataPos.y = vLastWidgetPos.y; }

// PC 00588C90 | PS2 ClearWidgets__12UIWidgetMenu
void UIWidgetMenu::ClearWidgets()
{
    for (FEWidget* w = Options.GetHead(); w != Options.EndOfList(); w = w->GetNext())
    {
        w->Hide();
        w->UnsetFocus();
    }
    while (!Options.IsEmpty())
        delete static_cast<FEWidget*>(Options.RemoveHead());
    iIndexToAdd = 1;
    iLastSelectedIndex = 1;
    pCurrentOption = 0;
    bCurrentOptionSet = false;
    SetInitialPositions();
}
template void bTList<FEWidget>::DeleteAllElements();

// PC 00588D20 | PS2 RefreshWidgets__12UIWidgetMenu
void UIWidgetMenu::RefreshWidgets()
{
    for (FEWidget* option = Options.GetHead(); option != Options.EndOfList(); option = option->GetNext()) option->Draw();
}

// PC 00588D60 | PS2 GetWidgetIndex__12UIWidgetMenuP8FEWidget
unsigned int UIWidgetMenu::GetWidgetIndex(FEWidget* option)
{
    unsigned int index = 1;
    for (FEWidget* current = Options.GetHead(); current != Options.EndOfList(); current = current->GetNext(), ++index)
        if (option == current) return index;
    return 0;
}

// PC 00593B10 | PS2 UpdateCursorPos__12UIWidgetMenu
void UIWidgetMenu::UpdateCursorPos()
{
    FEObject* cursor = pCursor;
    if (!cursor) return;
    FEWidget* current = pCurrentOption;
    if (current) {
        unsigned int pos=1u-GetWidgetIndex(pViewTop);
        pos+=GetWidgetIndex(current);
        if (pos && pos<=iMaxWidgetsOnScreen) FEngSetScript(pCursor,FEngHashString("POS%d",pos),true);
        else FEngSetScript(cursor,0x0016A259u,true);
    } else FEngSetScript(cursor,0x0016A259u,true);
}

// PC 0059BFB0 | PS2 SetOption__12UIWidgetMenuP8FEWidget
void UIWidgetMenu::SetOption(FEWidget* option)
{
    if (pCurrentOption != option && pCurrentOption) pCurrentOption->UnsetFocus();
    pCurrentOption = option;
    if (option) option->SetFocus(GetPackageName());
    UpdateCursorPos();
}

// PC 0059BFF0 | PS2 Reposition__12UIWidgetMenu
void UIWidgetMenu::Reposition()
{
    unsigned int top = GetWidgetIndex(pViewTop);
    float y = vWidgetStartPos.y;
    unsigned int index = 1;
    for (FEWidget* option = Options.GetHead(); option != Options.EndOfList(); option = option->GetNext(), ++index)
    {
        if (index >= top && index < top + iMaxWidgetsOnScreen)
        {
            option->Show();
            option->SetPosY(y);
            option->Draw();
            option->Position();
            y += vWidgetSize.y;
        }
        else
        {
            option->SetPosY(6969.0f);
            option->Hide();
        }
    }
    UpdateCursorPos();
}

// PC 0059C0B0 | PS2 Reset__12UIWidgetMenu
void UIWidgetMenu::Reset()
{
    if (!Options.IsEmpty())
    {
        pCurrentOption = Options.GetHead();
        pViewTop = pCurrentOption;
        bViewNeedsSync = false;
        SetOption(pCurrentOption);
        Reposition();
    }
}

// PC 0059C100 | PS2 SyncViewToSelection__12UIWidgetMenu
void UIWidgetMenu::SyncViewToSelection()
{
    if (Options.IsEmpty()) return;
    FEWidget* current = pCurrentOption;
    if (!current && !pDone) { Reset(); return; }
    unsigned int maximum = iMaxWidgetsOnScreen;
    unsigned int count = iIndexToAdd;
    if (count - 1u > maximum && GetWidgetIndex(current) <= count - maximum)
    {
        pViewTop = current;
        Reposition();
        bViewNeedsSync = false;
    }
    else
    {
        int index = static_cast<int>(count - maximum - 1u);
        if (index < 0) index = 0;
        pViewTop = static_cast<FEWidget*>(Options.GetNode(index));
        Reposition();
        bViewNeedsSync = false;
    }
}

// PC 00588350 | PS2 AddButtonOption__12UIWidgetMenuP14FEButtonWidget
unsigned int UIWidgetMenu::AddButtonOption(FEButtonWidget* option)
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    option->SetWidth(vWidgetSize.x);
    option->SetHeight(vWidgetSize.y);
    return iIndexToAdd - 1;
}

static inline float WidgetLeft(FEObject* object)
{
    float x, y;
    FEngGetTopLeft(object, x, y);
    return x;
}

static inline float WidgetWidth(FEObject* object)
{
    float x, y;
    FEngGetSize(object, x, y);
    return x;
}

static inline float WidgetHeight(FEObject* object)
{
    float x, y;
    FEngGetSize(object, x, y);
    return y;
}

// PC 00588420 | PS2 AddStatOption__12UIWidgetMenuP12FEStatWidget
unsigned int UIWidgetMenu::AddStatOption(FEStatWidget* option)
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetDataObject(GetCurrentFEString(pDataName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetDataObject());
    float width = WidgetWidth(option->GetDataObject());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetDataObject()));
    return iIndexToAdd - 1;
}

// PC 00588570 | PS2 AddToggleOption__12UIWidgetMenuP14FEToggleWidgetb
unsigned int UIWidgetMenu::AddToggleOption(FEToggleWidget* option, bool use_arrow )
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetDataObject(GetCurrentFEString(pDataName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    option->SetLeftImage(GetCurrentFEImage(pLeftArrowName));
    option->SetRightImage(GetCurrentFEImage(pRightArrowName));
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetRightImage());
    float width = WidgetWidth(option->GetRightImage());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetRightImage()));
    return iIndexToAdd - 1;
}

// PC 005886E0 | PS2 AddToggleImageOption__12UIWidgetMenuP19FEToggleImageWidgetb
unsigned int UIWidgetMenu::AddToggleImageOption(FEToggleImageWidget* option, bool use_arrow )
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetDataObject(GetCurrentFEString(pDataName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    option->SetDataImage(GetCurrentFEImage(pDataImageName));
    option->SetLeftImage(GetCurrentFEImage(pLeftArrowName));
    option->SetRightImage(GetCurrentFEImage(pRightArrowName));
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetRightImage());
    float width = WidgetWidth(option->GetRightImage());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetRightImage()));
    return iIndexToAdd - 1;
}

// PC 00588860 | PS2 AddSliderOption__12UIWidgetMenuP14FESliderWidgetb
unsigned int UIWidgetMenu::AddSliderOption(FESliderWidget* option, bool use_arrow )
{
    char sliderName[64];
    FEngSNPrintf(sliderName, 64, "%s%d", pSliderName, iIndexToAdd);
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->InitSliderObjects(GetPackageName(), sliderName);
    option->SetInitialValues();
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    option->SetLeftImage(GetCurrentFEImage(pLeftArrowName));
    option->SetRightImage(GetCurrentFEImage(pRightArrowName));
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetRightImage());
    float width = WidgetWidth(option->GetRightImage());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetTitleObject()));
    return iIndexToAdd - 1;
}

// PC 005889F0 | PS2 AddInputOption__12UIWidgetMenuP13FEInputWidget
unsigned int UIWidgetMenu::AddInputOption(FEInputWidget* option)
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetDataObject(GetCurrentFEString(pDataName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetDataObject());
    float width = WidgetWidth(option->GetDataObject());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetDataObject()));
    return iIndexToAdd - 1;
}

// PC 00588B40 | PS2 AddDateOption__12UIWidgetMenuP12FEDateWidget
unsigned int UIWidgetMenu::AddDateOption(FEDateWidget* option)
{
    option->SetTitleObject(GetCurrentFEString(pTitleName));
    option->SetDataObject(GetCurrentFEString(pDataName));
    option->SetBacking(GetCurrentFEObject(pBackingName));
    option->SetTopLeft(vLastWidgetPos);
    option->SetMaxTitleSize(vMaxTitleSize);
    option->SetMaxDataSize(vMaxDataSize);
    option->SetDataPos(vDataPos);
    Options.AddTail(option);
    ++iIndexToAdd;
    IncrementStartPos();
    if (!option->IsEnabled()) option->Disable();
    option->Show();
    option->Draw();
    option->Position();
    float left = WidgetLeft(option->GetDataObject());
    float width = WidgetWidth(option->GetDataObject());
    float right = left + std::fabs(width);
    option->SetWidth(option->GetTopLeftX() - right);
    option->SetHeight(WidgetHeight(option->GetDataObject()));
    return iIndexToAdd - 1;
}

// PC 005A58C0 | PS2 Scroll__12UIWidgetMenu10eScrollDir
void UIWidgetMenu::Scroll(eScrollDir direction)
{
    if (Options.IsEmpty()) return;
    if (bViewNeedsSync) { SyncViewToSelection(); return; }
    FEWidget* view = pViewTop;
    FEWidget* current = pCurrentOption;
    if (direction == eSD_NEXT)
    {
        FEWidget* tail = static_cast<FEWidget*>(Options.HeadNode.Prev);
        if (current && current == tail && pDone)
        {
            FEngSetCurrentButton(GetPackageName(), pDone->NameHash);
            current = 0;
        }
        else
        {
            tail = static_cast<FEWidget*>(Options.HeadNode.Prev);
            if (current != tail)
            {
                int maximum = static_cast<int>(iIndexToAdd - 1u);
                do
                {
                    current = current->GetNext();
                    int index = static_cast<int>(iLastSelectedIndex + 1u);
                    iLastSelectedIndex = maximum < index ? maximum : index;
                } while (current && !current->IsEnabled() && current != tail);
            }
            unsigned int limit = GetWidgetIndex(view);
            limit += iMaxWidgetsOnScreen;
            if (GetWidgetIndex(current) >= limit) view = view->GetNext();
        }
    }
    else
    {
        if (!current) current = static_cast<FEWidget*>(Options.HeadNode.Prev);
        else
        {
            FEWidget* head = Options.GetHead();
            if (current != head)
            {
                do
                {
                    current = static_cast<FEWidget*>(current->Prev);
                    int index = static_cast<int>(iLastSelectedIndex - 1u);
                    iLastSelectedIndex = index < 1 ? 1 : index;
                } while (current && !current->IsEnabled() && current != head);
            }
            FEWidget* previous = static_cast<FEWidget*>(view->Prev);
            if (current == previous) view = previous;
        }
    }
    if (pViewTop != view) { pViewTop = view; Reposition(); }
    if (pCurrentOption != current)
    {
        SetOption(current);
        if (bHasScrollBar && pCurrentOption)
        {
            unsigned int selected = GetWidgetIndex(pCurrentOption);
            unsigned int top = GetWidgetIndex(pViewTop);
            ScrollBar.Update(iMaxWidgetsOnScreen, iIndexToAdd - 1, top, selected);
        }
    }
}

// PC 005A5A90 | PS2 ScrollWrapped__12UIWidgetMenu10eScrollDir
void UIWidgetMenu::ScrollWrapped(eScrollDir direction)
{
    if (Options.IsEmpty()) return;
    if (bViewNeedsSync) { SyncViewToSelection(); return; }
    FEWidget* view = pViewTop;
    FEWidget* current = pCurrentOption;
    if (direction == eSD_NEXT)
    {
        do
        {
            FEWidget* tail = static_cast<FEWidget*>(Options.HeadNode.Prev);
            if (current && (current != tail || pDone))
            {
                if (current == tail && pDone)
                {
                    FEngSetCurrentButton(GetPackageName(), pDone->NameHash);
                    current = 0;
                    break;
                }
                current = current->GetNext();
                ++iLastSelectedIndex;
                if (iLastSelectedIndex > iIndexToAdd - 1u) iLastSelectedIndex = 1;
            }
            else
            {
                current = Options.GetHead();
                view = current;
            }
        } while (current && !current->IsEnabled());
        unsigned int selected = GetWidgetIndex(current);
        unsigned int top = GetWidgetIndex(view);
        unsigned int visible = iMaxWidgetsOnScreen;
        if (selected >= top + visible)
        {
            do { view = view->GetNext(); }
            while (selected >= GetWidgetIndex(view) + visible);
        }
    }
    else
    {
        do
        {
            FEWidget* head = Options.GetHead();
            if (current && (current != head || pDone))
            {
                if (current == head && pDone)
                {
                    FEngSetCurrentButton(GetPackageName(), pDone->NameHash);
                    current = 0;
                    break;
                }
                current = static_cast<FEWidget*>(current->Prev);
                --iLastSelectedIndex;
                if (iLastSelectedIndex < 1u) iLastSelectedIndex = iIndexToAdd - 1u;
            }
            else
            {
                current = static_cast<FEWidget*>(Options.HeadNode.Prev);
                int index = static_cast<int>(iIndexToAdd - iMaxWidgetsOnScreen - 1u);
                if (index < 0) index = 0;
                view = static_cast<FEWidget*>(Options.GetNode(index));
            }
        } while (current && !current->IsEnabled());
        if (iIndexToAdd - 1u > iMaxWidgetsOnScreen)
        {
            FEWidget* previous = static_cast<FEWidget*>(pViewTop->Prev);
            if (current == previous) view = previous;
        }
    }
    if (pViewTop != view) { pViewTop = view; Reposition(); }
    if (pCurrentOption != current)
    {
        SetOption(current);
        if (bHasScrollBar && pCurrentOption)
        {
            unsigned int selected = GetWidgetIndex(pCurrentOption);
            unsigned int top = GetWidgetIndex(pViewTop);
            ScrollBar.Update(iMaxWidgetsOnScreen, iIndexToAdd - 1, top, selected);
        }
    }
}

// PC 005A5D40 | PS2 ScrollView__12UIWidgetMenui
void UIWidgetMenu::ScrollView(int direction)
{
    if (Options.IsEmpty() || iIndexToAdd < iMaxWidgetsOnScreen) return;
    FEWidget* oldView = pViewTop;
    if (direction >= 1)
    {
        unsigned int limit = iIndexToAdd - iMaxWidgetsOnScreen;
        do
        {
            FEWidget* view = pViewTop;
            if (GetWidgetIndex(view) >= limit) break;
            pViewTop = view->GetNext();
            --direction;
        } while (direction >= 1);
    }
    if (direction <= -1)
    {
        FEWidget* head = Options.GetHead();
        do
        {
            if (pViewTop == head) break;
            pViewTop = static_cast<FEWidget*>(pViewTop->Prev);
            ++direction;
        } while (direction <= -1);
    }
    FEWidget* view = pViewTop;
    if (oldView != view)
    {
        unsigned int selected = GetWidgetIndex(pCurrentOption);
        unsigned int top = GetWidgetIndex(view);
        bViewNeedsSync = selected < top || selected >= top + iMaxWidgetsOnScreen;
        Reposition();
    }
}

// PC 005A5E40 | PS2 PageUp__12UIWidgetMenu
void UIWidgetMenu::PageUp()
{ for (unsigned int i = 0; i < iMaxWidgetsOnScreen; ++i) ScrollView(-1); }

// PC 005A5E70 | PS2 PageDown__12UIWidgetMenu
void UIWidgetMenu::PageDown()
{ for (unsigned int i = 0; i < iMaxWidgetsOnScreen; ++i) ScrollView(1); }

// PC 005A5EA0 | PS2 SetInitialOption__12UIWidgetMenui
void UIWidgetMenu::SetInitialOption(int number)
{
    if (!Options.IsEmpty() && !bCurrentOptionSet)
    {
        FEWidget* option = number ? static_cast<FEWidget*>(Options.GetNode(number - 1)) : 0;
        if (number && option && option != Options.EndOfList() && option->IsEnabled())
        {
            SetOption(option);
            iLastSelectedIndex = number;
            bCurrentOptionSet = true;
        }
        else if (!number && pDone)
        {
            if (pCurrentOption)
            {
                pCurrentOption->UnsetFocus();
                pCurrentOption = 0;
            }
            FEngSetCurrentButton(GetPackageName(), pDone->NameHash);
        }
        else
        {
            option = Options.GetHead();
            iLastSelectedIndex = 1;
            while (option && !option->IsEnabled() && option != Options.EndOfList())
            {
                option = option->GetNext();
                ++iLastSelectedIndex;
            }
            if (option)
            {
                SetOption(option);
                bCurrentOptionSet = true;
            }
        }
        SyncViewToSelection();
    }
    if (bHasScrollBar)
    {
        unsigned int selected = GetWidgetIndex(pCurrentOption);
        unsigned int top = GetWidgetIndex(pViewTop);
        ScrollBar.Update(iMaxWidgetsOnScreen, iIndexToAdd - 1, top, selected);
    }
}

extern Timer KBCreationTimer;
// Original g_KBDelaySeconds is defined once by the online menu owner.
extern float g_KBDelaySeconds;

// PC005882B0. Real widget prefix and original list iteration; no size inference.
FEWidget* UIWidgetMenu::FindWidgetAtPC(float x,float y)
{
    for(FEWidget* widget=Options.GetHead();widget!=Options.EndOfList();widget=widget->GetNext()) {
        if(!widget->IsHidden()) {
            bVector2 top_left,size;
            widget->GetTopLeft(top_left);
            widget->GetSize(size);
            if(FEngTestForIntersection(x,y,top_left,size))return widget;
        }
    }
    return 0;
}

// PC005A8DB0.
void UIWidgetMenu::UpdateMousePC()
{
    float x,y,center_x,center_y;
    FEngGetMousePositionPC(x,y);
    FEngGetCenter(FEngFindObject(GetPackageName(),0x78B4E2A9u),center_x,center_y);
    x=static_cast<float>(static_cast<float>(x)-center_x);
    unsigned char pressed=pcFrontendMouse.GetPrimaryPressed();
    y=static_cast<float>(static_cast<float>(y)-center_y);
    if(pressed) {
        FEWidget* widget=FindWidgetAtPC(x,y);
        if(widget && widget->IsEnabled()) {
            if(pCurrentOption && widget==pCurrentOption)
                pCurrentOption->CheckMouse(GetPackageName(),x,y);
            else SetOption(widget);
            return;
        }
        if(bAllowScroll && FEngTestForIntersection(x,y,pDone))
            cFEng::Get()->QueueGameMessage(0x406415E3u,GetPackageName(),0xFFu);
        return;
    }
    if(pcFrontendMouse.GetWheelDelta()) {
        // Native reloads the same signed integer into x87 before comparing.
        int wheel=pcFrontendMouse.GetWheelDelta();
        if(wheel>0)ScrollView(-1);
        else if(wheel<0)ScrollView(1);
        return;
    }
    if(pcFrontendMouse.GetDeltaX() || pcFrontendMouse.GetDeltaY()) {
        if(!FindWidgetAtPC(x,y) && FEngTestForIntersection(x,y,pDone) && bAllowScroll) {
            if(pCurrentOption) {
                pCurrentOption->UnsetFocus();
                pCurrentOption=0;
            }
            FEngSetCurrentButton(GetPackageName(),pDone->NameHash);
        }
    }
}

// PC005A8F60.
void UIWidgetMenu::UpdateMouseScrollPC()
{
    ScrollBar.UpdateMouse();
    int direction=ScrollBar.pcScrollDirection;
    if(direction==10001) {
        unsigned int selected=GetWidgetIndex(pCurrentOption);
        unsigned int top=GetWidgetIndex(pViewTop);
        ScrollBar.Update(static_cast<int>(iMaxWidgetsOnScreen),static_cast<int>(iIndexToAdd-1u),static_cast<int>(top),static_cast<int>(selected));
    } else if(direction==10000)PageDown();
    else if(direction==-10000)PageUp();
    else ScrollView(direction);
}

// PC005A96C0.
void UIWidgetMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    switch(message) {
    case 0x72619778u:
        if(bAllowScroll) {
            if(bScrollWrapped)ScrollWrapped(static_cast<eScrollDir>(-1));
            else Scroll(static_cast<eScrollDir>(-1));
        }
        return;
    case 0x911C0A4Bu:
        if(bAllowScroll) {
            if(bScrollWrapped)ScrollWrapped(static_cast<eScrollDir>(1));
            else Scroll(static_cast<eScrollDir>(1));
        }
        return;
    case 0x35F8620Bu:
        if(pCurrentOption && pCurrentOption->IsEnabled())SetOption(pCurrentOption);
        return;
    case 0x81017864u: {
        unsigned int elapsed_bits=static_cast<unsigned int>(RealTimer.GetPackedTime())-
            static_cast<unsigned int>(KBCreationTimer.GetPackedTime());
        float elapsed=static_cast<float>(static_cast<int>(elapsed_bits))*0.00025f;
        // Native only rejects ordered-less; NaN delay continues.
        if(elapsed<g_KBDelaySeconds)return;
        FEInputWidget* input=GetCurrentInputWidget();
        input->SetInputText("");
        FEngBeginTextInput(input->GetDataObject()->NameHash,input->GetEditMode(),input->GetInputText(),input->GetTitle(),input->GetMaxInputLength());
        bAllowScroll=false;
        return;
    }
    case 0x0C407210u:
    case 0x911AB364u:
        StorePrevNotification(message,object,param1,param2);
        if(bAllowScroll && pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),message);
        return;
    case 0x9120409Eu:
    case 0xB5971BF1u:
        if(bAllowScroll && pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),message);
        return;
    case 0x92B703B5u:RefreshWidgets();return;
    case 0xAF0BBD92u:ClearWidgets();Setup();return;
    case 0x9803F6E2u:UpdateMousePC();return;
    case 0xC98356BAu:UpdateMouseScrollPC();return;
    case 0xDA5B8712u: {
        KBCreationTimer=RealTimer;
        FEInputWidget* input=GetCurrentInputWidget();
        input->SetInputText(FEngGetEditedString());
        if(pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),0xDA5B8712u);
        input->Draw();
        bAllowScroll=true;
        return;
    }
    case 0xC9D30688u:bAllowScroll=true;return;
    default:return;
    }
}
