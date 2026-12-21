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


// PC 005890F8 | PS2 __8FEWidgetP8FEObjectbb
FEWidget::FEWidget(FEObject* backing, bool enabled, bool hidden)
{
    vTopLeft.x = 0.0f; vTopLeft.y = 0.0f;
    vSize.x = 0.0f; vSize.y = 0.0f;
    vBackingOffset.x = -276.0f; vBackingOffset.y = -10.0f;
    pBacking = backing;
    bEnabled = enabled; bHidden = hidden; bMovedLastUpdate = false;
}

// PC 005890F0 | PS2 __14FEButtonWidgetb
FEButtonWidget::FEButtonWidget(bool enabled)
: FEWidget(0, enabled, false), pTitle(0)
{
    vMaxTitleSize.x = 0.0f; vMaxTitleSize.y = 0.0f;
}

// PC 00589150 | PS2 __12FEStatWidgetb
FEStatWidget::FEStatWidget(bool enabled)
: FEWidget(0, enabled, false), pTitle(0), pData(0) {
    vMaxTitleSize.x = 0.0f;
    vMaxTitleSize.y = 0.0f;
    vMaxDataSize.x = 0.0f;
    vMaxDataSize.y = 0.0f;
    vDataPos.x = 0.0f;
    vDataPos.y = 0.0f;
}

// PC 00589300 | PS2 __14FEToggleWidgetb
FEToggleWidget::FEToggleWidget(bool enabled)
: FEStatWidget(enabled), pLeftImage(0), pRightImage(0), EnableScript(0x7AB5521Au), DisableScript(0x36819D93u) {}

// PC 00589470 | PS2 __19FEToggleImageWidgetb
#pragma inline_depth(0)
FEToggleImageWidget::FEToggleImageWidget(bool enabled)
: FEToggleWidget(enabled), pDataImage(0) {}
#pragma inline_depth()

// PC 00574290 | PS2 CheckMouse__14FEButtonWidgetPCcff
void FEButtonWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{ if (FEngTestForIntersection(mouse_x, mouse_y, GetTitleObject())) Act(parent_pkg, 0x0C407210u); }

// PC 005742D0 | PS2 Position__14FEButtonWidget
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


// PC 00574340 | PS2 Show__14FEButtonWidget
void FEButtonWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 00574370 | PS2 Hide__14FEButtonWidget
void FEButtonWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 00574420 | PS2 Show__12FEStatWidget
void FEStatWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 00574450 | PS2 Hide__12FEStatWidget
void FEStatWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 005745B0 | PS2 Show__14FEToggleWidget
void FEToggleWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 005745F0 | PS2 Hide__14FEToggleWidget
void FEToggleWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 00574840 | PS2 Show__19FEToggleImageWidget
void FEToggleImageWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    if (GetBacking()) FEngSetVisible(GetBacking());
    FEngSetVisible(GetDataImage());
}

// PC 00574890 | PS2 Hide__19FEToggleImageWidget
void FEToggleImageWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    if (GetBacking()) FEngSetInvisible(GetBacking());
    FEngSetInvisible(GetDataImage());
}

// PC 005743A0 | PS2 SetFocus__14FEButtonWidgetPCc
void FEButtonWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), 0x249DB7B7u, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x249DB7B7u, true);
}

// PC 005743F0 | PS2 UnsetFocus__14FEButtonWidget
void FEButtonWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574480 | PS2 SetPosX__12FEStatWidgetf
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

// PC 005744E0 | PS2 SetPosY__12FEStatWidgetf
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

// PC 00574540 | PS2 CheckMouse__14FEToggleWidgetPCcff
void FEToggleWidget::CheckMouse(const char*, float, float)
{}

// PC 00574670 | PS2 BlinkArrows__14FEToggleWidgetUi
void FEToggleWidget::BlinkArrows(unsigned int)
{}

