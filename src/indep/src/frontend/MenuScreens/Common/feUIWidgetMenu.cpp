#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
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

#pragma optimize("s", on)
UIWidgetMenu::UIWidgetMenu(ScreenConstructorData* data)
: MenuScreen(data), pCurrentOption(0), pViewTop(0), pTitleMaster(0),
  pDataMaster(0), pPrevButtonObj(0), pDone(0),
  ScrollBar(GetPackageName(), "scrollbar", true, false, false),
  pTitleName("OPTION_NAME_"), pDataName("OPTION_DATA_"), pDataImageName("OPTION_IMAGE_"),
  pBackingName("OPTION_BACKING_"), pLeftArrowName("LEFT_ARROW_"), pRightArrowName("RIGHT_ARROW_"),
  pSliderName("SLIDER_"),
  vWidgetStartPos(0.0f,0.0f), vLastWidgetPos(0.0f,0.0f), vWidgetSize(0.0f,0.0f),
  vMaxTitleSize(175.0f,24.0f), vMaxDataSize(175.0f,24.0f), vDataPos(0.0f,0.0f),
  vWidgetSpacing(4.0f,0.0f), iIndexToAdd(1), iLastSelectedIndex(1),
  iMaxWidgetsOnScreen(7), iPrevButtonMessage(0), iPrevParam1(0), iPrevParam2(0),
  bScrollWrapped(true), bCurrentOptionSet(false), bHasScrollBar(true), bViewNeedsSync(false), bAllowScroll(true)
{
    pTitleMaster = FEngFindObject(GetPackageName(), FE_KEY_TITLE_MASTER);
    pDataMaster = FEngFindObject(GetPackageName(), FE_KEY_DATA_MASTER);
    pCursor = FEngFindObject(GetPackageName(), FE_KEY_SCROLLER_PARENT_ITEM);
    pDoneText = FEngFindString(GetPackageName(), FE_KEY_DONE_LABEL);
    pDone = FEngFindObject(GetPackageName(), FE_KEY_DONE_BUTTON);
    if (pTitleMaster && pDataMaster)
    {
        SetInitialPositions();
        mPlaySound = false;
    }
}
#pragma optimize("", on)

