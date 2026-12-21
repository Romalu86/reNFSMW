#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"

// Native ScrollBar includes its real R23 temporary mouse word at+58.
// Later fields are original named members with independently traced PC offsets.
class UIWidgetMenu : public MenuScreen
{
public:
    UIWidgetMenu(ScreenConstructorData* data);
    ~UIWidgetMenu() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int, eMenuSoundTriggers) ;
    void StorePrevNotification(unsigned int, FEObject*, unsigned int, unsigned int);
    FEWidget* GetWidget(unsigned int);
    unsigned int GetNumWidgets();
protected:
    FEWidget* FindWidgetAtPC(float x,float y);
    void UpdateMousePC();
    void UpdateMouseScrollPC();
    void Scroll(eScrollDir);
    void ScrollWrapped(eScrollDir);
    void ScrollView(int);
    void PageUp();
    void PageDown();
    unsigned int AddButtonOption(FEButtonWidget*);
    unsigned int AddStatOption(FEStatWidget*);
    unsigned int AddToggleOption(FEToggleWidget*, bool);
    unsigned int AddToggleImageOption(FEToggleImageWidget*, bool);
    unsigned int AddSliderOption(FESliderWidget*, bool);
    unsigned int AddInputOption(FEInputWidget*);
    unsigned int AddDateOption(FEDateWidget*);
    void SetDoneButton(const char*);
    FEString* GetCurrentFEString(const char*);
    FEImage* GetCurrentFEImage(const char*);
    FEObject* GetCurrentFEObject(const char*);
    virtual void Setup();
    void ClearWidgets();
    void RefreshWidgets();
    void SetInitialOption(int);
    void SetOption(FEWidget*);
    void SetInitialPositions();
    void Reposition();
    void Reset();
    void UpdateCursorPos();
    void IncrementStartPos();
    void SetWidgetStartPos(bVector2&);
    void SetWidgetStartX(float);
    void SetWidgetStartY(float);
    void SyncViewToSelection();
    void SetScrollWrapped(bool);
    unsigned int GetWidgetIndex(FEWidget*);
    FEInputWidget* GetCurrentInputWidget();
    bTList<FEWidget> Options;
    FEWidget *pCurrentOption, *pViewTop;
    FEObject *pTitleMaster, *pDataMaster, *pPrevButtonObj;
    FEString* pDoneText;
    FEObject *pDone, *pCursor;
    FEScrollBar ScrollBar;
    const char *pTitleName, *pDataName, *pDataImageName, *pBackingName,
               *pLeftArrowName, *pRightArrowName, *pSliderName;
    bVector2 vWidgetStartPos, vLastWidgetPos, vWidgetSize, vMaxTitleSize,
             vMaxDataSize, vDataPos, vWidgetSpacing;
    unsigned int iIndexToAdd, iLastSelectedIndex, iMaxWidgetsOnScreen,
                 iPrevButtonMessage, iPrevParam1, iPrevParam2;
    bool bScrollWrapped, bCurrentOptionSet, bHasScrollBar, bViewNeedsSync, bAllowScroll;
};

// PC 00528E90 | PS2 Setup__12UIWidgetMenu
inline void UIWidgetMenu::Setup()
{}

// PC 00528E30 | PS2 _$_12UIWidgetMenu
inline UIWidgetMenu::~UIWidgetMenu()
{}


inline FEInputWidget* UIWidgetMenu::GetCurrentInputWidget() { return static_cast<FEInputWidget*>(pCurrentOption); }
