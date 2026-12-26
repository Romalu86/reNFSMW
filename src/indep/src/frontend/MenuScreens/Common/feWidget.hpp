#include <cmath>
#include "../../../misc/Timer.hpp"
#include "../../../../bware/inc/bware.hpp"
#include "Slider.hpp"
#pragma once
#include "../../../../bware/inc/bList.hpp"
#include "../../../../bware/inc/bMath.hpp"
#include "../../../feng/FEString.h"
#include "../../../feng/FEImage.h"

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
    void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) ;
    void Position() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char* parent_pkg) ;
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
    void Act(const char* parent_pkg, unsigned int data) ;
    void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) ;
    void Position() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char* parent_pkg) ;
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
    void Act(const char* packageName, unsigned int message)  = 0;
    ~FEToggleWidget() ;
    void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) ;
    void Position() ;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char* parent_pkg) ;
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
    void SetFocus(const char* parent_pkg) ;
    void UnsetFocus() ;
    void SetDataImage(FEImage* image);
    FEImage* GetDataImage();
private:
    FEImage* pDataImage;
};

inline FEWidget::~FEWidget()
{}

inline FEButtonWidget::~FEButtonWidget()
{}

inline FEStatWidget::~FEStatWidget()
{}

inline FEToggleWidget::~FEToggleWidget()
{}

inline FEToggleImageWidget::~FEToggleImageWidget()
{}

inline void FEWidget::Enable()
{ bEnabled = true; }

inline void FEWidget::Disable()
{ bEnabled = false; }

inline void FEWidget::SetPos(bVector2& pos)
{ SetTopLeft(pos); }

inline void FEWidget::SetPosX(float x)
{ SetTopLeftX(x); }

inline void FEWidget::SetPosY(float y)
{ SetTopLeftY(y); }

inline void FEButtonWidget::SetPos(bVector2& pos)
{ SetPosX(pos.x); SetPosY(pos.y); }

inline void FEStatWidget::SetPos(bVector2& pos)
{ SetPosX(pos.x); SetPosY(pos.y); }

inline FEString* FEButtonWidget::GetTitleObject()
{ return pTitle; }

inline FEString* FEStatWidget::GetTitleObject()
{ return pTitle; }

inline FEString* FEStatWidget::GetDataObject()
{ return pData; }

inline bool FEToggleWidget::Update(unsigned int message)
{ bMovedLastUpdate = true; BlinkArrows(message); return true; }

inline void FEStatWidget::Act(const char* parent_pkg, unsigned int data)
{}

inline void FEStatWidget::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{}

inline void FEStatWidget::SetFocus(const char* parent_pkg)
{}

inline void FEStatWidget::UnsetFocus()
{}

inline void FEWidget::SetTopLeft(bVector2& top_left)
{ vTopLeft.x = top_left.x; vTopLeft.y = top_left.y; }

inline void FEWidget::SetTopLeftX(float x)
{ vTopLeft.x = x; }

inline void FEWidget::SetTopLeftY(float y)
{ vTopLeft.y = y; }

inline float FEWidget::GetTopLeftX() { return vTopLeft.x; }

inline float FEWidget::GetTopLeftY() { return vTopLeft.y; }

inline FEObject* FEWidget::GetBacking() { return pBacking; }

inline void FEWidget::SetBackingOffset(float x, float y) { vBackingOffset.x = x; vBackingOffset.y = y; }

inline float FEWidget::GetBackingOffsetX() { return vBackingOffset.x; }

inline float FEWidget::GetBackingOffsetY() { return vBackingOffset.y; }

inline float FEButtonWidget::GetMaxTitleWidth()
{ return vMaxTitleSize.x; }

inline float FEButtonWidget::GetMaxTitleHeight()
{ return vMaxTitleSize.y; }

inline void FEButtonWidget::SetTitleObject(FEString* string)
{ pTitle = string; }

inline void FEButtonWidget::SetMaxTitleSize(bVector2& size)
{ vMaxTitleSize.x = size.x; vMaxTitleSize.y = size.y; }

inline void FEButtonWidget::SetMaxTitleWidth(float width)
{ vMaxTitleSize.x = width; }

inline void FEButtonWidget::SetMaxTitleHeight(float height)
{ vMaxTitleSize.y = height; }

inline void FEStatWidget::SetTitleObject(FEString* string)
{ pTitle = string; }

inline void FEStatWidget::SetDataObject(FEString* string)
{ pData = string; }

inline float FEStatWidget::GetMaxTitleWidth()
{ return vMaxTitleSize.x; }

inline float FEStatWidget::GetMaxTitleHeight()
{ return vMaxTitleSize.y; }

inline float FEStatWidget::GetMaxDataWidth()
{ return vMaxDataSize.x; }

inline float FEStatWidget::GetDataPosX()
{ return vDataPos.x; }

inline float FEStatWidget::GetDataPosY()
{ return vDataPos.y; }

inline void FEStatWidget::SetMaxTitleSize(bVector2& size)
{ vMaxTitleSize.x = size.x; vMaxTitleSize.y = size.y; }

inline void FEStatWidget::SetMaxTitleWidth(float width)
{ vMaxTitleSize.x = width; }

inline void FEStatWidget::SetMaxTitleHeight(float height)
{ vMaxTitleSize.y = height; }

inline void FEStatWidget::SetMaxDataSize(bVector2& size)
{ vMaxDataSize.x = size.x; vMaxDataSize.y = size.y; }

inline void FEStatWidget::SetMaxDataWidth(float width)
{ vMaxDataSize.x = width; }

