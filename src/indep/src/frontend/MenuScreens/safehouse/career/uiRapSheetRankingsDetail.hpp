#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetRankingsDatum : public ArrayDatum {
public: RapSheetRankingsDatum(unsigned int item_num,unsigned int player_hash,unsigned int car_hash,float val); ~RapSheetRankingsDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    unsigned int getItemNum(); unsigned int getPlayerName(); unsigned int getCarName(); float getValue();
private: unsigned int itemNum,nameHash,carHash; float value;
};
class RapSheetRankingsArraySlot : public ArraySlot {
public: RapSheetRankingsArraySlot(FEString* item_num,FEString* player_name,FEString* car_name,FEString* value); ~RapSheetRankingsArraySlot() ; void Update(ArrayDatum* datum,bool isSelected) ;
protected: FEString *pItemNum,*pPlayerName,*pCarName,*pValue;
};
class RapSheetRankingsTimerArraySlot : public RapSheetRankingsArraySlot {
public: RapSheetRankingsTimerArraySlot(FEString* item_num,FEString* player_name,FEString* car_name,FEString* value); ~RapSheetRankingsTimerArraySlot() ; void Update(ArrayDatum* datum,bool isSelected) ;
};
class uiRapSheetRankingsDetail : public ArrayScrollerMenu {
public: uiRapSheetRankingsDetail(ScreenConstructorData* sd); ~uiRapSheetRankingsDetail() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader() ; static bool career_view;
private: void Setup(); void SetupCostToState(); void UpdateHighlight(); ePursuitDetailTypes rank_type; int player_rank;
};

inline void RapSheetRankingsDatum::NotificationMessage(unsigned int msg , FEObject* pobj , unsigned int param1 , unsigned int param2 )
{

}

inline RapSheetRankingsDatum::~RapSheetRankingsDatum()
{

}

inline RapSheetRankingsArraySlot::RapSheetRankingsArraySlot(FEString* item_num, FEString* player_name, FEString* car_name, FEString* value) : ArraySlot(item_num),pItemNum(item_num),pPlayerName(player_name),pCarName(car_name),pValue(value)
{

}

inline RapSheetRankingsArraySlot::~RapSheetRankingsArraySlot()
{

}

inline RapSheetRankingsTimerArraySlot::RapSheetRankingsTimerArraySlot(FEString* item_num, FEString* player_name, FEString* car_name, FEString* value) : RapSheetRankingsArraySlot(item_num,player_name,car_name,value)
{

}

inline RapSheetRankingsTimerArraySlot::~RapSheetRankingsTimerArraySlot()
{

}

inline RapSheetRankingsDatum::RapSheetRankingsDatum(unsigned int item_num, unsigned int player_hash, unsigned int car_hash, float val) : ArrayDatum(0,0),itemNum(item_num),nameHash(player_hash),carHash(car_hash),value(val)
{}

inline uiRapSheetRankingsDetail::~uiRapSheetRankingsDetail()
{

}

inline unsigned int RapSheetRankingsDatum::getItemNum() { return itemNum; }

inline unsigned int RapSheetRankingsDatum::getPlayerName() { return nameHash; }

inline unsigned int RapSheetRankingsDatum::getCarName() { return carHash; }

inline float RapSheetRankingsDatum::getValue() { return value; }
