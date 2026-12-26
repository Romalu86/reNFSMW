#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetUSDatum : public ArrayDatum {
public: RapSheetUSDatum(unsigned int item_name,unsigned int unserved_infractions,unsigned int total_infractions); ~RapSheetUSDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    unsigned int getItemName(); unsigned int getNumUnserved(); unsigned int getTotalUnserved();
private: unsigned int itemName,unserved,total;
};

inline unsigned int RapSheetUSDatum::getItemName() {  return itemName; }
inline unsigned int RapSheetUSDatum::getNumUnserved() {  return unserved; }
inline unsigned int RapSheetUSDatum::getTotalUnserved() {  return total; }

class RapSheetUSArraySlot : public ArraySlot {
public: RapSheetUSArraySlot(FEObject* obj,FEString* item_name,FEString* unserved_infractions,FEString* total_infractions); ~RapSheetUSArraySlot() ; void Update(ArrayDatum* datum,bool isSelected) ;
private: FEString *pItemName,*pUnserved,*pTotal;
};
class uiRapSheetUS : public ArrayScrollerMenu {
public: uiRapSheetUS(ScreenConstructorData* sd); ~uiRapSheetUS() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader() ; void ToggleView();
private: void Setup(); bool view_unserved;
};

inline void RapSheetUSDatum::NotificationMessage(unsigned int msg , FEObject* pobj , unsigned int param1 , unsigned int param2 )
{

}

inline RapSheetUSDatum::~RapSheetUSDatum()
{

}

inline RapSheetUSArraySlot::RapSheetUSArraySlot(FEObject* obj, FEString* item_name, FEString* unserved_infractions, FEString* total_infractions) : ArraySlot(obj),pItemName(item_name),pUnserved(unserved_infractions),pTotal(total_infractions)
{

}

inline RapSheetUSArraySlot::~RapSheetUSArraySlot()
{

}

inline RapSheetUSDatum::RapSheetUSDatum(unsigned int item_name, unsigned int unserved_infractions, unsigned int total_infractions) : ArrayDatum(0,0),itemName(item_name),unserved(unserved_infractions),total(total_infractions)
{}

inline uiRapSheetUS::~uiRapSheetUS()
{

}
