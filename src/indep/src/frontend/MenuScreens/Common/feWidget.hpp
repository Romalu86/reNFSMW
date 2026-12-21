#include <cmath>
#include "../../../misc/Timer.hpp"
#include "../../../../bware/inc/bware.hpp"
#include "Slider.hpp"
#pragma once
#include "../../../../bware/inc/bList.hpp"
#include "../../../../bware/inc/bMath.hpp"
#include "../../../feng/FEString.h"
#include "../../../feng/FEImage.h"

// Original named fields and virtual order. PC uses one-byte bools and a leading
// compiler vptr: FEWidget44, FEButtonWidget56, FEStatWidget76,
// FEToggleWidget92 and FEToggleImageWidget96 bytes on x86.
class FEWidget : public bTNode<FEWidget>
{
public:
    FEWidget(FEObject* backing, bool enabled, bool hidden);
    virtual ~FEWidget();
    virtual void Act(const char* parent_pkg, unsigned int data) = 0;
    virtual void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) = 0;
    virtual void Draw() = 0;
    virtual void Position() = 0;
    virtual void Show() = 0;
    virtual void Hide() = 0;
    virtual void Enable();
    virtual void Disable();
    bool IsEnabled();
    bool IsHidden() { return bHidden; }
    virtual void SetFocus(const char* parent_pkg) = 0;
    virtual void UnsetFocus() = 0;
    void GetTopLeft(bVector2& top_left);
    float GetTopLeftX();
    float GetTopLeftY();
    void GetSize(bVector2& size);
    float GetWidth();
    float GetHeight();
    virtual void SetPos(bVector2& pos);
    virtual void SetPosX(float x);
    virtual void SetPosY(float y);
    void SetTopLeft(bVector2& top_left);
    void SetTopLeftX(float x);
    void SetTopLeftY(float y);
    void SetSize(bVector2& size);
    void SetWidth(float width);
    void SetHeight(float height);
    void SetBacking(FEObject* object);
    FEObject* GetBacking();
    void GetBackingOffset(bVector2& offset);
    float GetBackingOffsetX();
    float GetBackingOffsetY();
    void SetBackingOffset(bVector2& offset);
    void SetBackingOffset(float x, float y);
    void SetBackingOffsetX(float x) { vBackingOffset.x = x; }
    void SetBackingOffsetY(float y);
    bool MovedLastUpdate();
private:
    bVector2 vTopLeft, vSize, vBackingOffset;
    FEObject* pBacking;
    bool bEnabled, bHidden;
protected:
    bool bMovedLastUpdate;
};

class FEButtonWidget : public FEWidget
{
public:
    FEButtonWidget(bool enabled);
    ~FEButtonWidget() ;
    void CheckMouse(const char*, float, float) ;
    void Position() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    FEString* GetTitleObject();
    void SetTitleObject(FEString* string);
    void SetPos(bVector2& pos) ;
    void GetMaxTitleSize(bVector2& size);
    float GetMaxTitleWidth();
    float GetMaxTitleHeight();
    void SetMaxTitleSize(bVector2& size);
    void SetMaxTitleWidth(float width);
    void SetMaxTitleHeight(float height);
private:
    FEString* pTitle;
    bVector2 vMaxTitleSize;
};

class FEStatWidget : public FEWidget
{
public:
    FEStatWidget(bool enabled);
    ~FEStatWidget() ;
    void Act(const char*, unsigned int) ;
    void CheckMouse(const char*, float, float) ;
    void Position() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    FEString* GetTitleObject();
    FEString* GetDataObject();
    void SetTitleObject(FEString* string);
    void SetDataObject(FEString* string);
    void SetPos(bVector2& pos) ;
    void SetPosX(float x) ;
    void SetPosY(float y) ;
    void GetDataPos(bVector2& pos);
    float GetDataPosX();
    float GetDataPosY();
    void SetDataPos(bVector2& pos);
    void SetDataPosX(float x);
    void SetDataPosY(float y);
    void GetMaxTitleSize(bVector2& size);
    float GetMaxTitleWidth();
    float GetMaxTitleHeight();
    void GetMaxDataSize(bVector2& size);
    float GetMaxDataWidth();
    float GetMaxDataHeight();
    void SetMaxTitleSize(bVector2& size);
    void SetMaxTitleWidth(float width);
    void SetMaxTitleHeight(float height);
    void SetMaxDataSize(bVector2& size);
    void SetMaxDataWidth(float width);
    void SetMaxDataHeight(float height);
private:
    FEString* pTitle;
    FEString* pData;
    bVector2 vMaxTitleSize, vMaxDataSize, vDataPos;
};

