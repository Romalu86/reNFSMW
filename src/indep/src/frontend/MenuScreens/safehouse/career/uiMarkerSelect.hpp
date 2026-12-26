#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "uiRepSheetRivalStreamer.hpp"
#include "../../../careers/UnlockSystem.hpp"

class FEMarkerSelection : public MenuScreen
{
public:
    FEMarkerSelection(ScreenConstructorData* sd);
    ~FEMarkerSelection() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    int NumVisibleMarkers;
protected:
    int GetSelectedButtonIndex();int GetButtonIndex(unsigned int hash);
    unsigned int GetIconHashForType(FEMarkerManager::ePossibleMarker marker);
    unsigned int GetCategoryIconHashForType(FEMarkerManager::ePossibleMarker marker);
    unsigned int GetNameHashForType(FEMarkerManager::ePossibleMarker marker);
    unsigned int GetCategoryNameHashForType(FEMarkerManager::ePossibleMarker marker);
    unsigned int GetBlurbHashForType(FEMarkerManager::ePossibleMarker marker);
    unsigned int GetCategoryBlurbHashForType(FEMarkerManager::ePossibleMarker marker);
    void Redraw();void Setup();int GetNumSelected();
    void PcNotifyNewUnlock(eUnlockableEntity entity,unsigned int message);
    struct Selection {FEMarkerManager::ePossibleMarker Marker;int Param;bool Selected;};
    FEImage *pRivalImg,*pTagImg,*pBGImg;
    uiRepSheetRivalStreamer RivalStreamer;
    Selection TheMarkers[6];
};

inline FEMarkerSelection::~FEMarkerSelection() {}
