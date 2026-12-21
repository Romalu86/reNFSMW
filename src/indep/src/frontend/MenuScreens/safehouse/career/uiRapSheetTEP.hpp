#pragma once
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetTEP : public UIWidgetMenu {
    friend struct PursuitHistoryLayout;
public: uiRapSheetTEP(ScreenConstructorData*); ~uiRapSheetTEP() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ; unsigned int button_pressed; unsigned int focusedButtonHash_; int num_pursuits;
};

inline uiRapSheetTEP::~uiRapSheetTEP()
{

}
