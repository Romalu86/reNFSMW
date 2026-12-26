#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include <C99Format.h>
#include "../../../../../pc/src/Input/PCMouseInput.hpp"
#include <cstdio>
#include <cmath>
#include "../../FEngFont.hpp"
#include "FEMenuScreen.hpp"
#include "../../../misc/BuildRegion.hpp"
#include <cstring>
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../../feng/FEList.h"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../Common/feWidget.hpp"
static bVector2 WidgetVector(float x, float y)
{
    const bVector2 result(x, y);
    return result;
}
FEWidget::FEWidget(FEObject* backing, bool enabled, bool hidden)
{
    vTopLeft.x = 0.0f; vTopLeft.y = 0.0f;
    vSize.x = 0.0f; vSize.y = 0.0f;
    vBackingOffset.x = -276.0f; vBackingOffset.y = -10.0f;
    pBacking = backing;
    bEnabled = enabled; bHidden = hidden; bMovedLastUpdate = false;
}


FEButtonWidget::FEButtonWidget(bool enabled)
: FEWidget(0, enabled, false), pTitle(0)
{
    vMaxTitleSize.x = 0.0f; vMaxTitleSize.y = 0.0f;
}


FEStatWidget::FEStatWidget(bool enabled)
: FEWidget(0, enabled, false), pTitle(0), pData(0) {
    vMaxTitleSize.x = 0.0f;
    vMaxTitleSize.y = 0.0f;
    vMaxDataSize.x = 0.0f;
    vMaxDataSize.y = 0.0f;
    vDataPos.x = 0.0f;
    vDataPos.y = 0.0f;
}


FEToggleWidget::FEToggleWidget(bool enabled)
: FEStatWidget(enabled), pLeftImage(0), pRightImage(0), EnableScript(FE_KEY_UNHIGHLIGHT), DisableScript(FE_KEY_DISABLE) {}


#pragma inline_depth(0)
FEToggleImageWidget::FEToggleImageWidget(bool enabled)
: FEToggleWidget(enabled), pDataImage(0) {}
#pragma inline_depth()


void FEButtonWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{ if (FEngTestForIntersection(mouse_x, mouse_y, GetTitleObject())) Act(parent_pkg, FE_KEY_BUTTON_PRESSED); }


void FEButtonWidget::Position()
{
    unsigned int alignment = GetTitleObject()->Format;
    if (alignment & 1)
        FEngSetCenter(GetTitleObject(), GetTopLeftX(), GetMaxTitleHeight() * 0.5f + GetTopLeftY());
    else if (alignment & 2)
        FEngSetCenter(GetTitleObject(), GetMaxTitleWidth() + GetTopLeftX(), GetMaxTitleHeight() * 0.5f + GetTopLeftY());
    else
        FEngSetCenter(GetTitleObject(), GetMaxTitleWidth() * 0.5f + GetTopLeftX(), GetMaxTitleHeight() * 0.5f + GetTopLeftY());
    if (GetBacking()) FEngSetTopLeft(GetBacking(), GetTopLeftX()-GetBackingOffsetX(), GetTopLeftY()-GetBackingOffsetY());
}



void FEButtonWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FEButtonWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


void FEStatWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FEStatWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


void FEToggleWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FEToggleWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


void FEToggleImageWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    if (GetBacking()) FEngSetVisible(GetBacking());
    FEngSetVisible(GetDataImage());
}


void FEToggleImageWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    if (GetBacking()) FEngSetInvisible(GetBacking());
    FEngSetInvisible(GetDataImage());
}


void FEButtonWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), FE_KEY_HIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_HIGHLIGHT, true);
}


void FEButtonWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FEStatWidget::SetPosX(float x)
{
    float offset = vDataPos.x - GetTopLeftX();
    SetTopLeftX(x);
    vDataPos.x = offset + x;
    if (GetBacking()) {
        FEObject* backing = GetBacking();
        float backingOffset = GetBackingOffsetX();
        float oldX, oldY;
        FEngGetTopLeft(backing, oldX, oldY);
        FEngSetTopLeft(backing, x-backingOffset, oldY);
    }
}


void FEStatWidget::SetPosY(float y)
{
    float offset = vDataPos.y - GetTopLeftY();
    SetTopLeftY(y);
    vDataPos.y = offset + y;
    if (GetBacking()) {
        FEObject* backing = GetBacking();
        float backingOffset = GetBackingOffsetY();
        float oldX, oldY;
        FEngGetTopLeft(backing, oldX, oldY);
        FEngSetTopLeft(backing, oldX, y-backingOffset);
    }
}


void FEToggleWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{}


void FEToggleWidget::BlinkArrows(unsigned int data)
{}


void FEToggleWidget::SetScript(unsigned int script)
{
    FEngSetScript(GetTitleObject(), script, true);
    FEngSetScript(GetDataObject(), script, true);
    FEngSetScript(GetLeftImage(), script, true);
    FEngSetScript(GetRightImage(), script, true);
    if (GetBacking()) FEngSetScript(GetBacking(), script, true);
}


void FEToggleWidget::SetFocus(const char* parent_pkg)
{ FEngSetCurrentButton(parent_pkg, GetTitleObject()); SetScript(FE_KEY_HIGHLIGHT); }


void FEToggleWidget::UnsetFocus()
{ SetScript(FE_KEY_UNHIGHLIGHT); }


void FEToggleWidget::Position()
{
    FEStatWidget::Position();
    {
        float leftWidth, leftHeight;
        FEngGetSize(GetLeftImage(), leftWidth, leftHeight);
    }
    {
        float rightWidth, rightHeight;
        FEngGetSize(GetRightImage(), rightWidth, rightHeight);
    }
    FEngSetCenter(GetLeftImage(), GetDataPosX(), GetMaxTitleHeight()*0.5f+GetDataPosY());
    FEngSetCenter(GetRightImage(), GetMaxDataWidth()+GetDataPosX(), GetMaxTitleHeight()*0.5f+GetDataPosY());
}


void FEToggleWidget::Enable()
{ SetDisableScript(FEHashUpper("NORMAL")); FEWidget::Enable(); SetScript(EnableScript); }


void FEToggleWidget::Disable()
{ SetDisableScript(FEHashUpper("GREY")); FEWidget::Disable(); SetScript(DisableScript); }


void FEToggleImageWidget::Enable()
{ FEToggleWidget::Enable(); FEngSetScript(pDataImage, FE_KEY_UNHIGHLIGHT, true); }


void FEToggleImageWidget::Disable()
{ FEToggleWidget::Disable(); FEngSetScript(pDataImage, FE_KEY_DISABLE, true); }


void FEToggleImageWidget::SetFocus(const char* parent_pkg)
{ FEngSetCurrentButton(parent_pkg, GetTitleObject()); SetScript(FE_KEY_HIGHLIGHT); FEngSetScript(pDataImage, FE_KEY_HIGHLIGHT, true); }


void FEToggleImageWidget::UnsetFocus()
{ SetScript(FE_KEY_UNHIGHLIGHT); FEngSetScript(pDataImage, FE_KEY_UNHIGHLIGHT, true); }


void FEToggleImageWidget::Position()
{
    float imageWidth, imageHeight;
    FEngGetSize(GetDataImage(), imageWidth, imageHeight);
    FEngSetTopLeft(GetTitleObject(), GetTopLeftX(), imageHeight*0.5f+GetTopLeftY());
    float dataX = GetDataPosX(), dataWidth = GetMaxDataWidth();
    FEImage* image = GetDataImage();
    float x, y;
    FEngGetCenter(image, x, y);
    FEngSetCenter(image, dataWidth*0.5f+dataX, y);
    image = GetDataImage();
    float dataY = GetDataPosY();
    FEngGetTopLeft(image, x, y);
    FEngSetTopLeft(image, x, dataY);
    dataX = GetDataPosX();
    dataWidth = GetMaxDataWidth();
    FEString* text = GetDataObject();
    FEngGetCenter(text, x, y);
    FEngSetCenter(text, dataWidth*0.5f+dataX, y);
    dataY = GetDataPosY();
    text = GetDataObject();
    FEngGetTopLeft(text, x, y);
    FEngSetTopLeft(text, x, dataY+imageHeight+1.0f);
    float center = GetMaxDataWidth()*0.5f+GetDataPosX();
    float rightWidth, rightHeight;
    FEngGetSize(GetRightImage(), rightWidth, rightHeight);
    FEngSetTopLeft(GetLeftImage(), center-(GetMaxDataWidth()*0.5f+rightWidth), GetDataPosY());
    FEngSetTopLeft(GetRightImage(), GetMaxDataWidth()*0.5f+center, GetDataPosY());
    if (GetBacking()) FEngSetTopLeft(GetBacking(), GetTopLeftX()-GetBackingOffsetX(), GetTopLeftY()-GetBackingOffsetY());
}


