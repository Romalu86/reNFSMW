#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
class BountyDatum : public ArrayDatum
{
public:
    BountyDatum(unsigned int,unsigned int,unsigned int); ~BountyDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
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
    uiRepSheetBounty(ScreenConstructorData*);~uiRepSheetBounty() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void RefreshHeader() ;void RefreshTrack();void Setup();
    bool bIsInGame;UITrackMapStreamer* TrackMapStreamer;FEMultiImage* TrackMap;
    char orderedList[128];
    // Observed PC byte+16C: ctor0, manual preview1, movie-return test/clear.
    bool pcMoviePreview;
};

inline uiRepSheetBounty::~uiRepSheetBounty()
{
    delete TrackMapStreamer;
}
