#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../Common/feWidget.hpp"
#include "../../../../../bware/inc/bList.hpp"
#include "uiTrackMapStreamer.hpp"
class GRaceParameters;

class SelectableTrack : public bTNode<SelectableTrack> {
public:
    SelectableTrack(GRaceParameters* track,bool locked,int bin);
    GRaceParameters* pRaceParams;bool bLocked;int unlockBin_;
};

class UIQRTrackSelect : public MenuScreen {
public:
    UIQRTrackSelect(ScreenConstructorData* sd);~UIQRTrackSelect() ;
    void NotificationMessage(unsigned int message,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void RefreshHeader();
protected:
    virtual void Setup();
    void AppendPresetTrack(GRaceParameters* race, int unlockFilter, int bin);
    void BuildPresetTrackList();
    void SetSelectedTrack(GRaceParameters* track);void ScrollTracks(eScrollDir dir);void ScrollRegions(eScrollDir dir);
    bool IsRaceValidForMike(GRaceParameters* parms);
    bool UpdateMouseSelectionPC();
    UITrackMapStreamer TrackMapStreamer;bTList<SelectableTrack> Tracks;
    SelectableTrack* pCurrentNode;GRaceParameters* pCurrentTrack;FEMultiImage* TrackMap;unsigned int MapHash;
};

inline SelectableTrack::SelectableTrack(GRaceParameters* track,bool locked,int bin):pRaceParams(track),bLocked(locked),unlockBin_(bin) {}
