#pragma once
#include "FeHudElement.hpp"
#include "../database/FEDatabase.hpp"
#include "../../Gameplay/GIcon.h"
#include "../../world/TrackInfo.hpp"
#include "../../../libs/support/utility/FastMem.h"
class ISimable; class IVehicle; class GTrigger;
class MiniMapItem : public bTNode<MiniMapItem>
{
public:
    MiniMapItem(FEImage*,bVector2&,unsigned int,bool); void UpdatePos(float,float);
    static void operator delete(void*,size_t);
    FEImage* pIcon; bVector2 ItemPosition; unsigned int ItemType; bool bHidden;
};
// Native PC map-icon arrays contain17 categories, including two PC-specific
// values not named by the supplied PS2 GIcon enum. No new enum spellings assumed.
class Minimap : public HudElement
{
public:
    Minimap(const char*,int); ~Minimap() ; void SetupMinimap(IPlayer*);
    void RefreshMapItems(); void Update(IPlayer*) ;
    static void ConvertPos(bVector2&,bVector2&,TrackInfo*); void AdjustForWidescreen(bool);
    struct GameplayIconInfo
    {
        GIcon::Type mIconType; eWorldMapItemType mItemType; const char* mElementString;
        unsigned int mWorldMapTitle,mworldIconTexHash;
    };
    static GameplayIconInfo& GetGameplayIconInfo(GIcon::Type);
    static GameplayIconInfo& GetGameplayIconInfo(eWorldMapItemType);
private:
    void UpdateMiniMapItems(); void InitStaticMiniMapItems(); void UpdateGameplayIcons(IPlayer*);
    void UpdateTrackMapArt(); void UpdateElementArt(bVector2*,bVector2*,FEObject*,bool);
    void UpdateCopElements(IVehicle*); void UpdateAiRacerElements(); void UpdatePlayer2Element(); void UpdateRaceElements();
    void UpdateTriggerElement(FEImage*,GTrigger*); void UpdateIconElement(FEImage*,GIcon*);
    bTList<MiniMapItem> StaticMiniMapItems;
    static const unsigned int mMapPieces=4;
    FEObject* TrackmapLayout; FEMultiImage* TrackmapArt[mMapPieces]; FEVector2 TrackmapArtUVs[mMapPieces][2];
    FEImage *TrackmapNorth,*mPlayerCarIndicator,*mPlayerCarIndicator2;
    TrackInfo* CurrentTrack; FEVector3 mMapDefaultPos; float mSpeedZoomScale,mPolyRotation;
    bVector2 mTrackTargetNormalized; UMath::Vector2 mTrackMapCentre;
    int mCopFlashCounter,MinimapRotateWithPlayer;
    static const unsigned int mMaxElements=8;
    FEObject *mHeliElementArt,*mHeliLineOfSiteArt;
    FEImage *mCopElementArt[mMaxElements],*mRacerElementArt[mMaxElements],*mCheckpointElementArt,*mGPSSelectionElementArt;
    FEImage* mGameplayIcons[17][mMaxElements];
    static GameplayIconInfo kGameplayIconInfo[17];
};
void GetVehicleVectors(bVector2*,bVector2*,const ISimable*);

inline Minimap::GameplayIconInfo& Minimap::GetGameplayIconInfo(GIcon::Type iconType)
{
    return kGameplayIconInfo[static_cast<int>(iconType)];
}

inline Minimap::GameplayIconInfo& Minimap::GetGameplayIconInfo(eWorldMapItemType itemType)
{
    for (int i=0;i<17;++i) if (kGameplayIconInfo[i].mItemType == itemType) return kGameplayIconInfo[i];
    return kGameplayIconInfo[0];
}

inline void MiniMapItem::operator delete(void* memory, size_t size)
{
    if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0);
}
