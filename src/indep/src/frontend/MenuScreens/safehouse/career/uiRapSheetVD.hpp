#pragma once
#include <cstddef>
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../feng/FEString.h"
#include "../../../database/RaceDB.hpp"
class RapSheetVDDatum : public ArrayDatum {
public: RapSheetVDDatum(unsigned int carHash,unsigned int statusHash,int bounty,int fines,int unserved,int evaded,int busted); ~RapSheetVDDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    unsigned int getCarHash(); unsigned int getStatusHash(); int getBounty(); int getFines(); int getUnserved(); int getEvaded(); int getBusted();
private: unsigned int CarHash,StatusHash; int Bounty,Fines,Unserved,Evaded,Busted;
};

inline unsigned int RapSheetVDDatum::getCarHash() {  return CarHash; }
inline unsigned int RapSheetVDDatum::getStatusHash() {  return StatusHash; }
inline int RapSheetVDDatum::getBounty() {  return Bounty; }
inline int RapSheetVDDatum::getFines() {  return Fines; }
inline int RapSheetVDDatum::getUnserved() {  return Unserved; }
inline int RapSheetVDDatum::getEvaded() {  return Evaded; }
inline int RapSheetVDDatum::getBusted() {  return Busted; }

class RapSheetVDArraySlot : public ArraySlot {
public: RapSheetVDArraySlot(FEString* CarName,FEString* Bounty,FEString* Fines,FEString* Unserved,FEString* ToDrive,FEString* Evaded,FEString* Busted); ~RapSheetVDArraySlot() ; void Update(ArrayDatum* datum,bool isSelected) ;
private: FEString *pCar,*pBounty,*pFines,*pUnserved,*pToDrive,*pEvaded,*pBusted;
};
class uiRapSheetVD : public ArrayScrollerMenu {
public: uiRapSheetVD(ScreenConstructorData* sd); ~uiRapSheetVD() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ; void RefreshHeader() ;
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
