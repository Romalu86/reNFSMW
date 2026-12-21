#pragma once
#include "../common/feUIWidgetMenu.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../misc/Timer.hpp"
#include "../../../../bware/inc/bList.hpp"
#include "../../../Gameplay/GIcon.h"
class FEMultiImage; class TrackInfo; class UITrackMapStreamer;
enum eWorldMapZoomLevels { WMZ_ALL=0,WMZ_LEVEL_1=1,WMZ_LEVEL_2=2,WMZ_LEVEL_4=3,WMZ_MAX_ZOOM=3,NUM_ZOOM_LEVELS=4 };
// Native named storage: MapItem0x38, CopItem0x3C, HeliItem0x40.
class MapItem : public bTNode<MapItem>
{
public:
    MapItem(eWorldMapItemType,FEObject*,bVector2&,bVector2&,float,GIcon*);
    virtual ~MapItem();
    void GetInitialPos(bVector2&); void GetWorldPos(bVector2&); void GetCurrentPos(bVector2&);
    virtual void UpdatePos(bVector2&); virtual void UpdateScale(float); virtual void Draw();
    virtual void Show(); virtual void Hide(); virtual void ResetSize();
    GIcon* GetIcon(); void SetHidden(bool); bool IsHidden(); eWorldMapItemType GetType();
protected:
    FEObject* pIcon; bVector2 InitialPos,InitialSize,WorldPos;
    float Rot; eWorldMapItemType TheType; GIcon* TheIcon; bool bHidden;
};
class CopItem : public MapItem
{
public:
    CopItem(FEObject*,bVector2&,bVector2&,float,eWorldMapItemType); ~CopItem() ;
    void Draw() ;
protected: int FlashTimer;
};
class HeliItem : public CopItem
{
public:
    HeliItem(FEImage*,FEObject*,bVector2&,bVector2&,float); ~HeliItem() ;
    void Draw() ; void UpdatePos(bVector2&) ; void UpdateScale(float) ;
    void Show() ; void Hide() ; void ResetSize() ;
protected: FEImage* pViewCone;
};
class ItemTypeToggle : public FEButtonWidget
{
public:
    ItemTypeToggle(unsigned int,eWorldMapItemType,bool); ~ItemTypeToggle() ;
    void Act(const char*,unsigned int) ;
    void CheckMouse(const char*, float, float) ;
    void Draw() ;
    void Position() ; void UnsetFocus() ;
    void SetIcon(FEImage*,unsigned int,unsigned int); void SetIconGroup(FEObject*);
    eWorldMapItemType GetType(); bool GetVisibility();
    void Show() ; void Hide() ; void StartExit();
protected:
    eWorldMapItemType ItemType; unsigned int NameHash; FEImage* pIcon;
    FEObject* pIconGroup; bool bVisibility,bExiting;
};

inline MapItem::MapItem(eWorldMapItemType type, FEObject* iconObj, bVector2& map_pos, bVector2& world_pos, float rot, GIcon* icon)
    : pIcon(iconObj), InitialPos(map_pos), WorldPos(world_pos), Rot(rot), TheType(type), TheIcon(icon), bHidden(false)
{
    if (!FEDatabase->GetGameplaySettings()->IsMapItemEnabled(type)) { bHidden = true; Hide(); }
    else { bHidden = false; Show(); }
    FEngGetSize(pIcon, InitialSize.x, InitialSize.y);
    FEngSetCenter(pIcon, InitialPos.x, InitialPos.y);
    FEngSetRotationZ(pIcon, Rot);
}

inline MapItem::~MapItem()
{

}

inline CopItem::~CopItem()
{

}

inline HeliItem::~HeliItem()
{

}

inline ItemTypeToggle::~ItemTypeToggle()
{

}

inline void MapItem::GetCurrentPos(bVector2& pos)
{
    FEngGetCenter(pIcon, pos.x, pos.y);
}

inline void MapItem::UpdatePos(bVector2& pos)
{
    FEngSetCenter(pIcon, pos.x, pos.y);
}

inline void MapItem::UpdateScale(float scale)
{
    FEngSetSize(pIcon, InitialSize.x * scale, InitialSize.y * scale);
}

inline void MapItem::Draw()
{

}

inline void MapItem::Show()
{
    FEngSetVisible(pIcon);
}

inline void MapItem::Hide()
{
    FEngSetInvisible(pIcon);
}

inline void MapItem::ResetSize()
{
    FEngSetSize(pIcon, InitialSize.x, InitialSize.y);
}

inline void MapItem::GetWorldPos(bVector2& pos)
{
    const float x=WorldPos.x, y=WorldPos.y;
    pos.x=x; pos.y=y;
}

