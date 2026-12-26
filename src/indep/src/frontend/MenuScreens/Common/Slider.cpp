#include "../../../Identifiers/FrontEnd.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../Common/Slider.hpp"

unsigned int FEngHashString(const char* format, ...);

cSlider::cSlider()
: pBase(0), pFillBar(0), pHandle(0), pLeftCap(0), pRightCap(0), pValue(0),
  fMaxValue(0.0f), fMinValue(0.0f), fPrevValue(0.0f), fCurValue(0.0f), fDesiredValue(0.0f), fIncrement(0.0f), fRange(0.0f), fInnerOffset(0.0f)
{}

bool cSlider::Update(unsigned int msg)
{
    bool moved = false;
    if (msg == FE_MSG_PAD_LEFT) {
        fPrevValue = fCurValue;
        float value = fCurValue - fIncrement;
        fCurValue = fMinValue > value ? fMinValue : value;
        moved = !(fCurValue == fMinValue && fPrevValue == fMinValue);
    } else if (msg == FE_MSG_PAD_RIGHT) {
        fPrevValue = fCurValue;
        float value = fIncrement + fCurValue;
        fCurValue = fMaxValue < value ? fMaxValue : value;
        moved = !(fCurValue == fMaxValue && fPrevValue == fMaxValue);
    }
    Draw();
    if (!(moved)) return false;
    return true;
}

void cSlider::Init(const char* pkg_name, const char* name, float min, float max, float inc, float cur, float range)
{ InitObjects(pkg_name, name); InitValues(min, max, inc, cur, range); }

void cSlider::InitObjects(const char* pkg_name, const char* name)
{
    if (pkg_name && name) {
        pBase = FEngFindImage(pkg_name, FEngHashString("BASE_%s", name));
        pFillBar = FEngFindImage(pkg_name, FEngHashString("FILLBAR_%s", name));
        pHandle = FEngFindImage(pkg_name, FEngHashString("HANDLE_%s", name));
        pLeftCap = FEngFindImage(pkg_name, FEngHashString("LEFT_CAP_%s", name));
        pRightCap = FEngFindImage(pkg_name, FEngHashString("RIGHT_CAP_%s", name));
        pValue = FEngFindString(pkg_name, FEngHashString("VALUE_%s", name));
    }
}

void cSlider::InitValues(float min, float max, float inc, float cur, float range)
{
    fMaxValue = max;
    fMinValue = min;
    float value = cur > min ? cur : min;
    value = value < max ? value : max;
    fCurValue = value;
    fDesiredValue = value;
    fIncrement = inc;
    fRange = range;
}

void cSlider::Draw()
{
    float difference = fMaxValue - fMinValue;
    if (difference == 0.0f) {
        fMaxValue = 1.0f;
        fMinValue = 0.0f;
        difference = 1.0f;
    }
    float fillSize = ((fCurValue-fMinValue)/difference)*fRange;
    FEImage* image = pFillBar;
    float width, height;
    FEngGetSize(image, width, height);
    FEngSetSize(image, fillSize, height);
    float baseX, unusedY, unusedX, baseY;
    FEngGetTopLeft(pBase, baseX, unusedY);
    FEngGetTopLeft(pBase, unusedX, baseY);
    float top = baseY-12.0f;
    FEngSetTopLeft(pFillBar, baseX+2.0f, top);
    image = pFillBar;
    float u, v;
    FEngGetBottomRightUV(image, u, v);
    FEngSetBottomRightUV(image, fillSize, v);
    FEngSetTopLeft(pLeftCap, baseX-1.5f, top);
    FEngSetTopLeft(pRightCap, baseX+fillSize-7.0f, top);
    if (pValue) FEPrintf(pValue, "%d", static_cast<int>(fCurValue));
}

void cSlider::ToggleVisible(bool bOn)
{
    if (bOn) {
        FEngSetVisible(pBase); FEngSetVisible(pFillBar); FEngSetVisible(pValue); FEngSetVisible(pHandle);
    } else {
        FEngSetInvisible(pValue); FEngSetInvisible(pBase); FEngSetInvisible(pFillBar); FEngSetInvisible(pHandle);
    }
}

