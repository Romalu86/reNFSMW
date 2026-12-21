#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
// Original class has no own fields. Inherited IconScroller/ArrayScroller ABI
// remains partial; accepting this constructor does not accept a factory.
class UIQRMainMenu : public IconScrollerMenu {
public:
    UIQRMainMenu(ScreenConstructorData*);~UIQRMainMenu() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void RefreshHeader() ;
private:
    void Setup() ;
};


inline UIQRMainMenu::~UIQRMainMenu() {}
