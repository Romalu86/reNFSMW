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
    { static_cast<GIcon::Type>(0),static_cast<eWorldMapItemType>(0x0u),"",0x00000000u,0x00000000u },
    { static_cast<GIcon::Type>(1),static_cast<eWorldMapItemType>(0x100u),"MMICON_SPRINT_%d",0xB94FD70Eu,0x2521E5EBu },
    { static_cast<GIcon::Type>(2),static_cast<eWorldMapItemType>(0x80u),"MMICON_CIRCUIT_%d",0x034FA2C1u,0xE9638D3Eu },
    { static_cast<GIcon::Type>(3),static_cast<eWorldMapItemType>(0x400u),"MMICON_DRAG_%d",0x6F547E4Cu,0xAAAB31E9u },
    { static_cast<GIcon::Type>(4),static_cast<eWorldMapItemType>(0x200u),"MMICON_KNOCKOUT_%d",0x4930F5FCu,0x3A015595u },
    { static_cast<GIcon::Type>(5),static_cast<eWorldMapItemType>(0x1000u),"MMICON_TOLLBOOTH_%d",0xA15E4505u,0x1A091045u },
    { static_cast<GIcon::Type>(6),static_cast<eWorldMapItemType>(0x800u),"MMICON_SPEEDTRAP_%d",0xEE7386EAu,0x66C9A7B6u },
    { static_cast<GIcon::Type>(7),static_cast<eWorldMapItemType>(0x8000u),"MINIMAP_ICON_EVENT_RIVAL",0x213CC8D1u,0x9F562D57u },
    { static_cast<GIcon::Type>(8),static_cast<eWorldMapItemType>(0x200000u),"SAFEHOUSEINDICATOR_%d",0xDED7B298u,0x0ED39F69u },
    { static_cast<GIcon::Type>(9),static_cast<eWorldMapItemType>(0x800000u),"CAR_LOT_%d",0xB9D71959u,0x4EAEE18Bu },
    { static_cast<GIcon::Type>(10),static_cast<eWorldMapItemType>(0x400000u),"SHOP_%d",0xE0C8090Fu,0x0CF07089u },
    { static_cast<GIcon::Type>(11),static_cast<eWorldMapItemType>(0x2000000u),"HIDING_SPOT_%d",0xA31E817Au,0xF172B456u },
    { static_cast<GIcon::Type>(12),static_cast<eWorldMapItemType>(0x4000000u),"PURSUIT_BREAKER_%d",0xDAC9D619u,0xD01A771Eu },
    { static_cast<GIcon::Type>(13),static_cast<eWorldMapItemType>(0x100000u),"SPEED_TRAP_CAM_%d",0x5BDCF050u,0x66C9A7B6u },
    { static_cast<GIcon::Type>(14),static_cast<eWorldMapItemType>(0x100000u),"SPEED_TRAP_RACE_CAM_%d",0xEE7386EAu,0x66C9A7B6u },
    { static_cast<GIcon::Type>(15),static_cast<eWorldMapItemType>(0x1000000u),"MMICON_CHECKPOINT",0x00000000u,0x00000000u },
    { static_cast<GIcon::Type>(16),static_cast<eWorldMapItemType>(0x0u),"",0x00000000u,0x00000000u },
};
#pragma data_seg(pop)

Minimap::Minimap(const char* pkg_name, int player_number ) : HudElement(pkg_name,0x40010000u)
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
    mGPSSelectionElementArt=RegisterImage(0xE8741681u);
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
        unsigned int color=static_cast<unsigned int>(FEngGetObjectColor(elementArt))&0x00FFFFFFu;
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
    else
    {
        GameplaySettings* settings = FEDatabase->GetGameplaySettings();
        unsigned char rotate = GRaceStatus::Get().GetRaceParameters() ?
            settings->RacingMiniMapMode : settings->ExploringMiniMapMode;
        if (!rotate) MinimapRotateWithPlayer = 0;
    }
    SetupMinimap(player);
    ISimable* simable = player->GetSimable();
    bVector2 position, direction;
    GetVehicleVectors(&position, &direction, simable);
    IVehicle* vehicle = simable->PcQueryInterface<IVehicle>();
    float speed = vehicle ? std::fabs(vehicle->GetSpeed()) : 0.0f;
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
    float gridX = (position.x - CurrentTrack->TrackMapCalibrationUpperLeft.x) * reciprocal * 8.0f;
    float gridY = ((CurrentTrack->TrackMapCalibrationUpperLeft.y - position.y) * reciprocal + 1.0f) * 8.0f;
    int column = static_cast<int>(gridX);
    int row = static_cast<int>(gridY);
    float fractionX = gridX - column;
    float fractionY = gridY - row;
    int left = column;
    int top = row;
    if (fractionX < 0.5f) --left;
    else fractionX -= 1.0f;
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
        TrackmapArt[piece]->Flags |= 0x00400000u;
        TrackmapArt[piece]->SetTrackValue(FETrack_LowerRight, bottomRight[piece], false);
        TrackmapArt[piece]->Flags |= 0x00400000u;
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
                        FEHashUpper("TRACKING") : 0x001744B3u;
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
                unsigned int color = 0xFFCCCCCCu;
                if (ai && ai->GetInPursuit())
                {
                    if (mCopFlashCounter <= 2) color = 0xFF0000FFu;
                    else if (mCopFlashCounter >= 4 && mCopFlashCounter <= 6) color = 0xFFA00000u;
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

bChunkLoader bChunkLoaderMiniMap(0x0003A100u, LoaderMiniMap, UnloaderMiniMap);
