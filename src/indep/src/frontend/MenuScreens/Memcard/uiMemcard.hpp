#pragma once
#include "uiMemcardBase.hpp"
// Original derived classes add no fields to the complete native base0x88.
class UIMemcardBoot : public UIMemcardBase {
public:
    UIMemcardBoot(ScreenConstructorData*);~UIMemcardBoot() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class UIMemcardMain : public UIMemcardBase {
public:
    UIMemcardMain(ScreenConstructorData*);~UIMemcardMain() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void DoSelect(const char*) ;void SetPopupWindow(UIMemcardList*);
    void SetCurrentItemFlag(int);void ListDone();
};


inline UIMemcardMain::~UIMemcardMain() {}


inline void UIMemcardMain::SetPopupWindow(UIMemcardList* child) { m_pChild=child; }
