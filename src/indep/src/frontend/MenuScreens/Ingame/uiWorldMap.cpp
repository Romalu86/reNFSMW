#include "../../../Identifiers/InterfaceValues.hpp"
#include "../../../Identifiers/InterfaceLimits.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "../Ingame/uiWorldMap.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../../bware/inc/bMath.hpp"
#include <math.h>
void CopItem::Draw()
{
    if (!bHidden)
    {
        unsigned int color = FE_MAP_POLICE_IDLE_COLOR;
        if (FlashTimer <= 2) color = FE_MAP_POLICE_FLASH_BLUE;
        else if (FlashTimer > 4 && FlashTimer <= 6) color = FE_MAP_POLICE_FLASH_RED;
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
        FEObject* feObject=pViewCone;
        FEngGetSize(feObject, x, y);
        FEngSetSize(feObject, width, y);
        ++FlashTimer; if (FlashTimer > 32) FlashTimer = 1;
    }
}
void ItemTypeToggle::Act(const char* parent_pkg , unsigned int data)
{
    if (data == FE_KEY_BUTTON_PRESSED)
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
        cFEng::Get()->QueueGameMessage(FE_KEY_BUTTON_PRESSED, parent_pkg, FE_MSG_ALL_PLAYERS);
}

void ItemTypeToggle::Draw()
{
    FEngAssignStringLanguage(GetTitleObject(), NameHash);
    if (bVisibility)
    {
        FEngSetScript(pIconGroup, FE_KEY_NORMAL, true);
        if (!FEngIsScriptSet(GetTitleObject(), FE_KEY_HIGHLIGHT)) FEngSetScript(GetTitleObject(), FE_KEY_NORMAL, true);
    }
    else
    {
        FEngSetScript(pIconGroup, FE_KEY_GREY, true);
        if (!FEngIsScriptSet(GetTitleObject(), FE_KEY_HIGHLIGHT)) FEngSetScript(GetTitleObject(), FE_KEY_GREY, true);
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
        FEngApplyScript(GetTitleObject(), FE_KEY_GREY, true);
        FEngApplyScript(pIconGroup, FE_KEY_GREY, true);
        if (GetBacking()) FEngApplyScript(GetBacking(), FE_KEY_GREY, true);
    }
    else
    {
        FEButtonWidget::UnsetFocus(); FEngApplyScript(pIconGroup, FE_KEY_NORMAL, true);
    }
}

void ItemTypeToggle::SetIcon(FEImage* icon, unsigned int texHash, unsigned int texColour)
{
    unsigned int color = texColour, tex_hash = texHash;
    pIcon = icon;
    switch (ItemType)
    {
    case WMIT_PLAYER_CAR: color = FE_MAP_PLAYER_CAR_COLOR; tex_hash = FE_TEXTURE_MINIMAP_ICON_CAR; break;
    case WMIT_COP_CAR: color = DIALOG_MESSAGE_NOTHING; tex_hash = FE_KEY_COP_CAR_TEXTURE; break;
    case WMIT_ROADBLOCK: color = FE_MAP_ROADBLOCK_COLOR; tex_hash = FE_KEY_ROADBLOCK_TEXTURE; break;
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
    FEngSetInvisible(GetPackageName(),FE_KEY_WORLD_MAP_PRIMARY); FEngSetInvisible(GetPackageName(),FE_KEY_WORLD_MAP_SECONDARY);
    AddIcons(GIcon::kType_GateSafehouse); AddIcons(GIcon::kType_PursuitBreaker); AddIcons(GIcon::kType_HidingSpot);
    AddCops(); AddRoadBlocks();
}

#include "../../hud/FeMinimap.hpp"
#include "../../../Gameplay/GManager.h"
#include "../../../interfaces/simables/ISimable.h"
#include <cmath>
char* GetLocalizedString(unsigned int string_label);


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
    FEngSetLanguageHash(GetPackageName(),FE_KEY_MAP_TITLE,desiredIconInfo.mWorldMapTitle);
    if (desiredIconInfo.mWorldMapTitle) FEngSetVisible(GetPackageName(),FE_KEY_MAP_TITLE);
    else FEngSetInvisible(GetPackageName(),FE_KEY_MAP_TITLE);
}