// PC 00574550 | PS2 SetScript__14FEToggleWidgetUi
void FEToggleWidget::SetScript(unsigned int script)
{
    FEngSetScript(GetTitleObject(), script, true);
    FEngSetScript(GetDataObject(), script, true);
    FEngSetScript(GetLeftImage(), script, true);
    FEngSetScript(GetRightImage(), script, true);
    if (GetBacking()) FEngSetScript(GetBacking(), script, true);
}

// PC 00574630 | PS2 SetFocus__14FEToggleWidgetPCc
void FEToggleWidget::SetFocus(const char* parent_pkg)
{ FEngSetCurrentButton(parent_pkg, GetTitleObject()); SetScript(0x249DB7B7u); }

// PC 00574660 | PS2 UnsetFocus__14FEToggleWidget
void FEToggleWidget::UnsetFocus()
{ SetScript(0x7AB5521Au); }

// PC 00589390 | PS2 Position__14FEToggleWidget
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

// PC 00589410 | PS2 Enable__14FEToggleWidget
void FEToggleWidget::Enable()
{ SetDisableScript(FEHashUpper("NORMAL")); FEWidget::Enable(); SetScript(EnableScript); }

// PC 00589440 | PS2 Disable__14FEToggleWidget
void FEToggleWidget::Disable()
{ SetDisableScript(FEHashUpper("GREY")); FEWidget::Disable(); SetScript(DisableScript); }

// PC 005894C0 | PS2 Enable__19FEToggleImageWidget
void FEToggleImageWidget::Enable()
{ FEToggleWidget::Enable(); FEngSetScript(pDataImage, 0x7AB5521Au, true); }

// PC 00589500 | PS2 Disable__19FEToggleImageWidget
void FEToggleImageWidget::Disable()
{ FEToggleWidget::Disable(); FEngSetScript(pDataImage, 0x36819D93u, true); }

// PC 005748E0 | PS2 SetFocus__19FEToggleImageWidgetPCc
void FEToggleImageWidget::SetFocus(const char* parent_pkg)
{ FEngSetCurrentButton(parent_pkg, GetTitleObject()); SetScript(0x249DB7B7u); FEngSetScript(pDataImage, 0x249DB7B7u, true); }

// PC 00574920 | PS2 UnsetFocus__19FEToggleImageWidget
void FEToggleImageWidget::UnsetFocus()
{ SetScript(0x7AB5521Au); FEngSetScript(pDataImage, 0x7AB5521Au, true); }

// PC 00574680 | PS2 Position__19FEToggleImageWidget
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

// PC 00574950 | PS2 Position__14FESliderWidget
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

// PC 00574AA0 | PS2 Show__14FESliderWidget
void FESliderWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetLeftImage());
    FEngSetVisible(GetRightImage());
    ToggleSlider(true);
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 00574AE0 | PS2 Hide__14FESliderWidget
void FESliderWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetLeftImage());
    FEngSetInvisible(GetRightImage());
    ToggleSlider(false);
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 00574B20 | PS2 Enable__14FESliderWidget
void FESliderWidget::Enable()
{ FEWidget::Enable(); }

// PC 005895D0 | PS2 Disable__14FESliderWidget
void FESliderWidget::Disable()
{ FEToggleWidget::Disable(); }

// PC 00574B30 | PS2 SetFocus__14FESliderWidgetPCc
void FESliderWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), 0x249DB7B7u, true);
    Slider.Highlight();
    if (GetBacking()) FEngSetScript(GetBacking(), 0x249DB7B7u, true);
}

// PC 00574B80 | PS2 UnsetFocus__14FESliderWidget
void FESliderWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    Slider.UnHighlight();
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574BC0 | PS2 UpdateSlider__14FESliderWidgetUi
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

// PC 00589600 | PS2 __13FEInputWidgetUiPCcUib
FEInputWidget::FEInputWidget(unsigned int max_input_length, const char* init_text, unsigned int edit_mode, bool enabled)
: FEStatWidget(enabled), MaxInputLength(max_input_length), EditMode(edit_mode)
{
    std::memset(Title, 0, sizeof(Title));
    std::memset(InputText, 0, sizeof(InputText));
    if (init_text) bStrNCpy(InputText, init_text, 155);
}