void FESliderWidget::Position()
{
    unsigned int alignment = GetTitleObject()->Format;
    float y = GetMaxTitleHeight()*0.5f+GetTopLeftY();
    float x;
    if (alignment & 1) x = GetTopLeftX();
    else if (alignment & 2) x = GetMaxTitleWidth()+GetTopLeftX();
    else x = GetMaxTitleWidth()*0.5f+GetTopLeftX();
    FEngSetCenter(GetTitleObject(), x, y);
    float dataX = GetDataPosX(), dataWidth = GetMaxDataWidth(), dataY = GetDataPosY();
    float baseWidth = Slider.GetBaseWidth();
    Slider.SetPos(dataWidth*0.5f+dataX-baseWidth*0.5f, dataY+fVertOffset);
    Slider.Draw();
    float leftWidth, leftHeight, rightWidth, rightHeight;
    FEngGetSize(GetLeftImage(), leftWidth, leftHeight);
    FEngGetSize(GetRightImage(), rightWidth, rightHeight);
    FEngSetCenter(GetLeftImage(), GetDataPosX(), GetMaxTitleHeight()*0.5f+GetDataPosY());
    FEngSetCenter(GetRightImage(), GetDataPosX()+GetMaxDataWidth(), GetMaxTitleHeight()*0.5f+GetDataPosY());
    if (GetBacking()) FEngSetTopLeft(GetBacking(), GetTopLeftX()-GetBackingOffsetX(), GetTopLeftY()-GetBackingOffsetY());
}


void FESliderWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    ToggleSlider(true);
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FESliderWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    ToggleSlider(false);
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


void FESliderWidget::Enable()
{ FEWidget::Enable(); }


void FESliderWidget::Disable()
{ FEToggleWidget::Disable(); }


void FESliderWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), FE_KEY_HIGHLIGHT, true);
    Slider.Highlight();
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_HIGHLIGHT, true);
}


void FESliderWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    Slider.UnHighlight();
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FESliderWidget::UpdateSlider(unsigned int msg)
{
    if (Slider.Update(msg)) { BlinkArrows(msg); bMovedLastUpdate = true; }
    else bMovedLastUpdate = false;
}

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};
extern eLanguages CurrentLanguage;


FEInputWidget::FEInputWidget(unsigned int max_input_length, const char* init_text, unsigned int edit_mode, bool enabled)
: FEStatWidget(enabled), MaxInputLength(max_input_length), EditMode(edit_mode)
{
    std::memset(Title, 0, sizeof(Title));
    std::memset(InputText, 0, sizeof(InputText));
    if (init_text) bStrNCpy(InputText, init_text, 155);
}


void FEInputWidget::Act(const char* parent_pkg, unsigned int data)
{ if (data == FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueueGameMessage(FE_MSG_WIDGET_UPDATE, parent_pkg, FE_MSG_ALL_PLAYERS); }


void FEInputWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{
    bVector2 topLeft, size;
    GetTopLeft(topLeft);
    GetSize(size);
    if (FEngTestForIntersection(mouse_x, mouse_y, topLeft, size)) Act(parent_pkg, FE_KEY_BUTTON_PRESSED);
}


void FEInputWidget::SetInputFocus()
{}


void FEInputWidget::SetTitle(const char* text)
{ bStrNCpy(Title, text, 155); }


FEDateWidget::FEDateWidget(bool enabled)
: FEStatWidget(enabled) {}


void FEDateWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{
    bVector2 topLeft, bottomRight;
    GetTopLeft(topLeft);
    FEngGetBottomRight(GetDataObject(), bottomRight.x, bottomRight.y);
    bottomRight.x -= topLeft.x;
    bottomRight.y -= topLeft.y;
    if (FEngTestForIntersection(mouse_x, mouse_y, topLeft, bottomRight)) Act(parent_pkg, FE_KEY_BUTTON_PRESSED);
}


void FEDateWidget::Draw()
{
    if (CurrentLanguage == eLANGUAGE_ENGLISH && !BuildRegion::IsEurope())
        FEPrintf(GetDataObject(), "%d/%d/%d", mDay, mMonth, mYear);
    else
        FEPrintf(GetDataObject(), "%02d/%02d/%02d", mDay, mMonth, mYear);
}


void FEInputWidget::Enable()
{
    FEWidget::Enable();
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_UNHIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FEInputWidget::Disable()
{
    FEWidget::Disable();
    FEngSetScript(GetTitleObject(), FE_KEY_DISABLE, true);
    FEngSetScript(GetDataObject(), FE_KEY_DISABLE, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_DISABLE, true);
}


void FEInputWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), FE_KEY_HIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_HIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_HIGHLIGHT, true);
}


void FEInputWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_UNHIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FEInputWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FEInputWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


void FEDateWidget::Enable()
{
    FEWidget::Enable();
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_UNHIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FEDateWidget::Disable()
{
    FEWidget::Disable();
    FEngSetScript(GetTitleObject(), FE_KEY_DISABLE, true);
    FEngSetScript(GetDataObject(), FE_KEY_DISABLE, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_DISABLE, true);
}


void FEDateWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), FE_KEY_HIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_HIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_HIGHLIGHT, true);
}


void FEDateWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(GetDataObject(), FE_KEY_UNHIGHLIGHT, true);
    if (GetBacking()) FEngSetScript(GetBacking(), FE_KEY_UNHIGHLIGHT, true);
}


void FEDateWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}


void FEDateWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}


FEScrollBar::FEScrollBar(const char* parent_pkg, const char* name, bool vertical, bool resize, bool arrows_only)
: bVertical(vertical), bResizeHandle(resize), bHandleGrabbed(false),
  bArrowsOnly(arrows_only), bVisible(false),
  vGrabbedPos(0.0f,0.0f),
  vCurPos(0.0f,0.0f),
  vGrabOffset(0.0f,0.0f),
  vBackingPos(0.0f,0.0f),
  vBackingSize(0.0f,0.0f),
  vHandleMinSize(0.0f,0.0f),
  ScrollTime(), pBacking(0), pHandle(0), pFirstArrow(0),
  pSecondArrow(0), pFirstBackingEnd(0), pSecondBackingEnd(0)
{
    if (!name) return;
    char objectName[32];
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing");
    pBacking = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Handle");
    pHandle = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Arrow_1");
    pFirstArrow = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Arrow_2");
    pSecondArrow = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing_End_1");
    pFirstBackingEnd = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing_End_2");
    pSecondBackingEnd = FEngFindObject(parent_pkg, FEHashUpper(objectName));
    FEngGetTopLeft(pBacking, vBackingPos.x, vBackingPos.y);
    FEngGetSize(pBacking, vBackingSize.x, vBackingSize.y);
    if (bResizeHandle)
    {
        if (bVertical)
            vHandleMinSize.x = vHandleMinSize.y = vBackingSize.x;
        else
            vHandleMinSize.x = vHandleMinSize.y = vBackingSize.y;
    }
    else FEngGetSize(pHandle, vHandleMinSize.x, vHandleMinSize.y);
}


void FEScrollBar::SetPosResized(int num_view_items, int num_list_items, int view_head_index)
{
    float visibleCount = static_cast<float>(num_view_items);
    float totalCount = static_cast<float>(num_list_items);
    FEObject* handle = pHandle;
    if (bVertical)
    {
        float height = visibleCount / totalCount * vBackingSize.y;
        float width, oldHeight;
        FEngGetSize(handle, width, oldHeight);
        FEngSetSize(handle, width, height);
        float count = totalCount - visibleCount;
        float step = (vBackingSize.y - height) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(view_head_index) - 1.0f) * step + vBackingPos.y;
        vCurPos.y = position;
        if (!bHandleGrabbed)
        {
            handle = pHandle;
            float x, y;
            FEngGetTopLeft(handle, x, y);
            FEngSetTopLeft(handle, x, position);
        }
    }
    else
    {
        float width = visibleCount / totalCount * vBackingSize.x;
        float oldWidth, height;
        FEngGetSize(handle, oldWidth, height);
        FEngSetSize(handle, width, height);
        float count = totalCount - visibleCount;
        float step = (vBackingSize.x - width) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(view_head_index) - 1.0f) * step + vBackingPos.x;
        vCurPos.x = position;
        if (!bHandleGrabbed)
        {
            handle = pHandle;
            float x, y;
            FEngGetTopLeft(handle, x, y);
            FEngSetTopLeft(handle, position, y);
        }
    }
}


