#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetRS : public MenuScreen {
public: uiRapSheetRS(ScreenConstructorData*); ~uiRapSheetRS() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader();
};

inline uiRapSheetRS::~uiRapSheetRS()
{

}
