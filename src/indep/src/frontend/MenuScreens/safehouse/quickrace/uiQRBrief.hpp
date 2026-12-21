#pragma once
#include "uiQRCarSelect.hpp"
#include "uiQRTrackSelect.hpp"
#include "../../../database/RaceDB.hpp"
// Original UIQRBrief fields, native complete size300: lists2C/38,
// selected nodes34/40, RaceSettings44 size24, count5C, sliders60/A4/E8.
class UIQRBrief : public MenuScreen {
public:
    UIQRBrief(ScreenConstructorData*);~UIQRBrief() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void RefreshHeader();
private:
    void Setup();void UpdateSliders();SelectableCar* GetRandomCar();SelectableTrack* GetRandomTrack();
    bTList<SelectableCar> FilteredCarsList;SelectableCar* pSelectedCar;
    bTList<SelectableTrack> FilteredTracksList;SelectableTrack* pSelectedTrack;
    RaceSettings raceSettings;int randomCount;
    TwoStageSlider AccelerationSlider,TopSpeedSlider,HandlingSlider;
};
