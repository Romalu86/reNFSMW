#include "../Ingame/uiWorldMap.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../../bware/inc/bMath.hpp"
#include <math.h>

void CopItem::Draw()
{
    if (!bHidden)
    {
        unsigned int color = 0xFFCCCCCCu;
        if (FlashTimer <= 2) color = 0xFF0000FFu;
        else if (FlashTimer > 4 && FlashTimer <= 6) color = 0xFFA00000u;
        FEObject* icon=pIcon;
        if (icon) icon->SetColor(FEColor(color), false);
        ++FlashTimer; if (FlashTimer > 8) FlashTimer = 1;
    }
}

void HeliItem::Draw()
{
    if (!bHidden)
    {
        float width = 32.0f * bSin(RealTimer.GetSeconds());
        width += 32.0f;
        float x, y;
        FEObject* obj=pViewCone;
        FEngGetSize(obj, x, y);
        FEngSetSize(obj, width, y);
        ++FlashTimer; if (FlashTimer > 32) FlashTimer = 1;
    }
}

void ItemTypeToggle::Act(const char* parent_pkg , unsigned int data)
{
    if (data == 0x0C407210u)
    {
        bVisibility = !bVisibility;
        FEDatabase->GetGameplaySettings()->SetMapItem(GetType(), bVisibility);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(2));
        Draw();
    }
}

void ItemTypeToggle::CheckMouse(const char* parent_pkg, float mouse_x, float mouse_y)
{
    if (FEngTestForIntersection(mouse_x, mouse_y, GetTitleObject()))
        cFEng::Get()->QueueGameMessage(0x0C407210u, parent_pkg, 0xFF);
}

void ItemTypeToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(), NameHash);
    if (bVisibility)
    {
        FEngSetScript(pIconGroup, 0x6EBBFB68u, true);
        if (!FEngIsScriptSet(GetTitleObject(), 0x249DB7B7u)) FEngSetScript(GetTitleObject(), 0x6EBBFB68u, true);
    }
    else
    {
        FEngSetScript(pIconGroup, 0x00163C76u, true);
        if (!FEngIsScriptSet(GetTitleObject(), 0x249DB7B7u)) FEngSetScript(GetTitleObject(), 0x00163C76u, true);
    }
}

void ItemTypeToggle::Position()
{
    FEButtonWidget::Position(); FEngSetTopLeft(pIconGroup, GetTopLeftX() - 22.0f, GetTopLeftY() + 11.0f);
}

void ItemTypeToggle::UnsetFocus()
{
    if (!bVisibility && !bExiting)
    {
        FEngApplyScript(GetTitleObject(), 0x00163C76u, true);
        FEngApplyScript(pIconGroup, 0x00163C76u, true);
        if (GetBacking()) FEngApplyScript(GetBacking(), 0x00163C76u, true);
    }
    else
    {
        FEButtonWidget::UnsetFocus(); FEngApplyScript(pIconGroup, 0x6EBBFB68u, true);
    }
}

void ItemTypeToggle::SetIcon(FEImage* icon, unsigned int texHash, unsigned int texColour)
{
    unsigned int color = texColour, tex_hash = texHash;
    pIcon = icon;
    switch (ItemType)
    {
    case WMIT_PLAYER_CAR: color = 0xFFABDA4Du; tex_hash = 0xADA85247u; break;
    case WMIT_COP_CAR: color = 0xFFFFFFFFu; tex_hash = 0xDAC364E9u; break;
    case WMIT_ROADBLOCK: color = 0xFFFFED00u; tex_hash = 0x123F07E2u; break;
    default: break;
    }
    FEngSetColor(pIcon, color); FEngSetTextureHash(pIcon, tex_hash);
}

void ItemTypeToggle::Show()
{
    FEButtonWidget::Show(); FEngSetVisible(pIcon);
}

void ItemTypeToggle::Hide()
{
    FEButtonWidget::Hide(); FEngSetInvisible(pIcon);
}

#include "../safehouse/quickrace/uiTrackMapStreamer.hpp"
#include "../../../world/TrackInfo.hpp"
#include "../../../interfaces/simentities/IPlayer.h"
#include "../../../interfaces/IFengHud.h"
#include "../../../feng/FEMultiImage.h"
bool gWorldMapCursorDisabled;
#pragma bss_seg(".bss$200")
GIcon* WorldMap::mGPSingIcon;
#pragma bss_seg(MW_ZERO_SECTION)

WorldMap::WorldMap(ScreenConstructorData* sd)
    : UIWidgetMenu(sd), Cursor(0), CurrentVelocity(),
      TimeSinceLastMove(), CursorMoveFrom(), pCurrentTrack(0), TrackMap(0),
      MapTopLeft(), MapSize(), SelectedItem(0), MapStreamer(0),
      CurrentView(0), CurrentZoom(0), CurrentRaceType(-1), bInToggleMode(false),
      bCursorOn(false), bCursorMoving(false), leftMouseHeld_(false), fSnapDist(20.0f)
{
    bCursorOn = !gWorldMapCursorDisabled;
    FEngSetInvisible(Cursor);
    iMaxWidgetsOnScreen = 10;
    Setup(); RefreshHeader();
}

WorldMap::~WorldMap()
{
    delete MapStreamer; MapStreamer = 0;
    IPlayer* iplayer = IPlayer::First(PLAYER_LOCAL);
    if (iplayer) { IHud* hud = iplayer->GetHud(); hud->RefreshMiniMapItems(); }
}

void WorldMap::SetGPSing(GIcon* icon)
{
    if (icon) { mGPSingIcon = icon; icon->SetGPSing(); }
}

