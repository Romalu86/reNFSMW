#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetCTSDatum : public ArrayDatum {
public: RapSheetCTSDatum(int,unsigned int,int); ~RapSheetCTSDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    int getNumTimes(); unsigned int getItemHash(); int getTotalValue();
private: int times; unsigned int itemHash; int value;
};

inline int RapSheetCTSDatum::getNumTimes() { static_assert(offsetof(RapSheetCTSDatum,times)==0x18,"offsetof(RapSheetCTSDatum,times)==0x18"); return times; }
inline unsigned int RapSheetCTSDatum::getItemHash() { static_assert(offsetof(RapSheetCTSDatum,itemHash)==0x1C,"offsetof(RapSheetCTSDatum,itemHash)==0x1C"); return itemHash; }
inline int RapSheetCTSDatum::getTotalValue() { static_assert(offsetof(RapSheetCTSDatum,value)==0x20,"offsetof(RapSheetCTSDatum,value)==0x20"); return value; }
static_assert(sizeof(RapSheetCTSDatum)==0x24,"Native state-cost datum extent");
class RapSheetCTSArraySlot : public ArraySlot {
public: RapSheetCTSArraySlot(FEString*,FEString*,FEString*); ~RapSheetCTSArraySlot() ; void Update(ArrayDatum*,bool) ;
private: FEString *pTimes,*pItem,*pValue;
};
class uiRapSheetCTS : public ArrayScrollerMenu {
public: uiRapSheetCTS(ScreenConstructorData*); ~uiRapSheetCTS() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader() ;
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
