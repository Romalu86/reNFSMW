#pragma once
#include <cstdint>
#include "../../common/feArrayScrollerMenu.hpp"
class GRaceParameters;

class RaceDatum : public ArrayDatum
{
public:
    RaceDatum(unsigned int hash,unsigned int desc,GRaceParameters* race); ~RaceDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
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
    UISafehouseRaceSheet(ScreenConstructorData* sd);~UISafehouseRaceSheet() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void RefreshHeader() ;void Setup();bool AddRace(GRaceParameters* race);void ToggleList();
    UITrackMapStreamer TrackMapStreamer;FEMultiImage* TrackMap;bool bIsInGame,currentEvents;

    std::uint32_t displayedRaceIndex;
};