// PC 00574BF0 | PS2 Act__13FEInputWidgetPCcUi
void FEInputWidget::Act(const char* parent_pkg, unsigned int data)
{ if (data == 0x0C407210u) cFEng::Get()->QueueGameMessage(0x81017864u, parent_pkg, 0xFF); }

// PC 00574C20 | PS2 CheckMouse__13FEInputWidgetPCcff
void FEInputWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{
    bVector2 topLeft, size;
    GetTopLeft(topLeft);
    GetSize(size);
    if (FEngTestForIntersection(mouse_x, mouse_y, topLeft, size)) Act(parent_pkg, 0x0C407210u);
}

// PC 00574E20 | PS2 SetInputFocus__13FEInputWidget
void FEInputWidget::SetInputFocus()
{}

// PC 00574E30 | PS2 SetTitle__13FEInputWidgetPCc
void FEInputWidget::SetTitle(const char* text)
{ bStrNCpy(Title, text, 155); }

// PC 005896F0 | PS2 __12FEDateWidgetb
FEDateWidget::FEDateWidget(bool enabled)
: FEStatWidget(enabled) {}

// PC 00574E50 | PS2 CheckMouse__12FEDateWidgetPCcff
void FEDateWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{
    bVector2 topLeft, bottomRight;
    GetTopLeft(topLeft);
    FEngGetBottomRight(GetDataObject(), bottomRight.x, bottomRight.y);
    bottomRight.x -= topLeft.x;
    bottomRight.y -= topLeft.y;
    if (FEngTestForIntersection(mouse_x, mouse_y, topLeft, bottomRight)) Act(parent_pkg, 0x0C407210u);
}

// PC 00574ED0 | PS2 Draw__12FEDateWidget
void FEDateWidget::Draw()
{
    if (CurrentLanguage == eLANGUAGE_ENGLISH && !BuildRegion::IsEurope())
        FEPrintf(GetDataObject(), "%d/%d/%d", mDay, mMonth, mYear);
    else
        FEPrintf(GetDataObject(), "%02d/%02d/%02d", mDay, mMonth, mYear);
}

// PC 00574C80 | PS2 Enable__13FEInputWidget
void FEInputWidget::Enable()
{
    FEWidget::Enable();
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    FEngSetScript(GetDataObject(), 0x7AB5521Au, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574CD0 | PS2 Disable__13FEInputWidget
void FEInputWidget::Disable()
{
    FEWidget::Disable();
    FEngSetScript(GetTitleObject(), 0x36819D93u, true);
    FEngSetScript(GetDataObject(), 0x36819D93u, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x36819D93u, true);
}

// PC 00574D80 | PS2 SetFocus__13FEInputWidgetPCc
void FEInputWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), 0x249DB7B7u, true);
    FEngSetScript(GetDataObject(), 0x249DB7B7u, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x249DB7B7u, true);
}

