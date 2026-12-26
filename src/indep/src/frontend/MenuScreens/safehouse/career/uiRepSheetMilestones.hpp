#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
class GMilestone; class GSpeedTrap;
class MilestoneDatum : public ArrayDatum
{
public:
    MilestoneDatum(unsigned int hash,unsigned int desc,GMilestone* milestone); ~MilestoneDatum() ;
    virtual unsigned int GetType();
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    GMilestone* my_milestone;
};
class SpeedTrapDatum : public MilestoneDatum
{
public:
    SpeedTrapDatum(unsigned int lookupHash,unsigned int description,GSpeedTrap* speedtrap); ~SpeedTrapDatum() ;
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
    uiRepSheetMilestones(ScreenConstructorData* sd);~uiRepSheetMilestones() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void RefreshHeader() ;void RefreshTrack();void Setup();
    void AddMilestone(GMilestone* pMilestone);void AddSpeedtrap(GSpeedTrap* pSpeedTrap);
    bool bIsInGame;UITrackMapStreamer* TrackMapStreamer;FEMultiImage* TrackMap;
};

inline uiRepSheetMilestones::~uiRepSheetMilestones()
{
    delete TrackMapStreamer;
}

inline SpeedTrapDatum::SpeedTrapDatum(unsigned int lookupHash,unsigned int description,GSpeedTrap* speedtrap)
: MilestoneDatum(lookupHash,description,0),my_speedtrap(speedtrap)
{}
