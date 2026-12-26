#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#pragma once
#include "../../../feng/FEString.h"
#include "../../../feng/FEImage.h"
#include "../../../../bware/inc/bMath.hpp"

class cSlider
{
public:
    cSlider();
    virtual ~cSlider();
    virtual bool Update(unsigned int msg);
    virtual void Init(const char* package, const char* name, float min, float max, float inc, float cur, float range);
    virtual void InitObjects(const char* package, const char* name);
    virtual void InitValues(float min, float max, float inc, float cur, float range);
    virtual void ToggleVisible(bool bOn);
    void SetValue(float fvalue);
    void Increment();
    void Decrement();
    virtual void Highlight();
    virtual void UnHighlight();
    float GetMax();
    float GetMin();
    float GetValue();
    float GetPrevValue();
    float GetBaseWidth();
    float GetBaseHeight();
    virtual void SetPos(float x, float y);
    void SetValueText(const char* valueText);
    virtual void Draw();
protected:
    FEImage *pBase, *pFillBar, *pHandle, *pLeftCap, *pRightCap;
    FEString* pValue;
    float fMaxValue, fMinValue, fPrevValue, fCurValue, fDesiredValue;
    float fIncrement, fRange, fInnerOffset;
};

namespace Physics { namespace Info { struct Performance; } }

class TwoStageSlider : public cSlider
{
    friend void FEngUpdateCarPerformanceSlidersPC(const char* packageName,TwoStageSlider* speedSlider,TwoStageSlider* handlingSlider,TwoStageSlider* accelerationSlider,Physics::Info::Performance performance);
public:
    using cSlider::Init;
    TwoStageSlider();
    ~TwoStageSlider() ;
    virtual void Init(const char* package, const char* name, float min, float max, float inc, float cur, float preview, float range);
    void InitObjects(const char* package, const char* name) ;
    virtual void InitValues(float min, float max, float inc, float cur, float preview, float range);
    float GetPreviewValue();
    void SetPreviewValue(float preview_value);
    void ToggleVisible(bool bOn) ;
    void Draw() ;
protected:
    FEImage* pPreviewBar;
    float fPreviewValue;
};

inline cSlider::~cSlider()
{}

inline float cSlider::GetValue()
{ return fCurValue; }

inline TwoStageSlider::TwoStageSlider()
: cSlider() {}

inline TwoStageSlider::~TwoStageSlider()
{}

inline float cSlider::GetBaseWidth()
{ float width, height; FEngGetSize(pBase, width, height); return width; }

inline void TwoStageSlider::SetPreviewValue(float preview_value)
{
    float value=preview_value>fMinValue?preview_value:fMinValue;
    fPreviewValue=value<fMaxValue?value:fMaxValue;
}

inline float cSlider::GetMax() { return fMaxValue; }

inline float cSlider::GetMin() { return fMinValue; }

inline float cSlider::GetPrevValue() { return fPrevValue; }

inline float TwoStageSlider::GetPreviewValue() { return fPreviewValue; }