void FEScrollBar::SetPosNonResized(int num_view_items, int num_list_items, int view_head_index)
{
    if (bVertical)
    {
        float count = static_cast<float>(num_list_items) - static_cast<float>(num_view_items);
        float step = (vBackingSize.y - vHandleMinSize.y) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(view_head_index) - 1.0f) * step + vBackingPos.y;
        vCurPos.y = position;
        if (!bHandleGrabbed)
        {
            FEObject* handle = pHandle;
            float x, y;
            FEngGetTopLeft(handle, x, y);
            FEngSetTopLeft(handle, x, position);
        }
    }
    else
    {
        float count = static_cast<float>(num_list_items) - static_cast<float>(num_view_items);
        float step = (vBackingSize.x - vHandleMinSize.x) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(view_head_index) - 1.0f) * step + vBackingPos.x - vHandleMinSize.x * 0.5f;
        vCurPos.x = position;
        if (!bHandleGrabbed)
        {
            FEObject* handle = pHandle;
            float x, y;
            FEngGetTopLeft(handle, x, y);
            FEngSetTopLeft(handle, position, y);
        }
    }
}


void FEScrollBar::SetVisible(FEObject* object)
{ FEngSetVisible(object); FEngSetScript(object, FE_KEY_SHOW, true); }


void FEScrollBar::SetInvisible(FEObject* object)
{ FEngSetInvisible(object); FEngSetScript(object, FE_KEY_HIDE, true); }


void FEScrollBar::SetArrow1Dim(bool dim)
{ FEngSetScript(pFirstArrow, dim ? FE_KEY_DIM : FE_KEY_NORMAL, true); }


void FEScrollBar::SetArrow2Dim(bool dim)
{ FEngSetScript(pSecondArrow, dim ? FE_KEY_DIM : FE_KEY_NORMAL, true); }


void FEScrollBar::SetArrowVisibility(int arrow_num, bool visible)
{
    if (visible)
    {
        if (arrow_num == 1) SetVisible(pFirstArrow);
        else if (arrow_num == 2) SetVisible(pSecondArrow);
    }
    else
    {
        if (arrow_num == 1) SetInvisible(pFirstArrow);
        else if (arrow_num == 2) SetInvisible(pSecondArrow);
    }
}


void FEScrollBar::SetBackingVisibility(bool visible)
{ if (visible) SetVisible(pBacking); else SetInvisible(pBacking); }


CTextScroller::CTextScroller()
: m_pOwner(0), m_pFont(0), m_pScrollBar(0), m_NumAddedLines(0),
  m_pLines(0), m_pRawDataBlock(0), m_TopLine(0),
  m_ScrollDownMsg(FE_KEY_PAD_DOWN), m_ScrollUpMsg(FE_KEY_PAD_UP) {}


CTextScroller::~CTextScroller()
{
    if (m_pRawDataBlock) ::delete[] m_pRawDataBlock;
}

char* GetTranslatedString(int label_hash);
void PackedStringToWideString(unsigned short* wide_string, int wide_string_buffer_size, const char* packed_string);


void CTextScroller::SetTextHash(unsigned int language_hash)
{
    char* text = GetTranslatedString(static_cast<int>(language_hash));
    int TextSize = bStrLen(text) + 1;
    if (TextSize > 0)
    {
        short* wide = ::new (__FILE__, __LINE__) short[TextSize];
        PackedStringToWideString(reinterpret_cast<unsigned short*>(wide), TextSize * 2, text);
        SetText(wide);
        ::delete[] wide;
    }
}


void CTextScroller::WordWrapCountLinesAndChars(short* pTextStart, short* pTextEnd,
                                              int& NumLines, int& NumChars)
{
    NumLines = WordWrapAddLines(pTextStart, pTextEnd, true, &NumChars);
}


#pragma inline_depth(0)
void CTextScroller::SetText(short* pText)
{
    if (m_pFont && pText)
    {
        int NumLines = 0;
        int NumChars = 0;
        m_NumAddedLines = 0;
        m_DataBlockCurPos = 0;
        short* pTextPtr = pText;
        short* pNextCR = FindCR(pTextPtr);
        if (!pNextCR) pNextCR = FindEND(pTextPtr);
        while (*pTextPtr)
        {
            if (pNextCR == pTextPtr)
            {
                ++NumLines;
                ++NumChars;
            }
            else
            {
                int ThisSectionNumLines;
                int ThisSectionNumCharacters;
                WordWrapCountLinesAndChars(pTextPtr, pNextCR, ThisSectionNumLines, ThisSectionNumCharacters);
                NumLines += ThisSectionNumLines;
                NumChars += ThisSectionNumCharacters;
            }
            if (!*pNextCR) break;
            pTextPtr = pNextCR + 1;
            pNextCR = FindCR(pTextPtr);
            if (!pNextCR) pNextCR = FindEND(pTextPtr);
        }
        if (NumLines > 0)
        {
            if (!m_pRawDataBlock)
            {
                m_DataBlockSize = CalculateMemorySize(NumLines, NumChars);
                m_pRawDataBlock = ::new (__FILE__, __LINE__) char[m_DataBlockSize];
            }
            m_pLines = reinterpret_cast<short**>(m_pRawDataBlock);
            m_DataBlockCurPos = static_cast<unsigned int>(NumLines) * 4u;
            pTextPtr = pText;
            pNextCR = FindCR(pTextPtr);
            if (!pNextCR) pNextCR = FindEND(pTextPtr);
            while (pNextCR && *pTextPtr)
            {
                if (pNextCR == pTextPtr) AddLine(0, 0);
                else WordWrapAddLines(pTextPtr, pNextCR, false, 0);
                if (!*pNextCR) break;
                pTextPtr = pNextCR + 1;
                pNextCR = FindCR(pTextPtr);
                if (!pNextCR) pNextCR = FindEND(pTextPtr);
            }
        }
    }
    else m_NumAddedLines = 0;
    m_TopLine = 0;
    UpdateScrollBar();
    Display(m_TopLine);
}
#pragma inline_depth()