void WorldMap::ClearGPSing()
{
    if (mGPSingIcon) { mGPSingIcon->ClearGPSing(); mGPSingIcon = 0; }
}

float WorldMap::GetZoomFactor(eWorldMapZoomLevels level)
{
    float factor=1.0f;
    switch(level)
    {
    case WMZ_LEVEL_1: return 2.0f;
    case WMZ_LEVEL_2: return 3.3f;
    case WMZ_LEVEL_4: return 5.0f;
    default: return factor;
    }
}

void WorldMap::ConvertPos(bVector2& pos)
{
    pos.x = (pos.x - pCurrentTrack->TrackMapCalibrationUpperLeft.x) / pCurrentTrack->TrackMapCalibrationMapWidthMetres;
    pos.y = (pCurrentTrack->TrackMapCalibrationUpperLeft.y - pos.y) / pCurrentTrack->TrackMapCalibrationMapWidthMetres + 1.0f;
    pos.x = MapSize.x * pos.x + MapTopLeft.x;
    pos.y = MapSize.y * pos.y + MapTopLeft.y;
}

float WorldMap::ConvertRot(bVector2& dir)
{
    return static_cast<unsigned short>(bATan(dir.y,dir.x)) * 0.0054931640625f;
}

void WorldMap::UpdateIconVisibility(eWorldMapItemType type, bool vis)
{
    for (MapItem* item = TheMapItems.GetHead(); item != TheMapItems.EndOfList(); item = item->GetNext())
    {
        if (item->GetType() == type)
        {
            if (vis) { item->SetHidden(false); item->Show(); }
            else { item->SetHidden(true); item->Hide(); }
        }
    }
}

bool WorldMap::ClampToMapBounds(float& x, float& y)
{
    float right,bottom; FEngGetBottomRight(TrackMap,right,bottom);
    float lowerX = MapTopLeft.x + 8.0f;
    if (lowerX > x) { x = lowerX; return true; }
    float upperX = right - 8.0f;
    if (upperX < x) { x = upperX; return true; }
    float lowerY = MapTopLeft.y + 26.0f;
    if (lowerY > y) { y = lowerY; return true; }
    float upperY = bottom - 32.0f;
    if (upperY < y) { y = upperY; return true; }
    return false;
}

void WorldMap::ClearItems()
{
    for (MapItem* item = TheMapItems.GetHead(); item != TheMapItems.EndOfList(); item = item->GetNext())
    { item->Hide(); item->ResetSize(); }
    TheMapItems.DeleteAllElements();
    for (FEWidget* widget = Options.GetHead(); widget != Options.EndOfList(); widget = widget->GetNext())
        static_cast<ItemTypeToggle*>(widget)->StartExit();
    ClearWidgets();
}

void WorldMap::SetupNavigation()
{
    FEngSetVisible(Cursor);
    AddIcons(GIcon::kType_GateCustomShop); AddIcons(GIcon::kType_GateSafehouse); AddIcons(GIcon::kType_GateCarLot);
}

void WorldMap::SetupEvent()
{
    FEngSetVisible(Cursor);
    AddIcons(GIcon::kType_RaceSprint); AddIcons(GIcon::kType_RaceCircuit); AddIcons(GIcon::kType_RaceDrag);
    AddIcons(GIcon::kType_RaceKnockout); AddIcons(GIcon::kType_RaceTollbooth); AddIcons(GIcon::kType_RaceSpeedtrap);
    AddIcons(GIcon::kType_RaceRival); AddIcons(GIcon::kType_SpeedTrap); AddIcons(GIcon::kType_Checkpoint);
}

void WorldMap::SetupPursuit()
{
    FEngSetInvisible(GetPackageName(),0xA808E057u); FEngSetInvisible(GetPackageName(),0x95FDFC4Eu);
    AddIcons(GIcon::kType_GateSafehouse); AddIcons(GIcon::kType_PursuitBreaker); AddIcons(GIcon::kType_HidingSpot);
    AddCops(); AddRoadBlocks();
}

#include "../../hud/FeMinimap.hpp"
#include "../../../Gameplay/GManager.h"
#include "../../../interfaces/simables/ISimable.h"
#include <cmath>
char* GetLocalizedString(unsigned int);


void WorldMap::AddIcons(GIcon::Type desiredIconType)
{
    GIcon* sortedIcons[200];
    int numIcons=GManager::Get().GatherVisibleIcons(sortedIcons,IPlayer::First(PLAYER_LOCAL));
    int numIconsPlaced=0;
    for (int onIcon=0;onIcon<numIcons;++onIcon)
    {
        GIcon* icon=sortedIcons[onIcon]; GIcon::Type iconType=icon->GetType();
        Minimap::GameplayIconInfo& iconInfo=Minimap::GetGameplayIconInfo(iconType);
        if (iconInfo.mItemType && iconType==desiredIconType)
        {
            AddIcon(iconInfo.mItemType,FEngHashString(iconInfo.mElementString,numIconsPlaced),icon);
            ++numIconsPlaced;
        }
    }
    if (numIconsPlaced>0)
    {
        Minimap::GameplayIconInfo& desiredIconInfo=Minimap::GetGameplayIconInfo(desiredIconType);
        AddMapItemOption(desiredIconInfo.mWorldMapTitle,desiredIconInfo.mItemType);
    }
}

void WorldMap::DrawItemType()
{
    Minimap::GameplayIconInfo& desiredIconInfo=Minimap::GetGameplayIconInfo(SelectedItem->GetType());
    FEngSetLanguageHash(GetPackageName(),0x9331FD4Fu,desiredIconInfo.mWorldMapTitle);
    if (desiredIconInfo.mWorldMapTitle) FEngSetVisible(GetPackageName(),0x9331FD4Fu);
    else FEngSetInvisible(GetPackageName(),0x9331FD4Fu);
}