void WorldMap::DrawItemStats()
{
    UMath::Vector3 position=IPlayer::GetList(PLAYER_LOCAL).begin()[0]->GetSimable()->GetPosition();
    bVector2 selected; SelectedItem->GetWorldPos(selected);
    float dx=selected.x-position.z,dy=selected.y-(-position.x);
    float distance=std::sqrt(dx*dx+dy*dy);
    bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
    char* units=GetLocalizedString(metric?FE_KEY_HUD_KMS:FE_KEY_HUD_MILES);
    if (SelectedItem->GetType()!=WMIT_PLAYER_CAR)
    {
        float divisor=metric?1000.0f:1600.0f;
        FEPrintf(GetPackageName(),FE_KEY_RACE_LENGTH,"%$.1f %s",distance/divisor,units);
        FEngSetVisible(GetPackageName(),FE_KEY_RACE_LENGTH);
    }
    else FEngSetInvisible(GetPackageName(),FE_KEY_RACE_LENGTH);
    Minimap::GameplayIconInfo& desiredIconInfo=Minimap::GetGameplayIconInfo(SelectedItem->GetType());
    if (desiredIconInfo.mworldIconTexHash)
    {
        FEngSetTextureHash(GetPackageName(),FE_KEY_ICON_INDICATOR,desiredIconInfo.mworldIconTexHash);
        FEngSetVisible(GetPackageName(),FE_KEY_ICON_INDICATOR);
    }
    else FEngSetInvisible(GetPackageName(),FE_KEY_ICON_INDICATOR);
}

void WorldMap::RefreshHeader()
{
    switch (CurrentView)
    {
    case 0:FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_SUBTITLE,FE_TEXT_LOCATIONS);break;
    case 1:FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_SUBTITLE,FE_TEXT_EVENT);break;
    case 2:FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_SUBTITLE,FE_TEXT_RACE_UPPER);break;
    case 3:FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_SUBTITLE,FE_TEXT_PURSUIT_UPPER);break;
    }
    unsigned int zoomHash=FE_TEXT_ZOOM_ALL;
    if (CurrentZoom==1) zoomHash=FE_TEXT_ZOOM15_X;
    else if(CurrentZoom==2) zoomHash=FE_TEXT_ZOOM20_X;
    else if(CurrentZoom==3) zoomHash=FE_TEXT_ZOOM30_X;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_ZOOM_LABEL,zoomHash);
    if (SelectedItem) { DrawItemType(); DrawItemStats(); }
    else { FEPrintf(GetPackageName(),FE_KEY_MAP_TITLE,""); FEPrintf(GetPackageName(),FE_KEY_RACE_LENGTH,""); }
    if (pCurrentOption && bInToggleMode)
    {
        FEngSetScript(GetPackageName(),FE_KEY_MAP_ITEM_PANEL,FE_KEY_NORMAL,true);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_ITEM_TYPE_LABEL,static_cast<ItemTypeToggle*>(pCurrentOption)->GetVisibility()?FE_TEXT_HIDE_ICONS:FE_TEXT_SHOW_ICONS);
        FEngSetLanguageHash(GetPackageName(),FE_KEY_MAP_DONE_LABEL,FE_TEXT_DONE); return;
    }
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player && player->GetSimable())
    {
        if (SelectedItem && SelectedItem->GetIcon())
        { FEngSetLanguageHash(GetPackageName(),FE_KEY_ITEM_TYPE_LABEL,FE_KEY_ACTIVATE_GPS); FEngSetScript(GetPackageName(),FE_KEY_MAP_ITEM_PANEL,FE_KEY_NORMAL,true); }
        else if (mGPSingIcon)
        { FEngSetLanguageHash(GetPackageName(),FE_KEY_ITEM_TYPE_LABEL,FE_TEXT_DEACTIVATE_GPS); FEngSetScript(GetPackageName(),FE_KEY_MAP_ITEM_PANEL,FE_KEY_NORMAL,true); }
        else
        { FEngSetLanguageHash(GetPackageName(),FE_KEY_ITEM_TYPE_LABEL,FE_KEY_ACTIVATE_GPS); FEngSetScript(GetPackageName(),FE_KEY_MAP_ITEM_PANEL,FE_KEY_GREY,true); }
        FEngSetLanguageHash(GetPackageName(),FE_KEY_MAP_DONE_LABEL,FE_KEY_BACK);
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


#include "../../../../../pc/src/Input/PCMouseInput.hpp"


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
        FEngApplyScript(Cursor, FE_KEY_SNAP, true);
    }
    else
    {
        if (!SelectedItem)
            return false;
        FEngApplyScript(Cursor, FE_KEY_MAP_CURSOR_ANIMATION_INT, true);
        SelectedItem = 0;
    }
    return true;
}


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
    unsigned int colour=FE_MAP_DEFAULT_ICON_COLOR;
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
    FEImage* icon=FEngResolvePackageImage(GetPackageName(),FE_KEY_PLAYERCARINDICATOR);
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
    if (img_num>0) AddMapItemOption(FE_TEXT_ROADBLOCKS,WMIT_ROADBLOCK);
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
            AddMapItemOption(FE_TEXT_HELICOPTER,WMIT_COP_HELI);
            FEObject* icon=FEngResolvePackageObject(GetPackageName(),FE_KEY_HELICOPTER_ICON_GROUP);
            FEImage* view=FEngResolvePackageImage(GetPackageName(),FE_KEY_HELICOPTER_LINE_OF_SIGHT);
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
    if (img_num>0) AddMapItemOption(FE_TEXT_COP_CARS,WMIT_COP_CAR);
}

