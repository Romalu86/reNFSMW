#pragma once
#include "uiQRCarSelect.hpp"
#include "uiQRTrackSelect.hpp"
#include "../../../database/RaceDB.hpp"

class UIQRBrief : public MenuScreen {
public:
    UIQRBrief(ScreenConstructorData* sd);~UIQRBrief() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void RefreshHeader();
private:
    void Setup();void UpdateSliders();SelectableCar* GetRandomCar();SelectableTrack* GetRandomTrack();
    bTList<SelectableCar> FilteredCarsList;SelectableCar* pSelectedCar;
    bTList<SelectableTrack> FilteredTracksList;SelectableTrack* pSelectedTrack;
    RaceSettings raceSettings;int randomCount;
    TwoStageSlider AccelerationSlider,TopSpeedSlider,HandlingSlider;
};