class FEToggleWidget : public FEStatWidget
{
public:
    FEToggleWidget(bool enabled);
    void Act(const char*, unsigned int)  = 0;
    ~FEToggleWidget() ;
    void CheckMouse(const char*, float, float) ;
    void Position() ;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    virtual void BlinkArrows(unsigned int data);
    FEImage* GetLeftImage();
    FEImage* GetRightImage();
    void SetLeftImage(FEImage* image);
    void SetRightImage(FEImage* image);
    bool Update(unsigned int message);
    unsigned int GetEnableScript();
    unsigned int GetDisableScript();
    void SetEnableScript(unsigned int script);
    void SetDisableScript(unsigned int script);
    void SetScript(unsigned int script);
private:
    FEImage* pLeftImage;
    FEImage* pRightImage;
    unsigned int EnableScript, DisableScript;
};

class FEToggleImageWidget : public FEToggleWidget
{
public:
    FEToggleImageWidget(bool enabled);
    ~FEToggleImageWidget() ;
    void Position() ;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    void SetDataImage(FEImage* image);
    FEImage* GetDataImage();
private:
    FEImage* pDataImage;
};

// PC 0051A400 | PS2 _$_8FEWidget
inline FEWidget::~FEWidget()
{}

// PC 0051A490 | PS2 _$_14FEButtonWidget
inline FEButtonWidget::~FEButtonWidget()
{}

// PC 0051A4A0 | PS2 _$_12FEStatWidget
inline FEStatWidget::~FEStatWidget()
{}

// PC 0051A4B0 | PS2 _$_14FEToggleWidget
inline FEToggleWidget::~FEToggleWidget()
{}

// PC 005894B0 | PS2 _$_19FEToggleImageWidget
inline FEToggleImageWidget::~FEToggleImageWidget()
{}

// PC 0051A410 | PS2 Enable__8FEWidget
inline void FEWidget::Enable()
{ bEnabled = true; }

// PC 0051A420 | PS2 Disable__8FEWidget
inline void FEWidget::Disable()
{ bEnabled = false; }

// PC 0051A430 | PS2 SetPos__8FEWidgetR8bVector2
inline void FEWidget::SetPos(bVector2& pos)
{ SetTopLeft(pos); }

// PC 0051A450 | PS2 SetPosX__8FEWidgetf
inline void FEWidget::SetPosX(float x)
{ SetTopLeftX(x); }

// PC 0051A460 | PS2 SetPosY__8FEWidgetf
inline void FEWidget::SetPosY(float y)
{ SetTopLeftY(y); }

// PC 0051F0C0 | PS2 SetPos__14FEButtonWidgetR8bVector2
inline void FEButtonWidget::SetPos(bVector2& pos)
{ SetPosX(pos.x); SetPosY(pos.y); }

// PC 0051A6C0 | PS2 SetPos__12FEStatWidgetR8bVector2
inline void FEStatWidget::SetPos(bVector2& pos)
{ SetPosX(pos.x); SetPosY(pos.y); }

// PC 0050E610 | PS2 GetTitleObject__14FEButtonWidget
inline FEString* FEButtonWidget::GetTitleObject()
{ return pTitle; }

// PC 0050E620 | PS2 GetTitleObject__12FEStatWidget
inline FEString* FEStatWidget::GetTitleObject()
{ return pTitle; }

// PC 0050E630 | PS2 GetDataObject__12FEStatWidget
inline FEString* FEStatWidget::GetDataObject()
{ return pData; }

// PC 0050E640 | PS2 Update__14FEToggleWidgetUi
inline bool FEToggleWidget::Update(unsigned int message)
{ bMovedLastUpdate = true; BlinkArrows(message); return true; }

// PC 005891A0 | PS2 Act__12FEStatWidgetPCcUi
inline void FEStatWidget::Act(const char*, unsigned int)
{}

// PC 005891B0 | PS2 CheckMouse__12FEStatWidgetPCcff
inline void FEStatWidget::CheckMouse(const char*, float, float)
{}