void WorldMap::DrawItemStats()
{
    UMath::Vector3 position=IPlayer::GetList(PLAYER_LOCAL).begin()[0]->GetSimable()->GetPosition();
    bVector2 selected; SelectedItem->GetWorldPos(selected);
    float dx=selected.x-position.z,dy=selected.y-(-position.x);
    float distance=std::sqrt(dx*dx+dy*dy);
    bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
    char* units=GetLocalizedString(metric?0x8569A26Au:0x867DCFD9u);
    if (SelectedItem->GetType()!=WMIT_PLAYER_CAR)
    {
        float divisor=metric?1000.0f:1600.0f;
        FEPrintf(GetPackageName(),0xFEEEB39Bu,"%$.1f %s",distance/divisor,units);
        FEngSetVisible(GetPackageName(),0xFEEEB39Bu);
    }
    else FEngSetInvisible(GetPackageName(),0xFEEEB39Bu);
    Minimap::GameplayIconInfo& desiredIconInfo=Minimap::GetGameplayIconInfo(SelectedItem->GetType());
    if (desiredIconInfo.mworldIconTexHash)
    {
        FEngSetTextureHash(GetPackageName(),0x9A5AB124u,desiredIconInfo.mworldIconTexHash);
        FEngSetVisible(GetPackageName(),0x9A5AB124u);
    }
    else FEngSetInvisible(GetPackageName(),0x9A5AB124u);
}

void WorldMap::RefreshHeader()
{
    switch (CurrentView)
    {
    case 0:FEngSetLanguageHash(GetPackageName(),0xD259525Fu,0xBF55E8B2u);break;
    case 1:FEngSetLanguageHash(GetPackageName(),0xD259525Fu,0xDFD23484u);break;
    case 2:FEngSetLanguageHash(GetPackageName(),0xD259525Fu,0xF74B357Du);break;
    case 3:FEngSetLanguageHash(GetPackageName(),0xD259525Fu,0xFEA872D4u);break;
    }
    unsigned int zoomHash=0x213587BFu;
    if (CurrentZoom==1) zoomHash=0x0A9BE7D7u;
    else if(CurrentZoom==2) zoomHash=0x0A9BE7D8u;
    else if(CurrentZoom==3) zoomHash=0x0A9BE7DAu;
    FEngSetLanguageHash(GetPackageName(),0xCB76CE5Bu,zoomHash);
    if (SelectedItem) { DrawItemType(); DrawItemStats(); }
    else { FEPrintf(GetPackageName(),0x9331FD4Fu,""); FEPrintf(GetPackageName(),0xFEEEB39Bu,""); }
    if (pCurrentOption && bInToggleMode)
    {
        FEngSetScript(GetPackageName(),0x5EE23227u,0x6EBBFB68u,true);
        FEngSetLanguageHash(GetPackageName(),0x9ACD367Au,static_cast<ItemTypeToggle*>(pCurrentOption)->GetVisibility()?0x2C35EC64u:0xBA0A6A2Bu);
        FEngSetLanguageHash(GetPackageName(),0x51F0064Fu,0x58B828EDu); return;
    }
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player && player->GetSimable())
    {
        if (SelectedItem && SelectedItem->GetIcon())
        { FEngSetLanguageHash(GetPackageName(),0x9ACD367Au,0x43512519u); FEngSetScript(GetPackageName(),0x5EE23227u,0x6EBBFB68u,true); }
        else if (mGPSingIcon)
        { FEngSetLanguageHash(GetPackageName(),0x9ACD367Au,0xF1D0D8A5u); FEngSetScript(GetPackageName(),0x5EE23227u,0x6EBBFB68u,true); }
        else
        { FEngSetLanguageHash(GetPackageName(),0x9ACD367Au,0x43512519u); FEngSetScript(GetPackageName(),0x5EE23227u,0x00163C76u,true); }
        FEngSetLanguageHash(GetPackageName(),0x51F0064Fu,0x001335F0u);
    }
}

void WorldMap::ScrollZoom(eScrollDir dir)
{
    int zoom=CurrentZoom;
    if (dir==-1) { --zoom; if (zoom<=0) zoom=0; }
    else if (dir==1) { ++zoom; if (zoom>=3) zoom=3; }
    if (zoom != CurrentZoom)
    {
        CurrentZoom=zoom; RefreshHeader();
        float factor=GetZoomFactor(static_cast<eWorldMapZoomLevels>(zoom));
        bVector2 target(1.0f/factor, 1.0f/factor); MapStreamer->ZoomTo(target); PanToCursor(factor);
        if (CurrentView<=1) FEDatabase->GetGameplaySettings()->LastMapZoom=static_cast<unsigned char>(CurrentZoom);
        else if (CurrentView==3) FEDatabase->GetGameplaySettings()->LastPursuitMapZoom=static_cast<unsigned char>(CurrentZoom);
    }
}

void WorldMap::PanToPlayer()
{
    bVector2 target_pos,target_dir;
    GetVehicleVectors(&target_pos,&target_dir,IPlayer::GetList(PLAYER_LOCAL).begin()[0]->GetSimable());
    Minimap::ConvertPos(target_pos,target_pos,pCurrentTrack);
    float minimum=(1.0f/GetZoomFactor(static_cast<eWorldMapZoomLevels>(CurrentZoom)))*0.5f;
    float maximum=1.0f-minimum;
    float x=target_pos.x>minimum?target_pos.x:minimum;
    target_pos.x=maximum<x?maximum:x;
    float y=target_pos.y>minimum?target_pos.y:minimum;
    target_pos.y=maximum<y?maximum:y;
    MapStreamer->SetPan(target_pos);
}

