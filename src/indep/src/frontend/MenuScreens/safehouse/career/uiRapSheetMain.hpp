#pragma once
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetMain : public UIWidgetMenu {
public: uiRapSheetMain(ScreenConstructorData*); ~uiRapSheetMain() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void RefreshHeader(); unsigned int button_pressed; unsigned int focusedButtonHash_;
};

inline uiRapSheetMain::~uiRapSheetMain()
{

}