// PC 005891C0 | PS2 SetFocus__12FEStatWidgetPCc
inline void FEStatWidget::SetFocus(const char*)
{}

// PC 005891D0 | PS2 UnsetFocus__12FEStatWidget
inline void FEStatWidget::UnsetFocus()
{}

// PC 0051A434 | PS2 SetTopLeft__8FEWidgetR8bVector2
inline void FEWidget::SetTopLeft(bVector2& top_left)
{ vTopLeft.x = top_left.x; vTopLeft.y = top_left.y; }

// PC 0051A454 | PS2 SetTopLeftX__8FEWidgetf
inline void FEWidget::SetTopLeftX(float x)
{ vTopLeft.x = x; }

// PC 0051A464 | PS2 SetTopLeftY__8FEWidgetf
inline void FEWidget::SetTopLeftY(float y)
{ vTopLeft.y = y; }

inline float FEWidget::GetTopLeftX() { return vTopLeft.x; }

inline float FEWidget::GetTopLeftY() { return vTopLeft.y; }

inline FEObject* FEWidget::GetBacking() { return pBacking; }

inline void FEWidget::SetBackingOffset(float x, float y) { vBackingOffset.x = x; vBackingOffset.y = y; }

inline float FEWidget::GetBackingOffsetX() { return vBackingOffset.x; }

inline float FEWidget::GetBackingOffsetY() { return vBackingOffset.y; }

// PC 005742FE | PS2 GetMaxTitleWidth__14FEButtonWidget
inline float FEButtonWidget::GetMaxTitleWidth()
{ return vMaxTitleSize.x; }

// PC 005742D3 | PS2 GetMaxTitleHeight__14FEButtonWidget
inline float FEButtonWidget::GetMaxTitleHeight()
{ return vMaxTitleSize.y; }

// PC 00588364 | PS2 SetTitleObject__14FEButtonWidgetP8FEString
inline void FEButtonWidget::SetTitleObject(FEString* string)
{ pTitle = string; }

// PC 0058838A | PS2 SetMaxTitleSize__14FEButtonWidgetR8bVector2
inline void FEButtonWidget::SetMaxTitleSize(bVector2& size)
{ vMaxTitleSize.x = size.x; vMaxTitleSize.y = size.y; }

// PC 00588390 | PS2 SetMaxTitleWidth__14FEButtonWidgetf
inline void FEButtonWidget::SetMaxTitleWidth(float width)
{ vMaxTitleSize.x = width; }

// PC 00588399 | PS2 SetMaxTitleHeight__14FEButtonWidgetf
inline void FEButtonWidget::SetMaxTitleHeight(float height)
{ vMaxTitleSize.y = height; }

// PC 00588437 | PS2 SetTitleObject__12FEStatWidgetP8FEString
inline void FEStatWidget::SetTitleObject(FEString* string)
{ pTitle = string; }

// PC 00588448 | PS2 SetDataObject__12FEStatWidgetP8FEString
inline void FEStatWidget::SetDataObject(FEString* string)
{ pData = string; }

// PC 00589236 | PS2 GetMaxTitleWidth__12FEStatWidget
inline float FEStatWidget::GetMaxTitleWidth()
{ return vMaxTitleSize.x; }

// PC 00589206 | PS2 GetMaxTitleHeight__12FEStatWidget
inline float FEStatWidget::GetMaxTitleHeight()
{ return vMaxTitleSize.y; }

// PC 00589267 | PS2 GetMaxDataWidth__12FEStatWidget
inline float FEStatWidget::GetMaxDataWidth()
{ return vMaxDataSize.x; }

// PC 005892BD | PS2 GetDataPosX__12FEStatWidget
inline float FEStatWidget::GetDataPosX()
{ return vDataPos.x; }

// PC 005744E7 | PS2 GetDataPosY__12FEStatWidget
inline float FEStatWidget::GetDataPosY()
{ return vDataPos.y; }

// PC 0058846E | PS2 SetMaxTitleSize__12FEStatWidgetR8bVector2
inline void FEStatWidget::SetMaxTitleSize(bVector2& size)
{ vMaxTitleSize.x = size.x; vMaxTitleSize.y = size.y; }