// Existing R23 temporary globals; native mouse coordinates at00987F54/00987F58.
#include "../../../../../pc/src/Input/PCMouseInput.hpp"

// PC 00530A60; native mouse position is the origin of the snap-distance test.
bool WorldMap::SnapCursor()
{
    bVector2 cursor(static_cast<float>((pcFrontendMouse.GetXPosition()) - 320.0f), static_cast<float>((pcFrontendMouse.GetYPosition()) - 240.0f))


;
    bVector2 item_pos(0.0f, 0.0f);
    MapItem* snap_to = 0;
    float last_closest = 100000000.0f;
    for (MapItem* item = TheMapItems.GetHead(); item != TheMapItems.EndOfList(); item = item->GetNext())
    {
        bVector2 pos;
        item->GetCurrentPos(pos);
        float x = (cursor.x) - pos.x;
        float y = (cursor.y) - pos.y;
        float result = static_cast<float>(std::sqrt(y * y + x * x));
        if (!item->IsHidden() && result < fSnapDist && result < last_closest)
        {
            item_pos = pos;
            snap_to = item;
            last_closest = result;
        }
    }
    if (snap_to)
    {
        FEngSetCenter(Cursor, item_pos.x, item_pos.y);
        if (snap_to == SelectedItem)
            return false;
        SelectedItem = snap_to;
        FEngApplyScript(Cursor, 0x001CBF71, true);
    }
    else
    {
        if (!SelectedItem)
            return false;
        FEngApplyScript(Cursor, 0x7EFE8FF4, true);
        SelectedItem = 0;
    }
    return true;
}

// PC 00530C10; pre-clamp cursor movement and native comparison ordering.
void WorldMap::PanToCursor(float to_zoom)
{
    bVector2 cursor;
    FEngGetCenter(Cursor, cursor.x, cursor.y);
    bVector2 pan;
    MapStreamer->GetPan(pan);
    pan.x += 0.5f;
    pan.y += 0.5f;
    float zoom = MapStreamer->GetZoomFactor();
    bVector2 map_c;
    FEngGetCenter(TrackMap, map_c.x, map_c.y);
    bVector2 offset(cursor.x - map_c.x, cursor.y - map_c.y);
    offset.x = offset.x / MapSize.x;
    offset.y = offset.y / MapSize.y;
    offset.x = offset.x * (1.0f / zoom);
    offset.y = offset.y * (1.0f / zoom);
    bVector2 pan_to(pan.x + offset.x, pan.y + offset.y);
    CursorMoveFrom.x = pan_to.x * MapSize.x + MapTopLeft.x;
    CursorMoveFrom.y = pan_to.y * MapSize.y + MapTopLeft.y;
    float max_pan = (1.0f / to_zoom) * 0.5f;
    pan_to.x = pan_to.x > max_pan ? pan_to.x : max_pan;
    if (1.0f - max_pan < pan_to.x)
        pan_to.x = 1.0f - max_pan;
    pan_to.y = pan_to.y > max_pan ? pan_to.y : max_pan;
    if (1.0f - max_pan < pan_to.y)
        pan_to.y = 1.0f - max_pan;
    MapStreamer->PanTo(pan_to);
}

// PC 00530660; two separate native center reads and ordered edge handling.
void WorldMap::MoveCursor(float x, float y)
{
    float dx;
    {
        float mapX, mapY;
        FEngGetCenter(Cursor, mapX, mapY);
        dx = mapX;
    }
    dx += x;
    float dy;
    {
        float mapX, mapY;
        FEngGetCenter(Cursor, mapX, mapY);
        dy = mapY;
    }
    dy += y;
    bVector2 excess(0.0f, 0.0f);
    bVector2 bottom_right;
    FEngGetBottomRight(TrackMap, bottom_right.x, bottom_right.y);
    if (CurrentZoom != 0 && (x != 0.0f || y != 0.0f))
    {
        if (dx < MapTopLeft.x + 8.0f)
            excess.x = MapTopLeft.x + 8.0f - dx;
        else if (dx > bottom_right.x - 8.0f)
            excess.x = dx - (bottom_right.x - 8.0f);
        else if (dy < MapTopLeft.y + 26.0f)
            excess.y = MapTopLeft.y + 26.0f - dy;
        else if (dy > bottom_right.y - 32.0f)
            excess.y = dy - (bottom_right.y - 32.0f);
        if (excess.x != 0.0f || excess.y != 0.0f)
        {
            bVector2 cur_pan;
            MapStreamer->GetPan(cur_pan);
            if (excess.x != 0.0f)
                excess.x = x / MapSize.x;
            if (excess.y != 0.0f)
                excess.y = y / MapSize.y;
            float max_pan = MapStreamer->GetZoomFactor();
            cur_pan.x += excess.x;
            cur_pan.y += excess.y;
            max_pan = 0.5f - (1.0f / max_pan) * 0.5f;
            cur_pan.x = cur_pan.x > -max_pan ? cur_pan.x : -max_pan;
            if (max_pan < cur_pan.x)
                cur_pan.x = max_pan;
            cur_pan.y = cur_pan.y > -max_pan ? cur_pan.y : -max_pan;
            if (max_pan < cur_pan.y)
                cur_pan.y = max_pan;
            bVector2 prev_pan;
            MapStreamer->GetPan(prev_pan);
            cur_pan.x = cur_pan.x + prev_pan.x;
            cur_pan.y = cur_pan.y + prev_pan.y;
            cur_pan.x *= 0.5f;
            cur_pan.y *= 0.5f;
            cur_pan.x += 0.5f;
            cur_pan.y += 0.5f;
            MapStreamer->SetPan(cur_pan);
        }
    }
    dx = dx > MapTopLeft.x + 8.0f ? dx : MapTopLeft.x + 8.0f;
    if (bottom_right.x - 8.0f < dx)
        dx = bottom_right.x - 8.0f;
    dy = dy > MapTopLeft.y + 26.0f ? dy : MapTopLeft.y + 26.0f;
    if (bottom_right.y - 32.0f < dy)
        dy = bottom_right.y - 32.0f;
    FEngSetCenter(Cursor, dx, dy);
}

