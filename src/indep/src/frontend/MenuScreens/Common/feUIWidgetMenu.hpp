#pragma once
#include "FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"

class UIWidgetMenu : public MenuScreen
{
public:
    UIWidgetMenu(ScreenConstructorData* data);
    ~UIWidgetMenu() ;
    void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe) ;
    void StorePrevNotification(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2);
    FEWidget* GetWidget(unsigned int id);
    unsigned int GetNumWidgets();
protected:
    FEWidget* FindWidgetAtPC(float x,float y);
    void UpdateMousePC();
    void UpdateMouseScrollPC();
    void Scroll(eScrollDir dir);
    void ScrollWrapped(eScrollDir dir);
    void ScrollView(int dir);
    void PageUp();
    void PageDown();
    unsigned int AddButtonOption(FEButtonWidget* option);
    unsigned int AddStatOption(FEStatWidget* option);
    unsigned int AddToggleOption(FEToggleWidget* option, bool use_arrow);
    unsigned int AddToggleImageOption(FEToggleImageWidget* option, bool use_arrow);
    unsigned int AddSliderOption(FESliderWidget* option, bool use_arrow);
    unsigned int AddInputOption(FEInputWidget* option);
    unsigned int AddDateOption(FEDateWidget* option);
    void SetDoneButton(const char* doneButton);
    FEString* GetCurrentFEString(const char* string_name);
    FEImage* GetCurrentFEImage(const char* img_name);
    FEObject* GetCurrentFEObject(const char* name);
    virtual void Setup();
    void ClearWidgets();
    void RefreshWidgets();
    void SetInitialOption(int number);
    void SetOption(FEWidget* opt);
    void SetInitialPositions();
    void Reposition();
    void Reset();
    void UpdateCursorPos();
    void IncrementStartPos();
    void SetWidgetStartPos(bVector2& pos);
    void SetWidgetStartX(float x);
    void SetWidgetStartY(float y);
    void SyncViewToSelection();
    void SetScrollWrapped(bool wrapped);
    unsigned int GetWidgetIndex(FEWidget* opt);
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

inline void UIWidgetMenu::Setup()
{}

inline UIWidgetMenu::~UIWidgetMenu()
{}

inline FEInputWidget* UIWidgetMenu::GetCurrentInputWidget() { return static_cast<FEInputWidget*>(pCurrentOption); }
