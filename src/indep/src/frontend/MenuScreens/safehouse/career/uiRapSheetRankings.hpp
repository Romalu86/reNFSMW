#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class uiRapSheetRankings : public MenuScreen {
public: uiRapSheetRankings(ScreenConstructorData* sd); ~uiRapSheetRankings() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader(); static bool career_view;
private: void Setup(); void PrintRanking(unsigned int fe_rank,unsigned int button_hash,ePursuitDetailTypes type); unsigned int button_pressed,init_button; unsigned int focusedButtonHash_;
};

inline uiRapSheetRankings::~uiRapSheetRankings()
{

}
