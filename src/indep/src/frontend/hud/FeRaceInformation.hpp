#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class RaceInformation : public HudElement, public IRaceInformation {
    int mNumRacers, mNumLaps, mPlayerPosition, mPlayerLapNumber;
    float mPlayerLapTime;
    bool mSuddenDeath;
    float mPlayerPercentComplete;
    int mPlayerTollboothNumber, mNumTollbooths;
    FEString* mDataCurrentLapTime;
    FEString* mDataCompleteText;
    FEGroup* mDataPositionGroup;
    FEImage* mDataIconTollbooth;
    FEObject* mpDataTollboothNumTop;
    FEObject* mpDataTollboothNumBot;
    FEObject* mpDataRacePosNum;
    FEObject* mpDataRacerCount;
    FEObject* mpDataPercentComplete;
public:
    RaceInformation(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~RaceInformation();
    void Update(IPlayer* player) ;
    void SetNumRacers(int numRacers) ; void SetNumLaps(int numLaps) ;
    void SetPlayerPosition(int pos) ; void SetPlayerLapNumber(int lap) ;
    void SetPlayerLapTime(float playerLapTime) ; void SetSuddenDeathMode(bool suddenDeath) ;
    void SetPlayerPercentComplete(float percentComplete) ;
    void SetPlayerTollboothsCrossed(int numTollbooths) ; void SetNumTollbooths(int numTollbooths) ;
};

inline RaceInformation::~RaceInformation()
{}

inline void RaceInformation::SetNumRacers(int numRacers)
{ mNumRacers=numRacers; }

inline void RaceInformation::SetNumLaps(int numLaps)
{ mNumLaps=numLaps; }

inline void RaceInformation::SetPlayerPosition(int value)
{ mPlayerPosition=value; }

inline void RaceInformation::SetPlayerLapTime(float time)
{ mPlayerLapTime=time; }

inline void RaceInformation::SetSuddenDeathMode(bool suddenDeath)
{ mSuddenDeath=suddenDeath; }

inline void RaceInformation::SetPlayerPercentComplete(float percentComplete)
{ mPlayerPercentComplete=percentComplete; }

inline void RaceInformation::SetPlayerTollboothsCrossed(int numTollbooths)
{ mPlayerTollboothNumber=numTollbooths; }

inline void RaceInformation::SetNumTollbooths(int numTollbooths)
{ mNumTollbooths=numTollbooths; }

inline void RaceInformation::SetPlayerLapNumber(int lap)
{
    mPlayerLapNumber = lap <= mNumLaps ? lap : mNumLaps;
}
