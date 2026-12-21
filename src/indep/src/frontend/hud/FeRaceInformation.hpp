#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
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
    RaceInformation(UTL::COM::Object*, const char*, int);
    virtual ~RaceInformation();
    void Update(IPlayer*) ;
    void SetNumRacers(int) ; void SetNumLaps(int) ;
    void SetPlayerPosition(int) ; void SetPlayerLapNumber(int) ;
    void SetPlayerLapTime(float) ; void SetSuddenDeathMode(bool) ;
    void SetPlayerPercentComplete(float) ;
    void SetPlayerTollboothsCrossed(int) ; void SetNumTollbooths(int) ;
};

// PC 0059F050 | PS2 _$_15RaceInformation
inline RaceInformation::~RaceInformation()
{}

// PC 0059EF80 | PS2 SetNumRacers__15RaceInformationi
inline void RaceInformation::SetNumRacers(int value)
{ mNumRacers=value; }

// PC 0059EF90 | PS2 SetNumLaps__15RaceInformationi
inline void RaceInformation::SetNumLaps(int value)
{ mNumLaps=value; }

// PC 0059EFA0 | PS2 SetPlayerPosition__15RaceInformationi
inline void RaceInformation::SetPlayerPosition(int value)
{ mPlayerPosition=value; }

// PC 0059EFD0 | PS2 SetPlayerLapTime__15RaceInformationf
inline void RaceInformation::SetPlayerLapTime(float value)
{ mPlayerLapTime=value; }

// PC 0059EFE0 | PS2 SetSuddenDeathMode__15RaceInformationb
inline void RaceInformation::SetSuddenDeathMode(bool value)
{ mSuddenDeath=value; }

// PC 0059EFF0 | PS2 SetPlayerPercentComplete__15RaceInformationf
inline void RaceInformation::SetPlayerPercentComplete(float value)
{ mPlayerPercentComplete=value; }

// PC 0059F000 | PS2 SetPlayerTollboothsCrossed__15RaceInformationi
inline void RaceInformation::SetPlayerTollboothsCrossed(int value)
{ mPlayerTollboothNumber=value; }

// PC 0059F010 | PS2 SetNumTollbooths__15RaceInformationi
inline void RaceInformation::SetNumTollbooths(int value)
{ mNumTollbooths=value; }

// PC 0059EFB0 | PS2 SetPlayerLapNumber__15RaceInformationi
inline void RaceInformation::SetPlayerLapNumber(int lap)
{
    mPlayerLapNumber = lap <= mNumLaps ? lap : mNumLaps;
}
