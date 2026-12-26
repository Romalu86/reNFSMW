#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetLogin : public MenuScreen {
public: uiRapSheetLogin(ScreenConstructorData* sd); ~uiRapSheetLogin() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader();
private: void Setup(); int screen; bool returnToMainMenu;
};

inline uiRapSheetLogin::~uiRapSheetLogin()
{

}