#include "../../../interfaces/simables/IAI.h"
#include "../../../../bware/inc/bware.hpp"
#include <cstdint>

void WorldMap::AddMapItemOption(unsigned int name_hash,eWorldMapItemType type)
{
    ItemTypeToggle* option=::new ("ItemTypeToggle", 0) ItemTypeToggle(name_hash,type,FEDatabase->GetGameplaySettings()->IsMapItemEnabled(type));
    Minimap::GameplayIconInfo& iconInfo=Minimap::GetGameplayIconInfo(type);
    unsigned int colour=0xFFFFFFFFu;
    unsigned int tex_hash=0;
    FEObject* iconObj=FEngResolvePackageObject(GetPackageName(),FEngHashString(iconInfo.mElementString,0));
    if (iconObj)
    {
        colour=PcGetPackedObjectColor(iconObj);
        tex_hash=iconObj->Handle;
    }
    option->SetIcon(GetCurrentFEImage("OPTION_ICON_"),tex_hash,colour);
    option->SetIconGroup(GetCurrentFEObject("ICON_VIS_GROUP_"));
    AddButtonOption(option);
}

void WorldMap::AddPlayerCar()
{
    FEImage* icon=FEngResolvePackageImage(GetPackageName(),0xDD9EF5FFu);
    IPlayer* player=IPlayer::GetList(PLAYER_LOCAL).begin()[0];
    bVector2 target_pos,target_dir;
    GetVehicleVectors(&target_pos,&target_dir,player->GetSimable());
    bVector2 world_pos=target_pos;
    ConvertPos(target_pos);
    float rot=ConvertRot(target_dir);
    TheMapItems.AddTail(::new ("MapItem", 0) MapItem(WMIT_PLAYER_CAR,icon,target_pos,world_pos,rot,0));
}

void WorldMap::AddRoadBlocks()
{
    int img_num=0;
    IRoadBlock::List& blocks=IRoadBlock::GetList();
    for (IRoadBlock** i=blocks.begin();i!=blocks.end();++i)
    {
        IRoadBlock* rb=*i;
        UMath::Vector3 pos=rb->GetRoadBlockCentre();
        UMath::Vector3 dir=rb->GetRoadBlockDir();
        bVector2 world_pos(pos.z, -pos.x);
        bVector2 target_dir(dir.z, -dir.x);
        float reciprocal=1.0f/(pCurrentTrack->TrackMapCalibrationMapWidthMetres);
        float normalized_x=static_cast<float>(((pos.z)-pCurrentTrack->TrackMapCalibrationUpperLeft.x)*reciprocal);
        float normalized_y=((pCurrentTrack->TrackMapCalibrationUpperLeft.y)-(-(pos.x)))*reciprocal+1.0f;
        bVector2 target_pos;
        target_pos.x=static_cast<float>((normalized_x)*MapSize.x+MapTopLeft.x);
        target_pos.y=static_cast<float>(normalized_y*MapSize.y+MapTopLeft.y);
        float rot=ConvertRot(target_dir);
        FEImage* icon=FEngLookupImage(GetPackageName(),FEngHashString("MMICON_ROADBLOCK_%d",img_num));
        ++img_num;
        TheMapItems.AddTail(::new ("MapItem", 0) MapItem(WMIT_ROADBLOCK,icon,target_pos,world_pos,rot,0));
    }
    if (img_num>0) AddMapItemOption(0x411F1F86u,WMIT_ROADBLOCK);
}

void WorldMap::AddIcon(eWorldMapItemType type,unsigned int icon_hash,GIcon* icon)
{
    if (!icon_hash || !icon) return;
    FEImage* image=FEngResolvePackageImage(GetPackageName(),icon_hash);
    if (!image) return;
    bVector2 pos2D;
    pos2D.x=icon->GetPosition().x;
    pos2D.y=icon->GetPosition().y;
    bVector2 world_pos=pos2D;
    ConvertPos(pos2D);
    TheMapItems.AddTail(::new ("MapItem", 0) MapItem(type,image,pos2D,world_pos,0.0f,icon));
}

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(MapItem)==56,"MapItem native allocation");
static_assert(sizeof(ItemTypeToggle)==76,"ItemTypeToggle native allocation");
#endif

#include "../../../Gameplay/GRaceStatus.h"
#include "../../../world/RaceParameters.hpp"
#include "../../../Main/Event.h"
#include "../../FEPackageData.hpp"
#include <cmath>
#include <cstdarg>
extern RaceParameters TheRaceParameters;
namespace VehicleClass { extern const UCrc32 CHOPPER; }
bool GPS_IsEngaged();
void GPS_Disengage();
bool GPS_Engage(const UMath::Vector3& target,float maxDeviation);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};
class EWorldMapOff : public Event
{
public:
    // Original nested type record 0x01239830.
    struct StaticData : public Event::StaticData
    {
    };
    EWorldMapOff();
    virtual ~EWorldMapOff();
    virtual const char* GetEventName() const;
};

