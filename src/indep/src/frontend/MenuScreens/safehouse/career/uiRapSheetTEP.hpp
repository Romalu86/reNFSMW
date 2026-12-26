#pragma once
#include "../../common/feUIWidgetMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetTEP : public UIWidgetMenu {
    friend struct PursuitHistoryLayout;
public: uiRapSheetTEP(ScreenConstructorData* sd); ~uiRapSheetTEP() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void Setup() ; unsigned int button_pressed; unsigned int focusedButtonHash_; int num_pursuits;
};

inline uiRapSheetTEP::~uiRapSheetTEP()
{

}
