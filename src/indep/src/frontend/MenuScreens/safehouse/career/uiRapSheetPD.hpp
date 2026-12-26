#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetPD : public MenuScreen {
public: uiRapSheetPD(ScreenConstructorData* sd); ~uiRapSheetPD() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void Setup(); int pursuit_number;
};

inline uiRapSheetPD::~uiRapSheetPD()
{

}