// PC 00588474 | PS2 SetMaxTitleWidth__12FEStatWidgetf
inline void FEStatWidget::SetMaxTitleWidth(float width)
{ vMaxTitleSize.x = width; }

// PC 0058847D | PS2 SetMaxTitleHeight__12FEStatWidgetf
inline void FEStatWidget::SetMaxTitleHeight(float height)
{ vMaxTitleSize.y = height; }

// PC 00588480 | PS2 SetMaxDataSize__12FEStatWidgetR8bVector2
inline void FEStatWidget::SetMaxDataSize(bVector2& size)
{ vMaxDataSize.x = size.x; vMaxDataSize.y = size.y; }

// PC 00588486 | PS2 SetMaxDataWidth__12FEStatWidgetf
inline void FEStatWidget::SetMaxDataWidth(float width)
{ vMaxDataSize.x = width; }

// PC 0058848F | PS2 SetMaxDataHeight__12FEStatWidgetf
inline void FEStatWidget::SetMaxDataHeight(float height)
{ vMaxDataSize.y = height; }

// PC 00588492 | PS2 SetDataPos__12FEStatWidgetR8bVector2
inline void FEStatWidget::SetDataPos(bVector2& pos)
{ vDataPos.x = pos.x; vDataPos.y = pos.y; }

// PC 00588498 | PS2 SetDataPosX__12FEStatWidgetf
inline void FEStatWidget::SetDataPosX(float x)
{ vDataPos.x = x; }

// PC 005884A1 | PS2 SetDataPosY__12FEStatWidgetf
inline void FEStatWidget::SetDataPosY(float y)
{ vDataPos.y = y; }

// PC 00574570 | PS2 GetLeftImage__14FEToggleWidget
inline FEImage* FEToggleWidget::GetLeftImage()
{ return pLeftImage; }

// PC 0057457C | PS2 GetRightImage__14FEToggleWidget
inline FEImage* FEToggleWidget::GetRightImage()
{ return pRightImage; }

// PC 00588602 | PS2 SetLeftImage__14FEToggleWidgetP7FEImage
inline void FEToggleWidget::SetLeftImage(FEImage* image)
{ pLeftImage = image; }

// PC 00588613 | PS2 SetRightImage__14FEToggleWidgetP7FEImage
inline void FEToggleWidget::SetRightImage(FEImage* image)
{ pRightImage = image; }

// PC 0058941D | PS2 SetDisableScript__14FEToggleWidgetUi
inline void FEToggleWidget::SetDisableScript(unsigned int script)
{ DisableScript = script; }

// PC 00589420 | PS2 GetEnableScript__14FEToggleWidget
inline unsigned int FEToggleWidget::GetEnableScript()
{ return EnableScript; }

// PC 00574687 | PS2 GetDataImage__19FEToggleImageWidget
inline FEImage* FEToggleImageWidget::GetDataImage()
{ return pDataImage; }

// PC 00588772 | PS2 SetDataImage__19FEToggleImageWidgetP7FEImage
inline void FEToggleImageWidget::SetDataImage(FEImage* image)
{ pDataImage = image; }

class FESliderWidget : public FEToggleWidget
{
public:
    FESliderWidget(bool enabled);
    ~FESliderWidget() ;
    virtual void SetInitialValues() = 0;
    void Position() ;
    void Show() ;
    void Hide() ;
    void Enable() ;
    void Disable() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    void SetDataObject(FEString* string);
    void InitSliderObjects(const char* package, const char* name);
    void SetSliderValues(float min, float max, float inc, float cur);
    float GetValue();
    void SetValue(float value);
    void Increment();
    void Decrement();
    void DrawSlider();
    void ToggleSlider(bool on);
    void UpdateSlider(unsigned int msg);
    float GetVertOffset();
    void SetVertOffset(bool offset);
private:
    cSlider Slider;
    float fVertOffset;
};

// PC 0051A4C0 | PS2 _$_14FESliderWidget
inline FESliderWidget::~FESliderWidget()
{}

// PC 0050E660 | PS2 SetSliderValues__14FESliderWidgetffff
inline void FESliderWidget::SetSliderValues(float min, float max, float inc, float cur)
{ Slider.InitValues(min, max, inc, cur, 160.0f); }

// PC 0050E690 | PS2 GetValue__14FESliderWidget
inline float FESliderWidget::GetValue()
{ return Slider.GetValue(); }