void cSlider::SetValue(float fvalue)
{
    fPrevValue = fCurValue;
    const float lower = fMinValue;
    const float clamped = fvalue > lower ? fvalue : lower;
    const float upper = fMaxValue;
    fCurValue = clamped < upper ? clamped : upper;
}

void cSlider::Highlight()
{
    FEngSetScript(pBase, FE_KEY_HIGHLIGHT, true);
    FEngSetScript(pFillBar, FE_KEY_HIGHLIGHT, true);
    FEngSetScript(pValue, FE_KEY_HIGHLIGHT, true);
    FEngSetScript(pHandle, FE_KEY_HIGHLIGHT, true);
}

void cSlider::UnHighlight()
{
    FEngSetScript(pBase, FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(pFillBar, FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(pValue, FE_KEY_UNHIGHLIGHT, true);
    FEngSetScript(pHandle, FE_KEY_UNHIGHLIGHT, true);
}

void cSlider::SetPos(float x, float y)
{ FEngSetTopLeft(pBase, x, y); FEngSetTopLeft(pFillBar, x, y); }

void TwoStageSlider::Init(const char* pkg_name, const char* name, float min, float max, float inc, float cur, float preview, float range)
{ InitObjects(pkg_name, name); InitValues(min, max, inc, cur, preview, range); }

void TwoStageSlider::InitObjects(const char* pkg_name, const char* name)
{
    cSlider::InitObjects(pkg_name, name);
    if (pkg_name && name) pPreviewBar = FEngFindImage(pkg_name, FEngHashString("PREVIEWBAR_%s", name));
}

void TwoStageSlider::InitValues(float min, float max, float inc, float cur, float preview, float range)
{
    cSlider::InitValues(min, max, inc, cur, range);
    float value = min > preview ? min : preview;
    fPreviewValue = value < max ? value : max;
}

void TwoStageSlider::ToggleVisible(bool bOn)
{ cSlider::ToggleVisible(bOn); if (bOn) FEngSetVisible(pPreviewBar); else FEngSetInvisible(pPreviewBar); }

void TwoStageSlider::Draw()
{
    float difference = fMaxValue-fMinValue;
    if (difference == 0.0f) {
        fMaxValue = 1.0f;
        fMinValue = 0.0f;
        difference = 1.0f;
    }
    float inverse = 1.0f/difference;
    float fillSize = ((fCurValue-fMinValue)*inverse)*fRange;
    FEImage* image = pFillBar;
    float width, height;
    FEngGetSize(image, width, height);
    FEngSetSize(image, fillSize, height);
    float baseX, unusedY, unusedX, baseY;
    FEngGetTopLeft(pBase, baseX, unusedY);
    FEngGetTopLeft(pBase, unusedX, baseY);
    FEngSetTopLeft(pFillBar, baseX, baseY);
    image = pFillBar;
    float u, v;
    FEngGetBottomRightUV(image, u, v);
    FEngSetBottomRightUV(image, fillSize, v);
    float previewPercent = (fPreviewValue-fMinValue)*inverse;
    FEngSetTopLeft(pHandle, previewPercent*fRange+baseX, baseY);
    if (pValue) FEPrintf(pValue, "%d", static_cast<int>(fCurValue));
    image = pPreviewBar;
    if (image) {
        float previewSize = previewPercent*fRange;
        FEngGetSize(image, width, height);
        FEngSetSize(image, previewSize, height);
        image = pPreviewBar;
        FEngGetBottomRightUV(image, u, v);
        FEngSetBottomRightUV(image, previewSize, v);
        FEngSetTopLeft(pPreviewBar, baseX, baseY);
    }
}

#include "feWidget.hpp"

FESliderWidget::FESliderWidget(bool enabled)
: FEToggleWidget(enabled), Slider(), fVertOffset(9.5f) {}