inline GIcon* MapItem::GetIcon()
{
    return TheIcon;
}

inline void MapItem::SetHidden(bool hidden)
{
    bHidden = hidden;
}

inline bool MapItem::IsHidden()
{
    return bHidden;
}

inline eWorldMapItemType MapItem::GetType()
{
    return TheType;
}

inline CopItem::CopItem(FEObject* icon, bVector2& pos, bVector2& world_pos, float rot, eWorldMapItemType type)
    : MapItem(type, icon, pos, world_pos, rot, 0), FlashTimer(-1)
{

}

inline HeliItem::HeliItem(FEImage* view, FEObject* icon, bVector2& pos, bVector2& world_pos, float rot)
    : CopItem(icon, pos, world_pos, rot, WMIT_COP_HELI), pViewCone(view)
{
    InitialSize.x = FEngGetScaleX(pIcon);
    InitialSize.y = FEngGetScaleY(pIcon);
    FEngSetCenter(pViewCone, pos.x, pos.y);
    FEngSetRotationZ(pViewCone, rot);
}

inline void HeliItem::UpdatePos(bVector2& pos)
{
    FEngSetCenter(pIcon, pos.x, pos.y);
    FEngSetCenter(pViewCone, pos.x, pos.y);
}

inline void HeliItem::UpdateScale(float scale)
{
    FEngSetScaleX(pIcon, InitialSize.x * scale);
    FEngSetScaleY(pIcon, InitialSize.y * scale);
}

inline void HeliItem::Show()
{
    MapItem::Show(); FEngSetVisible(pViewCone);
}

inline void HeliItem::Hide()
{
    MapItem::Hide(); FEngSetInvisible(pViewCone);
}

inline void HeliItem::ResetSize()
{
    FEngSetScaleX(pIcon, InitialSize.x); FEngSetScaleY(pIcon, InitialSize.y);
}

inline void ItemTypeToggle::SetIconGroup(FEObject* obj)
{
    pIconGroup = obj;
}

inline eWorldMapItemType ItemTypeToggle::GetType()
{
    return ItemType;
}

inline bool ItemTypeToggle::GetVisibility()
{
    return bVisibility;
}

inline void ItemTypeToggle::StartExit()
{
    bExiting = true;
}

inline ItemTypeToggle::ItemTypeToggle(unsigned int name_hash, eWorldMapItemType type, bool vis) : FEButtonWidget(true)
{
    ItemType = type; NameHash = name_hash; pIcon = 0; bVisibility = vis; bExiting = false;
}

// PC storage ends at0x178. The PS2-only mActionQ does not exist in native PC.
// UIWidgetMenu inherited ABI remains partial; the PC-only byte at+0x173

class WorldMap : public UIWidgetMenu
{
    // Native icon removal compares this exact pointer before clearing GPS.
    // The access relationship is reconstructed; original friend syntax is unproved.
    friend class GManager;
public:
    WorldMap(ScreenConstructorData*); ~WorldMap() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void SetGPSing(GIcon*); static void ClearGPSing();
private:
    void ScrollZoom(eScrollDir); float GetZoomFactor(eWorldMapZoomLevels);
    void PcDragMap(); void PcUpdateMouse();
    void UpdateIconVisibility(eWorldMapItemType,bool); void ClearItems();
    bool ClampToMapBounds(float&,float&); void UpdateCursor(bool); void MoveCursor(float,float);
    bool SnapCursor(); void PanToCursor(float); void PanToPlayer(); void Setup() ;
    void AddMapItemOption(unsigned int,eWorldMapItemType); void AddPlayerCar(); void AddCops();
    void AddRoadBlocks(); void AddIcon(eWorldMapItemType,unsigned int,GIcon*); void AddIcons(GIcon::Type);
    void SetupNavigation(); void SetupEvent(); void SetupPursuit();
    void ConvertPos(bVector2&); float ConvertRot(bVector2&); void DrawItemType(); void DrawItemStats();
    void RefreshHeader();
    FEObject* Cursor;
    bVector2 CurrentVelocity; Timer TimeSinceLastMove; bVector2 CursorMoveFrom;
    TrackInfo* pCurrentTrack; FEMultiImage* TrackMap;
    bVector2 MapTopLeft,MapSize; bTList<MapItem> TheMapItems;
    MapItem* SelectedItem; UITrackMapStreamer* MapStreamer;
    unsigned int CurrentView; int CurrentZoom,CurrentRaceType;
    bool bInToggleMode,bCursorOn,bCursorMoving,leftMouseHeld_;
    float fSnapDist;
    static GIcon* mGPSingIcon;
};

inline void MapItem::GetInitialPos(bVector2& pos)
{
    pos=InitialPos;
}
