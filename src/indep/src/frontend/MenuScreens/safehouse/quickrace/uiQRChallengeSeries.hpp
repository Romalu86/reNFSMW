#pragma once
#include "../../common/feArrayScrollerMenu.hpp"
#include "uiTrackMapStreamer.hpp"
class GRaceParameters;class FEMultiImage;
// Native complete geometry: datum28, screen444. ArrayScrollerMenu224,
// prev_race_hashE0, TrackMapE4, UITrackMapStreamer208 atE8, pMovieName1B8.
class ChallengeDatum : public ArrayDatum {
public:
    ChallengeDatum(unsigned int,unsigned int,GRaceParameters*);~ChallengeDatum() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    GRaceParameters* race;
};
class UIQRChallengeSeries : public ArrayScrollerMenu {
public:
    UIQRChallengeSeries(ScreenConstructorData*);~UIQRChallengeSeries() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void ChooseTransmission();void RefreshHeader() ;void Setup();void AddRace(GRaceParameters*);bool IsRaceValidForMike(GRaceParameters*);
    unsigned int prev_race_hash;FEMultiImage* TrackMap;UITrackMapStreamer TrackMapStreamer;char* pMovieName;
};


inline ChallengeDatum::ChallengeDatum(unsigned int hash,unsigned int desc,GRaceParameters* race):ArrayDatum(hash,desc),race(race) {}


inline ChallengeDatum::~ChallengeDatum() {}
