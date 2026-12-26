#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetCTSDatum : public ArrayDatum {
public: RapSheetCTSDatum(int num_times,unsigned int item_name,int total_value); ~RapSheetCTSDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    int getNumTimes(); unsigned int getItemHash(); int getTotalValue();
private: int times; unsigned int itemHash; int value;
};

inline int RapSheetCTSDatum::getNumTimes() {  return times; }
inline unsigned int RapSheetCTSDatum::getItemHash() {  return itemHash; }
inline int RapSheetCTSDatum::getTotalValue() {  return value; }

class RapSheetCTSArraySlot : public ArraySlot {
public: RapSheetCTSArraySlot(FEString* times,FEString* item,FEString* value); ~RapSheetCTSArraySlot() ; void Update(ArrayDatum* datum,bool isSelected) ;
private: FEString *pTimes,*pItem,*pValue;
};
class uiRapSheetCTS : public ArrayScrollerMenu {
public: uiRapSheetCTS(ScreenConstructorData* sd); ~uiRapSheetCTS() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader() ;
private: void Setup();
};

inline void RapSheetCTSDatum::NotificationMessage(unsigned int msg , FEObject* pobj , unsigned int param1 , unsigned int param2 )
{

}

inline RapSheetCTSDatum::~RapSheetCTSDatum()
{

}

inline RapSheetCTSArraySlot::RapSheetCTSArraySlot(FEString* times, FEString* item, FEString* value) : ArraySlot(times),pTimes(times),pItem(item),pValue(value)
{

}

inline RapSheetCTSArraySlot::~RapSheetCTSArraySlot()
{

}

inline RapSheetCTSDatum::RapSheetCTSDatum(int num_times, unsigned int item_name, int total_value) : ArrayDatum(0,0),times(num_times),itemHash(item_name),value(total_value)
{}

inline uiRapSheetCTS::~uiRapSheetCTS()
{

}