void CTextScroller::Initialise(MenuScreen* pOwner, int ViewWidth, int ViewLines, char* pTextDisplayNameTempl, FEngFont* pFont)
{
    m_pOwner = pOwner;
    m_ViewVisibleLines = ViewLines;
    m_ViewWidth = ViewWidth;
    bStrNCpy(m_TextBoxNameTemplate, pTextDisplayNameTempl, 31);
    m_pFont = pFont;
}


#pragma optimize("s", on)
void CTextScroller::Display(int TopLine)
{
    if (!m_pOwner) return;
    for (int i = 0; i < m_ViewVisibleLines; ++i)
    {
        char name[32];
        short empty[2] = {0, 0};
        C99Format::Print(name, sizeof(name), m_TextBoxNameTemplate, i + 1);
        bool hasLine = i + TopLine < m_NumAddedLines;
        const char* package = m_pOwner->GetPackageName();
        FEString* feString = FEngFindString(package, FEHashUpper(name));
        FESetString(feString, hasLine ? m_pLines[i + TopLine] : empty);
        feString->Flags |= FF_DIRTY_UINT;
    }
}
#pragma optimize("", on)


void CTextScroller::AddLine(short* pLine, int Size)
{
    if (m_DataBlockCurPos > m_DataBlockSize - (static_cast<unsigned int>(Size) + 1u) * 2u) return;
    unsigned int bytes = static_cast<unsigned int>(Size) * 2u;
    m_pLines[m_NumAddedLines] = reinterpret_cast<short*>(m_pRawDataBlock + m_DataBlockCurPos);
    std::memcpy(m_pLines[m_NumAddedLines], pLine, bytes);
    m_pLines[m_NumAddedLines][Size] = 0;
    ++m_NumAddedLines;
    m_DataBlockCurPos += bytes + 2u;
}


short* CTextScroller::FindCR(short* pText)
{
    short* result = 0;
    while (*pText && !result)
    {
        if (*pText == 10 || *pText == '^') result = pText;
        ++pText;
    }
    return result;
}


short* CTextScroller::FindEND(short* pText)
{ while (*pText) ++pText; return pText; }


void CTextScroller::Scroll(int direction)
{
    if (m_NumAddedLines > m_ViewVisibleLines)
    {
        int top = m_TopLine + direction;
        if (top < 0) top = 0;
        else if (top + m_ViewVisibleLines >= m_NumAddedLines) top = m_NumAddedLines - m_ViewVisibleLines;
        m_TopLine = top;
        Display(top);
    }
}


void CTextScroller::UpdateScrollBar()
{
    if (m_pScrollBar) m_pScrollBar->Update(GetNumVisibleLines(), GetNumLines(), GetTopLine() + 1, GetTopLine() + 1);
}