void WorldMap::AddCops()
{
    int img_num=0;
    IVehicle::List& cops=IVehicle::GetList(VEHICLE_AICOPS);
    for (IVehicle** iter=cops.begin();iter!=cops.end();++iter)
    {
        if (!(*iter)->IsActive()) continue;
        IPursuitAI* pursuit=(*iter)->PcQueryInterface<IPursuitAI>();
        bVector2 target_pos,target_dir;
        GetVehicleVectors(&target_pos,&target_dir,(*iter)->GetSimable());
        bVector2 world_pos=target_pos;
        float normalized_x=static_cast<float>(((target_pos.x)-pCurrentTrack->TrackMapCalibrationUpperLeft.x)/pCurrentTrack->TrackMapCalibrationMapWidthMetres);
        float normalized_y=((pCurrentTrack->TrackMapCalibrationUpperLeft.y)-target_pos.y)/pCurrentTrack->TrackMapCalibrationMapWidthMetres+1.0f;
        target_pos.x=static_cast<float>((normalized_x)*MapSize.x+MapTopLeft.x);
        target_pos.y=static_cast<float>(normalized_y*MapSize.y+MapTopLeft.y);
        float rot=ConvertRot(target_dir);
        if (!pursuit || !pursuit->WasWithinEngagementRadius()) continue;
        MapItem* item;
        if ((*iter)->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue())
        {
            AddMapItemOption(0xEAD9BD85u,WMIT_COP_HELI);
            FEObject* icon=FEngResolvePackageObject(GetPackageName(),0xE26BE422u);
            FEImage* view=FEngResolvePackageImage(GetPackageName(),0x21390E47u);
            item=::new (__FILE__,__LINE__) HeliItem(view,icon,target_pos,world_pos,rot);
        }
        else
        {
            FEImage* icon=FEngResolvePackageImage(GetPackageName(),FEngHashString("MMICON_COPCAR_%d",img_num));
            ++img_num;
            item=::new ("CopItem", 0) CopItem(icon,target_pos,world_pos,rot,WMIT_COP_CAR);
        }
        TheMapItems.AddTail(item);
    }
    if (img_num>0) AddMapItemOption(0xEAD6EF6Cu,WMIT_COP_CAR);
}

void WorldMap::Setup()
{
    SetInitialPositions();
    FEngSetTextureHash(GetPackageName(),0x000005BCu,0x000005BCu);
    FEngSetTextureHash(GetPackageName(),0x00000682u,0x00000682u);
    FEngSetTextureHash(GetPackageName(),0xFBB0B78Eu,0xFBB0B78Eu);
    TrackMap=static_cast<FEMultiImage*>(FEngResolvePackageObject(GetPackageName(),0x0F365871u));
    FEngGetTopLeft(TrackMap,MapTopLeft.x,MapTopLeft.y);
    FEngGetSize(TrackMap,MapSize.x,MapSize.y);
    Cursor=FEngResolvePackageObject(GetPackageName(),0xF156F6C5u);
    int region_unlock=0;
    unsigned char bin=FEDatabase->GetCareerSettings()->CurrentBin;
    if (bin>12) region_unlock=1;
    else if (bin>8) region_unlock=2;
    MapStreamer=::new ("MapStreamer", 0) UITrackMapStreamer();
    GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
    MapStreamer->Init(race,TrackMap,0,region_unlock);
    MapStreamer->SetZoomSpeed(0.5f);
    MapStreamer->SetPanSpeed(0.5f);
    MapStreamer->ResetZoom(false);
    MapStreamer->ResetPan(false);
    CurrentRaceType=race?static_cast<int>(race->GetRaceType()):-1;
    pCurrentTrack=TrackInfo::GetTrackInfo(TheRaceParameters.TrackNumber);
    AddPlayerCar();
    IVehicle* vehicle;
    IPlayer::GetList(PLAYER_LOCAL).begin()[0]->GetSimable()->PcQueryInterface(&vehicle);
    if (vehicle && vehicle->GetAIVehiclePtr()->GetPursuit()) CurrentView=3;
    if (CurrentView!=3) CurrentView=FEDatabase->GetGameplaySettings()->LastMapView;
    switch (CurrentView)
    {
    case 0:
        CurrentZoom=FEDatabase->GetGameplaySettings()->LastMapZoom;
        SetupNavigation();
        break;
    case 1:
        CurrentZoom=FEDatabase->GetGameplaySettings()->LastMapZoom;
        SetupEvent();
        break;
    case 3:
        CurrentZoom=FEDatabase->GetGameplaySettings()->LastPursuitMapZoom;
        SetupPursuit();
        break;
    }
    PanToPlayer();
    float zoomFactor=static_cast<float>(1.0f/GetZoomFactor(static_cast<eWorldMapZoomLevels>(CurrentZoom)));
    bVector2 zoom_value(zoomFactor, zoomFactor);
    MapStreamer->SetZoom(zoom_value);
    SetInitialOption(0);
    RefreshHeader();
}

