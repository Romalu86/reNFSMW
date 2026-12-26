#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetRS : public MenuScreen {
public: uiRapSheetRS(ScreenConstructorData* sd); ~uiRapSheetRS() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader();
};

inline uiRapSheetRS::~uiRapSheetRS()
{

}
