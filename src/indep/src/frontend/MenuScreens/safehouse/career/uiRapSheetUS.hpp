#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetUSDatum : public ArrayDatum {
public: RapSheetUSDatum(unsigned int,unsigned int,unsigned int); ~RapSheetUSDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    unsigned int getItemName(); unsigned int getNumUnserved(); unsigned int getTotalUnserved();
private: unsigned int itemName,unserved,total;
};

inline unsigned int RapSheetUSDatum::getItemName() { static_assert(offsetof(RapSheetUSDatum,itemName)==0x18,"offsetof(RapSheetUSDatum,itemName)==0x18"); return itemName; }
inline unsigned int RapSheetUSDatum::getNumUnserved() { static_assert(offsetof(RapSheetUSDatum,unserved)==0x1C,"offsetof(RapSheetUSDatum,unserved)==0x1C"); return unserved; }
inline unsigned int RapSheetUSDatum::getTotalUnserved() { static_assert(offsetof(RapSheetUSDatum,total)==0x20,"offsetof(RapSheetUSDatum,total)==0x20"); return total; }
static_assert(sizeof(RapSheetUSDatum)==0x24,"Native infraction-count datum extent");
class RapSheetUSArraySlot : public ArraySlot {
public: RapSheetUSArraySlot(FEObject*,FEString*,FEString*,FEString*); ~RapSheetUSArraySlot() ; void Update(ArrayDatum*,bool) ;
private: FEString *pItemName,*pUnserved,*pTotal;
};
class uiRapSheetUS : public ArrayScrollerMenu {
public: uiRapSheetUS(ScreenConstructorData*); ~uiRapSheetUS() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader() ; void ToggleView();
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
