#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../Common/Slider.hpp"

unsigned int FEngHashString(const char* format, ...);

// PC 0056C9F0 | PS2 __7cSlider
cSlider::cSlider()
: pBase(0), pFillBar(0), pHandle(0), pLeftCap(0), pRightCap(0), pValue(0),
  fMaxValue(0.0f), fMinValue(0.0f), fPrevValue(0.0f), fCurValue(0.0f), fDesiredValue(0.0f), fIncrement(0.0f), fRange(0.0f), fInnerOffset(0.0f)
{}

// PC 0056CA30 | PS2 Update__7cSliderUi
bool cSlider::Update(unsigned int msg)
{
    bool moved = false;
    if (msg == 0x9120409Eu) {
        fPrevValue = fCurValue;
        float value = fCurValue - fIncrement;
        fCurValue = fMinValue > value ? fMinValue : value;
        moved = !(fCurValue == fMinValue && fPrevValue == fMinValue);
    } else if (msg == 0xB5971BF1u) {
        fPrevValue = fCurValue;
        float value = fIncrement + fCurValue;
        fCurValue = fMaxValue < value ? fMaxValue : value;
        moved = !(fCurValue == fMaxValue && fPrevValue == fMaxValue);
    }
    Draw();
    if (!(moved)) return false;
    return true;
}

// PC 0056CAE0 | PS2 Init__7cSliderPCcT1fffff
void cSlider::Init(const char* package, const char* name, float min, float max, float inc, float cur, float range)
{ InitObjects(package, name); InitValues(min, max, inc, cur, range); }

// PC 0057F390 | PS2 InitObjects__7cSliderPCcT1
void cSlider::InitObjects(const char* package, const char* name)
{
    if (package && name) {
        pBase = FEngFindImage(package, FEngHashString("BASE_%s", name));
        pFillBar = FEngFindImage(package, FEngHashString("FILLBAR_%s", name));
        pHandle = FEngFindImage(package, FEngHashString("HANDLE_%s", name));
        pLeftCap = FEngFindImage(package, FEngHashString("LEFT_CAP_%s", name));
        pRightCap = FEngFindImage(package, FEngHashString("RIGHT_CAP_%s", name));
        pValue = FEngFindString(package, FEngHashString("VALUE_%s", name));
    }
}

// PC 0056CB20 | PS2 InitValues__7cSliderfffff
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

// PC 0056CB70 | PS2 Draw__7cSlider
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

// PC 0056CCB0 | PS2 ToggleVisible__7cSliderb
void cSlider::ToggleVisible(bool on)
{
    if (on) {
        FEngSetVisible(pBase); FEngSetVisible(pFillBar); FEngSetVisible(pValue); FEngSetVisible(pHandle);
    } else {
        FEngSetInvisible(pValue); FEngSetInvisible(pBase); FEngSetInvisible(pFillBar); FEngSetInvisible(pHandle);
    }
}

// PC 0056CD20 | PS2 SetValue__7cSliderf
void cSlider::SetValue(float value)
{
    fPrevValue = fCurValue;
    const float lower = fMinValue;
    const float clamped = value > lower ? value : lower;
    const float upper = fMaxValue;
    fCurValue = clamped < upper ? clamped : upper;
}

// PC 0056CD60 | PS2 Highlight__7cSlider
void cSlider::Highlight()
{
    FEngSetScript(pBase, 0x249DB7B7u, true);
    FEngSetScript(pFillBar, 0x249DB7B7u, true);
    FEngSetScript(pValue, 0x249DB7B7u, true);
    FEngSetScript(pHandle, 0x249DB7B7u, true);
}

// PC 0056CDB0 | PS2 UnHighlight__7cSlider
void cSlider::UnHighlight()
{
    FEngSetScript(pBase, 0x7AB5521Au, true);
    FEngSetScript(pFillBar, 0x7AB5521Au, true);
    FEngSetScript(pValue, 0x7AB5521Au, true);
    FEngSetScript(pHandle, 0x7AB5521Au, true);
}

// PC 0056CE00 | PS2 SetPos__7cSliderff
void cSlider::SetPos(float x, float y)
{ FEngSetTopLeft(pBase, x, y); FEngSetTopLeft(pFillBar, x, y); }

// PC 0056CE30 | PS2 Init__14TwoStageSliderPCcT1ffffff
void TwoStageSlider::Init(const char* package, const char* name, float min, float max, float inc, float cur, float preview, float range)
{ InitObjects(package, name); InitValues(min, max, inc, cur, preview, range); }

// PC 0057F440 | PS2 InitObjects__14TwoStageSliderPCcT1
void TwoStageSlider::InitObjects(const char* package, const char* name)
{
    cSlider::InitObjects(package, name);
    if (package && name) pPreviewBar = FEngFindImage(package, FEngHashString("PREVIEWBAR_%s", name));
}

// PC 0056CE70 | PS2 InitValues__14TwoStageSliderffffff
void TwoStageSlider::InitValues(float min, float max, float inc, float cur, float preview, float range)
{
    cSlider::InitValues(min, max, inc, cur, range);
    float value = min > preview ? min : preview;
    fPreviewValue = value < max ? value : max;
}

// PC 0056CF00 | PS2 ToggleVisible__14TwoStageSliderb
void TwoStageSlider::ToggleVisible(bool on)
{ cSlider::ToggleVisible(on); if (on) FEngSetVisible(pPreviewBar); else FEngSetInvisible(pPreviewBar); }

// PC 0056CF40 | PS2 Draw__14TwoStageSlider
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

// PC 00589540 | PS2 __14FESliderWidgetb
FESliderWidget::FESliderWidget(bool enabled)
: FEToggleWidget(enabled), Slider(), fVertOffset(9.5f) {}
