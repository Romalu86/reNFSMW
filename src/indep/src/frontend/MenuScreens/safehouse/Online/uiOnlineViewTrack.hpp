#pragma once
#include "../quickrace/uiQRTrackSelect.hpp"

// Original derived class adds no fields to UIQRTrackSelect.
class uiOnlineViewTrack : public UIQRTrackSelect
{
public:
    uiOnlineViewTrack(ScreenConstructorData* sd);
    ~uiOnlineViewTrack() ;
    void NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2) ;
    void Setup() ;
private:
    void SetCurrentTrack();
};

// PC 0055F0D0; own explicit original header destructor.
inline uiOnlineViewTrack::~uiOnlineViewTrack() {}
