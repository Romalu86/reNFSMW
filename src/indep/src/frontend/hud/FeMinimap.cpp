#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/InterfaceLimits.hpp"
#include "../../Identifiers/Menus.hpp"
#include "FeMinimap.hpp"
#include "FeMinimapStreamer.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GTrigger.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../world/OnlineManager.hpp"
#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bware.hpp"
#include <cmath>
#include "../../Gameplay/GRaceStatus.h"
#include "../../World/RaceParameters.hpp"
#include "../../Interfaces/simables/IAI.h"
namespace VehicleClass { extern const UCrc32 CHOPPER; }
#pragma bss_seg(push, ".bss$735")
float MinimapPivotX;
#pragma bss_seg(pop)
float MinimapPivotY;
#pragma bss_seg(push, ".bss$736")
float MinimapDispX;
#pragma bss_seg(pop)
float MinimapMaxSpeed = 100.0f;
bool MinimapShowNonPursuitCops;
bool MinimapShowPursuitCops = true;
bool GPS_IsEngaged();

#pragma data_seg(push, ".data$W50")
Minimap::GameplayIconInfo Minimap::kGameplayIconInfo[17] = {
    { static_cast<GIcon::Type>(0),static_cast<eWorldMapItemType>(MW_WMIT_NONE),"",MW_WMIT_NONE,FE_KEY_NO_ICON_RESOURCE },
    { static_cast<GIcon::Type>(1),static_cast<eWorldMapItemType>(MW_WMIT_SPRINT_RACE),"MMICON_SPRINT_%d",FE_TEXT_SPRINT,FE_ICON_SPRINT },
    { static_cast<GIcon::Type>(2),static_cast<eWorldMapItemType>(MW_WMIT_CIRCUIT_RACE),"MMICON_CIRCUIT_%d",FE_TEXT_CIRCUIT,FE_ICON_CIRCUIT },
    { static_cast<GIcon::Type>(3),static_cast<eWorldMapItemType>(MW_WMIT_DRAG_RACE),"MMICON_DRAG_%d",FE_TEXT_DRAG,FE_ICON_DRAG },
    { static_cast<GIcon::Type>(4),static_cast<eWorldMapItemType>(MW_WMIT_LAP_KO_RACE),"MMICON_KNOCKOUT_%d",FE_TEXT_LAP_KNOCKOUT,FE_ICON_KNOCKOUT },
    { static_cast<GIcon::Type>(5),static_cast<eWorldMapItemType>(MW_WMIT_TOLLBOOTH_RACE),"MMICON_TOLLBOOTH_%d",FE_TEXT_TOLLBOOTH,FE_KEY_MILESTONE_TOLLBOOTH },
    { static_cast<GIcon::Type>(6),static_cast<eWorldMapItemType>(MW_WMIT_SPEED_TRAP_RACE),"MMICON_SPEEDTRAP_%d",FE_TEXT_SPEEDTRAP_RACE,FE_ICON_SPEED_TRAP },
    { static_cast<GIcon::Type>(7),static_cast<eWorldMapItemType>(MW_WMIT_RIVAL_RACE),"MINIMAP_ICON_EVENT_RIVAL",FE_TEXT_CHALLENGE,FE_KEY_RIVAL_MAP_MARKER },
    { static_cast<GIcon::Type>(8),static_cast<eWorldMapItemType>(MW_WMIT_SAFEHOUSE),"SAFEHOUSEINDICATOR_%d",FE_TEXT_SAFE_HOUSE,FE_ICON_SAFE_HOUSE },
    { static_cast<GIcon::Type>(9),static_cast<eWorldMapItemType>(MW_WMIT_CAR_LOT),"CAR_LOT_%d",FE_TEXT_CAR_LOT,FE_ICON_CAR_LOT },
    { static_cast<GIcon::Type>(10),static_cast<eWorldMapItemType>(MW_WMIT_SHOP),"SHOP_%d",FE_TEXT_SHOP,FE_ICON_CUSTOM_SHOP },
    { static_cast<GIcon::Type>(11),static_cast<eWorldMapItemType>(MW_WMIT_HIDING_SPOT),"HIDING_SPOT_%d",FE_TEXT_HIDING_SPOT,FE_KEY_HIDING_SPOT_MARKER },
    { static_cast<GIcon::Type>(12),static_cast<eWorldMapItemType>(MW_WMIT_PURSUIT_BREAKER),"PURSUIT_BREAKER_%d",FE_TEXT_PURSUIT_BREAKER,FE_KEY_PURSUIT_BREAKER_MARKER },
    { static_cast<GIcon::Type>(13),static_cast<eWorldMapItemType>(MW_WMIT_SPEED_TRAP),"SPEED_TRAP_CAM_%d",FE_TEXT_PHOTO_TICKET,FE_ICON_SPEED_TRAP },
    { static_cast<GIcon::Type>(14),static_cast<eWorldMapItemType>(MW_WMIT_SPEED_TRAP),"SPEED_TRAP_RACE_CAM_%d",FE_TEXT_SPEEDTRAP_RACE,FE_ICON_SPEED_TRAP },
    { static_cast<GIcon::Type>(15),static_cast<eWorldMapItemType>(MW_WMIT_TOKEN),"MMICON_CHECKPOINT",FE_KEY_NO_ICON_RESOURCE,FE_KEY_NO_ICON_RESOURCE },
    { static_cast<GIcon::Type>(16),static_cast<eWorldMapItemType>(MW_WMIT_NONE),"",MW_WMIT_NONE,FE_KEY_NO_ICON_RESOURCE },
};
#pragma data_seg(pop)