int CTextScroller::WordWrapAddLines(short* pTextStart, short* pTextEnd, bool bCountOnly, int* pNumCharsOut)
{
    int lines = 0;
    if (pNumCharsOut) *pNumCharsOut = 0;
    while (pTextStart < pTextEnd)
    {
        int remaining = static_cast<int>(pTextEnd - pTextStart);
        int count = 0;
        float width = 0.0f;
        short previous = 0;
        const short* cursor = pTextStart;
        while (width < static_cast<float>(m_ViewWidth - 16) && cursor < pTextEnd)
        {
            short character = *cursor;
            if (character == 10 || character == '^') break;
            if (FEngFont::IsJoyEventTexture(cursor, 0))
            {
                width += m_pFont->GetJoyEventTextureWidth(cursor);
                const short* next = FEngFont::SkipJoyEventTexture(cursor, 0);
                count += static_cast<int>(next - cursor);
                cursor = next;
                previous = 0;
            }
            else
            {
                width += m_pFont->GetCharacterWidth(character, previous, 0);
                ++count;
                ++cursor;
                previous = *cursor;
            }
        }
        if (count < remaining)
        {
            int space = count - 1;
            while (space > 0 && pTextStart[space] != ' ') --space;
            if (space > 0) count = space + 1;
            if (!bCountOnly) AddLine(pTextStart, count);
            if (pNumCharsOut) *pNumCharsOut += count + 1;
            ++lines;
            pTextStart += count;
        }
        else
        {
            if (!bCountOnly) AddLine(pTextStart, count);
            if (pNumCharsOut) *pNumCharsOut += count + 1;
            return lines + 1;
        }
    }
    return lines;
}


void FEScrollBar::UpdateArrowsMouse()
{
    if (FEngIsPrimaryReleasedOverObjectPC(pFirstArrow))
        pcScrollDirection=eSD_PREV;
    else if (FEngIsPrimaryReleasedOverObjectPC(pSecondArrow))
        pcScrollDirection=eSD_NEXT;
}


void FEScrollBar::UpdateHandleMouse()
{
    float mouse_x,mouse_y;
    FEngGetMousePositionPC(mouse_x,mouse_y);
    long double displacement;
    if (bVertical)
    {
        float desired=static_cast<float>(static_cast<long double>(mouse_y)-vGrabOffset.y);
        float width,height;
        FEngGetSize(pHandle,width,height);
        float limit=static_cast<float>(static_cast<long double>(vBackingSize.y)+vBackingPos.y-height);
        float clamped=desired>vBackingPos.y?desired:vBackingPos.y;
        if (limit<clamped) clamped=limit;
        FEObject* handle=pHandle;
        float x,y;
        FEngGetTopLeft(handle,x,y);
        FEngSetTopLeft(handle,x,clamped);
        displacement=static_cast<long double>(mouse_y)-vCurPos.y-vGrabOffset.y;
    }
    else
    {
        float desired=static_cast<float>(static_cast<long double>(mouse_x)-vGrabOffset.x);
        float width,height;
        FEngGetSize(pHandle,width,height);
        float limit=static_cast<float>(static_cast<long double>(vBackingSize.x)+vBackingPos.x-width);
        float clamped=desired>vBackingPos.x?desired:vBackingPos.x;
        if (limit<clamped) clamped=limit;
        FEObject* handle=pHandle;
        float x,y;
        FEngGetTopLeft(handle,x,y);
        FEngSetTopLeft(handle,clamped,y);
        displacement=static_cast<long double>(mouse_x)-vCurPos.x-vGrabOffset.x;
    }
    if (displacement>fSegSize || displacement<-static_cast<long double>(fSegSize))
        pcScrollDirection=static_cast<int>(static_cast<long long>(displacement/fSegSize));
}


void FEScrollBar::UpdateBackingMouse()
{
    float mouse_x,mouse_y,x,y,width,height;
    FEngGetMousePositionPC(mouse_x,mouse_y);
    if (bVertical)
    {
        FEngGetTopLeft(pHandle,x,y);
        if (mouse_y<y) { pcScrollDirection=eSD_PAGE_PREV; return; }
        FEngGetTopLeft(pHandle,x,y);
        float origin=y;
        FEngGetSize(pHandle,width,height);
        if (static_cast<long double>(height)+origin<mouse_y)
            pcScrollDirection=eSD_PAGE_NEXT;
    }
    else
    {
        FEngGetTopLeft(pHandle,x,y);
        if (mouse_x<x) { pcScrollDirection=eSD_PAGE_PREV; return; }
        FEngGetTopLeft(pHandle,x,y);
        float origin=x;
        FEngGetSize(pHandle,width,height);
        if (static_cast<long double>(width)+origin<mouse_x)
            pcScrollDirection=eSD_PAGE_NEXT;
    }
}


