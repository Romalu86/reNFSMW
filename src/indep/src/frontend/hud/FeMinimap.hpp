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
    MiniMapItem(FEImage* feImage,bVector2& position,unsigned int iconHash,bool enabled); void UpdatePos(float newPos,float triggerInd);
    static void operator delete(void* memory,size_t size);
    FEImage* pIcon; bVector2 ItemPosition; unsigned int ItemType; bool bHidden;
};

class Minimap : public HudElement
{
public:
    Minimap(const char* pkg_name,int player_number); ~Minimap() ; void SetupMinimap(IPlayer* player);
    void RefreshMapItems(); void Update(IPlayer* player) ;
    static void ConvertPos(bVector2& worldPos,bVector2& minimapPos,TrackInfo* track); void AdjustForWidescreen(bool moveOutwards);
    struct GameplayIconInfo
    {
        GIcon::Type mIconType; eWorldMapItemType mItemType; const char* mElementString;
        unsigned int mWorldMapTitle,mworldIconTexHash;
    };
    static GameplayIconInfo& GetGameplayIconInfo(GIcon::Type iconType);
    static GameplayIconInfo& GetGameplayIconInfo(eWorldMapItemType itemType);
private:
    void UpdateMiniMapItems(); void InitStaticMiniMapItems(); void UpdateGameplayIcons(IPlayer* player);
    void UpdateTrackMapArt(); void UpdateElementArt(bVector2* elementPos,bVector2* elementDir,FEObject* elementArt,bool pulse);
    void UpdateCopElements(IVehicle* ivehicle); void UpdateAiRacerElements(); void UpdatePlayer2Element(); void UpdateRaceElements();
    void UpdateTriggerElement(FEImage* image,GTrigger* trigger); void UpdateIconElement(FEImage* image,GIcon* icon);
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
void GetVehicleVectors(bVector2* pos,bVector2* dir,const ISimable* isimable);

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