Minimap::Minimap(const char* pkg_name, int player_number ) : HudElement(pkg_name,HUD_FEATURE_MINIMAP_GROUP)
{
    mCopFlashCounter=-1; mMapDefaultPos.x=0.0f; mMapDefaultPos.y=0.0f; mMapDefaultPos.z=0.0f;
    mSpeedZoomScale=0.0f; mPolyRotation=0.0f; MinimapPivotX=0.0f;
    mTrackTargetNormalized.x=0.0f; mTrackTargetNormalized.y=0.0f;
    mTrackMapCentre.x=0.0f; mTrackMapCentre.y=0.0f;
    for (unsigned int i=0;i<4;++i)
    {
        TrackmapArt[i]=RegisterMultiImage(FEngHashString("TRACK_MAP%d",i+1));
        if (TrackmapArt[i]) TrackmapArt[i]->GetUVs(0,TrackmapArtUVs[i][0],TrackmapArtUVs[i][1]);
    }
    TrackmapLayout=RegisterObject(FEngHashString("TRACK_MAP"));
    TrackmapNorth=RegisterImage(FEngHashString("MINIMAP_NORTH_INDICATOR"));
    mPlayerCarIndicator=RegisterImage(FEngHashString("PLAYERCARINDICATOR"));
    mPlayerCarIndicator2=RegisterImage(FEngHashString("PLAYERCARINDICATOR2"));
    RegisterObject(FEngHashString("TRACKMAPTARGETRING")); RegisterObject(FEngHashString("MAP_COLOR_TINT"));
    bMemSet(mGameplayIcons,0,sizeof(mGameplayIcons));
    mHeliElementArt=RegisterGroup(FEngHashString("HELICOPTER_ICON_GROUP"));
    mHeliLineOfSiteArt=RegisterImage(FEngHashString("HELICOPTER_LINE_OF_SIGHT"));
    for (unsigned int i=0;i<8;++i)
    {
        mCopElementArt[i]=RegisterImage(FEngHashString("MMICON_COPCAR_%d",i));
        mRacerElementArt[i]=RegisterImage(FEngHashString("MMICON_AIRACER_%d",i));
        for (int onType=0;onType<17;++onType)
        {
            if (kGameplayIconInfo[onType].mItemType != 0)
            {
                if (i==0 || bStrStr(kGameplayIconInfo[onType].mElementString,"%"))
                {
                    mGameplayIcons[onType][i]=RegisterImage(FEngHashString(kGameplayIconInfo[onType].mElementString,i));
                    if (mGameplayIcons[onType][i]) FEngSetInvisible(mGameplayIcons[onType][i]);
                }
                else mGameplayIcons[onType][i]=0;
            }
        }
    }
    mCheckpointElementArt=RegisterImage(FEngHashString("MMICON_CHECKPOINT"));
    mGPSSelectionElementArt=RegisterImage(FE_KEY_GPS_SELECTION_ART);
    if (TrackmapLayout)
    {
        mMapDefaultPos=TrackmapLayout->GetObjData()->Pos;
        float x,y; FEngGetCenter(TrackmapLayout,x,y); mTrackMapCentre.x=x;
        FEngGetCenter(TrackmapLayout,x,y); mTrackMapCentre.y=y;
    }
}

Minimap::~Minimap()
{
    gChoppedMiniMapManager->RemoveUncompressedMaps();
}

