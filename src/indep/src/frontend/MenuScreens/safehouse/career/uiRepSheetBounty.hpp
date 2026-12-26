#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
class BountyDatum : public ArrayDatum
{
public:
    BountyDatum(unsigned int hash,unsigned int desc,unsigned int index); ~BountyDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    int index;
};
extern unsigned int theMarker;

inline BountyDatum::BountyDatum(unsigned int hash,unsigned int desc,unsigned int index) : ArrayDatum(hash,desc),index(static_cast<int>(index))
{

}

inline BountyDatum::~BountyDatum()
{

}

#include "../quickrace/uiTrackMapStreamer.hpp"
class uiRepSheetBounty : public ArrayScrollerMenu
{
public:
    uiRepSheetBounty(ScreenConstructorData* sd);~uiRepSheetBounty() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void RefreshHeader() ;void RefreshTrack();void Setup();
    bool bIsInGame;UITrackMapStreamer* TrackMapStreamer;FEMultiImage* TrackMap;
    char orderedList[128];

    bool pcMoviePreview;
};

inline uiRepSheetBounty::~uiRepSheetBounty()
{
    delete TrackMapStreamer;
}
