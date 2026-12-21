#pragma once
#include <cstdint>
#include "../../common/feArrayScrollerMenu.hpp"
class GRaceParameters;
// Native ArrayDatum24 + original race pointer4.
class RaceDatum : public ArrayDatum
{
public:
    RaceDatum(unsigned int,unsigned int,GRaceParameters*); ~RaceDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    GRaceParameters* race;
};
extern GRaceParameters* theRace;

inline RaceDatum::RaceDatum(unsigned int hash,unsigned int desc,GRaceParameters* race) : ArrayDatum(hash,desc),race(race)
{

}

inline RaceDatum::~RaceDatum()
{

}

#include "../quickrace/uiTrackMapStreamer.hpp"
class UISafehouseRaceSheet : public ArrayScrollerMenu
{
public:
    UISafehouseRaceSheet(ScreenConstructorData*);~UISafehouseRaceSheet() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void RefreshHeader() ;void Setup();bool AddRace(GRaceParameters*);void ToggleList();
    UITrackMapStreamer TrackMapStreamer;FEMultiImage* TrackMap;bool bIsInGame,currentEvents;
    // Observed PC DWORD+1B8: zero in the constructor, then compared with and
    // assigned the selected index. Original spelling/type remain unconfirmed.
    std::uint32_t displayedRaceIndex;
};
