#pragma once
#include "../quickrace/uiQRTrackSelect.hpp"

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

inline uiOnlineViewTrack::~uiOnlineViewTrack() {}