void WorldMap::Setup()
{
    SetInitialPositions();
    FEngSetTextureHash(GetPackageName(),FE_KEY_LEFT_SHOULDER_BUTTON,FE_KEY_LEFT_SHOULDER_BUTTON);
    FEngSetTextureHash(GetPackageName(),FE_KEY_RIGHT_SHOULDER_BUTTON,FE_KEY_RIGHT_SHOULDER_BUTTON);
    FEngSetTextureHash(GetPackageName(),FE_KEY_RIGHT_ANALOG,FE_KEY_RIGHT_ANALOG);
    TrackMap=static_cast<FEMultiImage*>(FEngResolvePackageObject(GetPackageName(),FE_KEY_TRACK_MAP));
    FEngGetTopLeft(TrackMap,MapTopLeft.x,MapTopLeft.y);
    FEngGetSize(TrackMap,MapSize.x,MapSize.y);
    Cursor=FEngResolvePackageObject(GetPackageName(),FE_KEY_WORLD_MAP_CURSOR);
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
                cFEng::Get()->QueueMessage(FE_KEY_BUTTON_PRESSED,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(DIALOG_MESSAGE_NOTHING)),FE_MSG_ALL_PLAYERS_UINT);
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
            cFEng::Get()->SendPackageNotification(FE_MSG_MAP_CURSOR_MOVING,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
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
                FEngApplyScript(Cursor,FE_KEY_MAP_CURSOR_ANIMATION,true);
                SelectedItem=0;
                RefreshHeader();
            }
        }
    }
    else
    {
        if (bCursorMoving)
        {
            cFEng::Get()->SendPackageNotification(FE_MSG_MAP_CURSOR_STOPPED,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
            bCursorMoving=false;
        }
        if (SnapCursor()) RefreshHeader();
    }
}

