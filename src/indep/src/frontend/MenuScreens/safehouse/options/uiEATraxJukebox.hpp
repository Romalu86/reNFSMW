#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../database/FEDatabase.hpp"
class JukeBoxScrollerDatum : public ScrollerDatum
{
public:
    JukeBoxScrollerDatum(); ~JukeBoxScrollerDatum() ;
    unsigned int SongIndex; unsigned char PlayabilityField;
};
class JukeBoxScrollerSlot : public ScrollerSlot
{
public:
    JukeBoxScrollerSlot(); ~JukeBoxScrollerSlot() ;
};

class UIEATraxScreen : public MenuScreen
{
public:
    UIEATraxScreen(ScreenConstructorData* sd); ~UIEATraxScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
private:
    void SetupSongList(); unsigned int GetPlaybilityString(unsigned char playability); unsigned int GetStateString(unsigned char state);
    void AddTrackSlot(ScrollerSlot* slot,unsigned int baseHash,int num); void RefreshHeader();
    void ScrollTrackPlayability(unsigned int msg); void ScrollOrderState(unsigned int msg); void ScrollTracks(unsigned int msg);
    void ReInsertSong(); void PreviewSong(); void MoveTrack(unsigned int msg); bool OptionsDidNotChange(); void RestoreOriginals();
    Scrollerina Tracks; unsigned char playOrder; FEString* trackOrder; FEObject* pSlotHighlight[4];
    int NumSlots,NumSongs; JukeboxEntry* OriginalPlaylist;
    int originalPlayState_;
    bool bTrackGrabbed;
};

inline JukeBoxScrollerDatum::JukeBoxScrollerDatum() : ScrollerDatum(),SongIndex(0),PlayabilityField(0)
{

}

inline JukeBoxScrollerSlot::JukeBoxScrollerSlot() : ScrollerSlot()
{

}

inline JukeBoxScrollerDatum::~JukeBoxScrollerDatum()
{

}

inline JukeBoxScrollerSlot::~JukeBoxScrollerSlot()
{

}