eMenuSoundTriggers UIWidgetMenu::NotifySoundMessage(unsigned int message, eMenuSoundTriggers maybe)
{
    if ((message == FE_SOUND_LEFT || message == FE_SOUND_RIGHT) && pCurrentOption && !pCurrentOption->MovedLastUpdate())
        return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

void UIWidgetMenu::StorePrevNotification(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    iPrevButtonMessage = message;
    pPrevButtonObj = object;
    iPrevParam1 = param1;
    iPrevParam2 = param2;
}

FEWidget* UIWidgetMenu::GetWidget(unsigned int id)
{ return id ? static_cast<FEWidget*>(Options.GetNode(id - 1)) : 0; }

FEString* UIWidgetMenu::GetCurrentFEString(const char* string_name)
{
    char format[32], objectName[32];
    bStrCat(format, string_name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    return FEngFindString(package, FEHashUpper(objectName));
}

FEObject* UIWidgetMenu::GetCurrentFEObject(const char* name)
{
    char format[32], objectName[32];
    bStrCat(format, name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    return FEngFindObject(package, FEHashUpper(objectName));
}

FEImage* UIWidgetMenu::GetCurrentFEImage(const char* img_name)
{
    char format[32], objectName[32];
    bStrCat(format, img_name, "%d");
    FEngSNPrintf(objectName, 32, format, iIndexToAdd);
    const char* package = GetPackageName();
    FEImage* image = FEngFindImage(package, FEHashUpper(objectName));
    if (!image)
    {
        package = GetPackageName();
        image = FEngFindImage(package, FEngHashString("%s0", img_name));
    }
    return image;
}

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

void UIWidgetMenu::IncrementStartPos()
{ vLastWidgetPos.y = vLastWidgetPos.y + (vWidgetSpacing.y + vWidgetSize.y); vDataPos.y = vLastWidgetPos.y; }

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

void UIWidgetMenu::RefreshWidgets()
{
    for (FEWidget* option = Options.GetHead(); option != Options.EndOfList(); option = option->GetNext()) option->Draw();
}

unsigned int UIWidgetMenu::GetWidgetIndex(FEWidget* opt)
{
    unsigned int index = 1;
    for (FEWidget* current = Options.GetHead(); current != Options.EndOfList(); current = current->GetNext(), ++index)
        if (opt == current) return index;
    return 0;
}

void UIWidgetMenu::UpdateCursorPos()
{
    FEObject* cursor = pCursor;
    if (!cursor) return;
    FEWidget* current = pCurrentOption;
    if (current) {
        unsigned int pos=1u-GetWidgetIndex(pViewTop);
        pos+=GetWidgetIndex(current);
        if (pos && pos<=iMaxWidgetsOnScreen) FEngSetScript(pCursor,FEngHashString("POS%d",pos),true);
        else FEngSetScript(cursor,FE_KEY_HIDE,true);
    } else FEngSetScript(cursor,FE_KEY_HIDE,true);
}

void UIWidgetMenu::SetOption(FEWidget* opt)
{
    if (pCurrentOption != opt && pCurrentOption) pCurrentOption->UnsetFocus();
    pCurrentOption = opt;
    if (opt) opt->SetFocus(GetPackageName());
    UpdateCursorPos();
}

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

void UIWidgetMenu::PageUp()
{ for (unsigned int i = 0; i < iMaxWidgetsOnScreen; ++i) ScrollView(-1); }

void UIWidgetMenu::PageDown()
{ for (unsigned int i = 0; i < iMaxWidgetsOnScreen; ++i) ScrollView(1); }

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

extern float g_KBDelaySeconds;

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

void UIWidgetMenu::UpdateMousePC()
{
    float x,y,center_x,center_y;
    FEngGetMousePositionPC(x,y);
    FEngGetCenter(FEngFindObject(GetPackageName(),FE_KEY_WIDGET_CENTER),center_x,center_y);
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
            cFEng::Get()->QueueGameMessage(FE_MSG_PAD_ACCEPT,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
        return;
    }
    if(pcFrontendMouse.GetWheelDelta()) {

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

void UIWidgetMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    switch(message) {
    case FE_KEY_PAD_UP:
        if(bAllowScroll) {
            if(bScrollWrapped)ScrollWrapped(static_cast<eScrollDir>(-1));
            else Scroll(static_cast<eScrollDir>(-1));
        }
        return;
    case FE_KEY_PAD_DOWN:
        if(bAllowScroll) {
            if(bScrollWrapped)ScrollWrapped(static_cast<eScrollDir>(1));
            else Scroll(static_cast<eScrollDir>(1));
        }
        return;
    case FE_KEY_INIT_COMPLETE:
        if(pCurrentOption && pCurrentOption->IsEnabled())SetOption(pCurrentOption);
        return;
    case FE_MSG_WIDGET_UPDATE: {
        unsigned int elapsed_bits=static_cast<unsigned int>(RealTimer.GetPackedTime())-
            static_cast<unsigned int>(KBCreationTimer.GetPackedTime());
        float elapsed=static_cast<float>(static_cast<int>(elapsed_bits))*0.00025f;

        if(elapsed<g_KBDelaySeconds)return;
        FEInputWidget* input=GetCurrentInputWidget();
        input->SetInputText("");
        FEngBeginTextInput(input->GetDataObject()->NameHash,input->GetEditMode(),input->GetInputText(),input->GetTitle(),input->GetMaxInputLength());
        bAllowScroll=false;
        return;
    }
    case FE_KEY_BUTTON_PRESSED:
    case FE_KEY_PAD_BACK:
        StorePrevNotification(message,object,param1,param2);
        if(bAllowScroll && pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),message);
        return;
    case FE_MSG_PAD_LEFT:
    case FE_MSG_PAD_RIGHT:
        if(bAllowScroll && pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),message);
        return;
    case FE_MSG_FEMSG_REFRESH_WIDGETS:RefreshWidgets();return;
    case FE_MSG_REFRESH_WIDGET_MENU:ClearWidgets();Setup();return;
    case FE_KEY_UPDATE_MOUSE_SELECTION:UpdateMousePC();return;
    case FE_KEY_INPUT_NOTIFICATION:UpdateMouseScrollPC();return;
    case FE_KEY_CONFIRM_TEXT_ENTRY: {
        KBCreationTimer=RealTimer;
        FEInputWidget* input=GetCurrentInputWidget();
        input->SetInputText(FEngGetEditedString());
        if(pCurrentOption && pCurrentOption->IsEnabled())
            pCurrentOption->Act(GetPackageName(),FE_KEY_CONFIRM_TEXT_ENTRY);
        input->Draw();
        bAllowScroll=true;
        return;
    }
    case FE_KEY_CANCEL_TEXT_ENTRY:bAllowScroll=true;return;
    default:return;
    }
}