void WorldMap::PcDragMap()
{
    if (!leftMouseHeld_) return;
    float dx=static_cast<float>(static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(pcFrontendMouse.GetDeltaX())));
    float dy=static_cast<float>(static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(pcFrontendMouse.GetDeltaY())));
    float inverse_zoom=static_cast<float>(1.0f/(MapStreamer->GetZoomFactor()));
    float speed=(inverse_zoom)+inverse_zoom;
    dx=static_cast<float>((dx)*speed);
    dy=static_cast<float>((dy)*speed);
    if (CurrentZoom==0 || (dx==0.0f && dy==0.0f)) return;
    bVector2 pan;
    MapStreamer->GetPan(pan);
    float x_move=(dx)/MapSize.x;
    dy=static_cast<float>((dy)/MapSize.y);
    pan.x=static_cast<float>((pan.x)+x_move);
    pan.y=static_cast<float>((pan.y)+dy);
    float boundary=0.5f-(inverse_zoom)*0.5f;
    float maximum=static_cast<float>(boundary);
    float clamped_x=(pan.x)>-boundary?pan.x:-boundary;
    if (maximum<clamped_x) clamped_x=maximum;
    pan.x=static_cast<float>(clamped_x);
    float clamped_y=(pan.y)>-boundary?pan.y:-boundary;
    if (maximum<clamped_y) clamped_y=maximum;
    pan.y=static_cast<float>(clamped_y);
    bVector2 previous;
    MapStreamer->GetPan(previous);
    pan.x=static_cast<float>(((previous.x)+pan.x)*0.5f);
    float y_average=((previous.y)+pan.y)*0.5f;
    pan.x=static_cast<float>((pan.x)+0.5f);
    pan.y=static_cast<float>(y_average+0.5f);
    MapStreamer->SetPan(pan);
}

void WorldMap::PcUpdateMouse()
{
    if (!bInToggleMode)
    {
        float mouse_x=static_cast<float>((pcFrontendMouse.GetXPosition())-320.0f);
        float mouse_y=static_cast<float>((pcFrontendMouse.GetYPosition())-240.0f);
        bVector2 top_left=MapTopLeft;
        bVector2 size=MapSize;
        top_left.x+=8.0f;
        top_left.y+=26.0f;
        size.x=static_cast<float>(size.x-(fabs(8.0)+fabs(-8.0)));
        size.y=static_cast<float>(size.y-(fabs(26.0)+fabs(-32.0)));
        if (FEngTestForIntersection(mouse_x,mouse_y,top_left,size))
        {
            gWorldMapCursorDisabled=true;
            FEngSetVisible(Cursor);
            if (SnapCursor()) RefreshHeader();
            if (!SelectedItem)
            {
                FEngSetCenter(Cursor,mouse_x,mouse_y);
                if (pcFrontendMouse.GetPrimaryButton()) leftMouseHeld_=true;
            }
            if (SelectedItem && FEngIsPrimaryReleasedOverRectPC(top_left,size))
                cFEng::Get()->QueueMessage(0x0C407210u,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFFu)),0xFFu);
        }
        else
        {
            gWorldMapCursorDisabled=false;
            FEngSetInvisible(Cursor);
        }
    }
    if (!pcFrontendMouse.GetPrimaryButton()) leftMouseHeld_=false;
}