void FEScrollBar::UpdateMouse()
{
    pcScrollDirection=eSD_NONE;
    if (!bArrowsOnly)
    {
        if (FEngIsPrimaryPressedOverObjectPC(pHandle))
        {
            bHandleGrabbed=true;
            FEngGetMousePositionPC(vGrabbedPos.x,vGrabbedPos.y);
            {
                float x,y;
                FEngGetTopLeft(pHandle,x,y);
                vGrabOffset.x=static_cast<float>(std::fabs(static_cast<long double>(x)-vGrabbedPos.x));
            }
            {
                float x,y;
                FEngGetTopLeft(pHandle,x,y);
                vGrabOffset.y=static_cast<float>(std::fabs(static_cast<long double>(y)-vGrabbedPos.y));
            }
        }
        else if (FEngIsPrimaryPressedOverObjectPC(pBacking))
            UpdateBackingMouse();
        if (pcFrontendMouse.GetPrimaryReleased()) bHandleGrabbed=false;
    }
    if (bHandleGrabbed) UpdateHandleMouse();
    else UpdateArrowsMouse();
}


void FEScrollBar::SetMouseVisibilityPC(bool visible)
{
    if (visible)
    {
        bVisible=true;
        SetVisible(pBacking);
        SetVisible(pHandle);
        SetVisible(pFirstArrow);
        SetVisible(pSecondArrow);
    }
    else
    {
        bVisible=false;
        SetInvisible(pBacking);
        SetInvisible(pHandle);
        SetInvisible(pFirstArrow);
        SetInvisible(pSecondArrow);
        SetInvisible(pFirstBackingEnd);
        SetInvisible(pSecondBackingEnd);
    }
}


void FEScrollBar::Update(int num_view_items,int num_list_items,int view_head_index,int selected_item)
{
    if (selected_item==-1) selected_item=view_head_index;
    if (num_list_items>num_view_items && num_list_items!=0)
    {
        SetMouseVisibilityPC(true);
        SetPosResized(num_view_items,num_list_items,view_head_index);
        if (selected_item==1) SetArrow1Dim(true);
        else if (selected_item==num_list_items) SetArrow2Dim(true);
    }
    else SetMouseVisibilityPC(false);
}

void FEStatWidget::Position()
{
    const float y = static_cast<float>(static_cast<float>(vMaxTitleSize.y) * 0.5f + GetTopLeftY());
    if (pTitle)
    {
        float x;
        if (pTitle->Format & 1u) x = GetTopLeftX();
        else if (pTitle->Format & 2u) x = vMaxTitleSize.x + GetTopLeftX();
        else x = static_cast<float>(static_cast<float>(vMaxTitleSize.x) * 0.5f + GetTopLeftX());
        FEngSetCenter(pTitle, x, y);
    }
    if (pData)
    {
        if (pData->Format & 1u)
            FEngSetCenter(pData, static_cast<float>(static_cast<float>(vMaxDataSize.x) * 0.5f + vDataPos.x), y);
        else if (pData->Format & 2u)
        {
            PcSetFEObjectCenterY(pData, y);
            FEVector3 position = pData->GetObjData()->Pos;
            position.x = vDataPos.x + vMaxDataSize.x;
            pData->SetPosition(position, false);
        }
        else FEngSetCenter(pData, vDataPos.x, y);
    }
    if (GetBacking())
        FEngSetTopLeft(GetBacking(), GetTopLeftX() - GetBackingOffsetX(), GetTopLeftY() - GetBackingOffsetY());
}

bool CTextScroller::HandleNotificationMessage(unsigned int message)
{
    if (message == m_ScrollUpMsg)
    {
        Scroll(-1);
        UpdateScrollBar();
        return true;
    }
    if (message == m_ScrollDownMsg)
    {
        Scroll(1);
        UpdateScrollBar();
        return true;
    }
    if (message != FE_KEY_UPDATE_MOUSE_SELECTION || !m_pScrollBar) return false;
    m_pScrollBar->UpdateMouse();
    int direction = m_pScrollBar->pcScrollDirection;
    float wheel;
    FEngGetMouseWheelPC(wheel);
    if (wheel > 0.0f)
    {
        direction = -1;
        cFEng::Get()->QueuePackageMessage(FE_KEY_UP, m_pOwner->GetPackageName(), 0);
    }
    else if (wheel < 0.0f)
    {
        direction = 1;
        cFEng::Get()->QueuePackageMessage(FE_KEY_DOWN, m_pOwner->GetPackageName(), 0);
    }
    else
    {
        if (direction == 10001) return false;
        if (direction == 10000) Scroll(m_ViewVisibleLines);
        else if (direction == -10000) Scroll(-m_ViewVisibleLines);
    }
    Scroll(direction);
    UpdateScrollBar();
    return true;
}