void Minimap::ConvertPos(bVector2& worldPos, bVector2& minimapPos, TrackInfo* track)
{
    minimapPos.x=(worldPos.x-track->TrackMapCalibrationUpperLeft.x)/track->TrackMapCalibrationMapWidthMetres;
    minimapPos.y=(track->TrackMapCalibrationUpperLeft.y-worldPos.y)/track->TrackMapCalibrationMapWidthMetres+1.0f;
}

void Minimap::UpdateTrackMapArt()
{
    if (MinimapRotateWithPlayer == 0)
    { FEngSetRotationZ(mPlayerCarIndicator,mPolyRotation); FEngSetRotationZ(TrackmapLayout,0.0f); FEngSetRotationZ(TrackmapNorth,0.0f); }
    else
    { FEngSetRotationZ(mPlayerCarIndicator,0.0f); FEngSetRotationZ(TrackmapLayout,-mPolyRotation); FEngSetRotationZ(TrackmapNorth,-mPolyRotation); }
}

void Minimap::UpdateElementArt(bVector2* elementPos, bVector2* elementDir, FEObject* elementArt, bool pulse)
{
    bVector2 mapPos;
    ConvertPos(*elementPos,mapPos,CurrentTrack);
    float epoly_x=(mapPos.x-mTrackTargetNormalized.x)*mSpeedZoomScale;
    float epoly_y=(mapPos.y-mTrackTargetNormalized.y)*mSpeedZoomScale;
    float sa=bSin(mPolyRotation*0.01745329238474369f);
    float ca=bSin(mPolyRotation*0.01745329238474369f+1.5707963705062866f);
    float rot_epoly_x=epoly_y*sa+epoly_x*ca;
    float rot_epoly_y=epoly_y*ca-epoly_x*sa;
    float distance=std::sqrt(rot_epoly_y*rot_epoly_y+rot_epoly_x*rot_epoly_x);
    float alpha=1.0f;
    if (distance > 0.0f && distance > 0.06f)
    {
        float scaleDist=0.06f/distance;
        rot_epoly_x*=scaleDist; rot_epoly_y*=scaleDist;
        if (distance > 0.125f) alpha=1.0f-(distance-0.125f)*9.523809432983398f;
        if (distance > 0.23f) alpha=0.0f;
        if (pulse) alpha=1.0f;
        distance=0.06f;
    }
    if (distance <= 0.06f)
    {
        float screen_x=rot_epoly_x*1024.0f+mTrackMapCentre.x;
        float screen_y=rot_epoly_y*1024.0f+mTrackMapCentre.y;
        FEngSetCenter(elementArt,screen_x,screen_y); FEngSetVisible(elementArt);
        FEngSetRotationZ(elementArt,static_cast<unsigned short>(bATan(elementDir->y,elementDir->x))*0.0054931640625f-mPolyRotation);
        unsigned int color=static_cast<unsigned int>(FEngGetObjectColor(elementArt))&FE_COLOR_RGB_MASK;
        color|=static_cast<unsigned int>(static_cast<unsigned char>(static_cast<int>(alpha*255.0f)))<<24;
        FEngSetColor(elementArt,color);
        if (pulse) { FEngSetVisible(mGPSSelectionElementArt); FEngSetCenter(mGPSSelectionElementArt,screen_x,screen_y); }
    }
    else
        FEngSetInvisible(elementArt);
}

void Minimap::UpdateTriggerElement(FEImage* image, GTrigger* trigger)
{
    UMath::Vector3 position; trigger->GetPosition(position);
    bVector2 target_pos(position.z, -position.x),target_dir(1.0f, 0.0f);
    UpdateElementArt(&target_pos,&target_dir,image,false); FEngSetRotationZ(image,0.0f);
}

void Minimap::AdjustForWidescreen(bool moveOutwards)
{
    float x_offset;
    if (moveOutwards) { x_offset=-120.0f; MinimapPivotX=-120.0f; MinimapDispX=-0.9375f; }
    else { x_offset=120.0f; MinimapPivotX=0.0f; MinimapDispX=0.9375f; }
    mTrackMapCentre.x+=x_offset;
    for (int i=0;i<4;++i) TrackmapArt[i]->GetObjData()->Pos.x+=x_offset;
    mPlayerCarIndicator->GetObjData()->Pos.x+=x_offset;
    mPlayerCarIndicator->GetObjData()->Pos.y=mTrackMapCentre.y;
}

