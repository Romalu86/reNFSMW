#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
class GMilestone; class GSpeedTrap;
class MilestoneDatum : public ArrayDatum
{
public:
    MilestoneDatum(unsigned int,unsigned int,GMilestone*); ~MilestoneDatum() ;
    virtual unsigned int GetType();
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    GMilestone* my_milestone;
};
class SpeedTrapDatum : public MilestoneDatum
{
public:
    SpeedTrapDatum(unsigned int,unsigned int,GSpeedTrap*); ~SpeedTrapDatum() ;
    unsigned int GetType() ;
    GSpeedTrap* my_speedtrap;
};
extern MilestoneDatum* theMilestone;

inline MilestoneDatum::MilestoneDatum(unsigned int hash,unsigned int desc,GMilestone* milestone) : ArrayDatum(hash,desc),my_milestone(milestone)
{

}

inline MilestoneDatum::~MilestoneDatum()
{

}

inline unsigned int MilestoneDatum::GetType()
{
    return 0;
}

inline SpeedTrapDatum::~SpeedTrapDatum()
{

}

inline unsigned int SpeedTrapDatum::GetType()
{
    return 1;
}

#include "../quickrace/uiTrackMapStreamer.hpp"
class uiRepSheetMilestones : public ArrayScrollerMenu
{
public:
    uiRepSheetMilestones(ScreenConstructorData*);~uiRepSheetMilestones() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void RefreshHeader() ;void RefreshTrack();void Setup();
    void AddMilestone(GMilestone*);void AddSpeedtrap(GSpeedTrap*);
    bool bIsInGame;UITrackMapStreamer* TrackMapStreamer;FEMultiImage* TrackMap;
};

inline uiRepSheetMilestones::~uiRepSheetMilestones()
{
    delete TrackMapStreamer;
}

// Original header definition line39; whole native constructor51F403..51F424.
inline SpeedTrapDatum::SpeedTrapDatum(unsigned int lookupHash,unsigned int description,GSpeedTrap* speedtrap)
: MilestoneDatum(lookupHash,description,0),my_speedtrap(speedtrap)
{}
