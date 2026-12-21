#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetRankings : public MenuScreen {
public: uiRapSheetRankings(ScreenConstructorData*); ~uiRapSheetRankings() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader(); static bool career_view;
private: void Setup(); void PrintRanking(unsigned int,unsigned int,ePursuitDetailTypes); unsigned int button_pressed,init_button; unsigned int focusedButtonHash_;
};

inline uiRapSheetRankings::~uiRapSheetRankings()
{

}