void WorldMap::UpdateCursor(bool zoom_thing)
{
    if (MapStreamer->IsZooming())
    {
        float zoom=MapStreamer->GetZoomFactor();
        bVector2 pan(0.0f, 0.0f);
        MapStreamer->GetPan(pan);
        bVector2 map_center;
        FEngGetCenter(TrackMap,map_center.x,map_center.y);
        FEngGetTopLeft(TrackMap,MapTopLeft.x,MapTopLeft.y);
        float delta_x=static_cast<float>(((CursorMoveFrom.x)-map_center.x)*zoom);
        float delta_y=((CursorMoveFrom.y)-map_center.y)*zoom;
        bVector2 pos(static_cast<float>((map_center.x)+delta_x), static_cast<float>((map_center.y)+delta_y));
        bVector2 dpan(static_cast<float>(((pan.x)*MapSize.x)*zoom), static_cast<float>(((pan.y)*MapSize.y)*zoom));
        pos.x-=dpan.x;pos.y-=dpan.y;
        ClampToMapBounds(pos.x,pos.y);
        FEngSetCenter(Cursor,pos.x,pos.y);
        return;
    }
    if (zoom_thing) return;
    if (CurrentVelocity.x!=0.0f || CurrentVelocity.y!=0.0f)
    {
        if (!bCursorMoving)
        {
            cFEng::Get()->SendPackageNotification(0x9F710838u,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
            bCursorMoving=true;
        }
        MoveCursor(CurrentVelocity.x,CurrentVelocity.y);
        if (SelectedItem)
        {
            bVector2 cursor,pos;
            FEngGetCenter(Cursor,cursor.x,cursor.y);
            SelectedItem->GetCurrentPos(pos);
            float dx=(pos.x)-cursor.x;
            float dy=(pos.y)-cursor.y;
            if (std::sqrt(dx*dx+dy*dy)>=(fSnapDist))
            {
                FEngApplyScript(Cursor,0x7EFE8FF4u,true);
                SelectedItem=0;
                RefreshHeader();
            }
        }
    }
    else
    {
        if (bCursorMoving)
        {
            cFEng::Get()->SendPackageNotification(0x7E6687DAu,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
            bCursorMoving=false;
        }
        if (SnapCursor()) RefreshHeader();
    }
}

void WorldMap::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if (msg!=0x0C407210u && (bInToggleMode || (msg!=0x72619778u && msg!=0x911C0A4Bu && msg!=0x9803F6E2u)))
        UIWidgetMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case 0x5073EF13u:if (!bInToggleMode) ScrollZoom(eSD_PREV);return;
    case 0xD9FEEC59u:if (!bInToggleMode) ScrollZoom(eSD_NEXT);return;
    case 0x35F8620Bu:if (pCurrentOption) pCurrentOption->UnsetFocus();return;
    case 0x0C407210u:
        if (bInToggleMode)
        {
            if (pCurrentOption)
            {
                pCurrentOption->Act(GetPackageName(),0x0C407210u);
                ItemTypeToggle* tog=static_cast<ItemTypeToggle*>(pCurrentOption);
                UpdateIconVisibility(tog->GetType(),tog->GetVisibility());
                RefreshHeader();
            }
            return;
        }
        {
            IPlayer* iplayer=IPlayer::First(PLAYER_LOCAL);
            if (!iplayer || !iplayer->GetSimable()) return;
            if (gWorldMapCursorDisabled) gWorldMapCursorDisabled=false;
            if (SelectedItem && SelectedItem->GetIcon())
                DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_confirmation,0x70E01038u,0x417B25E4u,0xA16CA7BDu,0xB4EDEB6Du,0xB4EDEB6Du,first_dialog_button2,0x96AC0A32u);
            else if (mGPSingIcon)
                DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_confirmation,0x417B2601u,0x1A294DADu,0xA16CA7BDu,0xB4EDEB6Du,0xB4EDEB6Du,first_dialog_button2,0xA6BE2EBBu);
        }
        return;
    case 0x9120409Eu:
    case 0xB5971BF1u:
        if (bInToggleMode || CurrentView==3) return;
        FEngApplyScript(Cursor,0x7EFE8FF4u,true);
        SelectedItem=0;
        ClearItems();AddPlayerCar();
        if (CurrentView==0) { CurrentView=1;SetupEvent();SetInitialOption(0); }
        else if (CurrentView==1) { CurrentView=0;SetupNavigation();SetInitialOption(0); }
        FEDatabase->GetGameplaySettings()->LastMapView=static_cast<unsigned char>(CurrentView);
        if (pCurrentOption) pCurrentOption->UnsetFocus();
        RefreshHeader();return;
    case 0x9803F6E2u:
        if (pcFrontendMouse.GetWheelDelta()>0) ScrollZoom(eSD_PREV);
        else if (pcFrontendMouse.GetWheelDelta()<0) ScrollZoom(eSD_NEXT);
        PcDragMap();return;
    case 0xB5AF2461u:
        FEngSetLastButton(GetPackageName(),0);
        
    case 0x911AB364u:
        if (bInToggleMode)
        {
            bInToggleMode=false;
            cFEng::Get()->SendPackageNotification(0x947E6205u,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
            if (pCurrentOption) pCurrentOption->UnsetFocus();
            RefreshHeader();
        }
        else cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
        return;
    case 0xA16CA7BDu:
        if (!bCursorOn) gWorldMapCursorDisabled=true;
        if (GPS_IsEngaged()) { GPS_Disengage();ClearGPSing(); }
        if (SelectedItem && SelectedItem->GetIcon())
        {
            const UMath::Vector3& source=SelectedItem->GetIcon()->GetPosition();
            UMath::Vector3 pos;
            pos.x=-source.y;pos.y=source.z;pos.z=source.x;
            if (!GPS_Engage(pos,0.0f))
            {
                DialogInterface::ShowOneButton(GetPackageName(),"Dialog.fng",dialog_alert,0x417B2601u,0x34DC1BECu,0x7AFDF4CCu);
                RefreshHeader();return;
            }
            SetGPSing(SelectedItem->GetIcon());
            FEngSetLastButton(GetPackageName(),0);
            cFEng::Get()->SendPackageNotification(0x911AB364u,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
        }
        RefreshHeader();return;
    case 0xC519BFC3u:
        if (!bInToggleMode)
        {
            bInToggleMode=true;
            cFEng::Get()->SendPackageNotification(0x5C28136Du,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
            if (pCurrentOption) pCurrentOption->SetFocus(GetPackageName());
        }
        else
        {
            bInToggleMode=false;
            cFEng::Get()->SendPackageNotification(0x947E6205u,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(0xFFFFFFFCu)));
            if (pCurrentOption) pCurrentOption->UnsetFocus();
        }
        RefreshHeader();return;
    case 0x72619778u:
    case 0x911C0A4Bu:RefreshHeader();return;
    case 0xE1FDE1D1u:new EWorldMapOff();return;
    case 0xC98356BAu:
        if (!cFEng::Get()->IsPackageInControl(GetPackageName())) return;
        MapStreamer->UpdateAnimation();
        PcUpdateMouse();
        {
            float zoom=MapStreamer->GetZoomFactor();
            bVector2 pan(0.0f, 0.0f);MapStreamer->GetPan(pan);
            bVector2 map_center,map_br;
            FEngGetCenter(TrackMap,map_center.x,map_center.y);
            FEngGetBottomRight(TrackMap,map_br.x,map_br.y);
            for (MapItem* item=TheMapItems.GetHead();item!=TheMapItems.EndOfList();item=item->GetNext())
            {
                bVector2 initial;item->GetInitialPos(initial);
                float delta_x=initial.x-map_center.x;
                float scaled_x=(delta_x)*zoom;
                float scaled_y=static_cast<float>(((initial.y)-map_center.y)*zoom);
                bVector2 dpan(static_cast<float>(((pan.x)*MapSize.x)*zoom), static_cast<float>(((pan.y)*MapSize.y)*zoom));
                bVector2 pos(static_cast<float>(((map_center.x)+scaled_x)-dpan.x), static_cast<float>(((map_center.y)+scaled_y)-dpan.y));
                item->UpdatePos(pos);
                item->UpdateScale(static_cast<float>((((zoom)-1.0f)*0.25f)*0.5f+1.0f));
                item->GetCurrentPos(pos);
                if (ClampToMapBounds(pos.x,pos.y)) item->Hide();
                else if (!item->IsHidden()) item->Show();
                item->Draw();
            }
        }
        return;
    }
}

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(CopItem)==60,"CopItem native allocation");
static_assert(sizeof(HeliItem)==64,"HeliItem native allocation");
static_assert(sizeof(UITrackMapStreamer)==208,"UITrackMapStreamer native allocation");
static_assert(sizeof(EWorldMapOff)==8,"World-map-off event native allocation");
#endif
