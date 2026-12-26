#pragma once
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetMain : public UIWidgetMenu {
public: uiRapSheetMain(ScreenConstructorData* sd); ~uiRapSheetMain() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void RefreshHeader(); unsigned int button_pressed; unsigned int focusedButtonHash_;
};

inline uiRapSheetMain::~uiRapSheetMain()
{

}