// PC 0050E6A0 | PS2 SetValue__14FESliderWidgetf
inline void FESliderWidget::SetValue(float value)
{ Slider.SetValue(value); }

// PC 0050E6B0 | PS2 DrawSlider__14FESliderWidget
inline void FESliderWidget::DrawSlider()
{ Slider.Draw(); }

// PC 00574ABE | PS2 ToggleSlider__14FESliderWidgetb
inline void FESliderWidget::ToggleSlider(bool on)
{ Slider.ToggleVisible(on); }

class FEInputWidget : public FEStatWidget
{
public:
    FEInputWidget(unsigned int max_input_length, const char* init_text, unsigned int edit_mode, bool enabled);
    ~FEInputWidget() ;
    void Act(const char* parent_pkg, unsigned int data) ;
    void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) ;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    void SetInputFocus();
    void SetInputText(const char* text);
    const char* GetInputText();
    void SetEditMode(unsigned int mode);
    unsigned int GetEditMode();
    void SetTitle(const char* text);
    const char* GetTitle();
    unsigned int GetMaxInputLength();
private:
    char InputText[156], Title[156];
    unsigned int MaxInputLength, EditMode;
};

class FEDateWidget : public FEStatWidget
{
    // Native UIDateMenu reads this widget's existing callback package directly.
    friend class UIDateMenu;
public:
    FEDateWidget(bool enabled);
    ~FEDateWidget() ;
    void Act(const char*, unsigned int)  = 0;
    void CheckMouse(const char*, float, float) ;
    // Both pure slots are present in the original PC FEDateWidget table.
    void Draw()  = 0;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char*) ;
    void UnsetFocus() ;
    virtual const char* GetHeaderText();
    virtual int GetMaxYear();
    void SetDate(int day, int month, int year);
    void GetDate(int* day, int* month, int* year);
    void SetPackageName(const char* name);
private:
    int mDay, mMonth, mYear;
    const char* mPkgName;
};

// PC 0051A4D0 | PS2 _$_13FEInputWidget
inline FEInputWidget::~FEInputWidget()
{}

// PC 0051A4E0 | PS2 _$_12FEDateWidget
inline FEDateWidget::~FEDateWidget()
{}

// PC 0050E6C0 | PS2 SetInputText__13FEInputWidgetPCc
inline void FEInputWidget::SetInputText(const char* text)
{ bStrNCpy(InputText, text, 155); }

// PC 00521520 | PS2 GetHeaderText__12FEDateWidget
inline const char* FEDateWidget::GetHeaderText()
{ return ""; }

// PC 00589740 | PS2 GetMaxYear__12FEDateWidget
inline int FEDateWidget::GetMaxYear()
{ return 2015; }

inline void FEWidget::GetTopLeft(bVector2& top_left) { top_left.x = vTopLeft.x; top_left.y = vTopLeft.y; }

inline void FEWidget::GetSize(bVector2& size) { size.x = vSize.x; size.y = vSize.y; }

// Native PC size0x5C. Original named prefix ends0x58; the final real
// scroll-direction state has an authorized temporary name recorded in R23.
class FEScrollBar
{
public:
    FEScrollBar(const char* package, const char* name, bool vertical, bool resize, bool arrows_only);
    void Update(int visible, int total, int current, int item);
    void UpdateMouse();
    void SetArrow1Visibility(bool visible);
    void SetArrow2Visibility(bool visible);
    void SetBackingVisibility(bool visible);
    void SetArrow1Dim(bool dim);
    void SetArrow2Dim(bool dim);
    bool IsVisible();
private:
    void SetPosResized(int visible, int total, int current);
    void SetPosNonResized(int visible, int total, int current);
    void UpdateArrowsMouse();
    void UpdateHandleMouse();
    void UpdateBackingMouse();
    void SetMouseVisibilityPC(bool visible);
    void SetVisible(FEObject* object);
    void SetInvisible(FEObject* object);
    void SetArrowVisibility(int arrow, bool visible);
    bool bVertical, bResizeHandle, bHandleGrabbed, bArrowsOnly, bVisible;
    bVector2 vGrabbedPos, vCurPos, vGrabOffset, vBackingPos, vBackingSize, vHandleMinSize;
    float fSegSize;
    Timer ScrollTime;
    FEObject *pBacking, *pHandle, *pFirstArrow, *pSecondArrow, *pFirstBackingEnd, *pSecondBackingEnd;
public:
    // R25 corrects only the unproved R23 visibility hypothesis for this
    // temporary PC field: native Scrollerina reads the word directly at+58.
    int pcScrollDirection;
};

