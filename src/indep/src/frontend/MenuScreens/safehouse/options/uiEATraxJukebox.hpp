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
// Full named own fields; Scrollerina/FEScrollBar and UserProfile retain partial ABI.
class UIEATraxScreen : public MenuScreen
{
public:
    UIEATraxScreen(ScreenConstructorData*); ~UIEATraxScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void SetupSongList(); unsigned int GetPlaybilityString(unsigned char); unsigned int GetStateString(unsigned char);
    void AddTrackSlot(ScrollerSlot*,unsigned int,int); void RefreshHeader();
    void ScrollTrackPlayability(unsigned int); void ScrollOrderState(unsigned int); void ScrollTracks(unsigned int);
    void ReInsertSong(); void PreviewSong(); void MoveTrack(unsigned int); bool OptionsDidNotChange(); void RestoreOriginals();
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
