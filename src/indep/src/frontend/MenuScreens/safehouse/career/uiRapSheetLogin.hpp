#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetLogin : public MenuScreen {
public: uiRapSheetLogin(ScreenConstructorData*); ~uiRapSheetLogin() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader();
private: void Setup(); int screen; bool returnToMainMenu;
};

inline uiRapSheetLogin::~uiRapSheetLogin()
{

}
