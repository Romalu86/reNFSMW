#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetVDDatum : public ArrayDatum {
public: RapSheetVDDatum(unsigned int,unsigned int,int,int,int,int,int); ~RapSheetVDDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    unsigned int getCarHash(); unsigned int getStatusHash(); int getBounty(); int getFines(); int getUnserved(); int getEvaded(); int getBusted();
private: unsigned int CarHash,StatusHash; int Bounty,Fines,Unserved,Evaded,Busted;
};

// Original inline reads in the complete vehicle-detail slot update.
inline unsigned int RapSheetVDDatum::getCarHash() { static_assert(offsetof(RapSheetVDDatum,CarHash)==0x18,"offsetof(RapSheetVDDatum,CarHash)==0x18"); return CarHash; }
inline unsigned int RapSheetVDDatum::getStatusHash() { static_assert(offsetof(RapSheetVDDatum,StatusHash)==0x1C,"offsetof(RapSheetVDDatum,StatusHash)==0x1C"); return StatusHash; }
inline int RapSheetVDDatum::getBounty() { static_assert(offsetof(RapSheetVDDatum,Bounty)==0x20,"offsetof(RapSheetVDDatum,Bounty)==0x20"); return Bounty; }
inline int RapSheetVDDatum::getFines() { static_assert(offsetof(RapSheetVDDatum,Fines)==0x24,"offsetof(RapSheetVDDatum,Fines)==0x24"); return Fines; }
inline int RapSheetVDDatum::getUnserved() { static_assert(offsetof(RapSheetVDDatum,Unserved)==0x28,"offsetof(RapSheetVDDatum,Unserved)==0x28"); return Unserved; }
inline int RapSheetVDDatum::getEvaded() { static_assert(offsetof(RapSheetVDDatum,Evaded)==0x2C,"offsetof(RapSheetVDDatum,Evaded)==0x2C"); return Evaded; }
inline int RapSheetVDDatum::getBusted() { static_assert(offsetof(RapSheetVDDatum,Busted)==0x30,"offsetof(RapSheetVDDatum,Busted)==0x30"); return Busted; }
static_assert(sizeof(RapSheetVDDatum)==0x34,"Native vehicle-detail datum extent");
class RapSheetVDArraySlot : public ArraySlot {
public: RapSheetVDArraySlot(FEString*,FEString*,FEString*,FEString*,FEString*,FEString*,FEString*); ~RapSheetVDArraySlot() ; void Update(ArrayDatum*,bool) ;
private: FEString *pCar,*pBounty,*pFines,*pUnserved,*pToDrive,*pEvaded,*pBusted;
};
class uiRapSheetVD : public ArrayScrollerMenu {
public: uiRapSheetVD(ScreenConstructorData*); ~uiRapSheetVD() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ; void RefreshHeader() ;
private: void Setup();
};

inline void RapSheetVDDatum::NotificationMessage(unsigned int msg , FEObject* pobj , unsigned int param1 , unsigned int param2 )
{

}

inline RapSheetVDDatum::~RapSheetVDDatum()
{

}

inline RapSheetVDArraySlot::RapSheetVDArraySlot(FEString* CarName, FEString* Bounty, FEString* Fines, FEString* Unserved, FEString* ToDrive, FEString* Evaded, FEString* Busted) : ArraySlot(ToDrive),pCar(CarName),pBounty(Bounty),pFines(Fines),pUnserved(Unserved),pToDrive(ToDrive),pEvaded(Evaded),pBusted(Busted)
{

}

inline RapSheetVDArraySlot::~RapSheetVDArraySlot()
{

}

inline RapSheetVDDatum::RapSheetVDDatum(unsigned int carHash, unsigned int statusHash, int bounty, int fines, int unserved, int evaded, int busted) : ArrayDatum(0,0),CarHash(carHash),StatusHash(statusHash),Bounty(bounty),Fines(fines),Unserved(unserved),Evaded(evaded),Busted(busted)
{}

inline uiRapSheetVD::~uiRapSheetVD()
{

}