void Minimap::UpdateIconElement(FEImage* image, GIcon* icon)
{
    bVector2 target_pos(icon->GetPosition().x, icon->GetPosition().y),target_dir(1.0f, 0.0f);
    if (static_cast<int>(icon->GetType()) != 15 && !GPS_IsEngaged() && icon->GetIsGPSing()) icon->ClearGPSing();
    UpdateElementArt(&target_pos,&target_dir,image,icon->GetIsGPSing()); FEngSetRotationZ(image,0.0f);
}

void Minimap::UpdateMiniMapItems()
{
    for (MiniMapItem* item=StaticMiniMapItems.GetHead();item!=StaticMiniMapItems.EndOfList();item=item->GetNext())
    {
        if (item->bHidden) FEngSetInvisible(item->pIcon);
        else { FEngSetVisible(item->pIcon); bVector2 target_dir(0.0f, 1.0f);
            UpdateElementArt(&item->ItemPosition,&target_dir,item->pIcon,false); FEngSetRotationZ(item->pIcon,0.0f); }
    }
}

void Minimap::UpdateGameplayIcons(IPlayer* player)
{
    FEngSetInvisible(mGPSSelectionElementArt);
    unsigned int iconsDrawn[17]={}; GIcon* sortedIcons[200];
    int numIcons=GManager::Get().GatherVisibleIcons(sortedIcons,player);
    for (int onIcon=0;onIcon<numIcons;++onIcon)
    {
        GIcon* icon=sortedIcons[onIcon]; int type=static_cast<int>(icon->GetType());
        GameplayIconInfo& info=GetGameplayIconInfo(icon->GetType());
        if (info.mItemType && iconsDrawn[type]<8 && FEDatabase->GetGameplaySettings()->IsMapItemEnabled(info.mItemType))
        {
            FEImage* art=mGameplayIcons[type][iconsDrawn[type]++];
            if (art) UpdateIconElement(art,icon);
        }
    }
    for (int type=0;type<17;++type)
        for (unsigned int i=iconsDrawn[type];i<8;++i)
            if (mGameplayIcons[type][i]) FEngSetInvisible(mGameplayIcons[type][i]);
}

void Minimap::UpdateRaceElements()
{
    UpdateMiniMapItems();
}

void Minimap::RefreshMapItems()
{
    for (MiniMapItem* item=StaticMiniMapItems.GetHead();item!=StaticMiniMapItems.EndOfList();item=item->GetNext()) FEngSetInvisible(item->pIcon);
    StaticMiniMapItems.DeleteAllElements();
}

void Minimap::UpdatePlayer2Element()
{
    if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN)
    {
        bVector2 target_pos,target_dir;
        GetVehicleVectors(&target_pos,&target_dir,IPlayer::Last(PLAYER_LOCAL)->GetSimable());
        UpdateElementArt(&target_pos,&target_dir,mPlayerCarIndicator2,false);
    }
}

void Minimap::UpdateAiRacerElements()
{
    unsigned int artIter=0;
    eVehicleList listid=TheOnlineManager.IsOnlineRace()?VEHICLE_REMOTE:VEHICLE_AIRACERS;
    const IVehicle::List& vehicles=IVehicle::GetList(listid);
    for (IVehicle* const* iter=vehicles.begin();iter!=vehicles.end();++iter)
    {
        if ((*iter)->IsActive())
        {
            bVector2 target_pos,target_dir;
            GetVehicleVectors(&target_pos,&target_dir,(*iter)->GetSimable());
            UpdateElementArt(&target_pos,&target_dir,mRacerElementArt[artIter],false); ++artIter;
        }
    }
    for (unsigned int i=artIter;i<8;++i) FEngSetInvisible(mRacerElementArt[i]);
}

static int LoaderMiniMap(bChunk* chunk)
{
    return gChoppedMiniMapManager->Loader(chunk);
}

static int UnloaderMiniMap(bChunk* chunk)
{
    return gChoppedMiniMapManager->Unloader(chunk);
}

#include "../../interfaces/simables/ICollisionBody.h"

void GetVehicleVectors(bVector2* pos,bVector2* dir,const ISimable* isimable)
{
    UMath::Vector3 position=isimable->GetPosition();
    pos->y=-position.x;
    pos->x=position.z;
    ICollisionBody* collision=isimable->PcQueryInterface<ICollisionBody>();
    if (collision)
    {
        UMath::Vector3 forwardVec=collision->GetForwardVector();
        dir->y=-forwardVec.x;
        dir->x=forwardVec.z;
    }
}

