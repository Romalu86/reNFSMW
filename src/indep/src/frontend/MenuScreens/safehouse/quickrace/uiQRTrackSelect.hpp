#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../Common/feWidget.hpp"
#include "../../../../../bware/inc/bList.hpp"
#include "uiTrackMapStreamer.hpp"
class GRaceParameters;
// Original class name/fields; PC has an extra signed bin word+10 recorded as
// a temporary variable. Native size20; constructor is declaration-only.
class SelectableTrack : public bTNode<SelectableTrack> {
public:
    SelectableTrack(GRaceParameters*,bool,int);
    GRaceParameters* pRaceParams;bool bLocked;int unlockBin_;
};

// Native class276=MenuScreen44+UITrackMapStreamer208+list8+four pointers/words.
// The original factory requests0x114 through the proven debug scalar overload.
class UIQRTrackSelect : public MenuScreen {
public:
    UIQRTrackSelect(ScreenConstructorData*);~UIQRTrackSelect() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void RefreshHeader();
protected:
    virtual void Setup();
    void AppendPresetTrack(GRaceParameters* race, int unlockFilter, int bin);
    void BuildPresetTrackList();
    void SetSelectedTrack(GRaceParameters*);void ScrollTracks(eScrollDir);void ScrollRegions(eScrollDir);
    bool IsRaceValidForMike(GRaceParameters*);
    bool UpdateMouseSelectionPC();
    UITrackMapStreamer TrackMapStreamer;bTList<SelectableTrack> Tracks;
    SelectableTrack* pCurrentNode;GRaceParameters* pCurrentTrack;FEMultiImage* TrackMap;unsigned int MapHash;
};


inline SelectableTrack::SelectableTrack(GRaceParameters* track,bool locked,int bin):pRaceParams(track),bLocked(locked),unlockBin_(bin) {}
