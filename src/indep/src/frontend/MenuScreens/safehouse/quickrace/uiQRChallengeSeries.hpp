#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
#include "uiTrackMapStreamer.hpp"
class GRaceParameters;class FEMultiImage;

class ChallengeDatum : public ArrayDatum {
public:
    ChallengeDatum(unsigned int hash,unsigned int desc,GRaceParameters* race);~ChallengeDatum() ;
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    GRaceParameters* race;
};
class UIQRChallengeSeries : public ArrayScrollerMenu {
public:
    UIQRChallengeSeries(ScreenConstructorData* sd);~UIQRChallengeSeries() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
private:
    void ChooseTransmission();void RefreshHeader() ;void Setup();void AddRace(GRaceParameters* race);bool IsRaceValidForMike(GRaceParameters* parms);
    unsigned int prev_race_hash;FEMultiImage* TrackMap;UITrackMapStreamer TrackMapStreamer;char* pMovieName;
};

inline ChallengeDatum::ChallengeDatum(unsigned int hash,unsigned int desc,GRaceParameters* race):ArrayDatum(hash,desc),race(race) {}

inline ChallengeDatum::~ChallengeDatum() {}