void Minimap::Update(IPlayer* player)
{
    if (!IsElementVisible() || !player || !player->GetSimable()) return;
    MinimapRotateWithPlayer = 1;
    if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN)
        MinimapRotateWithPlayer = 0;
    else if (!GRaceStatus::Get().GetRaceParameters())
    {
        if (!FEDatabase->GetGameplaySettings()->ExploringMiniMapMode)
            MinimapRotateWithPlayer = 0;
    }
    else if (!FEDatabase->GetGameplaySettings()->RacingMiniMapMode)
        MinimapRotateWithPlayer = 0;
    SetupMinimap(player);
    float speed = 0.0f;
    ISimable* simable = player->GetSimable();
    bVector2 position, direction;
    GetVehicleVectors(&position, &direction, simable);
    IVehicle* vehicle = simable->PcQueryInterface<IVehicle>();
    if (vehicle) speed = std::fabs(vehicle->GetSpeed());
    mPolyRotation = static_cast<unsigned short>(bATan(direction.y, direction.x)) * 0.0054931640625f;
    mTrackTargetNormalized.x = (position.x - CurrentTrack->TrackMapCalibrationUpperLeft.x) /
        CurrentTrack->TrackMapCalibrationMapWidthMetres;
    mTrackTargetNormalized.y = (CurrentTrack->TrackMapCalibrationUpperLeft.y - position.y) /
        CurrentTrack->TrackMapCalibrationMapWidthMetres + 1.0f;
    if (speed > MinimapMaxSpeed) speed = MinimapMaxSpeed;
    else if (speed < 0.0f) speed = 0.0f;
    mSpeedZoomScale = 1.0f - (1.0f / MinimapMaxSpeed) * speed;
    if (mSpeedZoomScale < 1.0f) mSpeedZoomScale = 1.0f;
    UpdateTrackMapArt();
    if (!MinimapRotateWithPlayer) mPolyRotation = 0.0f;
    UpdateCopElements(vehicle);
    UpdateAiRacerElements();
    UpdatePlayer2Element();
    UpdateMiniMapItems();
    UpdateGameplayIcons(player);
}

void Minimap::SetupMinimap(IPlayer* player)
{
    CurrentTrack = TrackInfo::GetTrackInfo(TheRaceParameters.TrackNumber);
    bVector2 position, direction;
    GetVehicleVectors(&position, &direction, player->GetSimable());
    float reciprocal = 1.0f / CurrentTrack->TrackMapCalibrationMapWidthMetres;

    const volatile float gridY = ((CurrentTrack->TrackMapCalibrationUpperLeft.y - position.y) * reciprocal + 1.0f) * 8.0f;
    const float gridX = (position.x - CurrentTrack->TrackMapCalibrationUpperLeft.x) * reciprocal * 8.0f;
    const int column = static_cast<int>(gridX);
    int left = column;
    float fractionX;
    if (gridX - column < 0.5f) {
        --left;
        fractionX = gridX - column;
    } else {
        fractionX = gridX - column - 1.0f;
    }
    const int row = static_cast<int>(gridY);
    int top = row;
    float fractionY = gridY - row;
    if (fractionY < 0.5f) --top;
    else fractionY -= 1.0f;
    short chops[4] = { static_cast<short>(left + top * 8), static_cast<short>(left + 1 + top * 8),
        static_cast<short>(left + (top + 1) * 8), static_cast<short>(left + 1 + (top + 1) * 8) };
    gChoppedMiniMapManager->UncompressMaps(chops, 4);
    for (unsigned int piece = 0; piece < 4; ++piece)
    {
        char textureName[128];
        gChoppedMiniMapManager->GetTextureName(textureName, 128, chops[piece]);
        FEngSetTextureHash(TrackmapArt[piece], FEngHashString(textureName));
    }
    fractionX *= mSpeedZoomScale;
    fractionY *= mSpeedZoomScale;
    float expansion = mSpeedZoomScale - 1.0f;
    const FEVector2 topLeft[4] = { FEVector2(expansion,expansion), FEVector2(0.0f,expansion),
        FEVector2(expansion,0.0f), FEVector2(0.0f,0.0f) };
    float contraction = 1.0f - expansion;
    const FEVector2 bottomRight[4] = { FEVector2(1.0f,1.0f), FEVector2(contraction,1.0f),
        FEVector2(1.0f,contraction), FEVector2(contraction,contraction) };
    for (unsigned int piece = 0; piece < 4; ++piece)
    {
        TrackmapArt[piece]->SetTrackValue(FETrack_UpperLeft, topLeft[piece], false);
        TrackmapArt[piece]->Flags |= FF_DIRTY_CODE;
        TrackmapArt[piece]->SetTrackValue(FETrack_LowerRight, bottomRight[piece], false);
        TrackmapArt[piece]->Flags |= FF_DIRTY_CODE;
    }
    for (unsigned int piece = 0; piece < 4; ++piece)
    {
        FEVector2 uvTop(TrackmapArtUVs[piece][0].x - fractionX, TrackmapArtUVs[piece][0].y - fractionY);
        FEVector2 uvBottom(TrackmapArtUVs[piece][1].x - fractionX, TrackmapArtUVs[piece][1].y - fractionY);
        TrackmapArt[piece]->SetUVs(0, uvTop, uvBottom);
    }
    float displacementX = fractionX * 128.0f;
    float displacementY = fractionY * 128.0f;
    TrackmapLayout->GetObjData()->Pos = FEVector3(mMapDefaultPos.x - displacementX,
        mMapDefaultPos.y - displacementY, mMapDefaultPos.z);
    TrackmapLayout->GetObjData()->Pivot = FEVector3(displacementX + MinimapPivotX,
        displacementY + MinimapPivotY, 0.0f);
}

