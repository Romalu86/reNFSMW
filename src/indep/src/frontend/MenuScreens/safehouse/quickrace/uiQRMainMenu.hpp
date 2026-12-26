#pragma once
#include "../../common/FEIconScrollerMenu.hpp"

class UIQRMainMenu : public IconScrollerMenu {
public:
    UIQRMainMenu(ScreenConstructorData* sd);~UIQRMainMenu() ;
    void NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2) ;
    void RefreshHeader() ;
private:
    void Setup() ;
};

inline UIQRMainMenu::~UIQRMainMenu() {}