enum eScrollDir { eSD_PREV = -1, eSD_NEXT = 1, eSD_PAGE_PREV = -10000, eSD_PAGE_NEXT = 10000, eSD_NONE = 10001 };

class MenuScreen;
class FEngFont;
class CTextScroller
{
public:
    CTextScroller();
    ~CTextScroller();
    bool PreAllocate(int);
    void Initialise(MenuScreen*, int, int, char*, FEngFont*);
    void UseScrollBar(FEScrollBar*);
    void SetScrollMessages(unsigned int, unsigned int);
    void SetText(short*);
    void SetTextHash(unsigned int);
    void Scroll(int);
    bool HandleNotificationMessage(unsigned int);
    int GetNumVisibleLines();
    int GetNumLines();
    int GetTopLine();
private:
    unsigned int CalculateMemorySize(int lines, int characters);
    void Display(int);
    void AddLine(short*, int);
    void WordWrapCountLinesAndChars(short*, short*, int&, int&);
    int WordWrapAddLines(short*, short*, bool, int*);
    short* FindCR(short*);
    short* FindEND(short*);
    void UpdateScrollBar();
    MenuScreen* m_pOwner;
    FEngFont* m_pFont;
    FEScrollBar* m_pScrollBar;
    char m_TextBoxNameTemplate[32];
    int m_ViewWidth, m_ViewVisibleLines, m_NumAddedLines;
    short** m_pLines;
    char* m_pRawDataBlock;
    unsigned int m_DataBlockSize, m_DataBlockCurPos;
    int m_TopLine;
    unsigned int m_ScrollDownMsg, m_ScrollUpMsg;
};

inline int CTextScroller::GetNumVisibleLines() { return m_ViewVisibleLines; }

inline int CTextScroller::GetNumLines() { return m_NumAddedLines; }

inline int CTextScroller::GetTopLine() { return m_TopLine; }

inline unsigned int CTextScroller::CalculateMemorySize(int lines, int characters) { return static_cast<unsigned int>(lines) * 4u + static_cast<unsigned int>(characters) * 2u; }

inline bool FEWidget::MovedLastUpdate() { return bMovedLastUpdate; }

inline bool FEWidget::IsEnabled() { return bEnabled; }

inline void FEWidget::SetBacking(FEObject* object) { pBacking = object; }

inline void FEWidget::SetWidth(float value) { vSize.x = std::fabs(value); }

inline void FEWidget::SetHeight(float value) { vSize.y = std::fabs(value); }

// PC 0058889B | PS2 InitSliderObjects__14FESliderWidgetPCcT1
inline void FESliderWidget::InitSliderObjects(const char* package, const char* name)
{ Slider.InitObjects(package, name); }


inline void FEScrollBar::SetArrow1Visibility(bool visible) { SetArrowVisibility(1,visible); }


inline void FEScrollBar::SetArrow2Visibility(bool visible) { SetArrowVisibility(2,visible); }


inline unsigned int FEInputWidget::GetMaxInputLength() { return MaxInputLength; }


inline unsigned int FEInputWidget::GetEditMode() { return EditMode; }


inline const char* FEInputWidget::GetTitle() { return Title; }


inline const char* FEInputWidget::GetInputText() { return InputText; }


inline void FEInputWidget::SetEditMode(unsigned int mode) { EditMode=mode; }


inline float FESliderWidget::GetVertOffset() { return fVertOffset; }


inline void FEDateWidget::GetDate(int* pDay,int* pMonth,int* pYear) { *pDay=mDay; *pMonth=mMonth; *pYear=mYear; }


inline void FEDateWidget::SetDate(int d,int m,int y) { mDay=d; mMonth=m; mYear=y; }


inline void FEDateWidget::SetPackageName(const char* pName) { mPkgName=pName; }

// Native inlined call in CustomTuningScreen::ShowHelpBlurb, 005A6298..005A62A7.
inline void CTextScroller::UseScrollBar(FEScrollBar* pScrollBar)
{ m_pScrollBar = pScrollBar; }
