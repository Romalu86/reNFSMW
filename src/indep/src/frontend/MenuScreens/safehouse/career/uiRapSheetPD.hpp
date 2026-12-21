#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetPD : public MenuScreen {
public: uiRapSheetPD(ScreenConstructorData*); ~uiRapSheetPD() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup(); int pursuit_number;
};

inline uiRapSheetPD::~uiRapSheetPD()
{

}