void WorldMap::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if (msg!=FE_KEY_BUTTON_PRESSED && (bInToggleMode || (msg!=FE_KEY_PAD_UP && msg!=FE_KEY_PAD_DOWN && msg!=FE_KEY_UPDATE_MOUSE_SELECTION)))
        UIWidgetMenu::NotificationMessage(msg,obj,param1,param2);
    switch (msg)
    {
    case FE_KEY_PAD_LTRIGGER:if (!bInToggleMode) ScrollZoom(eSD_PREV);return;
    case FE_KEY_PAD_RTRIGGER:if (!bInToggleMode) ScrollZoom(eSD_NEXT);return;
    case FE_KEY_INIT_COMPLETE:if (pCurrentOption) pCurrentOption->UnsetFocus();return;
    case FE_KEY_BUTTON_PRESSED:
        if (bInToggleMode)
        {
            if (pCurrentOption)
            {
                pCurrentOption->Act(GetPackageName(),FE_KEY_BUTTON_PRESSED);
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
                DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_confirmation,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,FE_MSG_CONFIRM_MAP_DESTINATION,dialog_message_cancelled,dialog_message_cancelled,first_dialog_button2,FE_TEXT_CONFIRM_GPS_DESTINATION);
            else if (mGPSingIcon)
                DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_confirmation,text_hash_ok,text_hash_cancel,FE_MSG_CONFIRM_MAP_DESTINATION,dialog_message_cancelled,dialog_message_cancelled,first_dialog_button2,FE_TEXT_LIKE_DE_ACTIVATE_GPS);
        }
        return;
    case FE_MSG_PAD_LEFT:
    case FE_MSG_PAD_RIGHT:
        if (bInToggleMode || CurrentView==3) return;
        FEngApplyScript(Cursor,FE_KEY_MAP_CURSOR_ANIMATION,true);
        SelectedItem=0;
        ClearItems();AddPlayerCar();
        if (CurrentView==0) { CurrentView=1;SetupEvent();SetInitialOption(0); }
        else if (CurrentView==1) { CurrentView=0;SetupNavigation();SetInitialOption(0); }
        FEDatabase->GetGameplaySettings()->LastMapView=static_cast<unsigned char>(CurrentView);
        if (pCurrentOption) pCurrentOption->UnsetFocus();
        RefreshHeader();return;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        if (pcFrontendMouse.GetWheelDelta()>0) ScrollZoom(eSD_PREV);
        else if (pcFrontendMouse.GetWheelDelta()<0) ScrollZoom(eSD_NEXT);
        PcDragMap();return;
    case FE_MSG_PAD_START:
        FEngSetLastButton(GetPackageName(),0);

    case FE_KEY_PAD_BACK:
        if (bInToggleMode)
        {
            bInToggleMode=false;
            cFEng::Get()->SendPackageNotification(FE_MSG_END_ITEM_TOGGLE,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
            if (pCurrentOption) pCurrentOption->UnsetFocus();
            RefreshHeader();
        }
        else cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
        return;
    case FE_MSG_CONFIRM_MAP_DESTINATION:
        if (!bCursorOn) gWorldMapCursorDisabled=true;
        if (GPS_IsEngaged()) { GPS_Disengage();ClearGPSing(); }
        if (SelectedItem && SelectedItem->GetIcon())
        {
            const UMath::Vector3& source=SelectedItem->GetIcon()->GetPosition();
            UMath::Vector3 pos;
            pos.x=-source.y;pos.y=source.z;pos.z=source.x;
            if (!GPS_Engage(pos,0.0f))
            {
                DialogInterface::ShowOneButton(GetPackageName(),"Dialog.fng",dialog_alert,text_hash_ok,dialog_message_ok,FE_TEXT_ESTABLISH_GPS_CONNECTION);
                RefreshHeader();return;
            }
            SetGPSing(SelectedItem->GetIcon());
            FEngSetLastButton(GetPackageName(),0);
            cFEng::Get()->SendPackageNotification(FE_KEY_PAD_BACK,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
        }
        RefreshHeader();return;
    case FE_MSG_PAD_BUTTON4:
        if (!bInToggleMode)
        {
            bInToggleMode=true;
            cFEng::Get()->SendPackageNotification(FE_MSG_BEGIN_ITEM_TOGGLE,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
            if (pCurrentOption) pCurrentOption->SetFocus(GetPackageName());
        }
        else
        {
            bInToggleMode=false;
            cFEng::Get()->SendPackageNotification(FE_MSG_END_ITEM_TOGGLE,GetPackageName(),reinterpret_cast<FEObject*>(static_cast<std::uintptr_t>(FE_TARGET_CURRENT_AND_OBJECTS)));
            if (pCurrentOption) pCurrentOption->UnsetFocus();
        }
        RefreshHeader();return;
    case FE_KEY_PAD_UP:
    case FE_KEY_PAD_DOWN:RefreshHeader();return;
    case FE_KEY_EXIT_COMPLETE:new EWorldMapOff();return;
    case FE_KEY_INPUT_NOTIFICATION:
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




#endif