inline void FEStatWidget::SetMaxDataHeight(float height)
{ vMaxDataSize.y = height; }

inline void FEStatWidget::SetDataPos(bVector2& pos)
{ vDataPos.x = pos.x; vDataPos.y = pos.y; }

inline void FEStatWidget::SetDataPosX(float x)
{ vDataPos.x = x; }

inline void FEStatWidget::SetDataPosY(float y)
{ vDataPos.y = y; }

inline FEImage* FEToggleWidget::GetLeftImage()
{ return pLeftImage; }

inline FEImage* FEToggleWidget::GetRightImage()
{ return pRightImage; }

inline void FEToggleWidget::SetLeftImage(FEImage* image)
{ pLeftImage = image; }

inline void FEToggleWidget::SetRightImage(FEImage* image)
{ pRightImage = image; }

inline void FEToggleWidget::SetDisableScript(unsigned int script)
{ DisableScript = script; }

inline unsigned int FEToggleWidget::GetEnableScript()
{ return EnableScript; }

inline FEImage* FEToggleImageWidget::GetDataImage()
{ return pDataImage; }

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
    void SetFocus(const char* parent_pkg) ;
    void UnsetFocus() ;
    void SetDataObject(FEString* string);
    void InitSliderObjects(const char* pkg_name, const char* name);
    void SetSliderValues(float min, float max, float inc, float cur);
    float GetValue();
    void SetValue(float value);
    void Increment();
    void Decrement();
    void DrawSlider();
    void ToggleSlider(bool on);
    void UpdateSlider(unsigned int msg);
    float GetVertOffset();
    void SetVertOffset(bool vertOffset);
private:
    cSlider Slider;
    float fVertOffset;
};

inline FESliderWidget::~FESliderWidget()
{}

inline void FESliderWidget::SetSliderValues(float min, float max, float inc, float cur)
{ Slider.InitValues(min, max, inc, cur, 160.0f); }

inline float FESliderWidget::GetValue()
{ return Slider.GetValue(); }

inline void FESliderWidget::SetValue(float value)
{ Slider.SetValue(value); }

inline void FESliderWidget::DrawSlider()
{ Slider.Draw(); }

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
    void SetFocus(const char* parent_pkg) ;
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

    friend class UIDateMenu;
public:
    FEDateWidget(bool enabled);
    ~FEDateWidget() ;
    void Act(const char* packageName, unsigned int message)  = 0;
    void CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y) ;

    void Draw()  = 0;
    void Enable() ;
    void Disable() ;
    void Show() ;
    void Hide() ;
    void SetFocus(const char* parent_pkg) ;
    void UnsetFocus() ;
    virtual const char* GetHeaderText();
    virtual int GetMaxYear();
    void SetDate(int day, int month, int year);
    void GetDate(int* pDay, int* pMonth, int* pYear);
    void SetPackageName(const char* pName);
private:
    int mDay, mMonth, mYear;
    const char* mPkgName;
};

inline FEInputWidget::~FEInputWidget()
{}

inline FEDateWidget::~FEDateWidget()
{}

inline void FEInputWidget::SetInputText(const char* text)
{ bStrNCpy(InputText, text, 155); }

inline const char* FEDateWidget::GetHeaderText()
{ return ""; }

inline int FEDateWidget::GetMaxYear()
{ return 2015; }

inline void FEWidget::GetTopLeft(bVector2& top_left) { top_left.x = vTopLeft.x; top_left.y = vTopLeft.y; }

inline void FEWidget::GetSize(bVector2& size) { size.x = vSize.x; size.y = vSize.y; }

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
    void SetArrowVisibility(int arrow_num, bool visible);
    bool bVertical, bResizeHandle, bHandleGrabbed, bArrowsOnly, bVisible;
    bVector2 vGrabbedPos, vCurPos, vGrabOffset, vBackingPos, vBackingSize, vHandleMinSize;
    float fSegSize;
    Timer ScrollTime;
    FEObject *pBacking, *pHandle, *pFirstArrow, *pSecondArrow, *pFirstBackingEnd, *pSecondBackingEnd;
public:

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
    bool PreAllocate(int BytesToAllocate);
    void Initialise(MenuScreen* pOwner, int ViewWidth, int ViewLines, char* pTextDisplayNameTempl, FEngFont* pFont);
    void UseScrollBar(FEScrollBar* pScrollBar);
    void SetScrollMessages(unsigned int previousMessage, unsigned int nextMessage);
    void SetText(short* pText);
    void SetTextHash(unsigned int language_hash);
    void Scroll(int Amount);
    bool HandleNotificationMessage(unsigned int Msg);
    int GetNumVisibleLines();
    int GetNumLines();
    int GetTopLine();
private:
    unsigned int CalculateMemorySize(int lines, int characters);
    void Display(int TopLine);
    void AddLine(short* pLine, int Size);
    void WordWrapCountLinesAndChars(short* pTextStart, short* pTextEnd, int& NumLines, int& NumChars);
    int WordWrapAddLines(short* pTextStart, short* pTextEnd, bool bCountOnly, int* pNumCharsOut);
    short* FindCR(short* pText);
    short* FindEND(short* pText);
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

inline void FESliderWidget::InitSliderObjects(const char* pkg_name, const char* name)
{ Slider.InitObjects(pkg_name, name); }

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

inline void CTextScroller::UseScrollBar(FEScrollBar* pScrollBar)
{ m_pScrollBar = pScrollBar; }
