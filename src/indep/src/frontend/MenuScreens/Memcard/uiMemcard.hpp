#pragma once
#include "uiMemcardBase.hpp"

class UIMemcardBoot : public UIMemcardBase {
public:
    UIMemcardBoot(ScreenConstructorData* sd);~UIMemcardBoot() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class UIMemcardMain : public UIMemcardBase {
public:
    UIMemcardMain(ScreenConstructorData* sd);~UIMemcardMain() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    void DoSelect(const char* pName) ;void SetPopupWindow(UIMemcardList* pChild);
    void SetCurrentItemFlag(int currentItemFlag);void ListDone();
};

inline UIMemcardMain::~UIMemcardMain() {}

inline void UIMemcardMain::SetPopupWindow(UIMemcardList* pChild) { m_pChild=pChild; }