// PC 00574DE0 | PS2 UnsetFocus__13FEInputWidget
void FEInputWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    FEngSetScript(GetDataObject(), 0x7AB5521Au, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574D20 | PS2 Show__13FEInputWidget
void FEInputWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 00574D50 | PS2 Hide__13FEInputWidget
void FEInputWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 00574F30 | PS2 Enable__12FEDateWidget
void FEDateWidget::Enable()
{
    FEWidget::Enable();
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    FEngSetScript(GetDataObject(), 0x7AB5521Au, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574F80 | PS2 Disable__12FEDateWidget
void FEDateWidget::Disable()
{
    FEWidget::Disable();
    FEngSetScript(GetTitleObject(), 0x36819D93u, true);
    FEngSetScript(GetDataObject(), 0x36819D93u, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x36819D93u, true);
}

// PC 00575030 | PS2 SetFocus__12FEDateWidgetPCc
void FEDateWidget::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg, GetTitleObject());
    FEngSetScript(GetTitleObject(), 0x249DB7B7u, true);
    FEngSetScript(GetDataObject(), 0x249DB7B7u, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x249DB7B7u, true);
}

// PC 00575090 | PS2 UnsetFocus__12FEDateWidget
void FEDateWidget::UnsetFocus()
{
    FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
    FEngSetScript(GetDataObject(), 0x7AB5521Au, true);
    if (GetBacking()) FEngSetScript(GetBacking(), 0x7AB5521Au, true);
}

// PC 00574FD0 | PS2 Show__12FEDateWidget
void FEDateWidget::Show()
{
    FEngSetVisible(GetTitleObject());
    FEngSetVisible(GetDataObject());
    if (GetBacking()) FEngSetVisible(GetBacking());
}

// PC 00575000 | PS2 Hide__12FEDateWidget
void FEDateWidget::Hide()
{
    FEngSetInvisible(GetTitleObject());
    FEngSetInvisible(GetDataObject());
    if (GetBacking()) FEngSetInvisible(GetBacking());
}

// PC 005750D0 | PS2 __11FEScrollBarPCcT1bbb
FEScrollBar::FEScrollBar(const char* package, const char* name, bool vertical, bool resize, bool arrows_only)
: bVertical(vertical), bResizeHandle(resize), bHandleGrabbed(false),
  bArrowsOnly(arrows_only), bVisible(false),
      ScrollTime(), pBacking(0), pHandle(0), pFirstArrow(0),
  pSecondArrow(0), pFirstBackingEnd(0), pSecondBackingEnd(0)
{
    vGrabbedPos.x=0.0f; vGrabbedPos.y=0.0f;
    vCurPos.x=0.0f; vCurPos.y=0.0f;
    vGrabOffset.x=0.0f; vGrabOffset.y=0.0f;
    vBackingPos.x=0.0f; vBackingPos.y=0.0f;
    vBackingSize.x=0.0f; vBackingSize.y=0.0f;
    vHandleMinSize.x=0.0f; vHandleMinSize.y=0.0f;

    if (!name) return;
    char objectName[32];
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing");
    pBacking = FEngFindObject(package, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Handle");
    pHandle = FEngFindObject(package, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Arrow_1");
    pFirstArrow = FEngFindObject(package, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Arrow_2");
    pSecondArrow = FEngFindObject(package, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing_End_1");
    pFirstBackingEnd = FEngFindObject(package, FEHashUpper(objectName));
    FEngSNPrintf(objectName, 32, "%s%s", name, "_Backing_End_2");
    pSecondBackingEnd = FEngFindObject(package, FEHashUpper(objectName));
    FEngGetTopLeft(pBacking, vBackingPos.x, vBackingPos.y);
    FEngGetSize(pBacking, vBackingSize.x, vBackingSize.y);
    if (bResizeHandle)
    {
        float side = bVertical ? vBackingSize.x : vBackingSize.y;
        vHandleMinSize.y = side;
        vHandleMinSize.x = side;
    }
    else FEngGetSize(pHandle, vHandleMinSize.x, vHandleMinSize.y);
}

// PC 005752D0 | PS2 SetPosResized__11FEScrollBariii
void FEScrollBar::SetPosResized(int visible, int total, int current)
{
    float visibleCount = static_cast<float>(visible);
    float totalCount = static_cast<float>(total);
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
        float position = (static_cast<float>(current) - 1.0f) * step + vBackingPos.y;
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
        float position = (static_cast<float>(current) - 1.0f) * step + vBackingPos.x;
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

// PC 00575450 | PS2 SetPosNonResized__11FEScrollBariii
void FEScrollBar::SetPosNonResized(int visible, int total, int current)
{
    if (bVertical)
    {
        float count = static_cast<float>(total) - static_cast<float>(visible);
        float step = (vBackingSize.y - vHandleMinSize.y) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(current) - 1.0f) * step + vBackingPos.y;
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
        float count = static_cast<float>(total) - static_cast<float>(visible);
        float step = (vBackingSize.x - vHandleMinSize.x) / (1.0f > count ? 1.0f : count);
        fSegSize = step;
        float position = (static_cast<float>(current) - 1.0f) * step + vBackingPos.x - vHandleMinSize.x * 0.5f;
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

// PC 00575810 | PS2 SetVisible__11FEScrollBarP8FEObject
void FEScrollBar::SetVisible(FEObject* object)
{ FEngSetVisible(object); FEngSetScript(object, 0x001CA7C0u, true); }

// PC 00575830 | PS2 SetInvisible__11FEScrollBarP8FEObject
void FEScrollBar::SetInvisible(FEObject* object)
{ FEngSetInvisible(object); FEngSetScript(object, 0x0016A259u, true); }

// PC 00575850 | PS2 SetArrow1Dim__11FEScrollBarb
void FEScrollBar::SetArrow1Dim(bool dim)
{ FEngSetScript(pFirstArrow, dim ? 0x00009E99u : 0x6EBBFB68u, true); }

// PC 00575880 | PS2 SetArrow2Dim__11FEScrollBarb
void FEScrollBar::SetArrow2Dim(bool dim)
{ FEngSetScript(pSecondArrow, dim ? 0x00009E99u : 0x6EBBFB68u, true); }

// PC 005899F0 | PS2 SetArrowVisibility__11FEScrollBarib
void FEScrollBar::SetArrowVisibility(int arrow, bool visible)
{
    if (visible)
    {
        if (arrow == 1) SetVisible(pFirstArrow);
        else if (arrow == 2) SetVisible(pSecondArrow);
    }
    else
    {
        if (arrow == 1) SetInvisible(pFirstArrow);
        else if (arrow == 2) SetInvisible(pSecondArrow);
    }
}

// PC 00589A70 | PS2 SetBackingVisibility__11FEScrollBarb
void FEScrollBar::SetBackingVisibility(bool visible)
{ if (visible) SetVisible(pBacking); else SetInvisible(pBacking); }

// PC 005758B0 | PS2 __13CTextScroller
CTextScroller::CTextScroller()
: m_pOwner(0), m_pFont(0), m_pScrollBar(0), m_NumAddedLines(0),
  m_pLines(0), m_pRawDataBlock(0), m_TopLine(0),
  m_ScrollDownMsg(0x911C0A4Bu), m_ScrollUpMsg(0x72619778u) {}

// PC 005758E0.
CTextScroller::~CTextScroller()
{
    if (m_pRawDataBlock) ::delete[] m_pRawDataBlock;
}

char* GetTranslatedString(int);
void PackedStringToWideString(unsigned short*, int, const char*);

// PC 005A5FE0. Capacity is the native byte count, twice TextSize.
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

// Whole original wrapper is inlined in PC 0059C202..0059C212.
void CTextScroller::WordWrapCountLinesAndChars(short* pTextStart, short* pTextEnd,
                                              int& NumLines, int& NumChars)
{
    NumLines = WordWrapAddLines(pTextStart, pTextEnd, true, &NumChars);
}

// PC 0059C1A0. Existing preallocated storage is retained and never resized here.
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

// PC 00575920 | PS2 Initialise__13CTextScrollerP10MenuScreeniiPcP8FEngFont
void CTextScroller::Initialise(MenuScreen* owner, int width, int visible_lines, char* name, FEngFont* font)
{
    m_pOwner = owner;
    m_ViewVisibleLines = visible_lines;
    m_ViewWidth = width;
    bStrNCpy(m_TextBoxNameTemplate, name, 31);
    m_pFont = font;
}

// PC 00575960 | PS2 Display__13CTextScrolleri
#pragma optimize("s", on)
void CTextScroller::Display(int top_line)
{
    if (!m_pOwner) return;
    for (int i = 0; i < m_ViewVisibleLines; ++i)
    {
        char name[32];
        short empty[2] = {0, 0};
        C99Format::Print(name, sizeof(name), m_TextBoxNameTemplate, i + 1);
        bool hasLine = i + top_line < m_NumAddedLines;
        const char* package = m_pOwner->GetPackageName();
        FEString* object = FEngFindString(package, FEHashUpper(name));
        FESetString(object, hasLine ? m_pLines[i + top_line] : empty);
        object->Flags |= 0x02000000u;
    }
}
#pragma optimize("", on)

// PC 00575A20 | PS2 AddLine__13CTextScrollerPsi
void CTextScroller::AddLine(short* text, int length)
{
    if (m_DataBlockCurPos > m_DataBlockSize - (static_cast<unsigned int>(length) + 1u) * 2u) return;
    unsigned int bytes = static_cast<unsigned int>(length) * 2u;
    m_pLines[m_NumAddedLines] = reinterpret_cast<short*>(m_pRawDataBlock + m_DataBlockCurPos);
    std::memcpy(m_pLines[m_NumAddedLines], text, bytes);
    m_pLines[m_NumAddedLines][length] = 0;
    ++m_NumAddedLines;
    m_DataBlockCurPos += bytes + 2u;
}

// PC 00575AA0 | PS2 FindCR__13CTextScrollerPs
short* CTextScroller::FindCR(short* text)
{
    short* result = 0;
    while (*text && !result)
    {
        if (*text == 10 || *text == '^') result = text;
        ++text;
    }
    return result;
}

// PC 00575AE0 | PS2 FindEND__13CTextScrollerPs
short* CTextScroller::FindEND(short* text)
{ while (*text) ++text; return text; }

// PC 00589AB0 | PS2 Scroll__13CTextScrolleri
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

// PC 00589D40 | PS2 UpdateScrollBar__13CTextScroller
void CTextScroller::UpdateScrollBar()
{
    if (m_pScrollBar) m_pScrollBar->Update(GetNumVisibleLines(), GetNumLines(), GetTopLine() + 1, GetTopLine() + 1);
}

// PC 00589B00 | PS2 WordWrapAddLines__13CTextScrollerPsT1bPi
int CTextScroller::WordWrapAddLines(short* text, short* end, bool count_only, int* characters)
{
    int lines = 0;
    if (characters) *characters = 0;
    while (text < end)
    {
        int remaining = static_cast<int>(end - text);
        int count = 0;
        float width = 0.0f;
        short previous = 0;
        const short* cursor = text;
        while (width < static_cast<float>(m_ViewWidth - 16) && cursor < end)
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
            while (space > 0 && text[space] != ' ') --space;
            if (space > 0) count = space + 1;
            if (!count_only) AddLine(text, count);
            if (characters) *characters += count + 1;
            ++lines;
            text += count;
        }
        else
        {
            if (!count_only) AddLine(text, count);
            if (characters) *characters += count + 1;
            return lines + 1;
        }
    }
    return lines;
}

// R25: native00575550; existing method spelling remains provisionally bound.
void FEScrollBar::UpdateArrowsMouse()
{
    if (FEngIsPrimaryReleasedOverObjectPC(pFirstArrow))
        pcScrollDirection=eSD_PREV;
    else if (FEngIsPrimaryReleasedOverObjectPC(pSecondArrow))
        pcScrollDirection=eSD_NEXT;
}

// Native00575590. Keep float stores and ordered x87 comparisons explicit.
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

// Native00575710. Both repeated top-left queries and strict comparisons matter.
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

// Native00589900, no private access is exported by this body.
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

// Native00589770: provisional PC-only visibility boundary.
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

// Native00589870; original Update__11FEScrollBariiii.
void FEScrollBar::Update(int visible,int total,int current,int item)
{
    if (item==-1) item=current;
    if (total>visible && total!=0)
    {
        SetMouseVisibilityPC(true);
        SetPosResized(visible,total,current);
        if (item==1) SetArrow1Dim(true);
        else if (item==total) SetArrow2Dim(true);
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
    if (message != 0x9803F6E2u || !m_pScrollBar) return false;
    m_pScrollBar->UpdateMouse();
    int direction = m_pScrollBar->pcScrollDirection;
    float wheel;
    FEngGetMouseWheelPC(wheel);
    if (wheel > 0.0f)
    {
        direction = -1;
        cFEng::Get()->QueuePackageMessage(0x704u, m_pOwner->GetPackageName(), 0);
    }
    else if (wheel < 0.0f)
    {
        direction = 1;
        cFEng::Get()->QueuePackageMessage(0x148CD7u, m_pOwner->GetPackageName(), 0);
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
