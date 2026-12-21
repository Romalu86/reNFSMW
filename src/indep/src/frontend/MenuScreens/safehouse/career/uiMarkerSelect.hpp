#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "../../../careers/UnlockSystem.hpp"
// Complete named PC layout: MenuScreen44, count4, three image pointers12,
// RivalStreamer56, six Selection12 records; native total188; ctor and factory recovered in R26.
class FEMarkerSelection : public MenuScreen
{
public:
    FEMarkerSelection(ScreenConstructorData*);
    ~FEMarkerSelection() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    int NumVisibleMarkers;
protected:
    int GetSelectedButtonIndex();int GetButtonIndex(unsigned int);
    unsigned int GetIconHashForType(FEMarkerManager::ePossibleMarker);
    unsigned int GetCategoryIconHashForType(FEMarkerManager::ePossibleMarker);
    unsigned int GetNameHashForType(FEMarkerManager::ePossibleMarker);
    unsigned int GetCategoryNameHashForType(FEMarkerManager::ePossibleMarker);
    unsigned int GetBlurbHashForType(FEMarkerManager::ePossibleMarker);
    unsigned int GetCategoryBlurbHashForType(FEMarkerManager::ePossibleMarker);
    void Redraw();void Setup();int GetNumSelected();
    void PcNotifyNewUnlock(eUnlockableEntity entity,unsigned int message);
    struct Selection {FEMarkerManager::ePossibleMarker Marker;int Param;bool Selected;};
    FEImage *pRivalImg,*pTagImg,*pBGImg;
    uiRepSheetRivalStreamer RivalStreamer;
    Selection TheMarkers[6];
};


inline FEMarkerSelection::~FEMarkerSelection() {}