#pragma inline_depth(0)
void Minimap::UpdateCopElements(IVehicle* ivehicle)
{
    int copsDrawn = 0;
    bool helicopterDrawn = false;
    int previousFlashCounter = mCopFlashCounter++;
    if (previousFlashCounter >= 8) mCopFlashCounter = 0;
    IPursuit* pursuit = ivehicle->GetAIVehiclePtr()->GetPursuit();
    if (MinimapShowNonPursuitCops || (pursuit && !pursuit->IsPursuitBailed()))
    {
        const IVehicle::List& cops = IVehicle::GetList(VEHICLE_AICOPS);
        for (IVehicle* const* iter = cops.begin(); iter != cops.end(); ++iter)
        {
            IVehicle* cop = *iter;
            if (!cop->IsActive()) continue;
            if (copsDrawn >= 8) break;
            bVector2 position, direction;
            GetVehicleVectors(&position, &direction, cop->GetSimable());
            IPursuitAI* ai = cop->PcQueryInterface<IPursuitAI>();
            bool helicopter = cop->GetVehicleClass() == VehicleClass::CHOPPER;
            if (helicopter)
            {
                if (MinimapShowNonPursuitCops || (ai && ai->WasWithinEngagementRadius()))
                {
                    unsigned int script = ai->GetPursuitTarget() && ai->GetTimeSinceTargetSeen() <= 0.25f ?
                        FEHashUpper("TRACKING") : FE_KEY_INIT;
                    if (!FEngIsScriptSet(mHeliLineOfSiteArt, script))
                        FEngSetScript(mHeliLineOfSiteArt, script, true);
                }
                UpdateElementArt(&position, &direction, mHeliElementArt, false);
                UpdateElementArt(&position, &direction, mHeliLineOfSiteArt, false);
                helicopterDrawn = true;
            }
            else
            {
                if (MinimapShowNonPursuitCops || (ai && ai->WasWithinEngagementRadius() && MinimapShowPursuitCops))
                    UpdateElementArt(&position, &direction, mCopElementArt[copsDrawn], false);
                else
                    FEngSetInvisible(mCopElementArt[copsDrawn]);
            }
            if (cop->GetVehicleClass() != VehicleClass::CHOPPER)
            {
                unsigned int color = FE_MAP_POLICE_IDLE_COLOR;
                if (ai && ai->GetInPursuit())
                {
                    if (mCopFlashCounter <= 2) color = FE_MAP_POLICE_FLASH_BLUE;
                    else if (mCopFlashCounter >= 4 && mCopFlashCounter <= 6) color = FE_MAP_POLICE_FLASH_RED;
                }
                FEngSetColor(mCopElementArt[copsDrawn], color);
            }
            if (cop->GetVehicleClass() != VehicleClass::CHOPPER) ++copsDrawn;
        }
    }
    for (; copsDrawn < 8; ++copsDrawn) FEngSetInvisible(mCopElementArt[copsDrawn]);
    if (!helicopterDrawn)
    {
        FEngSetInvisible(mHeliElementArt);
        FEngSetInvisible(mHeliLineOfSiteArt);
    }
}
#pragma inline_depth()

bChunkLoader bChunkLoaderMiniMap(FE_KEY_MINIMAP_CHUNK, LoaderMiniMap, UnloaderMiniMap);
