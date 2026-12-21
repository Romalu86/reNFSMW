#include "CarRenderInfo.hpp"
#include "CarInfo.hpp"
#include "Car.hpp"
#include "../ecstasy/DefragFixer.hpp"
#include "VehicleRenderConn.h"
#include "VehicleFragmentConn.h"
#include "Damagezones.h"
#include "../World/interfaces/IVehicleDamageBehaviour.h"
#include "../generated/attribsys/classes/ecar.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include "../../bware/inc/bware.hpp"
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <new>
#include "../frontend/FEManager.hpp"
#include "../misc/GameFlow.hpp"
#include "../misc/BuildRegion.hpp"
#include "../ecstasy/Texture.hpp"
#include "VehiclePartDamage.h"
#include "../Sim/Simulation.h"
#include "../interfaces/simactivities/INIS.h"
#include "../camera/Camera.hpp"

#pragma bss_seg(push, ".bss$7BK")
float HackTime; // Original PS2 global in CarRender.cpp; PC zero-filled float at 009B0988.
#pragma bss_seg(pop)

class RideInfo;
class WCollider;
namespace VehicleFX { enum ID; }
extern float RealTimeElapsed;
extern float WorldTimeElapsed;
extern SlotPool* CarPartModelPool;
extern float NISCopCarDoorOpenAmount[4];
#pragma bss_seg(push, ".bss$7BL")
bMatrix4 NISCopCarDoorOpenMarkers[4];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BM")
bMatrix4 NISCopCarDoorClosedMarkers[4];
#pragma bss_seg(pop)

// Original scalar names017F2D84/90; native defaults903318/1C.
float WheelStandardWidth=0.22499999403953552f;
#pragma data_seg(push, ".data$912")
float WheelStandardRadius=0.3199999928474426f;
#pragma data_seg(pop)

// PC00750B00 is a tail alias of00744E20. Original own CarRender.cpp scope
// 0182648C proves the free-function name; the alias earns no extra credit.
void RenderVehicleFlares(eView* view,int reflection,int flags)
{
    VehicleRenderConn::RenderFlares(view,reflection,flags);
}

void CarRender_Service(float dT)
{
    VehicleRenderConn::FetchData(dT);
    VehicleFragmentConn::FetchData(dT);
}

// Original CarRender.cpp local node: native20 bytes, Next+0, X/Y/Z+4/+8/+C,
// PositionMarker+10. The implicit base constructor performs no native stores.
extern SlotPool* CarEmitterPositionSlotPool;
void* CarEmitterPosition::operator new(std::size_t) { return bOMalloc(CarEmitterPositionSlotPool); }
CarEmitterPosition::CarEmitterPosition(ePositionMarker* position_marker)
{
    PositionMarker=position_marker;
    X=position_marker->Matrix.v3.x;
    Y=position_marker->Matrix.v3.y;
    Z=position_marker->Matrix.v3.z;
}
CarEmitterPosition::CarEmitterPosition(float x,float y,float z)
{
    X=x;PositionMarker=0;Y=y;Z=z;
}


// Existing authored definitions retained once in their original CPP owner.
CarPartModel::CarPartModel() : mModel(0) {}

CarPartModel::~CarPartModel() { mModel=0; }

void CarPartModel::Clear() { mModel=0; }


void CarPartModel::Hide(int hide)
{
    mModel = (mModel & ~3u) | (hide ? 1u : 0u);
}

eModel* CarPartModel::GetModel() { return reinterpret_cast<eModel*>(mModel&~3u); }

void CarPartModel::SetModel(eModel* model) { mModel=static_cast<unsigned int>(reinterpret_cast<uintptr_t>(model))|IsHidden(); }

bool CarPartModel::IsLodMissing() const { return (mModel&~3u)==0; }

const Attrib::Gen::ecar& CarRenderInfo::GetAttributes() const { return mAttributes; }








void CarRenderInfo::UpdateFlashing()
{
    if (mFlashing)
    {
        mFlashInterval+=RealTimeElapsed;
        if (mFlashInterval>0.05f) mFlashInterval-=0.12000000476837158203125f;
    }
}

void CarRenderInfo::SetCarRenderFlags(int draw_solid,int draw_alpha,int draw_shadows)
{
    AAdraw_solid=draw_solid;
    AAdraw_alpha=draw_alpha;
    AAdraw_shadows=draw_shadows;
}




// PC007556C0..00755800; own PS2 destructor017FB838.
CarRenderInfo::~CarRenderInfo()
{
    for(int slot=0;slot<76;++slot) {
        for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) {
            CarPartModel& part=mCarPartModels[slot][0][lod];
            eModel* model=part.GetModel();
            if(model && model->NameHash) {
                model->UnInit();
                bFree(CarPartModelPool,model);
                part.SetModel(0);
            }
            part.Clear();
        }
    }
    if(mDamageBehaviour) {
        delete mDamageBehaviour;
        mDamageBehaviour=0;
    }
}

// PC00755800..00755E13, excluding alignment gaps; own PS2 UpdateCarParts017FD800.
void CarRenderInfo::UpdateCarParts()
{
    bInitializeBoundingBox(&AABBMin,&AABBMax);
    for(int slot=0;slot<76;++slot) {
        for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) {
            CarPartModel& part=mCarPartModels[slot][0][lod];
            eModel* model=part.GetModel();
            if(model && model->NameHash) {
                model->UnInit();
                bFree(CarPartModelPool,model);
                part.SetModel(0);
            }
        }
    }
    RideInfo* ride=pRideInfo;
    for(int slot=0;slot<76;++slot) {
        CarPart* carPart=ride->GetPart(slot);
        if(carPart) {
            for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) {
                int modelLod=lod;
                CARPART_LOD first,last;
                if(ride->GetSpecialLODRangeForCarSlot(slot,&first,&last,
                    TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)) {
                    if(modelLod<first) modelLod=first;
                    if(modelLod>last) modelLod=last;
                }
                const unsigned int hash=carPart->GetModelNameHash(0,modelLod);
                if(hash) {
                    eModel* model=static_cast<eModel*>(bOMalloc(CarPartModelPool));
                    CarPartModel& part=mCarPartModels[slot][0][lod];
                    part.SetModel(model);
                    model->Init(hash);
                    if(!model->Solid) {
                        model->UnInit();
                        bFree(CarPartModelPool,model);
                        part.SetModel(0);
                    } else if(slot>=70 && slot<=75) {
                        model->AttachReplacementTextureTable(DecalReplacementTextureTable+(slot-70)*8,8,0);
                    } else if(slot==63) {
                        if(ride->GetPart(63)->GetAppliedAttributeIParam(0x721AFF7Cu,0)) {
                            model->AttachReplacementTextureTable(CarbonReplacementTextureTable,73,0);
                            CarbonHood=1;
                        } else {
                            model->AttachReplacementTextureTable(MasterReplacementTextureTable,73,0);
                            CarbonHood=0;
                        }
                    } else model->AttachReplacementTextureTable(MasterReplacementTextureTable,73,0);
                }
            }
            switch(slot) {
            case 0: case 2: case 3: case 10: case 11: case 12: case 15:
            case 16: case 23: case 33: case 42: case 44: case 62: case 63:
                if(eModel* model=mCarPartModels[slot][0][mMinLodLevel].GetModel()) {
                    bVector3 minimum,maximum;
                    model->GetBoundingBox(&minimum,&maximum);
                    bExpandBoundingBox(&AABBMin,&AABBMax,&minimum,&maximum);
                }
                break;
            }
        }
    }
    for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) {
        eModel* frontWheel=mCarPartModels[66][0][lod].GetModel();
        if(frontWheel && !mCarPartModels[67][0][lod].GetModel()) {
            eModel* model=static_cast<eModel*>(bOMalloc(CarPartModelPool));
            mCarPartModels[67][0][lod].SetModel(model);
            model->Init(frontWheel->NameHash);
            if(!model->Solid) {
                model->UnInit();bFree(CarPartModelPool,model);
                mCarPartModels[67][0][lod].SetModel(0);
            } else model->AttachReplacementTextureTable(MasterReplacementTextureTable,73,0);
        }
        eModel* frontBrake=mCarPartModels[24][0][lod].GetModel();
        if(frontBrake && !mCarPartModels[34][0][lod].GetModel()) {
            eModel* model=static_cast<eModel*>(bOMalloc(CarPartModelPool));
            mCarPartModels[34][0][lod].SetModel(model);
            model->Init(frontBrake->NameHash);
            if(!model->Solid) {
                model->UnInit();bFree(CarPartModelPool,model);
                mCarPartModels[34][0][lod].SetModel(0);
            } else model->AttachReplacementTextureTable(MasterReplacementTextureTable,73,0);
        }
    }
    eModel* frontWheel=mCarPartModels[66][0][mMinLodLevel].GetModel();
    eModel* rearWheel=mCarPartModels[67][0][mMinLodLevel].GetModel();
    if(frontWheel) {
        bVector3 minimum,maximum;frontWheel->GetBoundingBox(&minimum,&maximum);
        long double width=static_cast<long double>(maximum.y)-minimum.y;
        if(width<0.0f) width=-width;
        WheelWidths[0]=static_cast<float>(width);
        long double diameter=static_cast<long double>(maximum.x)-minimum.x;
        if(diameter<0.0f) diameter=-diameter;
        WheelRadius[0]=static_cast<float>(diameter*0.5f);
    }
    if(rearWheel) {
        bVector3 minimum,maximum;rearWheel->GetBoundingBox(&minimum,&maximum);
        long double width=static_cast<long double>(maximum.y)-minimum.y;
        if(width<0.0f) width=-width;
        WheelWidths[1]=static_cast<float>(width);
        WheelRadius[1]=WheelWidths[1];
        long double diameter=static_cast<long double>(maximum.x)-minimum.x;
        if(diameter<0.0f) diameter=-diameter;
        WheelRadius[1]=static_cast<float>(diameter*0.5f);
    }
    ModelOffset.x=(AABBMin.x+AABBMax.x)*0.5f;
    ModelOffset.y=(AABBMin.y+AABBMax.y)*0.5f;
    ModelOffset.z=(AABBMin.z+AABBMax.z)*0.5f;
    eSolid* solid=0;
    if(ride->GetPart(0)) solid=eFindSolid(ride->GetPart(0)->GetModelNameHash(0,mMinLodLevel));
    if(solid) {
        SpoilerPositionMarker=solid->GetPostionMarker(0xC93B73FDu);
        SpoilerPositionMarker2=solid->GetPostionMarker(0xF0A9F3CFu);
        RoofScoopPositionMarker=solid->GetPostionMarker(0x90C81258u);
    } else SpoilerPositionMarker=SpoilerPositionMarker2=RoofScoopPositionMarker=0;
    CarPart* window=ride->GetPart(44);
    const bool hideWindow=!window || !(window->GroupNumber_UpgradeLevel&0xE0);
    for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) mCarPartModels[45][0][lod].Hide(hideWindow);
    SetCarDamageState(false,46,51);
}

// Original PS2 CarReplacementDecalHash[26]; PC dynamic initializer0088B4F0.
#pragma bss_seg(push, ".bss$7BN")
unsigned int CarReplacementDecalHash[26] = {
    bStringHash("BOTTOM_DECAL"),
    bStringHash("FRONT_BUMPER_DECAL"),
    bStringHash("FRONT_DECAL"),
    bStringHash("GTWING_DECAL"),
    bStringHash("HOOD_DECAL"),
    bStringHash("LEFT_BRAKELIGHT_DECAL"),
    bStringHash("LEFT_DOOR_DECAL"),
    bStringHash("LEFT_FENDER_DECAL"),
    bStringHash("LEFT_QUARTER_DECAL"),
    bStringHash("LEFT_SIDE_MIRROR_DECAL"),
    bStringHash("LEFT_SKIRT_DECAL"),
    bStringHash("REAR_BUMPER_DECAL"),
    bStringHash("REAR_DECAL"),
    bStringHash("RIGHT_BRAKELIGHT_DECAL"),
    bStringHash("RIGHT_DOOR_DECAL"),
    bStringHash("RIGHT_FENDER_DECAL"),
    bStringHash("RIGHT_QUARTER_DECAL"),
    bStringHash("RIGHT_SIDE_MIRROR_DECAL"),
    bStringHash("RIGHT_SKIRT_DECAL"),
    bStringHash("TOP_DECAL"),
    bStringHash("FRONT_WINDOW_DECAL"),
    bStringHash("REAR_WINDOW_DECAL"),
    bStringHash("LEFT_FRONT_WINDOW_DECAL"),
    bStringHash("LEFT_REAR_WINDOW_DECAL"),
    bStringHash("RIGHT_FRONT_WINDOW_DECAL"),
    bStringHash("RIGHT_REAR_WINDOW_DECAL"),
};
#pragma bss_seg(pop)

// PC00755E60..00756057; own PS2 SwitchSkin018003E0.
void CarRenderInfo::SwitchSkin(RideInfo* ride)
{
    pRideInfo=ride;
    GetUsedCarTextureInfo(&mUsedTextureInfos,ride,0);
    MasterReplacementTextureTable[0].SetNewNameHash(mUsedTextureInfos.ReplaceSkinHash);
    MasterReplacementTextureTable[1].SetNewNameHash(mUsedTextureInfos.ReplaceSkinBHash);
    MasterReplacementTextureTable[6].SetNewNameHash(mUsedTextureInfos.ReplaceWheelHash);
    MasterReplacementTextureTable[7].SetNewNameHash(mUsedTextureInfos.ReplaceSpinnerHash);
    MasterReplacementTextureTable[8].SetNewNameHash(mUsedTextureInfos.ReplaceSpoilerHash);
    MasterReplacementTextureTable[9].SetNewNameHash(mUsedTextureInfos.ReplaceRoofScoopHash);
    MasterReplacementTextureTable[2].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    MasterReplacementTextureTable[3].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    MasterReplacementTextureTable[4].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    std::memcpy(CarbonReplacementTextureTable,MasterReplacementTextureTable,sizeof(CarbonReplacementTextureTable));
    CarbonReplacementTextureTable[0].SetNewNameHash(bStringHash("CARBONFIBRE"));
    CarbonReplacementTextureTable[1].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    CarbonReplacementTextureTable[2].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    CarbonReplacementTextureTable[3].SetNewNameHash(bStringHash("CARBONFIBRE"));
    CarbonReplacementTextureTable[4].SetNewNameHash(bStringHash("CARBONFIBRE"));
    BrakeLeftReplacementTextureTable[1].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    BrakeRightReplacementTextureTable[1].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
}

// PC0074DA80..0074DF06; own PS2 UpdateDecalTextures0180095C.
void CarRenderInfo::UpdateDecalTextures(RideInfo* ride)
{
    const unsigned int defaultAlpha=bStringHash("DEFAULTALPHA");
    for(int decal=0;decal<26;++decal) {
        MasterReplacementTextureTable[47+decal].SetOldNameHash(CarReplacementDecalHash[decal]);
        MasterReplacementTextureTable[47+decal].SetNewNameHash(defaultAlpha);
    }
    const unsigned int dummyNames[8]={
        bStringHash("DUMMY_DECAL1"),bStringHash("DUMMY_DECAL2"),
        bStringHash("DUMMY_DECAL3"),bStringHash("DUMMY_DECAL4"),
        bStringHash("DUMMY_DECAL5"),bStringHash("DUMMY_DECAL6"),
        bStringHash("DUMMY_NUMBER_LEFT"),bStringHash("DUMMY_NUMBER_RIGHT")};
    for(int decal=0;decal<48;++decal) {
        DecalReplacementTextureTable[decal].SetOldNameHash(dummyNames[decal&7]);
        DecalReplacementTextureTable[decal].SetNewNameHash(defaultAlpha);
    }
    const bool haveHood=ride->GetInstalledPart(63)!=0;
    const unsigned int sizeHash=bStringHash("SIZE");
    const unsigned int shapeHash=bStringHash("SHAPE");
    bStringHash("SMALL");bStringHash("MEDIUM");bStringHash("LARGE");
    const unsigned int squareHash=bStringHash("SQUARE");
    const unsigned int rectHash=bStringHash("RECT");
    const unsigned int wideHash=bStringHash("WIDE");
    char suffix[128];
    for(int location=0;location<6;++location) {
        CarPart* panel=ride->GetInstalledPart(70+location);
        if(!panel || !haveHood || !panel->HasAppliedAttribute(sizeHash) ||
            !panel->HasAppliedAttribute(shapeHash)) continue;
        panel->GetAppliedAttributeIParam(sizeHash,0);
        const unsigned int shape=panel->GetAppliedAttributeIParam(shapeHash,0);
        for(int decal=0;decal<8;++decal) {
            CarPart* part=ride->GetInstalledPart(83+location*8+decal);
            if(!part) continue;
            const unsigned int name=part->GetAppliedAttributeUParam(bStringHash("NAME"),0);
            // The original leaves the buffer unchanged for an unknown shape;
            // preserve that branch instead of supplying a default suffix.
            if(shape==squareHash) bStrCpy(suffix,"_SQUARE");
            else if(shape==rectHash) bStrCpy(suffix,"_RECT");
            else if(shape==wideHash) bStrCpy(suffix,"_WIDE");
            DecalReplacementTextureTable[location*8+decal].SetNewNameHash(bStringHash(suffix,name));
        }
    }
}

// PC0074DF10..0074E15B; own PS2 CreateCarLightFlares01802354.
void CarRenderInfo::CreateCarLightFlares()
{
    if(!pCarTypeInfo) return;
    int leftPart=-1,rightPart=-1;
    for(int slot=75;slot>=0;--slot) {
        eModel* model=mCarPartModels[slot][0][mMinLodLevel].GetModel();
        if(!model) continue;
        for(ePositionMarker* marker=model->GetPostionMarker(static_cast<ePositionMarker*>(0));marker;
            marker=model->GetPostionMarker(marker)) {
            int type;
            switch(marker->NameHash) {
            case 0x31A66786u:case 0xBF700A79u:case 0xA2A2FC7Cu:type=1;break;
            case 0x28CD78F5u:type=12;break;
            case 0x1E4150B4u:type=5;break;
            case 0x41489594u:type=10;break;
            case 0x6A52A241u:type=11;break;
            case 0x7A5B2F25u:
                if(leftPart!=slot && leftPart>0) continue;
                leftPart=slot;type=3;break;
            case 0x7ADF7EF8u:
                if(rightPart!=slot && rightPart>0) continue;
                rightPart=slot;type=3;break;
            case 0x7A5BCF69u:case 0x9DB90133u:case 0xD09091C6u:type=0;break;
            case 0xB4348DBAu:type=7;break;
            case 0xE662C161u:type=6;break;
            default:continue;
            }
            eLightFlare* flare=static_cast<eLightFlare*>(gFastMem.Alloc(sizeof(eLightFlare),0));
            flare->NameHash=marker->NameHash;
            flare->Type=static_cast<unsigned char>(type);
            flare->Flags=(type==5 || type==6 || type==7 || type==10 || type==11 || type==12) ? 2 : 4;
            flare->PositionX=marker->Matrix.v3.x;
            flare->PositionY=marker->Matrix.v3.y;
            flare->PositionZ=marker->Matrix.v3.z;
            flare->ReflectPosZ=0.0f;
            flare->DirectionX=marker->Matrix.v2.x;
            flare->DirectionY=marker->Matrix.v2.y;
            flare->DirectionZ=marker->Matrix.v2.z;
            static_cast<bList&>(LightFlareList).AddTail(flare);
        }
    }
}

// PC0075F5D0..00760560; own PS2 constructor017F57B4.
CarRenderInfo::CarRenderInfo(RideInfo* ride)
    : mDamageBehaviour(0),mWCollider(0),mWorldPos(0.02500000037252903f),
      mEmitterPositionsInitialized(false),mOnLights(0),mBrokenLights(0),mRadius(3.0f),
      mAttributes(0xEEC2271Au,0,0),mFlashing(false),mFlashInterval(0.0f),
      mMirrorLeftWheels(false)
{
    for (int index=0;index<4;++index) mWheelWobbleEnabled[index]=false;
    mAttributes.ChangeWithDefault(Attrib::StringToLowerCaseKey(CarTypeInfoArray[ride->Type].BaseModelName));
    mMirrorLeftWheels=mAttributes.WheelSpokeCount()<0;
    AnimTime=0.0f;
    bVector3 tirePositions[4];
    float tireRadii[4];
    for(unsigned int tire=0;tire<4;++tire) {
        UMath::Vector4 offset;
        mAttributes.TireOffsets(offset,tire);
        tirePositions[tire].x=offset.x;tirePositions[tire].y=offset.y;tirePositions[tire].z=offset.z;
        tireRadii[tire]=offset.w;
    }
    WheelWidths[0]=WheelStandardWidth;WheelWidths[1]=WheelStandardWidth;
    WheelRadius[0]=WheelStandardRadius;WheelRadius[1]=WheelStandardRadius;
    for(int tire=0;tire<4;++tire) { WheelWidthScales[tire]=1.0f;WheelRadiusScales[tire]=1.0f; }
    mVelocity.x=mVelocity.y=mVelocity.z=0.0f;
    mAngularVelocity.x=mAngularVelocity.y=mAngularVelocity.z=0.0f;
    mAcceleration.x=mAcceleration.y=mAcceleration.z=0.0f;
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) {
        mMinLodLevel=ride->GetMinFELodLevel();mMaxLodLevel=ride->GetMaxFELodLevel();
    } else { mMinLodLevel=ride->GetMinLodLevel();mMaxLodLevel=ride->GetMaxLodLevel(); }
    mMinReflectionLodLevel=ride->GetMinReflectionLodLevel();
    LastCarPartChanged=0xFFFF;
    pRideInfo=ride;
    CarTimebaseStart=bRandom(1.0f);
    mDeltaTime=0.0f;
    pCarTypeInfo=CarTypeInfoArray+pRideInfo->Type;
    const bool traffic=pCarTypeInfo->GetCarUsageType()==CAR_USAGE_TYPE_TRAFFIC;
    for(int slot=0;slot<76;++slot) for(int lod=0;lod<5;++lod) mCarPartModels[slot][0][lod].Clear();
    CarbonHood=0;
    GetUsedCarTextureInfo(&mUsedTextureInfos,pRideInfo,0);
    MasterReplacementTextureTable[0].SetOldNameHash(mUsedTextureInfos.MappedSkinHash);
    MasterReplacementTextureTable[1].SetOldNameHash(mUsedTextureInfos.MappedSkinBHash);
    MasterReplacementTextureTable[2].SetOldNameHash(mUsedTextureInfos.MappedGlobalHash);
    MasterReplacementTextureTable[5].SetOldNameHash(mUsedTextureInfos.MappedBadging);
    MasterReplacementTextureTable[6].SetOldNameHash(mUsedTextureInfos.MappedWheelHash);
    MasterReplacementTextureTable[7].SetOldNameHash(mUsedTextureInfos.MappedSpinnerHash);
    MasterReplacementTextureTable[8].SetOldNameHash(mUsedTextureInfos.MappedSpoilerHash);
    MasterReplacementTextureTable[9].SetOldNameHash(mUsedTextureInfos.MappedRoofScoopHash);
    MasterReplacementTextureTable[10].SetOldNameHash(mUsedTextureInfos.MappedDashSkinHash);
    MasterReplacementTextureTable[12].SetOldNameHash(mUsedTextureInfos.MappedTireHash);
    MasterReplacementTextureTable[3].SetOldNameHash(0xA7366AE6u);
    MasterReplacementTextureTable[4].SetOldNameHash(0x3C84D757u);
    MasterReplacementTextureTable[11].SetOldNameHash(0x5799E60Bu);
    if(traffic) MasterReplacementTextureTable[12].SetNewNameHash(bStringHash("TRAFFIC_TIRE"));
    const char* windowNames[7]={"WINDOW_FRONT","WINDOW_REAR","WINDOW_LEFT_FRONT","WINDOW_LEFT_REAR","WINDOW_RIGHT_FRONT","WINDOW_RIGHT_REAR","REAR_DEFROSTER"};
    for(int i=0;i<14;++i) MasterReplacementTextureTable[13+i].SetOldNameHash(bStringHash(windowNames[i%7]));
    for(int i=0;i<10;++i) MasterReplacementTextureTable[37+i].SetOldNameHash(mUsedTextureInfos.MappedLightHash[i]);
    MasterReplacementTextureTable[27].SetOldNameHash(0xA7E6EA53u);
    MasterReplacementTextureTable[28].SetOldNameHash(0xA532FC46u);
    BrakeLeftReplacementTextureTable[0].SetOldNameHash(0x17F9F794u);
    BrakeLeftReplacementTextureTable[0].SetNewNameHash(0x85E9C79Eu);
    BrakeLeftReplacementTextureTable[1].SetOldNameHash(mUsedTextureInfos.MappedGlobalHash);
    BrakeRightReplacementTextureTable[0].SetOldNameHash(0x17F9F794u);
    BrakeRightReplacementTextureTable[0].SetNewNameHash(0x17F9F794u);
    BrakeRightReplacementTextureTable[1].SetOldNameHash(mUsedTextureInfos.MappedGlobalHash);
    SwitchSkin(pRideInfo);
    unsigned int badging=mUsedTextureInfos.MappedBadging;
    if(BuildRegion::IsEurope()) {
        const unsigned int european=bStringHash("_EU",badging);
        if(GetTextureInfo(european,0,0)) badging=european;
    }
    if(TextureInfo* texture=GetTextureInfo(badging,0,0)) texture->ApplyAlphaSorting=0;
    MasterReplacementTextureTable[5].SetNewNameHash(badging);
    UpdateCarReplacementTextures();
    UpdateDecalTextures(ride);
    MasterReplacementTextureTable[11].SetNewNameHash(0xA244D489u);
    UpdateCarParts();
    ShadowTexture=GetTextureInfo(bStringHash("CARSHADOW"),1,0);
    ShadowRampTexture=GetTextureInfo(0xBADB4475u,0,0);
    if(ShadowTexture) { ShadowTexture->ApplyAlphaSorting=0;ShadowTexture->RenderingOrder=2; }
    if(ShadowRampTexture) { ShadowRampTexture->ApplyAlphaSorting=0;ShadowRampTexture->RenderingOrder=3; }
    if(eModel* body=reinterpret_cast<eModel*>(mCarPartModels[0][0][mMinLodLevel].mModel & ~3u)) {
        bVector4* pivot=body->GetPivotPosition();
        PivotPosition.x=pivot ? pivot->x : 0.0f;
        PivotPosition.y=pivot ? pivot->y : 0.0f;
        PivotPosition.z=pivot ? pivot->z : 0.0f;
    }
    CreateCarLightFlares();
    for(int tire=0;tire<4;++tire) TheCarPartCuller.InitPart(static_cast<eCullableCarParts>(tire),&tirePositions[tire]);
    bVector3 firstCentre,secondCentre;
    firstCentre.x=(tirePositions[3].x+tirePositions[0].x)*0.5f;
    firstCentre.y=(tirePositions[3].y+tirePositions[0].y)*0.5f;
    firstCentre.z=(tirePositions[3].z+tirePositions[0].z)*0.5f;
    secondCentre.x=(tirePositions[2].x+tirePositions[1].x)*0.5f;
    secondCentre.y=(tirePositions[2].y+tirePositions[1].y)*0.5f;
    secondCentre.z=(tirePositions[1].z+tirePositions[2].z)*0.5f;
    for(int tire=0;tire<4;++tire) TheCarPartCuller.InitPart(static_cast<eCullableCarParts>(4+tire),&tirePositions[tire]);
    TheCarPartCuller.InitPart(CULLABLE_CAR_PART_SIDE_FRONT,&tirePositions[0]);
    TheCarPartCuller.InitPart(CULLABLE_CAR_PART_SIDE_REAR,&tirePositions[2]);
    firstCentre.x=(secondCentre.x+firstCentre.x)*0.5f;
    firstCentre.y=(secondCentre.y+firstCentre.y)*0.5f;
    firstCentre.z=(secondCentre.z+firstCentre.z)*0.5f;
    TheCarPartCuller.InitPart(CULLABLE_CAR_PART_UNDERNEATH,&firstCentre);
    bVector3 firstEdge,secondEdge,normal;
    firstEdge.x=tirePositions[0].x-tirePositions[1].x;
    firstEdge.y=tirePositions[0].y-tirePositions[1].y;
    firstEdge.z=tirePositions[0].z-tirePositions[1].z;
    secondEdge.x=tirePositions[1].x-tirePositions[2].x;
    secondEdge.y=tirePositions[1].y-tirePositions[2].y;
    secondEdge.z=tirePositions[1].z-tirePositions[2].z;
    PcCrossVector3(&normal,&firstEdge,&secondEdge);
    PcNormalizeVector3(&normal,&normal);
    float maximumRadius=tireRadii[0];
    for(int tire=1;tire<4;++tire) if(maximumRadius<tireRadii[tire]) maximumRadius=tireRadii[tire];
    normal.x*=maximumRadius;normal.y*=maximumRadius;normal.z*=maximumRadius;
    for(int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod) {
        eModel* models[76]={};
        for(int slot=0;slot<76;++slot) {
            eModel* model=reinterpret_cast<eModel*>(mCarPartModels[slot][0][lod].mModel & ~3u);
            eModel* previous=lod>mMinLodLevel ? reinterpret_cast<eModel*>(mCarPartModels[slot][0][lod-1].mModel & ~3u) : 0;
            switch(slot) {
            case 0:case 23:case 33:case 42:case 44:case 62:case 63:case 64:case 65:
                if(model && (lod==mMinLodLevel || !previous || previous->NameHash!=model->NameHash)) models[slot]=model;
                break;
            }
        }
        eSmoothNormals(models,76);
    }
    CarPart* materialPart=ride->GetInstalledPart(76);
    LightMaterial_CarSkin=elGetLightMaterial(materialPart ? materialPart->GetLightMaterialNameHash() : 0);
    LightMaterial_Carbon=elGetLightMaterial(bStringHash("CARBONFIBER"));
    materialPart=ride->GetInstalledPart(131);
    LightMaterial_WindowTint=elGetLightMaterial(materialPart ? materialPart->GetLightMaterialNameHash() : 0x471A1DCAu);
    materialPart=ride->GetInstalledPart(78);
    CarPart* wheel=ride->GetInstalledPart(66);
    unsigned int rimMaterial=0;
    if(wheel && wheel->GetUpgradeLevel()>=1 && materialPart) rimMaterial=materialPart->GetLightMaterialNameHash();
    LightMaterial_WheelRim=rimMaterial ? elGetLightMaterial(rimMaterial) : 0;
    LightMaterial_Caliper=LightMaterial_Spoiler=LightMaterial_Roof=0;
    UpdateWheelYRenderOffset();
    eModel* frontWheel=reinterpret_cast<eModel*>(mCarPartModels[66][0][mMinLodLevel].mModel & ~3u);
    eModel* rearWheel=reinterpret_cast<eModel*>(mCarPartModels[67][0][mMinLodLevel].mModel & ~3u);
    ePositionMarker* frontMarker=frontWheel ? frontWheel->GetPostionMarker(0xA4CCD4ACu) : 0;
    ePositionMarker* rearMarker=rearWheel ? rearWheel->GetPostionMarker(0xB2E13A0Du) : 0;
    if(frontMarker && !rearMarker) rearMarker=frontMarker;
    WheelBrakeMarkerY[0]=frontMarker ? frontMarker->Matrix.v3.y : 0.0f;
    WheelBrakeMarkerY[1]=rearMarker ? rearMarker->Matrix.v3.y : 0.0f;
    if(pRideInfo->Type==51) {
        for(int door=0;door<4;++door) NISCopCarDoorOpenAmount[door]=0.0f;
        for(int door=0;door<4;++door) {
            NISCopCarDoorOpenMarkers[door].v0.x=1.0f;NISCopCarDoorOpenMarkers[door].v0.y=0.0f;NISCopCarDoorOpenMarkers[door].v0.z=0.0f;NISCopCarDoorOpenMarkers[door].v0.w=0.0f;NISCopCarDoorOpenMarkers[door].v1.x=0.0f;NISCopCarDoorOpenMarkers[door].v1.y=1.0f;NISCopCarDoorOpenMarkers[door].v1.z=0.0f;NISCopCarDoorOpenMarkers[door].v1.w=0.0f;
            NISCopCarDoorOpenMarkers[door].v2.x=0.0f;NISCopCarDoorOpenMarkers[door].v2.y=0.0f;NISCopCarDoorOpenMarkers[door].v2.z=1.0f;NISCopCarDoorOpenMarkers[door].v2.w=0.0f;NISCopCarDoorOpenMarkers[door].v3.x=0.0f;NISCopCarDoorOpenMarkers[door].v3.y=0.0f;NISCopCarDoorOpenMarkers[door].v3.z=0.0f;NISCopCarDoorOpenMarkers[door].v3.w=1.0f;
            NISCopCarDoorClosedMarkers[door].v0.x=1.0f;NISCopCarDoorClosedMarkers[door].v0.y=0.0f;NISCopCarDoorClosedMarkers[door].v0.z=0.0f;NISCopCarDoorClosedMarkers[door].v0.w=0.0f;NISCopCarDoorClosedMarkers[door].v1.x=0.0f;NISCopCarDoorClosedMarkers[door].v1.y=1.0f;NISCopCarDoorClosedMarkers[door].v1.z=0.0f;NISCopCarDoorClosedMarkers[door].v1.w=0.0f;
            NISCopCarDoorClosedMarkers[door].v2.x=0.0f;NISCopCarDoorClosedMarkers[door].v2.y=0.0f;NISCopCarDoorClosedMarkers[door].v2.z=1.0f;NISCopCarDoorClosedMarkers[door].v2.w=0.0f;NISCopCarDoorClosedMarkers[door].v3.x=0.0f;NISCopCarDoorClosedMarkers[door].v3.y=0.0f;NISCopCarDoorClosedMarkers[door].v3.z=0.0f;NISCopCarDoorClosedMarkers[door].v3.w=1.0f;
        }
        if(eModel* doors=reinterpret_cast<eModel*>(mCarPartModels[23][0][mMinLodLevel].mModel & ~3u)) {
            const unsigned int openHashes[4]={0xF91BCA96u,0x8DE14C29u,0x60989ECAu,0xD0F2CD17u};
            const unsigned int closedHashes[4]={0x58A2A425u,0x8FE91DD8u,0x05C907D9u,0x7B3CD206u};
            for(int door=0;door<4;++door) {
                ePositionMarker* open=doors->GetPostionMarker(openHashes[door]);
                ePositionMarker* closed=doors->GetPostionMarker(closedHashes[door]);
                if(open && closed) {
                    PcCopyMatrix4(&NISCopCarDoorOpenMarkers[door],&open->Matrix);
                    PcCopyMatrix4(&NISCopCarDoorClosedMarkers[door],&closed->Matrix);
                }
            }
        }
    }
    const int type=pRideInfo->Type;
    if(type==3 || type==57 || type==61 || type==71 || type==73 || type==72 || type==75 || type==76 || type==77)
        mDamageBehaviour=new(__FILE__,__LINE__) VehiclePartDamageBehaviour(this);
    for(int window=0;window<6;++window) MasterReplacementTextureTable[13+window].SetNewNameHash(bStringHash("WINDOW_FRONT"));
    MasterReplacementTextureTable[19].SetNewNameHash(bStringHash("REAR_DEFROSTER"));
}



bool CarRenderInfo::IsLightBroken(VehicleFX::ID id) const { return ((mBrokenLights&id)!=0) ? true : false; }

bool CarRenderInfo::IsLightOn(VehicleFX::ID id) const { return ((mOnLights&id)!=0) ? true : false; }

unsigned int CarRenderInfo::FindCarPart(int slotId)
{
    unsigned int hash=0;
    if (slotId<=76)
    {
        eModel* model=mCarPartModels[slotId][0][mMinLodLevel].GetModel();
        if (model) hash=model->NameHash;
    }
    return hash;
}
#pragma optimize("y", off)
unsigned int CarRenderInfo::HideCarPart(int slotId,bool hide)
{
    unsigned int hash=0;
    if (slotId<=76)
    {
        for (int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod)
        {
            CarPartModel* part=&mCarPartModels[slotId][0][lod];
            eModel* model=reinterpret_cast<eModel*>(part->mModel & ~3u);
            part->mModel = (part->mModel & ~3u) | (hide ? 1u : 0u);
            if (lod==mMinLodLevel && model) hash=model->NameHash;
        }
    }
    return hash;
}
#pragma optimize("", on)
#pragma optimize("y", off)
void CarRenderInfo::SetCarDamageState(bool on,unsigned int startID,unsigned int endID)
{
    for (int lod=mMinLodLevel;lod<=mMaxLodLevel;++lod)
    {
        for (unsigned int slot=startID;slot<=endID;++slot)
        {
            CarPartModel* part=&mCarPartModels[slot][0][lod];
            if (part && (part->mModel & ~3u))
                part->mModel = (part->mModel & ~3u) | (!on ? 1u : 0u);
        }
    }
}
#pragma optimize("", on)
void CarRenderInfo::SetCarGlassDamageState(bool on,CarReplacementTexID replacementId,unsigned int undamageHash,unsigned int damageHash)
{
    eReplacementTextureTable* replacement;
    unsigned int hash;
    if (on)
    {
        replacement=&MasterReplacementTextureTable[replacementId];
        hash=damageHash;
    }
    else
    {
        replacement=&MasterReplacementTextureTable[replacementId];
        hash=undamageHash;
    }
    if (hash!=replacement->hNewNameHash)
    {
        replacement->hNewNameHash=hash;
        replacement->pTextureInfo=reinterpret_cast<TextureInfo*>(static_cast<uintptr_t>(~0u));
    }
}


// PC00736EB0. Usage values and returned strings are native PC switch data.
const char* GetCarRenderUsageString(CarRenderUsage usage)
{
    switch (static_cast<int>(usage))
    {
    case 0: return "Player";
    case 1: return "RemotePlayer";
    case 2: return "AIRacer";
    case 3: return "AICop";
    case 4: return "AITraffic";
    case 5: return "AIHeli";
    case 6: return "NISCar";
    case 7: return "Invalid";
    default: return "Error!";
    }
}

enum CarEffectPosition
{
    CARFXPOS_NONE=0,
    CARFXPOS_FRONT_TIRES=1,
    CARFXPOS_REAR_TIRES=2,
    CARFXPOS_LEFT_TIRES=3,
    CARFXPOS_RIGHT_TIRES=4,
    CARFXPOS_TIRE_FL=5,
    CARFXPOS_TIRE_FR=6,
    CARFXPOS_TIRE_RR=7,
    CARFXPOS_TIRE_RL=8,
    CARFXPOS_ENGINE=9,
    CARFXPOS_EXHAUST=10,
    CARFXPOS_RADIATOR=11,
    CARFXPOS_WINDSHIELD=12,
    CARFXPOS_WINDOW_REAR=13,
    CARFXPOS_WINDOW_LEFT_FRONT=14,
    CARFXPOS_WINDOW_LEFT_REAR=15,
    CARFXPOS_WINDOW_RIGHT_FRONT=16,
    CARFXPOS_WINDOW_RIGHT_REAR=17,
    CARFXPOS_HEADLIGHT=18,
    CARFXPOS_HEADLIGHT_LEFT=19,
    CARFXPOS_HEADLIGHT_RIGHT=20,
    CARFXPOS_BRAKELIGHT=21,
    CARFXPOS_BRAKELIGHT_LEFT=22,
    CARFXPOS_BRAKELIGHT_RIGHT=23,
    CARFXPOS_SIDE_MIRROR_LEFT=24,
    CARFXPOS_SIDE_MIRROR_RIGHT=25,
    CARFXPOS_LICENSE_PLATE_FRONT=26,
    CARFXPOS_LICENSE_PLATE_REAR=27,
    NUM_CARFXPOS=28
};
struct CarFXPosInfo
{
    unsigned int position_marker_hashes[4];
    unsigned char marker_count;
};
// Original table8B2C30; preserve all28 native entries.
static const CarFXPosInfo FXMarkerNameHashMappings[28] = {
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},255},
    {{0xA5B28001u,0xBCF8A18Bu,0xBD7CF15Eu,0x00000000u},3},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
    {{0x00000000u,0x00000000u,0x00000000u,0x00000000u},0},
};
// PC00736F20.
bool GetNumCarEffectMarkerHashes(CarEffectPosition fx_pos,int& count_out)
{
    count_out = 0;
    bool position_marker_based_fxpos = false;
    if (FXMarkerNameHashMappings[fx_pos].marker_count != 255)
    {
        count_out = FXMarkerNameHashMappings[fx_pos].marker_count;
        position_marker_based_fxpos = true;
    }
    return position_marker_based_fxpos;
}

// PC00750610..0075094E; original InitEmitterPositions0181F094. The original
// switch table00750950 names all ten fallbacks; the entry catalog's181-byte
// partial CFG is superseded by this complete830-byte method boundary.
#pragma optimize("y", off)
void CarRenderInfo::InitEmitterPositions(bVector4* tires)
{
    if(!pCarTypeInfo||mEmitterPositionsInitialized) return;
    for(int position=0;position<28;++position) {
        const CarFXPosInfo& mapping=FXMarkerNameHashMappings[position];
        bSList<CarEmitterPosition>& list=EmitterPositionList[position];
        if(mapping.marker_count!=255) {
            if(mapping.marker_count>0) GetEmitterPositions(list,mapping.position_marker_hashes,mapping.marker_count);
            continue;
        }
        if(position>9) continue;
        CarEmitterPosition* node;
        if(position==0) node=new CarEmitterPosition(0.0f,0.0f,0.0f);
        else if(position>=5&&position<=8) {
            bVector4& tire=tires[position-5];
            node=new CarEmitterPosition(tire.x,tire.y,tire.z);
        } else {
            int first,second;
            switch(position) {
            case 1:case 9:first=0;second=1;break;
            case 2:first=2;second=3;break;
            case 3:first=0;second=3;break;
            default:first=1;second=2;break;
            }
            bVector4 midpoint;
            midpoint.x=(tires[first].x+tires[second].x)*0.5f;
            midpoint.y=(tires[first].y+tires[second].y)*0.5f;
            midpoint.z=(tires[first].z+tires[second].z)*0.5f;
            if(position==9) {
                const float differenceY=tires[0].y-tires[1].y;
                midpoint.z=static_cast<float>(static_cast<float>(differenceY)*0.20000000298023224f+midpoint.z);
            }
            node=new CarEmitterPosition(midpoint.x,midpoint.y,midpoint.z);
        }
        list.AddTail(node);
    }
    mEmitterPositionsInitialized=true;
}
#pragma optimize("", on)
// PC00736F50.
const unsigned int* GetCarEffectMarkerHashes(CarEffectPosition position)
{
    return FXMarkerNameHashMappings[position].position_marker_hashes;
}
#pragma data_seg(push, ".data$913")
int NISRaceDriverVisible = 1; // PC90330C.
#pragma data_seg(pop)
// PC00737490.
void SetNISRaceDriverVisible(int visible) { NISRaceDriverVisible = visible; }

#pragma data_seg(push, ".data$914")
float copm = 12.0f; // PC903534.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$915")
float copt = 1.5f; // PC903538.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$916")
int copModulo = 19; // PC90353C.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$917")
float cpr=1.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$918")
float cpb=1.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$919")
float cpw=1.0f;
#pragma data_seg(pop)
// Descriptive names for the PC dynamic initializers88B7D0/88B7C0.
#pragma data_seg(push, ".data$920")
float CopLightAmplitudePeriod=0.2617993950843811f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$921")
float CopLightPulsePeriod=0.7853981852531433f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$922")
float copWhitemul=3.0f;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7BO")
float copoffsetr;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$923")
float copoffsetb=3.1415927410125732f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$924")
float copoffsetw=4.0f;
#pragma data_seg(pop)
// The original helper and its inlined copies share one counter at009B3718.
// The descriptive storage name is recorded separately from author definitions.
#pragma bss_seg(push, ".bss$7BP")
static int copLightPulseCounter;
#pragma bss_seg(pop)
// PC00738300. Preserve static counter side effect and PC bSin phase.
float coplightflicker(float time,int offset)
{
    static int counter = 0;
    counter = (counter + 1) % copModulo;
    return bSin((time + copt * static_cast<float>(offset)) * copm + 1.5707963705062866f);
}

// PC00738340..00738437; own PS2 coplightflicker2__Ffii01804F4C.
#pragma optimize("y", off)
float coplightflicker2(float time,int colour,int offset)
{
    copLightPulseCounter=(copLightPulseCounter+1)%copModulo;
    float phase;
    std::memcpy(&phase,&colour,sizeof(phase));
    if(colour==0) phase=copoffsetr;
    else if(colour==1) phase=copoffsetb;
    else if(colour==2) phase=copoffsetw;
    const float first=bSin(static_cast<float>((static_cast<float>(6.2831854820251465f)/CopLightAmplitudePeriod)*time+1.5707963705062866f));
    const float amplitude=static_cast<float>(static_cast<float>(first)*first);
    if(colour==2) return coplightflicker(time,offset)*amplitude;
    const float gate=bSin(static_cast<float>((static_cast<float>(6.2831854820251465f)/CopLightPulsePeriod)*time+phase+1.5707963705062866f));
    return gate>0.20000000298023224f?amplitude:0.0f;
}
#pragma optimize("", on)

// PC00738560.
int cmpl(const void* a,const void* b)
{
    const float* av = *static_cast<float* const*>(a);
    const float* bv = *static_cast<float* const*>(b);
    float value = av[0] - bv[0];
    if (value > 0.0f) return 1;
    if (value < 0.0f) return -1;
    value = bv[1] - av[1];
    if (value > 0.0f) return 1;
    if (value < 0.0f) return -1;
    return 0;
}
// PC007385C0.
int cmph(const void* a,const void* b) { return cmpl(b,a); }
// PC007385E0. The turn test is inline in this PC function.
int make_chain(float** points,int count,int (*compare)(const void*,const void*))
{
    std::qsort(points,count,4,compare);
    int last = 1;
    for (int i = 2; i < count; ++i)
    {
        int j = last;
        while (j >= 1)
        {
            const float cross = (points[j-1][1]-points[j][1]) * (points[i][0]-points[j][0])
                              - (points[i][1]-points[j][1]) * (points[j-1][0]-points[j][0]);
            if (!(cross <= 0.0f)) break;
            --j;
        }
        last = j + 1;
        float* temporary = points[last];
        points[last] = points[i];
        points[i] = temporary;
    }
    return last;
}
// PC00738760.
int ch2d(float** points,int count)
{
    const int lower = make_chain(points,count,cmpl);
    points[count] = points[0];
    return lower + make_chain(points+lower,count-lower+1,cmph);
}

// Original Sun types (PS2 FDR30 017EEEB4..017EEED8). Exact original
// declaration placement remains pending; no unproven Sun.hpp path is created.
enum SUN_TEXTURE { SUNTEX_CENTER=0,SUNTEX_HALO=1,SUNTEX_MAJORRAYS=2,SUNTEX_MINORRAYS=3,SUNTEX_RING=4,NUM_SUN_TEXTURES=5 };
enum SUN_ALPHA { SUNALPHA_BLEND=0,SUNALPHA_ADD=1 };
class SunLayer
{
public:
    SUN_TEXTURE Texture;
    SUN_ALPHA AlphaType;
    float IntensityScale,Size,OffsetX,OffsetY;
    unsigned char Colour[4];
    int Angle;
    float SweepAngleAmount;
};
class SunChunkInfo
{
public:
    int Version;
    unsigned int NameHash;
    char Name[24];
    float PositionX,PositionY,PositionZ;
    float CarShadowPositionX,CarShadowPositionY,CarShadowPositionZ;
    SunLayer SunLayers[6];
};
static_assert(sizeof(SunLayer)==36,"PC sun layer stride");
static_assert(sizeof(SunChunkInfo)==272,"PC sun information stride");

extern SunChunkInfo* SunInfo;
#pragma bss_seg(push, ".bss$7BQ")
bVector3 cs_lightV; // PC009B27D0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BR")
float cs_OneOverZ; // PC009AE498
#pragma bss_seg(pop)

// PC007437B0..0074391C; PS2 sh_Setup__FP8bVector3.
#pragma optimize("y", off)
void sh_Setup(bVector3* car_position)
{
    const float x=SunInfo?SunInfo->CarShadowPositionX:-16384.0f;
    const float y=SunInfo?SunInfo->CarShadowPositionY:0.0f;
    const float z=SunInfo?SunInfo->CarShadowPositionZ:7000.0f;
    cs_lightV.x=car_position->x-x;
    cs_lightV.y=car_position->y-y;
    cs_lightV.z=car_position->z-z;
    const float base=std::sqrt(cs_lightV.x*cs_lightV.x+cs_lightV.y*cs_lightV.y);
    if (bATan(base,-cs_lightV.z)<4000)
    {
        float sine,cosine;
        bSinCos(&sine,&cosine,4000);
        const float length=std::sqrt(cs_lightV.z*cs_lightV.z+cs_lightV.y*cs_lightV.y+cs_lightV.x*cs_lightV.x);
        cs_lightV.z=-length*sine;
        const float inverse=1.0f/(std::fabs(cs_lightV.x)+std::fabs(cs_lightV.y));
        cs_lightV.x=cs_lightV.x*inverse*length*cosine;
        cs_lightV.y=cs_lightV.y*inverse*length*cosine;
    }
    cs_OneOverZ=cs_lightV.z!=0.0f?1.0f/cs_lightV.z:0.0f;
}
#pragma optimize("", on)

// Original local culling types. PC byte IsVisible and32-byte entry stride.
enum eCullingPolarity { CULLING_POLARITY_ANY_VISIBLE=0,CULLING_POLARITY_ALL_MUST_BE_VISIBLE=1 };
struct __declspec(align(16)) CarPartCullingPlaneInfo
{
    eCullableCarParts Type;
    char* Name;
    eCullingPolarity Polarity;
    int NumPlanes;
    bVector3 Normal[3];
    float NormalDistance[3];
    // PC00736F60..00736FDA; original local definition lines408-418.
    CarPartCullingPlaneInfo(eCullableCarParts type,char* name,eCullingPolarity polarity,int num_planes,
        const bVector3& normal0,const bVector3& normal1,const bVector3& normal2,float nd0,float nd1,float nd2)
    {
        Type=type;Name=name;Polarity=polarity;NumPlanes=num_planes;
        Normal[0].x=normal0.x;Normal[0].y=normal0.y;Normal[0].z=normal0.z;
        Normal[1].x=normal1.x;Normal[1].y=normal1.y;Normal[1].z=normal1.z;
        Normal[2].x=normal2.x;Normal[2].y=normal2.y;Normal[2].z=normal2.z;
        NormalDistance[0]=nd0;NormalDistance[1]=nd1;NormalDistance[2]=nd2;
    }
};
// Original880-byte PC table00905040; own PS2 symbol29830.

#pragma data_seg(push, ".data$925")
CarPartCullingPlaneInfo CarPartCullingPlaneInfoTable[11] = {
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(0),const_cast<char*>("CULLABLE_CAR_PART_TIRE_FL"),static_cast<eCullingPolarity>(0),3,bVector3(-0.009999999776482582f, -1.0f, 0.0f, 0.0f),bVector3(0.0f, 0.0f, 1.0f, 0.0f),bVector3(-0.7070000171661377f, 0.0f, 0.7070000171661377f, 0.0f),0.10000000149011612f,0.41999998688697815f,-0.2980000078678131f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(1),const_cast<char*>("CULLABLE_CAR_PART_TIRE_FR"),static_cast<eCullingPolarity>(0),3,bVector3(-0.009999999776482582f, 1.0f, 0.0f, 0.0f),bVector3(0.0f, 0.0f, 1.0f, 0.0f),bVector3(-0.7070000171661377f, 0.0f, 0.7070000171661377f, 0.0f),0.10000000149011612f,0.41999998688697815f,-0.2980000078678131f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(2),const_cast<char*>("CULLABLE_CAR_PART_TIRE_RR"),static_cast<eCullingPolarity>(0),3,bVector3(0.009999999776482582f, 1.0f, 0.0f, 0.0f),bVector3(0.0f, 0.0f, 1.0f, 0.0f),bVector3(0.7070000171661377f, 0.0f, 0.7070000171661377f, 0.0f),0.10000000149011612f,0.41999998688697815f,-0.2980000078678131f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(3),const_cast<char*>("CULLABLE_CAR_PART_TIRE_RL"),static_cast<eCullingPolarity>(0),3,bVector3(0.009999999776482582f, -1.0f, 0.0f, 0.0f),bVector3(0.0f, 0.0f, 1.0f, 0.0f),bVector3(0.7070000171661377f, 0.0f, 0.7070000171661377f, 0.0f),0.10000000149011612f,0.41999998688697815f,-0.2980000078678131f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(4),const_cast<char*>("CULLABLE_CAR_PART_BRAKE_FL"),static_cast<eCullingPolarity>(1),2,bVector3(0.2199999988079071f, -1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),0.0f,0.05000000074505806f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(5),const_cast<char*>("CULLABLE_CAR_PART_BRAKE_FR"),static_cast<eCullingPolarity>(1),2,bVector3(0.2199999988079071f, 1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, 1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),0.0f,0.05000000074505806f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(6),const_cast<char*>("CULLABLE_CAR_PART_BRAKE_RR"),static_cast<eCullingPolarity>(1),2,bVector3(0.2199999988079071f, 1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, 1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),0.0f,0.05000000074505806f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(7),const_cast<char*>("CULLABLE_CAR_PART_BRAKE_RL"),static_cast<eCullingPolarity>(1),2,bVector3(0.2199999988079071f, -1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),bVector3(-0.2199999988079071f, -1.0f, 0.0f, 0.0f),0.0f,0.05000000074505806f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(8),const_cast<char*>("CULLABLE_CAR_PART_SIDE_FRONT"),static_cast<eCullingPolarity>(0),1,bVector3(-1.0f, 0.0f, 0.0f, 0.0f),bVector3(-1.0f, 0.0f, 0.0f, 0.0f),bVector3(-1.0f, 0.0f, 0.0f, 0.0f),0.0f,0.0f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(9),const_cast<char*>("CULLABLE_CAR_PART_SIDE_REAR"),static_cast<eCullingPolarity>(0),1,bVector3(1.0f, 0.0f, 0.0f, 0.0f),bVector3(-1.0f, 0.0f, 0.0f, 0.0f),bVector3(-1.0f, 0.0f, 0.0f, 0.0f),0.0f,0.0f,0.0f),
    CarPartCullingPlaneInfo(static_cast<eCullableCarParts>(10),const_cast<char*>("CULLABLE_CAR_PART_UNDERNEATH"),static_cast<eCullingPolarity>(1),2,bVector3(-0.07000000029802322f, 0.0f, 1.0f, 0.0f),bVector3(0.07000000029802322f, 0.0f, 1.0f, 0.0f),bVector3(0.07000000029802322f, 0.0f, 1.0f, 0.0f),0.05000000074505806f,0.05000000074505806f,0.0f),
};
#pragma data_seg(pop)

static_assert(sizeof(CarPartCullingPlaneInfo)==80,"PC culling plane stride");
#pragma data_seg(push, ".data$926")
float culldiv=12000.0f; // Native initialized float009032F0.
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7BS")
int my_xyz;
#pragma bss_seg(pop)

// PC007422D0..007425EA; own PS2 CullParts017F1140.
void CarPartCuller::CullParts(bVector3* eye,unsigned short steering)
{
    bVector3 rotated;
    rotated.x=eye->x;rotated.y=eye->y;rotated.z=eye->z;
    if(steering) {
        bMatrix4 rotation;
        PcIdentityMatrix4(&rotation);
        eRotateZ(&rotation,&rotation,static_cast<unsigned short>(-steering));
        eMulVector(&rotated,&rotation,eye);
    }
    for(int type=0;type<11;++type) {
        CarPartCullingPlaneInfo& info=CarPartCullingPlaneInfoTable[type];
        CarPartInfo& part=CarPartInfoTable[type];
        const float distance=info.NormalDistance[0];
        bool visible=true;
        if(TheGameFlowManager.GetState()!=3) {
            const bVector3* selectedEye=(type==4||type==5)?&rotated:eye;
            if(type<=1) {
                if(steering>0x8000) steering=static_cast<unsigned short>(-steering);
                info.NormalDistance[0]=steering/culldiv+info.NormalDistance[0];
            }
            if(info.NumPlanes>0) {
                bVector3 delta;
                delta.x=selectedEye->x-part.Position.x;
                delta.y=selectedEye->y-part.Position.y;
                delta.z=selectedEye->z-part.Position.z;
                if(info.Polarity==0) {
                    int plane=0;
                    for(;plane<info.NumPlanes;++plane) {
                        bVector3 normal;
                        normal.x=info.Normal[plane].x;normal.y=info.Normal[plane].y;normal.z=info.Normal[plane].z;
                        if(my_xyz) PcNormalizeVector3(&normal,&normal);
                        const float side=(normal.z*delta.z+normal.y*delta.y)+delta.x*normal.x-info.NormalDistance[plane];
                        if(side<0.0f) break;
                    }
                    if(plane==info.NumPlanes) visible=false;
                } else if(info.Polarity==1) {
                    for(int plane=0;plane<info.NumPlanes;++plane) {
                        bVector3 normal;
                        normal.x=info.Normal[plane].x;normal.y=info.Normal[plane].y;normal.z=info.Normal[plane].z;
                        if(my_xyz) PcNormalizeVector3(&normal,&normal);
                        const float side=(normal.z*delta.z+normal.y*delta.y)+normal.x*delta.x-info.NormalDistance[plane];
                        if(side>=0.0f) { visible=false;break; }
                    }
                }
            }
        }
        part.IsVisible=visible;
        info.NormalDistance[0]=distance;
        if(visible) ++part.NumCulledVisible;else ++part.NumCulledNotVisible;
    }
}

// PC00737000..0073708F; own PS2 InitPart017EF6D0.
void CarPartCuller::InitPart(eCullableCarParts type,const bVector3* position)
{
    CarPartCullingPlaneInfo& info=CarPartCullingPlaneInfoTable[type];
    for(int plane=0;plane<info.NumPlanes;++plane) {
        bVector3& normal=info.Normal[plane];
        const float x=normal.x,y=normal.y,z=normal.z;
        const float length=std::sqrt((x*x+y*y)+z*z);
        if(std::fabs(1.0f-length)>0.009999999776482582f)
            PcNormalizeVector3(&normal,&normal);
    }
    CarPartInfo& part=CarPartInfoTable[type];
    part.Position.x=position->x;
    part.Position.y=position->y;
    part.Position.z=position->z;
}

// Original PS2 globals29914/29915; native zero-filled signed words9B0960/64.
#pragma bss_seg(push, ".bss$7BT")
int TweakKitWheelOffsetFront;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BU")
int TweakKitWheelOffsetRear;
#pragma bss_seg(pop)

// PC0074D780..0074DA76, excluding alignment gap; own PS2 procedure017FFAA4.
void CarRenderInfo::UpdateWheelYRenderOffset()
{
    if(!pCarTypeInfo) {
        WheelYRenderOffset[0]=WheelYRenderOffset[1]=WheelYRenderOffset[2]=WheelYRenderOffset[3]=0.0f;
        return;
    }
    for(int wheel=0;wheel<4;++wheel) {
        const int rear=wheel>=2;
        WheelYRenderOffset[wheel]=-mAttributes.TireOffsets(wheel).y;
        CarPart* kit=pRideInfo->GetPart(23);
        const unsigned int kitIndex=kit ? kit->GetAppliedAttributeIParam(0x796C0CB0u,0) : 0;
        int kitOffset;
        if(!rear) {
            kitOffset=TweakKitWheelOffsetFront;
            if(!kitOffset) kitOffset=mAttributes.KitWheelOffsetFront(kitIndex);
        } else {
            kitOffset=TweakKitWheelOffsetRear;
            if(!kitOffset) kitOffset=mAttributes.KitWheelOffsetRear(kitIndex);
        }
        long double extra=static_cast<long double>(kitOffset)*0.0010000000474974513f;
        if(!(WheelYRenderOffset[wheel]>0.0f)) extra=-extra;
        WheelYRenderOffset[wheel]=static_cast<float>(WheelYRenderOffset[wheel]+extra);
        const float width=WheelWidths[rear];
        const float radius=WheelRadius[rear];
        const float wantedWidth=mAttributes.TireSkidWidth(wheel);
        const UMath::Vector2& scale=mAttributes.TireSkidWidthKitScale(kitIndex);
        const float scaledWidth=static_cast<float>(static_cast<long double>(wheel<2 ? scale.x : scale.y)*wantedWidth);
        UMath::Vector4 offsets;
        mAttributes.TireOffsets(offsets,wheel);
        WheelWidthScales[wheel]=(width>0.0f && scaledWidth>0.0f) ? scaledWidth/width : 1.0f;
        WheelRadiusScales[wheel]=(radius>0.0f && offsets.w>0.0f) ? offsets.w/radius : 1.0f;
    }
}
static_assert(sizeof(CarPartInfo)==32,"PC culling part stride");
static_assert(sizeof(CarPartCuller)==352,"PC culling table size");

#pragma bss_seg(push, ".bss$7BV")
SlotPool* CarPartModelPool; // PC009B091C
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BW")
SlotPool* CarEmitterPositionSlotPool; // PC009B0950
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BX")
bMatrix4 LeftTireRotateZMatrix;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BY")
bMatrix4 LeftTireMirrorMatrix;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BZ")
bMatrix4 CarScaleMatrix; // PC9B3600/9B0BF0/9B34B0
#pragma bss_seg(pop)
struct tagCarEffectParam { const char* Name;unsigned int NameHash; };
#pragma data_seg(push, ".data$927")
tagCarEffectParam CarEffectParameters[29]=
{
    {"CARFX_NONE",0},
    {"CARFX_DRIVE_OVER",0},
    {"CARFX_DRIVE_OVER2",0},
    {"CARFX_SKID_SMOKE",0},
    {"CARFX_TIRE_SPEW",0},
    {"CARFX_BOTTOM_OUT",0},
    {"CARFX_DAM_RADIATOR",0},
    {"CARFX_DAM_ENGINE",0},
    {"CARFX_BLOWN_TIRE",0},
    {"CARFX_DRIVE_ON_FLAT_TIRE",0},
    {"CARFX_NITRO",0},
    {"CARFX_EXHAUST_SMOKE",0},
    {"CARFX_EXHAUST_BLOWOFF",0},
    {"CARFX_NOS_BLOWOFF",0},
    {"CARFX_BREAK_SIDE_MIRROR_LEFT",0},
    {"CARFX_BREAK_SIDE_MIRROR_RIGHT",0},
    {"CARFX_BREAK_LICENSE_PLATE_FRONT",0},
    {"CARFX_BREAK_LICENSE_PLATE_RIGHT",0},
    {"CARFX_BREAK_HEADLIGHT_LEFT",0},
    {"CARFX_BREAK_HEADLIGHT_RIGHT",0},
    {"CARFX_BREAK_BRAKELIGHT_LEFT",0},
    {"CARFX_BREAK_BRAKELIGHT_RIGHT",0},
    {"CARFX_BREAK_BRAKELIGHT_CENTRE",0},
    {"CARFX_BREAK_WINDSHIELD",0},
    {"CARFX_BREAK_WINDOW_REAR",0},
    {"CARFX_BREAK_WINDOW_LEFT_FRONT",0},
    {"CARFX_BREAK_WINDOW_LEFT_REAR",0},
    {"CARFX_BREAK_WINDOW_RIGHT_FRONT",0},
    {"CARFX_BREAK_WINDOW_RIGHT_REAR",0},
};
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7C0")
ePointSprite3D TestSprite; // PC009B2A18
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7C1")
eModel StandardCubeModel;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7C2")
eModel StandardDebugModel; // PC9B2AC0/9B0BD8
#pragma bss_seg(pop)

// PC007376C0..00737830; PS2 InitCarRender__Fv.
void InitCarRender()
{
    CarPartModelPool=bNewSlotPool(24,1024,"CarPartModelPool",0);
    LeftTireRotateZMatrix.v0.x=1.0f;LeftTireRotateZMatrix.v0.y=0.0f;LeftTireRotateZMatrix.v0.z=0.0f;LeftTireRotateZMatrix.v0.w=0.0f;LeftTireRotateZMatrix.v1.x=0.0f;LeftTireRotateZMatrix.v1.y=1.0f;LeftTireRotateZMatrix.v1.z=0.0f;LeftTireRotateZMatrix.v1.w=0.0f;
    LeftTireRotateZMatrix.v2.x=0.0f;LeftTireRotateZMatrix.v2.y=0.0f;LeftTireRotateZMatrix.v2.z=1.0f;LeftTireRotateZMatrix.v2.w=0.0f;LeftTireRotateZMatrix.v3.x=0.0f;LeftTireRotateZMatrix.v3.y=0.0f;LeftTireRotateZMatrix.v3.z=0.0f;LeftTireRotateZMatrix.v3.w=1.0f;
    eRotateZ(&LeftTireRotateZMatrix,&LeftTireRotateZMatrix,32768);
    LeftTireMirrorMatrix.v0.x=1.0f;LeftTireMirrorMatrix.v0.y=0.0f;LeftTireMirrorMatrix.v0.z=0.0f;LeftTireMirrorMatrix.v0.w=0.0f;LeftTireMirrorMatrix.v1.x=0.0f;LeftTireMirrorMatrix.v1.y=-1.0f;LeftTireMirrorMatrix.v1.z=0.0f;LeftTireMirrorMatrix.v1.w=0.0f;
    LeftTireMirrorMatrix.v2.x=0.0f;LeftTireMirrorMatrix.v2.y=0.0f;LeftTireMirrorMatrix.v2.z=1.0f;LeftTireMirrorMatrix.v2.w=0.0f;LeftTireMirrorMatrix.v3.x=0.0f;LeftTireMirrorMatrix.v3.y=0.0f;LeftTireMirrorMatrix.v3.z=0.0f;LeftTireMirrorMatrix.v3.w=1.0f;
}

// PC00737830..0073797A; PS2 InitCarEffects__Fv.
void InitCarEffects()
{
    CarEmitterPositionSlotPool=bNewSlotPool(20,500,"CarEmitterPositionSlotPool",0);
    for (int i=0;i<29;++i) CarEffectParameters[i].NameHash=bStringHash(CarEffectParameters[i].Name);
    CarScaleMatrix.v0.x=1.0f;CarScaleMatrix.v0.y=0.0f;CarScaleMatrix.v0.z=0.0f;CarScaleMatrix.v0.w=0.0f;CarScaleMatrix.v1.x=0.0f;CarScaleMatrix.v1.y=1.0f;CarScaleMatrix.v1.z=0.0f;CarScaleMatrix.v1.w=0.0f;
    CarScaleMatrix.v2.x=0.0f;CarScaleMatrix.v2.y=0.0f;CarScaleMatrix.v2.z=1.0f;CarScaleMatrix.v2.w=0.0f;CarScaleMatrix.v3.x=0.0f;CarScaleMatrix.v3.y=0.0f;CarScaleMatrix.v3.z=0.0f;CarScaleMatrix.v3.w=1.0f;
    TestSprite.X=0;TestSprite.Y=0;TestSprite.Z=0;TestSprite.Radius=1;
    TestSprite.S0=0;TestSprite.T0=0;TestSprite.S1=1;TestSprite.T1=1;
    TestSprite.Cos=1;TestSprite.Sin=0;TestSprite.Colour=0x80808080u;
}

// PC00737980..0073798D; PS2 CloseCarEffects__Fv.
void CloseCarEffects() { bDeleteSlotPool(CarEmitterPositionSlotPool); }

// PC00737990..007379B8; PS2 InitStandardModels__Fv.
void InitStandardModels()
{
    StandardCubeModel.Init(0x0C7395A8u);
    StandardDebugModel.Init(bStringHash("DEBUG_LOD_CUBE"));
}

// Original CarRenderDoorID, PS2 FDR30 017B40FC.
enum CarRenderDoorID { CRD_LeftFront=0,CRD_RightFront=1,CRD_RightRear=2,CRD_LeftRear=3,CRD_Max=4 };
#pragma bss_seg(push, ".bss$7C3")
float NISCopCarDoorOpenAmount[4]; // PC009AE8A0
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7C4")
int NISCopCarDriverVisible; // PC009B0920
#pragma bss_seg(pop)
// PC00737470..00737480; PS2 SetNISCopCarDoorOpenAmount__F15CarRenderDoorIDf.
void SetNISCopCarDoorOpenAmount(CarRenderDoorID door,float amount) { NISCopCarDoorOpenAmount[door]=amount; }
// PC00737480..0073748A; PS2 SetNISCopCarDriverVisible__Fi.
void SetNISCopCarDriverVisible(int visible) { NISCopCarDriverVisible=visible; }

// FrontEndRenderingCar uses its original Car.hpp declaration.
#pragma data_seg(push, ".data$928")
#pragma bss_seg(push, ".bss$W46")
bTList<FrontEndRenderingCar> FrontEndRenderingCarList; // PC009B27EC
#pragma bss_seg(pop)
#pragma data_seg(pop)
void eWaitUntilRenderingDone();

namespace {
void SetFrontEndCarMatrixIdentity(bMatrix4& matrix)
{
    matrix.v0.x=1.0f;matrix.v0.y=0.0f;matrix.v0.z=0.0f;matrix.v0.w=0.0f;
    matrix.v1.x=0.0f;matrix.v1.y=1.0f;matrix.v1.z=0.0f;matrix.v1.w=0.0f;
    matrix.v2.x=0.0f;matrix.v2.y=0.0f;matrix.v2.z=1.0f;matrix.v2.w=0.0f;
    matrix.v3.x=0.0f;matrix.v3.y=0.0f;matrix.v3.z=0.0f;matrix.v3.w=1.0f;
}
}

FrontEndRenderingCar::FrontEndRenderingCar(RideInfo* ride,int view)
    : RenderInfo(0)
{
    static_assert(sizeof(FrontEndRenderingCar)==0x590,"Frontend rendering car fields");
    static_assert(offsetof(FrontEndRenderingCar,RenderInfo)==0x318,"Frontend render information member");
    static_assert(offsetof(FrontEndRenderingCar,BodyMatrix)==0x330,"Frontend body matrix member");
    static_assert(offsetof(FrontEndRenderingCar,OverrideModel)==0x570,"Frontend override model member");
    ReInit(ride);
    ViewID=view;
    Position.x=0.0f;Position.y=0.0f;Position.z=0.0f;
    SetFrontEndCarMatrixIdentity(BodyMatrix);
    for(unsigned idx=0;idx<sizeof(TireMatrices)/sizeof(TireMatrices[0]);++idx) SetFrontEndCarMatrixIdentity(TireMatrices[idx]);
    for(unsigned idx=0;idx<sizeof(BrakeMatrices)/sizeof(BrakeMatrices[0]);++idx) SetFrontEndCarMatrixIdentity(BrakeMatrices[idx]);
    OverrideModel=0;
    Visible=1;nPasses=1;Reflection=0;LightsOn=0;CopLightsOn=0;
    FrontEndRenderingCarList.AddTail(this);
}

void FrontEndRenderingCar::ReInit(RideInfo* ride)
{
    if(RenderInfo)
    {
        delete RenderInfo;
        RenderInfo=0;
    }
    if(!ride) return;
    mRideInfo=*ride;
    static_assert(sizeof(CarRenderInfo)==0x17E0,"Car rendering information fields");
    void* memory=::operator new[](sizeof(CarRenderInfo));
    if(!memory) { RenderInfo=0;return; }
    try { RenderInfo=::new(memory) CarRenderInfo(&mRideInfo); }
    catch(...) { ::operator delete[](memory);throw; }
}

FrontEndRenderingCar::~FrontEndRenderingCar()
{
    eWaitUntilRenderingDone();
    if(RenderInfo)
    {
        delete RenderInfo;
        RenderInfo=0;
    }
    if(OverrideModel)
    {
        OverrideModel->~eModel();
        bFree(CarPartModelPool,OverrideModel);
        OverrideModel=0;
    }
    Remove();
}

#pragma bss_seg(push, ".bss$7C5")
int ForceBrakelightsOn; // PC009B0930
#pragma bss_seg(pop)
int ForceHeadlightsOn;
#pragma bss_seg(push, ".bss$7C6")
int ForceReverselightsOn;
#pragma bss_seg(pop)
// Original PS2 globals01805294..018052DC, native009B0978..84/903548/4C.
#pragma bss_seg(push, ".bss$7C7")
bool gTWEAKER_NISLightEnabled;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$929")
float gTWEAKER_NISLightIntensity=1.0f;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7C8")
float gTWEAKER_NISLightPosX;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7C9")
float gTWEAKER_NISLightPosY;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CA")
float gTWEAKER_NISLightPosZ;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$930")
int Lightslot=3;
#pragma data_seg(pop)
extern eShaperLightRig ShaperLightsCharacters,ShaperLightsCharactersBackup;

// Original CarRender.cpp globals01802AC8..01802B70/01803BD8. Values are PC
// data, including the platform-specific colour40CCCCCC rather than PS280CCCCCC.
#pragma data_seg(push, ".data$931")
float hOffX=13.0f;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7CB")
float hOffY;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$934")
float hRad1x=10.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$935")
float hRad2x=10.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$936")
float hRad1y=4.900000095367432f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$937")
float hRad2y=4.900000095367432f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$939")
float hRad0x=10.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$940")
float hRad3x=10.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$941")
float hRad0y=4.900000095367432f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$942")
float hRad3y=4.900000095367432f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$943")
unsigned int hcL=0x40CCCCCCu;
#pragma data_seg(pop)

// PC00738180..007382FC; own PS2 RenderTextureHeadlights01803BFC.
void CarRenderInfo::RenderTextureHeadlights(eView* view,bMatrix4* localToWorld,unsigned int)
{
    bMatrix4* matrix=static_cast<bMatrix4*>(AllocateFrameMemory(64));
    PcCopyMatrix4(matrix,localToWorld);
    const long double up=(static_cast<float>(matrix->v1.z)+matrix->v0.z)*0.0f+matrix->v2.z;
    if(up<0.7070000171661377f) return;
    ePoly poly;
    TextureInfo* texture=GetTextureInfo(bStringHash("2PLAYERHEADLIGHT1"),1,0);
    poly.Vertices[0].x=hOffX-hRad0x;
    poly.Vertices[0].y=hOffY-hRad0y;
    poly.Vertices[1].x=hRad1x+hOffX;
    poly.Vertices[1].y=hOffY-hRad1y;
    poly.Vertices[0].z=poly.Vertices[1].z=0.0f;
    poly.Vertices[3].x=hOffX-hRad3x;
    poly.Vertices[3].y=hRad3y+hOffY;
    poly.Vertices[2].z=poly.Vertices[3].z=0.0f;
    poly.Vertices[2].x=hRad2x+hOffX;
    poly.Vertices[2].y=hRad2y+hOffY;
    for(int i=0;i<4;++i) std::memcpy(poly.Colours[i],&hcL,sizeof(hcL));
    view->Render(&poly,texture,matrix,0,0.0f);
}

#pragma bss_seg(push, ".bss$7CC")
float enX;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$944")
float enY=1.0f;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7CD")
float enZ;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CE")
float FaceCos;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$945")
unsigned int TireFaceIt=1;
#pragma data_seg(pop)

// PC00738440..007384F9; own PS2 TireFace01807274.
float TireFace(bMatrix4* matrix,eView* view)
{
    if(!TireFaceIt) return 1.0f;
    const bVector3 direction=*view->pCamera->GetDirection();
    bMatrix4 basis;
    PcCopyMatrix4(&basis,matrix);
    bVector3 normal;
    normal.x=enX;normal.y=enY;normal.z=enZ;
    basis.v3.x=0.0f;basis.v3.y=0.0f;basis.v3.z=0.0f;basis.v3.w=1.0f;
    eMulVector(&normal,&basis,&normal);
    return static_cast<float>((static_cast<float>(direction.z)*normal.z+static_cast<float>(normal.y)*direction.y)+static_cast<float>(normal.x)*direction.x);
}

// PC00742950..00743389; own PS2 RenderFlaresOnCar01805300.
#pragma inline_depth(0)
void CarRenderInfo::RenderFlaresOnCar(eView* view,const bVector3* position,const bMatrix4* body_matrix,
    int force_light_state,int reflexion,int renderFlareFlags)
{
    const float time=Sim::GetTime()+CarTimebaseStart;
    bMatrix4* matrix=static_cast<bMatrix4*>(AllocateFrameMemory(64));
    if(!matrix) return;
    PcCopyMatrix4(matrix,body_matrix);
    matrix->v3.x=position->x;matrix->v3.y=position->y;matrix->v3.z=position->z;matrix->v3.w=1.0f;
    if(reflexion) RenderTextureHeadlights(view,matrix,0);
    if(pCarTypeInfo&&pCarTypeInfo->UsageType==CAR_USAGE_TYPE_COP&&(mOnLights&0x1000)) ++view->NumCopsCherry;
    int pixels=view->GetPixelSize(position,mRadius);
    if(eGetCurrentViewMode()==3) pixels=static_cast<int>(static_cast<float>(pixels)*0.699999988079071f);
    if(pixels<view->PixelMinSize) return;
    if(!view->GetVisibleState(&AABBMin,&AABBMax,matrix)) return;
    RideInfo* ride=pRideInfo;
    const bool traffic=CarTypeInfoArray[ride->Type].UsageType==CAR_USAGE_TYPE_TRAFFIC;
    float headLeft=INIS::Exists()?0.0f:1.0f,headRight=headLeft;
    float brakeLeft=0.5f,brakeRight=0.5f,brakeCentre=0.0f,reverseLeft=0.0f,reverseRight=0.0f;
    float red=0.0f,blue=0.0f,white=0.0f;
    bool flashing=false;
    if(ForceHeadlightsOn) force_light_state|=1;
    if(ForceBrakelightsOn) force_light_state|=2;
    if(ForceReverselightsOn) force_light_state|=4;
    if(force_light_state&1) { headLeft+=1.0f;headRight+=1.0f; }
    else if(force_light_state&8) headLeft=headRight=0.0f;
    if(force_light_state&2) { brakeLeft=brakeRight=1.5f;brakeCentre=1.0f; }
    if(mOnLights&1) headLeft=1.0f;
    if(mBrokenLights&1) headLeft=0.0f;
    if(mOnLights&2) headRight=1.0f;
    if(mBrokenLights&2) headRight=0.0f;
    if(mOnLights&0x40) reverseLeft=1.0f;
    if(mBrokenLights&0x40) reverseLeft=0.0f;
    if(mOnLights&0x40) reverseRight=1.0f;
    if(mBrokenLights&0x40) reverseRight=0.0f;
    if(mOnLights&8) brakeLeft+=16.0f;
    if(mBrokenLights&8) brakeLeft=0.0f;
    if(mOnLights&0x10) brakeRight+=16.0f;
    if(mBrokenLights&0x10) brakeRight=0.0f;
    if(mOnLights&0x20) brakeCentre=16.5f;
    if(mBrokenLights&0x20) brakeCentre=0.0f;
    if(mOnLights&0x40) reverseLeft+=16.0f;
    if(mBrokenLights&0x40) reverseLeft=0.0f;
    if(mOnLights&0x80) reverseRight+=16.0f;
    if(mBrokenLights&0x80) reverseRight=0.0f;
    if(mOnLights&0x1000) red=cpr;
    if(mOnLights&0x2000) blue=cpb;
    if(mOnLights&0x4000) { white=cpw;flashing=true; }
    if(mBrokenLights&0x1000) red=0.0f;
    if(mBrokenLights&0x2000) blue=0.0f;
    if(mBrokenLights&0x4000) white=0.0f;
    CarPart* preview=ride?ride->GetPreviewPart():0;
    (void)preview;
    const float headFlicker=coplightflicker(time,0);
    int flareIndex=0;
    for(eLightFlare* flare=LightFlareList.GetHead();flare!=LightFlareList.EndOfList();flare=flare->GetNext()) {
        float size=1.0f;
        if(traffic&&flare->Type==1) flare->Type=2;
        if((renderFlareFlags&2)&&flare->Type!=1) continue;
        if(renderFlareFlags&1) {
            if(static_cast<signed char>(flare->Type)<5||static_cast<signed char>(flare->Type)>12) continue;
            size=10.0f;
        }
        // These are inlined copies of coplightflicker2. Their first sine is
        // stored before squaring; their amplitude has no intermediate float store.
        struct Pulse { static float sample(float time,float phase) {
            copLightPulseCounter=(copLightPulseCounter+1)%copModulo;
            const float first=bSin(static_cast<float>((static_cast<float>(6.2831854820251465f)/CopLightAmplitudePeriod)*time+1.5707963705062866f));
            const float gate=bSin(static_cast<float>((static_cast<float>(6.2831854820251465f)/CopLightPulsePeriod)*time+phase+1.5707963705062866f));
            return gate>0.20000000298023224f?static_cast<float>(first)*first:0.0f;
        } };
        float intensity=0.0f;
        bool selected=true;
        switch(flare->NameHash) {
        case 0x31A66786: intensity=brakeLeft;break;
        case 0xBF700A79: intensity=brakeRight;break;
        case 0xA2A2FC7C: intensity=brakeCentre;break;
        case 0x7A5B2F25: intensity=reverseLeft;break;
        case 0x7ADF7EF8: intensity=reverseRight;break;
        case 0x9DB90133: intensity=flashing?headFlicker*headLeft:headLeft;break;
        case 0xD09091C6: intensity=flashing?static_cast<float>((1.0f-headFlicker)*headRight):headRight;break;
        case 0x1E4150B4: red=static_cast<float>(Pulse::sample(time,copoffsetr)*red);intensity=red;break;
        case 0x41489594: intensity=static_cast<float>(Pulse::sample(time,copoffsetr)*red);break;
        case 0x6A52A241: intensity=static_cast<float>(Pulse::sample(time,copoffsetb)*blue);break;
        case 0xE662C161: blue=static_cast<float>(Pulse::sample(time,copoffsetb)*blue);intensity=blue;break;
        case 0xB4348DBA: {
            copLightPulseCounter=(copLightPulseCounter+1)%copModulo;
            const float first=bSin(static_cast<float>((static_cast<float>(6.2831854820251465f)/CopLightAmplitudePeriod)*time+1.5707963705062866f));
            const float flicker=coplightflicker(time,flareIndex);
            intensity=bSin(static_cast<float>(static_cast<float>(first)*first*flicker*white*copWhitemul));
            break;
        }
        case 0x28CD78F5: intensity=1.0f;break;
        default: selected=false;break;
        }
        if(selected&&(flare->NameHash==0x28CD78F5||intensity>0.0f)) {
            if(intensity>1.0f) intensity=1.0f;
            if(!reflexion) eRenderLightFlare(view,flare,matrix,intensity,REF_NONE,
                (renderFlareFlags&1)?FLARE_ENV:FLARE_NORM,0.0f,0,size);
            else eRenderLightFlare(view,flare,matrix,intensity,REF_TOPO,FLARE_REFLECT,mCar_elevation,0,1.0f);
        }
        ++flareIndex;
    }
    if(view->ID!=EVIEW_PLAYER1||reflexion) return;
    bVector3 lightPosition;
    lightPosition.x=gTWEAKER_NISLightPosX+position->x;
    lightPosition.y=gTWEAKER_NISLightPosY+position->y;
    lightPosition.z=gTWEAKER_NISLightPosZ+position->z;
    const bVector3* selectedPosition=gTWEAKER_NISLightEnabled?&lightPosition:position;
    const float scale=gTWEAKER_NISLightEnabled?gTWEAKER_NISLightIntensity:1.0f;
    if(!(red>0.0f)&&!(blue>0.0f)) RestoreShaperRig(&ShaperLightsCharacters,Lightslot,&ShaperLightsCharactersBackup);
    else if(red>0.0f) AddQuickDynamicLight(&ShaperLightsCharacters,Lightslot,0.800000011920929f,0.20000000298023224f,0.0f,
        scale*red,const_cast<bVector3*>(selectedPosition));
    else if(blue>0.0f) AddQuickDynamicLight(&ShaperLightsCharacters,Lightslot,0.20000000298023224f,0.20000000298023224f,0.800000011920929f,
        scale*blue,const_cast<bVector3*>(selectedPosition));
}
#pragma inline_depth()

// PC00737AD0..00737B53; PS2 LookupWheelPosition__20FrontEndRenderingCarUiP8bVector4.
#pragma inline_depth(0)
bool FrontEndRenderingCar::LookupWheelPosition(unsigned int index,bVector4* position)
{
    if (!RenderInfo || !position) return false;
    UMath::Vector4 offset;
    RenderInfo->GetAttributes().TireOffsets(offset,index);
    position->x=offset.x;position->y=offset.y;position->z=offset.z;position->w=offset.w;
    position->z+=RenderInfo->GetAttributes().FECompressions(index/2);
    position->w=1.0f;
    return true;
}
#pragma inline_depth()

// PC00737B60..00737BB1; PS2 LookupWheelRadius__20FrontEndRenderingCarUiRf.
bool FrontEndRenderingCar::LookupWheelRadius(unsigned int index,float& radius)
{
    if (RenderInfo) {
        UMath::Vector4 offset;
        RenderInfo->GetAttributes().TireOffsets(offset,index);
        radius=offset.w;
        return true;
    }
    return false;
}

void CarRenderInfo::SetPlayerDamage(const DamageZone::Info& damageInfo)
{
    if (mDamageInfoCache.Value==damageInfo.Value) return;
    mDamageInfoCache=damageInfo;
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_FRONT)>0,46,46);
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_REAR)>0,49,49);
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_LFRONT)>0,47,47);
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_RFRONT)>0,48,48);
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_LREAR)>0,50,50);
    SetCarDamageState(damageInfo.Get(DamageZone::DZ_RREAR)>0,51,51);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_FRONT)>=2,static_cast<CarReplacementTexID>(13),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_REAR)>=2,static_cast<CarReplacementTexID>(14),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_LFRONT)>=2,static_cast<CarReplacementTexID>(15),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_LREAR)>=2,static_cast<CarReplacementTexID>(16),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_RFRONT)>=2,static_cast<CarReplacementTexID>(17),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_RREAR)>=2,static_cast<CarReplacementTexID>(18),bStringHash("WINDOW_FRONT"),0x0A155545);
    SetCarGlassDamageState(damageInfo.Get(DamageZone::DZ_REAR)>=2,static_cast<CarReplacementTexID>(19),bStringHash("REAR_DEFROSTER"),0x0A155545);
}
void CarRenderInfo::SetDamageInfo(const DamageZone::Info& damageInfo)
{
    if (damageInfo.Value!=mDamageZoneInfo.Value)
    {
        mDamageZoneInfo=damageInfo;
        if (mDamageBehaviour)
        {
            if (mDamageZoneInfo.Value==0) mDamageBehaviour->Reset();
            else mDamageBehaviour->DamageVehicle(mDamageZoneInfo);
        }
    }
    if (!mDamageBehaviour) SetPlayerDamage(damageInfo);
}


void CarEmitterPosition::operator delete(void* ptr)
{
    bFree(CarEmitterPositionSlotPool,ptr);
}


void CarRenderInfo::Init()
{
    if (mDamageBehaviour) mDamageBehaviour->Init();
    mDamageInfoCache.Value=0;
}


void CarRenderInfo::Refresh()
{
    SpoilerPositionMarker=static_cast<ePositionMarker*>(gDefragFixer.Fix(SpoilerPositionMarker));
    SpoilerPositionMarker2=static_cast<ePositionMarker*>(gDefragFixer.Fix(SpoilerPositionMarker2));
    RoofScoopPositionMarker=static_cast<ePositionMarker*>(gDefragFixer.Fix(RoofScoopPositionMarker));
    for (int fxpos=0;fxpos<28;++fxpos) {
        for (CarEmitterPosition* empos=EmitterPositionList[fxpos].GetHead();
             empos!=EmitterPositionList[fxpos].EndOfList();empos=empos->GetNext()) {
            if (empos->PositionMarker)
                empos->PositionMarker=static_cast<ePositionMarker*>(gDefragFixer.Fix(empos->PositionMarker));
        }
    }
}


int CarRenderInfo::GetEmitterPositions(bSList<CarEmitterPosition>& markers_out,const unsigned int* position_name_hashes,int num_pos_name_hashes)
{
    if (!pCarTypeInfo) return 0;
    int count=0;
    for (int slot_model_index=0;slot_model_index<76;++slot_model_index) {
        eModel* model=mCarPartModels[slot_model_index][0][mMinLodLevel].GetModel();
        if (!model) continue;
        for (ePositionMarker* position_marker=model->GetPostionMarker(static_cast<ePositionMarker*>(0));
             position_marker;position_marker=model->GetPostionMarker(position_marker)) {
            for (int i=0;i<num_pos_name_hashes;++i) {
                if (position_marker->NameHash!=position_name_hashes[i]) continue;
                ++count;
                markers_out.AddTail(new CarEmitterPosition(position_marker));
            }
        }
    }
    return count;
}


void CarRenderInfo::GetLightPositions(bSList<CarEmitterPosition>& pos,unsigned int position)
{
    if (!pCarTypeInfo) return;
    for (int slot_model_index=0;slot_model_index<76;++slot_model_index) {
        eModel* model=mCarPartModels[slot_model_index][0][mMinLodLevel].GetModel();
        if (!model) continue;
        for (ePositionMarker* position_marker=model->GetPostionMarker(static_cast<ePositionMarker*>(0));
             position_marker;position_marker=model->GetPostionMarker(position_marker)) {
            if (position_marker->NameHash!=position) continue;
            model->GetPivotPosition();
            const float pX=position_marker->Matrix.v3.x;
            const float pY=position_marker->Matrix.v3.y;
            const float pZ=position_marker->Matrix.v3.z;
            pos.AddTail(new CarEmitterPosition(pX,pY,pZ));
        }
    }
}


void CarRenderInfo::RenderPart(eView* view,CarPartModel* carPart,bMatrix4* local_to_world,eDynamicLightContext* light_context,unsigned int flags)
{
    if (!carPart) return;
    if ((carPart->mModel & ~3u)==0)
        view->Render(&StandardDebugModel,local_to_world,light_context,flags,0);
    else
        view->Render(reinterpret_cast<eModel*>(carPart->mModel & ~3u),local_to_world,light_context,flags,0);
}


int IsAnyFrontEndCars()
{
    return !FrontEndRenderingCarList.IsEmpty();
}


void SetFeCarRenderFlagsGlob(int draw_solid,int draw_alpha,int draw_shadows)
{
    for (FrontEndRenderingCar* fecar=FrontEndRenderingCarList.GetHead();
         fecar!=FrontEndRenderingCarList.EndOfList();fecar=fecar->GetNext()) {
        CarRenderInfo* info=fecar->RenderInfo;
        if (info && fecar->Visible) info->SetCarRenderFlags(draw_solid,draw_alpha,draw_shadows);
    }
}


void RefreshAllFrontEndCarRenderInfos(CarType type)
{
    for (FrontEndRenderingCar* fecar=FrontEndRenderingCarList.GetHead();
         fecar!=FrontEndRenderingCarList.EndOfList();fecar=fecar->GetNext()) {
        if (static_cast<int>(type)!=-1 && fecar->GetCarType()!=type) continue;
        if (fecar->GetRenderInfo()) fecar->GetRenderInfo()->Refresh();
    }
}


void CarRenderInfo::UpdateCarReplacementTextures()
{
    std::memcpy(CarbonReplacementTextureTable,MasterReplacementTextureTable,sizeof(CarbonReplacementTextureTable));
    CarbonReplacementTextureTable[0].SetNewNameHash(bStringHash("CARBONFIBRE"));
    CarbonReplacementTextureTable[1].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    CarbonReplacementTextureTable[2].SetNewNameHash(mUsedTextureInfos.ReplaceGlobalHash);
    CarbonReplacementTextureTable[3].SetNewNameHash(bStringHash("CARBONFIBRE"));
    CarbonReplacementTextureTable[4].SetNewNameHash(bStringHash("CARBONFIBRE"));
}


void CarRenderInfo::UpdateLightStateTextures()
{
    {
        const unsigned int left_light_state_hash=mUsedTextureInfos.ReplaceHeadlightHash[1];
        const unsigned int left_light_glass_state_hash=mUsedTextureInfos.ReplaceHeadlightGlassHash[1];
        MasterReplacementTextureTable[27].SetNewNameHash(left_light_state_hash);
        MasterReplacementTextureTable[28].SetNewNameHash(left_light_state_hash);
        MasterReplacementTextureTable[32].SetNewNameHash(left_light_glass_state_hash);
        MasterReplacementTextureTable[33].SetNewNameHash(left_light_glass_state_hash);
        MasterReplacementTextureTable[37].SetNewNameHash(left_light_state_hash);
        MasterReplacementTextureTable[38].SetNewNameHash(left_light_state_hash);
        MasterReplacementTextureTable[42].SetNewNameHash(left_light_glass_state_hash);
        MasterReplacementTextureTable[43].SetNewNameHash(left_light_glass_state_hash);
        CarbonReplacementTextureTable[27].SetNewNameHash(left_light_state_hash);
        CarbonReplacementTextureTable[28].SetNewNameHash(left_light_state_hash);
        CarbonReplacementTextureTable[32].SetNewNameHash(left_light_glass_state_hash);
        CarbonReplacementTextureTable[33].SetNewNameHash(left_light_glass_state_hash);
        CarbonReplacementTextureTable[37].SetNewNameHash(left_light_state_hash);
        CarbonReplacementTextureTable[38].SetNewNameHash(left_light_state_hash);
        CarbonReplacementTextureTable[42].SetNewNameHash(left_light_glass_state_hash);
        CarbonReplacementTextureTable[43].SetNewNameHash(left_light_glass_state_hash);
    }
    int left_light_state=!(mBrokenLights&8) && (mOnLights&8);
    int right_light_state=!(mBrokenLights&16) && (mOnLights&16);
    int centre_light_state=!(mBrokenLights&32) && (mOnLights&32);
    if (ForceBrakelightsOn) left_light_state=right_light_state=1;
    const unsigned int left_light_state_hash=mUsedTextureInfos.ReplaceBrakelightHash[left_light_state];
    const unsigned int left_light_glass_state_hash=mUsedTextureInfos.ReplaceBrakelightGlassHash[left_light_state];
    const unsigned int right_light_state_hash=mUsedTextureInfos.ReplaceBrakelightHash[right_light_state];
    const unsigned int centre_light_state_hash=mUsedTextureInfos.ReplaceBrakelightHash[centre_light_state];
    const unsigned int right_light_glass_state_hash=mUsedTextureInfos.ReplaceBrakelightGlassHash[right_light_state];
    const unsigned int centre_light_glass_state_hash=mUsedTextureInfos.ReplaceBrakelightGlassHash[centre_light_state];
    MasterReplacementTextureTable[29].SetNewNameHash(left_light_state_hash);
    MasterReplacementTextureTable[30].SetNewNameHash(right_light_state_hash);
    MasterReplacementTextureTable[31].SetNewNameHash(centre_light_state_hash);
    MasterReplacementTextureTable[34].SetNewNameHash(left_light_glass_state_hash);
    MasterReplacementTextureTable[35].SetNewNameHash(right_light_glass_state_hash);
    MasterReplacementTextureTable[36].SetNewNameHash(centre_light_glass_state_hash);
    MasterReplacementTextureTable[39].SetNewNameHash(left_light_state_hash);
    MasterReplacementTextureTable[40].SetNewNameHash(right_light_state_hash);
    MasterReplacementTextureTable[41].SetNewNameHash(centre_light_state_hash);
    MasterReplacementTextureTable[44].SetNewNameHash(left_light_glass_state_hash);
    MasterReplacementTextureTable[45].SetNewNameHash(right_light_glass_state_hash);
    MasterReplacementTextureTable[46].SetNewNameHash(centre_light_glass_state_hash);
}

#include "../ecstasy/eEnvMap.hpp"
#include "../camera/CameraMover.hpp"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IRigidBody.h"

#pragma bss_seg(push, ".bss$7CF")
bVector3 EnvMapEyeOffset; //009B0AA0; original raw FDR30 017F2EB0.
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$946")
bVector3 environmentMapPositionOffset(0.0f, 0.0f, 0.949999988079071f, 0.0f); //009053B0
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7CG")
unsigned int environmentPositionInitializationFlags; //009B37A0, compiler local-static guard.
#pragma bss_seg(pop)

// PC00756060..007561BC; original own CarRender.cpp procedure01821F20.
#pragma optimize("y", off)
void UpdateEnvironmentMapCameras()
{
    bVector3* car_world_position=0;
    eView* view=&eViews[1];
    if (view->GetCameraMover())
    {
        CameraAnchor* anchor=view->GetCameraMover()->GetAnchor();
        if (anchor)
            car_world_position=anchor->GetGeometryPosition();
        else
        {
            static bVector3 sCarWorldPosition; //009B3790; original local static.
            if (!(environmentPositionInitializationFlags&1))
                environmentPositionInitializationFlags|=1;
            const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
            if (players.size() && players.front())
            {
                const IRigidBody* player_rigid_body=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
                if (player_rigid_body)
                {
                    const UMath::Vector3& position=player_rigid_body->GetPosition();
                    sCarWorldPosition.x=position.z;
                    sCarWorldPosition.y=-position.x;
                    sCarWorldPosition.z=position.y;
                    PcSubtractVector3Snapshot(&sCarWorldPosition,&sCarWorldPosition,
                        &environmentMapPositionOffset);
                    car_world_position=&sCarWorldPosition;
                }
            }
        }
    }
    if (!car_world_position && !FrontEndRenderingCarList.IsEmpty())
        car_world_position=&FrontEndRenderingCarList.GetHead()->Position;
    if (car_world_position)
    {
        bVector3 envmap_position;
        bVector3 camera_eye_position;
        const bVector3* position=view->pCamera->GetPosition();
        envmap_position.x=environmentMapPositionOffset.x+car_world_position->x;
        envmap_position.y=environmentMapPositionOffset.y+car_world_position->y;
        envmap_position.z=environmentMapPositionOffset.z+car_world_position->z;
        camera_eye_position.x=position->x+EnvMapEyeOffset.x;
        camera_eye_position.y=position->y+EnvMapEyeOffset.y;
        camera_eye_position.z=position->z+EnvMapEyeOffset.z;
        eGetEnvMap()->UpdateCameras(&camera_eye_position,&envmap_position);
    }
}
#pragma optimize("", on)

#pragma data_seg(push, ".data$947")
int DrawCars=1; //Native00903320; original int32 global017F2D9C.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$954")
bVector3 frontEndReflectionPositionOffset(0.0f, 0.0f, -0.3499999940395355f, 0.0f);
#pragma data_seg(pop)

// Native00750980..00750AFE; original own source scope01823888.
void RenderFrontEndCars(eView* view,int reflection)
{
    if (!DrawCars) return;
    if (reflection && FEManager::Get()->GetGarageType()==GARAGETYPE_CAR_LOT) return;
    eGetCurrentViewMode();
    for (FrontEndRenderingCar* fecar=FrontEndRenderingCarList.GetHead();
         fecar!=FrontEndRenderingCarList.EndOfList();fecar=fecar->GetNext())
    {
        CarRenderInfo* info=fecar->RenderInfo;
        if (!info || !fecar->Visible) continue;
        const CARPART_LOD car_lod=info->GetMinLodLevel();
        bMatrix4 cbm;
        PcCopyMatrix4(&cbm,&fecar->BodyMatrix);
        bVector3 cpos;
        cpos.x=fecar->Position.x;
        cpos.y=fecar->Position.y;
        cpos.z=fecar->Position.z;
        int render_flags=0;
        if (reflection)
        {
            const long double x=static_cast<float>(cpos.x)+frontEndReflectionPositionOffset.x;
            const long double y=static_cast<float>(cpos.y)+frontEndReflectionPositionOffset.y;
            cpos.z=frontEndReflectionPositionOffset.z+cpos.z;
            cbm.v2.x=-cbm.v2.x;
            cbm.v2.y=-cbm.v2.y;
            cbm.v2.z=-cbm.v2.z;
            const float reflectionOffset=static_cast<const Attrib::Gen::ecar::_LayoutStruct*>(
                info->GetAttributes().mLayoutPtr)->ReflectionOffset;
            const long double scaledX=static_cast<float>(cbm.v2.x)*reflectionOffset;
            const float scaledY=static_cast<float>(static_cast<float>(cbm.v2.y)*reflectionOffset);
            const float scaledZ=static_cast<float>(static_cast<float>(cbm.v2.z)*reflectionOffset);
            cpos.x=static_cast<float>(x+scaledX);
            cpos.y=static_cast<float>(y+scaledY);
            cpos.z+=scaledZ;
            render_flags=1;
        }
        info->Render(view,&cpos,&cbm,fecar->TireMatrices,fecar->BrakeMatrices,
            fecar->TireMatrices,render_flags,0,reflection,1.0f,car_lod,car_lod);
    }
}


// Original named mutable renderer data; native values are from speed.exe.
// These fields are storage,0 new author bodies.
#pragma data_seg(push, ".data$955")
int DrawCarShadow=1; //PC903328, own PS2 variable017F2DB4.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$956")
bool AlphaWritesEnabled=true; //PC903310, own017F2D60.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$957")
float WheelPivotTranslationAmount=0.5f; //PC903314, own017F2D78.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$958")
CARPART_LOD ForceCarLOD=static_cast<CARPART_LOD>(-1); //PC903384, own017F2E8C.
#pragma data_seg(pop)
#pragma data_seg(push, ".data$959")
CARPART_LOD ForceTireLOD=static_cast<CARPART_LOD>(-1); //PC903388, own017F2E98.
#pragma data_seg(pop)
// Original spellings are not established for these three observed cells.
#pragma data_seg(push, ".data$960")
int CarDetailPixelFlagsEnabled=1; //PC8F9334.
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7CH")
int CarDynamicLightsDisabled; //PC9B0940.
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CI")
float TireFacingLodThreshold; //PC9B0994.
#pragma bss_seg(pop)

#include "WCollisionMgr.h"
#include "../../../pc/src/ecstasy/GraphicsTimeOfDay.hpp"
#pragma bss_seg(push, ".bss$7CJ")
float pcPlaneOriginX;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CK")
float pcPlaneOriginY;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CL")
float pcPlaneOriginZ;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CM")
float pcPlaneAxisX;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CN")
float pcPlaneAxisY;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CO")
float pcPlaneAxisZ;
#pragma bss_seg(pop)
// Native mutable shadow cells; original identifiers have not been established.
#pragma bss_seg(push, ".bss$7CP")
float AmbientShadowGroundHeightDifference;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7CQ")
float AmbientShadowHeightFade;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$961")
float HelicopterAmbientShadowScale=0.4300000071525574f;
#pragma data_seg(pop)
bool PcWithinReferencePlaneSlab(const bVector3&);
bool exBeginStrip(TextureInfo*,int,bMatrix4*);
bool FinishCurrentStripSubmission(eView*);
void exAddVertex(const bVector3&);
void exAddColour(unsigned int);
void exAddUV(float,float);
void PcNormalizeUMathVector3(const UMath::Vector3&,UMath::Vector3&);

void CarRenderInfo::DrawAmbientShadow(eView* view,const bVector3* position,float,
    bMatrix4* localWorld,bMatrix4* inverse,bMatrix4* biased_identity)
{
    pcPlaneOriginX=position->x;
    pcPlaneOriginY=position->y;
    pcPlaneOriginZ=position->z;
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
    {
        const UMath::Vector3 pt={-position->y,position->z,position->x};
        mWorldPos.FindClosestFace(mWCollider,pt,false);
        if (mWorldPos.OnValidFace())
        {
            mCar_elevation=mWorldPos.HeightAtPoint(pt);
            AmbientShadowGroundHeightDifference=position->z-mCar_elevation;
        }
    }
    AmbientShadowHeightFade=0.0f;
    if (AmbientShadowGroundHeightDifference>0.0f && AmbientShadowGroundHeightDifference<8.0f)
        AmbientShadowHeightFade=AmbientShadowGroundHeightDifference*0.125f;
    else if (AmbientShadowGroundHeightDifference>8.0f)
        AmbientShadowHeightFade=1.0f;

    const bool inFE=TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND;
    const float scaleW=pRideInfo->Type==4?HelicopterAmbientShadowScale:1.0f;
    const float minX=static_cast<float>(static_cast<long double>(AABBMin.x)*scaleW*1.05f);
    const float minY=static_cast<float>(static_cast<long double>(AABBMin.y)*scaleW*1.05f);
    const float maxX=static_cast<float>(static_cast<long double>(AABBMax.x)*scaleW*1.05f);
    const float maxY=static_cast<float>(static_cast<long double>(AABBMax.y)*scaleW*1.05f);
    const TimeOfDaySunState& sun=GetTimeOfDaySunState(pcTimeOfDayState);
    const bVector3 SunCarVector(sun.position.x, sun.position.y, sun.position.z, 0.0f);
    const float SunScale=(1.0f-sun.direction.z)*0.5f;
    bVector3 sunpos_in_car_space;
    bMulMatrix(&sunpos_in_car_space,inverse,&SunCarVector);
    PcNormalizeVector3(&sunpos_in_car_space,&sunpos_in_car_space);
    const long double sunAdjX=-static_cast<long double>(sunpos_in_car_space.x)*SunScale;
    const float sunAdjY=-sunpos_in_car_space.y*SunScale;
    const float step=1.0f/3.0f;
    const float sunDX=static_cast<float>(std::fabs(sunAdjX*step));
    const float sunDY=std::fabs(sunAdjY*step);
    const float sunStartX=static_cast<float>(minX+(sunAdjX>0.0L?0.0L:sunAdjX));
    const float sunStartY=minY+(sunAdjY>0.0f?0.0f:sunAdjY);
    const float dx=static_cast<float>((static_cast<long double>(maxX)-minX)*step);
    const float dy=static_cast<float>((static_cast<long double>(maxY)-minY)*step);

    __declspec(align(16)) bVector3 p[16];
    bVector2 uv[16];
    int bad_points[4]={};
    float pt=0.0f,y=sunStartY;
    for (int row=0;row<4;++row)
    {
        float ps=0.0f,x=sunStartX;
        for (int column=0;column<4;++column)
        {
            const int index=row*4+column;
            { const bVector3 initial(x, y, 0.0f, 0.0f); p[index]=initial; }
            { const bVector2 initial(ps, pt); uv[index]=initial; }
            eMulVector(&p[index],localWorld,&p[index]);
            x=static_cast<float>(static_cast<long double>(x)+sunDX+dx);
            ps+=step;
        }
        y=static_cast<float>(static_cast<long double>(y)+sunDY+dy);
        pt+=step;
    }
    if (inFE)
    {
        for (int idx=0;idx<16;++idx) p[idx].z=0.0f;
    }
    else if (mWCollider)
    {
        const UMath::Vector3 centre={-position->y,position->z,position->x};
        mWorldPos.SetTolerance(1.25f);
        mWorldPos.FindClosestFace(mWCollider,centre,false);
        if (mWorldPos.OnValidFace())
        {
            UMath::Vector3 normal={0.0f,1.0f,0.0f};
            mWorldPos.UNormal(&normal);
            PcNormalizeUMathVector3(normal,normal);
            pcPlaneAxisX=normal.z;
            pcPlaneAxisY=-normal.x;
            pcPlaneAxisZ=normal.y;
        }
        else
        {
            pcPlaneAxisX=pcPlaneAxisY=0.0f;
            pcPlaneAxisZ=1.0f;
        }
        bVector3 sCenter(0.0f, 0.0f, 0.0f, 0.0f);
        eMulVector(&sCenter,localWorld,&sCenter);
        sCenter.z+=0.02f;
        mWorldPos.SetTolerance(1.25f);
        bool same=true;
        for (int index=0;index<16;++index)
        {
            bVector3& sPoint=p[index];
            const UMath::Vector3 sample={-sPoint.y,sPoint.z,sPoint.x};
            mWorldPos.FindClosestFace(mWCollider,sample,same);
            const bool valid=mWorldPos.OnValidFace();
            sPoint.z=mWorldPos.HeightAtPoint(sample)+0.02f;
            same=valid && PcWithinReferencePlaneSlab(sPoint);
            if (!same)
            {
                if (pRideInfo->Type==4)
                {
                    ++bad_points[index/4];
                    sPoint.z=-100.0f;
                }
                else sPoint.z=sCenter.z=mCar_elevation;
            }
        }
    }

    const float shadow_alpha_min=inFE?110.0f:50.0f;
    const float shadow_alpha_max=110.0f;
    const long double shadow_alpha_scale=std::fabs(localWorld->v2.z)*(1.0L-AmbientShadowHeightFade);
    int shadow_alpha=static_cast<int>(2.0L*(shadow_alpha_min+
        (shadow_alpha_max-shadow_alpha_min)*shadow_alpha_scale));
    if (shadow_alpha<0) shadow_alpha=0;
    if (shadow_alpha>254) shadow_alpha=254;
    const unsigned int shadow_colour=(static_cast<unsigned int>(shadow_alpha)<<24)|0x808080u;
    TextureInfo* texture=ShadowTexture;
    if (!texture || !shadow_alpha) return;

    int cursor=0;
    for (int row=0;row<3;++row)
    {
        if (bad_points[row]+bad_points[row+1]>=4)
            cursor+=4;
        else if (exBeginStrip(texture,8,biased_identity))
        {
            for (int column=0;column<4;++column,++cursor)
            {
                exAddVertex(p[cursor]);
                exAddColour(shadow_colour);
                exAddUV(uv[cursor].x,uv[cursor].y);
                exAddVertex(p[cursor+4]);
                exAddColour(shadow_colour);
                exAddUV(uv[cursor+4].x,uv[cursor+4].y);
            }
            FinishCurrentStripSubmission(view);
        }
    }
}

extern int elDisable;
extern eShaperLightRig ShaperLightsCarsInGame,ShaperLightsSafehouse,ShaperLightsCShop,
    ShaperLightsBackRoom,ShaperLightsCarLot,ShaperLightsQRace;
extern bMatrix4 environmentLightingMatrix;
bMatrix4* PcAllocateSceneryMatrices(int);
int elSetupLights(eDynamicLightContext*,eShaperLightRig*,bVector3*,bMatrix4*,bMatrix4*,eView*);
int elCloneLightContext(eDynamicLightContext*,bMatrix4*,bMatrix4*,bVector4*,eView*,eDynamicLightContext*);
static_assert(sizeof(eDynamicLightContext)==304,"PC light context stride");

#pragma inline_depth(0)
bool CarRenderInfo::Render(eView* view,const bVector3* position,const bMatrix4* body_matrix,
    bMatrix4* tire_matrices,bMatrix4* brake_matrices,bMatrix4*,unsigned int extra_render_flags,
    int,int reflexion,float shadow_scale,CARPART_LOD,CARPART_LOD)
{
    __declspec(align(16)) bVector3 pos(position->x, position->y, position->z, 0.0f);
    if (pCarTypeInfo && pCarTypeInfo->UsageType==CAR_USAGE_TYPE_COP)
        ++view->NumCopsTotal;
    int pixels=view->GetPixelSize(&pos,mRadius);
    if (view->ID==15) pixels=eViews[EVIEW_PLAYER1].GetPixelSize(&pos,mRadius);
    if (eGetCurrentViewMode()==EVIEWMODE_TWOH &&
        TheGameFlowManager.GetState()!=GAMEFLOW_STATE_IN_FRONTEND)
        pixels=static_cast<int>(static_cast<float>(pixels)*0.7f);
    if (pixels<view->PixelMinSize && view->ID!=15 && view->ID!=16) return false;
    if (!DrawCars) return true;

    Camera* camera=view->pCamera;
    const bool is_traffic_car=pCarTypeInfo && pCarTypeInfo->UsageType==CAR_USAGE_TYPE_TRAFFIC;
    eDynamicLightContext* light_context=static_cast<eDynamicLightContext*>(
        AllocateFrameMemory(sizeof(eDynamicLightContext)));
    bMatrix4* local_world=PcAllocateSceneryMatrices(1);
    bMatrix4* cpy_local_world=PcAllocateSceneryMatrices(1);
    bMatrix4* biased_local_world=PcAllocateSceneryMatrices(1);
    bMatrix4* biased_identity=PcAllocateSceneryMatrices(1);
    if (!light_context || !local_world || !biased_local_world || !biased_identity) return false;
    PcCopyMatrix4(local_world,body_matrix);
    eMulMatrix(local_world,&CarScaleMatrix,local_world);
    { const bVector4 row = {pos.x,pos.y,pos.z,1.0f}; local_world->v3 = row; }
    if (!view->GetVisibleState(&AABBMin,&AABBMax,local_world)) return false;

    const bVector3* camera_position=camera->GetPosition();
    __declspec(align(16)) bVector4 eye={camera_position->x,camera_position->y,camera_position->z,1.0f};
    const bool inFE=TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND;
    if (CarDynamicLightsDisabled) elDisable=1;
    PcCopyMatrix4(cpy_local_world,body_matrix);
    { const bVector4 row = {pos.x,pos.y,pos.z,1.0f}; cpy_local_world->v3 = row; }
    __declspec(align(16)) eDynamicLightContext base_light_context;
    elResetLightContext(&base_light_context);
    eShaperLightRig* shaper_lights;
    switch (FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE: shaper_lights=&ShaperLightsSafehouse; break;
    case GARAGETYPE_CUSTOMIZATION_SHOP: shaper_lights=&ShaperLightsCShop; break;
    case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM: shaper_lights=&ShaperLightsBackRoom; break;
    case GARAGETYPE_CAR_LOT: shaper_lights=&ShaperLightsCarLot; break;
    default: shaper_lights=&ShaperLightsQRace; break;
    }
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
        shaper_lights=&ShaperLightsCarsInGame;
    elSetupLights(&base_light_context,shaper_lights,&pos,0,&environmentLightingMatrix,view);
    elCloneLightContext(light_context,cpy_local_world,&environmentLightingMatrix,&eye,view,&base_light_context);
    CarFrame=eFrameCounter;
    if (CarDynamicLightsDisabled) elDisable=0;
    UpdateLightStateTextures();

    const unsigned int disable_env_flag=(!CarDetailPixelFlagsEnabled || static_cast<float>(pixels)<18.0f)?1u:0u;
    const unsigned int disable_env_flag_tires=disable_env_flag;
    static const float bodyPixels[]={120.0f,25.0f,20.0f,10.0f,0.0f};
    static const float trafficPixels[]={80.0f,40.0f,20.0f,10.0f,0.0f};
    if (is_traffic_car) extra_render_flags=0x80000u;
    const float* thresholds=(is_traffic_car || mMinLodLevel==2)?trafficPixels:bodyPixels;
    int bodyLodIx=0,tireLodIx=0;
    while (pixels<thresholds[bodyLodIx])
    {
        ++bodyLodIx;
        ++tireLodIx;
    }
    int car_body_lod=mMinLodLevel+bodyLodIx;
    int car_tire_lod=mMinLodLevel+tireLodIx;
    if (car_body_lod>=mMaxLodLevel) car_body_lod=mMaxLodLevel;
    if (car_tire_lod>=mMaxLodLevel) car_tire_lod=mMaxLodLevel;
    if (ForceCarLOD!=-1)
    {
        car_body_lod=ForceCarLOD<mMinLodLevel?mMinLodLevel:ForceCarLOD;
        if (car_body_lod>mMaxLodLevel) car_body_lod=mMaxLodLevel;
    }
    if (ForceTireLOD!=-1)
    {
        car_tire_lod=ForceTireLOD<mMinLodLevel?mMinLodLevel:ForceTireLOD;
        if (car_tire_lod>mMaxLodLevel) car_tire_lod=mMaxLodLevel;
    }
    if (car_body_lod==-1 && car_tire_lod==-1) return false;
    if (pRideInfo && CarTypeInfoArray[pRideInfo->Type].UsageType!=CAR_USAGE_TYPE_RACING)
    {
        extra_render_flags|=0x800u;
        if (INIS::Exists()) extra_render_flags|=0x80000u;
    }
    __declspec(align(16)) bMatrix4 inverse;
    bInvertMatrix(&inverse,local_world);
    __declspec(align(16)) bVector3 camera_eye_in_car_space;
    bMulMatrix(&camera_eye_in_car_space,&inverse,camera_position);
    const bVector3 translation(local_world->v3.x, local_world->v3.y, local_world->v3.z, 0.0f);
    const float distance=PcDistanceVector3(camera_position,&translation);
    if (!is_traffic_car && distance<4.0f && view->ID==EVIEW_PLAYER1 && !INIS::Exists())
    {
        camera_eye_in_car_space.z+=0.5f;
        if (bBoundingBoxIsInside(&AABBMin,&AABBMax,&camera_eye_in_car_space,0.0f)) return false;
        camera_eye_in_car_space.z-=0.5f;
    }
    if (mFlashing && mFlashInterval>0.0f) return true;

    PcCopyMatrix4(biased_local_world,local_world);
    PcCopyBasisAndPositionMatrix4(biased_identity,&eMathIdentityMatrix,&pos);
    if (INIS::Exists()) INIS::Get()->IsPlaying();
    if (!reflexion)
    {
        biased_local_world->v3.z+=0.01f;
        const float bias=static_cast<float>((static_cast<float>(distance)-0.1f)/distance);
        if (inFE) view->BiasMatrixForZSorting(biased_local_world,bias);
        view->BiasMatrixForZSorting(biased_identity,bias);
        __declspec(align(16)) bMatrix4 pre_translate;
        PcIdentityMatrix4(&pre_translate);
        { const bVector4 row = {-pos.x,-pos.y,-pos.z,1.0f}; pre_translate.v3 = row; }
        eMulMatrix(biased_identity,&pre_translate,biased_identity);
    }
    const unsigned short tangR=static_cast<unsigned short>(mSteeringR>0x8000?-mSteeringR:mSteeringR);
    const unsigned short tangL=static_cast<unsigned short>(mSteeringL>0x8000?-mSteeringL:mSteeringL);
    TheCarPartCuller.CullParts(&camera_eye_in_car_space,tangR>tangL?mSteeringR:mSteeringL);
    if (DrawCarShadow && !reflexion && view->ID==EVIEW_PLAYER1)
        DrawAmbientShadow(view,&pos,shadow_scale,local_world,&inverse,biased_identity);

    const unsigned int body_render_flags=TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING &&
        view->ID!=EVIEW_PLAYER1_RVM?0x8000u:0u;
    if (mDamageBehaviour)
    {
        if ((view->ID==EVIEW_PLAYER1 || view->ID==EVIEW_PLAYER2) && WorldTimeElapsed>0.0f)
            mDamageBehaviour->Update(biased_local_world);
        else mDamageBehaviour->Pose(biased_local_world);
    }
    if (pCarTypeInfo && pCarTypeInfo->UsageType==CAR_USAGE_TYPE_COP)
        ++view->NumCopsInView;

    eLightMaterial* light_material_carskin=LightMaterial_CarSkin;
    eLightMaterial* light_material_spoiler=LightMaterial_Spoiler?LightMaterial_Spoiler:light_material_carskin;
    eLightMaterial* light_material_roof=LightMaterial_Roof?LightMaterial_Roof:light_material_carskin;
    eLightMaterial* light_material_tint=LightMaterial_WindowTint;
    const unsigned int combined_flags=body_render_flags|extra_render_flags|disable_env_flag;
    for (int model_number=0;model_number<76;++model_number)
    {
        bMatrix4* finalmat=static_cast<bMatrix4*>(AllocateFrameMemory(sizeof(bMatrix4)));
        if (!finalmat) continue;
        *finalmat=*biased_local_world;
        CarPartModel* m=&mCarPartModels[model_number][0][car_body_lod];
        eModel* model=reinterpret_cast<eModel*>(m->mModel & ~3u);
        if (!model || (m->mModel & 1u)) continue;
        switch (model_number)
        {
        case 24: case 34: case 44: case 62: case 66: case 67: case 68: case 69:
            continue;
        case 33: case 42:
            if (!reflexion)
            {
                model->ReplaceLightMaterial(0xD6D6080Au,LightMaterial_CarSkin);
                view->Render(model,biased_local_world,light_context,combined_flags,0);
            }
            continue;
        }
        int draw_part=pRideInfo->IsPartEnabled(model_number);
        if (!AlphaWritesEnabled && (model_number==1 || (model_number>=17 && model_number<=20) ||
            (model_number>=25 && model_number<=27) || (model_number>=35 && model_number<=37)))
            continue;

        eLightMaterial* model_light_material=light_material_carskin;
        switch (model_number)
        {
        case 13: case 14: case 21: case 22:
            if (pRideInfo->Type==0x33)
            {
                const CarRenderDoorID door_index=model_number==21?CRD_LeftFront:
                    model_number==13?CRD_RightFront:model_number==14?CRD_RightRear:CRD_LeftRear;
                const float amount=NISCopCarDoorOpenAmount[door_index];
                bMatrix4& open=NISCopCarDoorOpenMarkers[door_index];
                bMatrix4& closed=NISCopCarDoorClosedMarkers[door_index];
                if (amount==0.0f) eMulMatrix(finalmat,&closed,biased_local_world);
                else if (amount==1.0f) eMulMatrix(finalmat,&open,biased_local_world);
                else
                {
                    bQuaternion open_quaternion,closed_quaternion,blend_quaternion;
                    bMatrixToQuaternion(open_quaternion,open);
                    bMatrixToQuaternion(closed_quaternion,closed);
                    closed_quaternion.Slerp(blend_quaternion,open_quaternion,amount);
                    bVector4 blend_translation=open.v3;
                    PcScaleVector4Snapshot(&blend_translation,&blend_translation,amount);
                    PcScaleAddVector4(&blend_translation,&blend_translation,&closed.v3,1.0f-amount);
                    __declspec(align(16)) bMatrix4 blend_matrix;
                    blend_quaternion.GetMatrix(&blend_matrix);
                    blend_matrix.v3=blend_translation;
                    eMulMatrix(finalmat,&blend_matrix,biased_local_world);
                }
            }
            break;
        case 43:
            draw_part&=1;
            if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) draw_part=0;
            draw_part&=pRideInfo->Type==0x33?NISCopCarDriverVisible:NISRaceDriverVisible;
            break;
        default:
            if (model_number==63 && CarbonHood) model_light_material=LightMaterial_Carbon;
            draw_part&=1;
            break;
        }
        if (!draw_part) continue;
        reinterpret_cast<eModel*>(m->mModel & ~3u)->ReplaceLightMaterial(0xD6D6080Au,model_light_material);
        reinterpret_cast<eModel*>(m->mModel & ~3u)->ReplaceLightMaterial(0x471A1DCAu,light_material_tint);
        if (mDamageBehaviour && model_number!=43)
        {
            if (model_number>23) continue;
            *finalmat=*mDamageBehaviour->GetPartMatrix(model_number);
            if (mDamageBehaviour->IsPartHidden(model_number)) continue;
        }
        RenderPart(view,m,finalmat,light_context,combined_flags);
    }

    if (car_body_lod<=pRideInfo->GetMaxLicenseLodLevel() || reflexion)
    {
        __declspec(align(16)) bMatrix4 local_rot;
        PcIdentityMatrix4(&local_rot);
        eRotateY(&local_rot,&local_rot,0x4000);
        bSList<CarEmitterPosition>& markers=EmitterPositionList[CARFXPOS_LICENSE_PLATE_REAR];
        for (CarEmitterPosition* emitter_position=markers.GetHead();
            emitter_position!=markers.EndOfList();emitter_position=emitter_position->GetNext())
        {
            ePositionMarker* marker=emitter_position->PositionMarker;
            bMatrix4* part_local_world=PcAllocateSceneryMatrices(1);
            if (!part_local_world) continue;
            eMulMatrix(part_local_world,&local_rot,&marker->Matrix);
            eMulMatrix(part_local_world,part_local_world,biased_local_world);
            if (eModel* model=reinterpret_cast<eModel*>(mCarPartModels[69][0][mMinLodLevel].mModel & ~3u))
                view->Render(model,part_local_world,light_context,combined_flags,0);
        }
    }
    if (car_body_lod<=pRideInfo->GetMaxSpoilerLodLevel())
    {
        if (bMatrix4* spoiler_local_world=PcAllocateSceneryMatrices(1))
        {
            CarPart* part_spoiler=pRideInfo->GetInstalledPart(44);
            if (part_spoiler && part_spoiler->GetAppliedAttributeIParam(bStringHash("USEMARKER2"),0)
                && SpoilerPositionMarker2)
                SpoilerPositionMarker=SpoilerPositionMarker2;
            if (eModel* model=reinterpret_cast<eModel*>(mCarPartModels[44][0][car_body_lod].mModel & ~3u))
            {
                if (SpoilerPositionMarker && part_spoiler && part_spoiler->GetUpgradeLevel()>=1)
                    eMulMatrix(spoiler_local_world,&SpoilerPositionMarker->Matrix,biased_local_world);
                else spoiler_local_world=biased_local_world;
                model->ReplaceLightMaterial(0xD6D6080Au,light_material_spoiler);
                view->Render(model,spoiler_local_world,light_context,extra_render_flags|disable_env_flag,0);
            }
        }
    }
    if (car_body_lod<=pRideInfo->GetMaxRoofScoopLodLevel())
    {
        if (bMatrix4* roof_local_world=PcAllocateSceneryMatrices(1))
        {
            if (RoofScoopPositionMarker)
                eMulMatrix(roof_local_world,&RoofScoopPositionMarker->Matrix,biased_local_world);
            else roof_local_world=biased_local_world;
            if (eModel* model=reinterpret_cast<eModel*>(mCarPartModels[62][0][car_body_lod].mModel & ~3u))
            {
                model->ReplaceLightMaterial(0xD6D6080Au,light_material_roof);
                view->Render(model,roof_local_world,light_context,combined_flags,0);
            }
        }
    }

    __declspec(align(16)) bMatrix4 trans_pivot[4],trans_axle[4],brake_trans_pivot[4];
    const float wheel_pivot_trans_amount=WheelPivotTranslationAmount;
    const float front_wheel_brake_marker=WheelBrakeMarkerY[0];
    const float rear_wheel_brake_marker=WheelBrakeMarkerY[1];
    unsigned short wheel_camber_angle_front=0,wheel_camber_angle_rear=0;
    float wheel_camber_push_down_front=0.0f,wheel_camber_push_down_rear=0.0f;
    if (car_body_lod<=1)
    {
        const Attrib::Gen::ecar::_LayoutStruct* layout=static_cast<const Attrib::Gen::ecar::_LayoutStruct*>(mAttributes.mLayoutPtr);
        const float camber_amount_front=layout->CamberFront;
        const float camber_amount_rear=layout->CamberRear;
        wheel_camber_angle_front=static_cast<unsigned short>(
            static_cast<int>(static_cast<float>(camber_amount_front)*458752.0f)/360);
        wheel_camber_angle_rear=static_cast<unsigned short>(
            static_cast<int>(static_cast<float>(camber_amount_rear)*458752.0f)/360);
        wheel_camber_push_down_front=static_cast<float>(camber_amount_front)*0.03f;
        wheel_camber_push_down_rear=static_cast<float>(camber_amount_rear)*0.03f;
    }
    for (int wheel=0;wheel<4;++wheel)
    {
        const float wheel_width_scale=WheelWidthScales[wheel];
        const float wheel_width=WheelWidths[wheel>=2];
        const float wheel_radius_scale=WheelRadiusScales[wheel];
        const float yrender_offset=WheelYRenderOffset[wheel];
        const float pivot_y=static_cast<float>(static_cast<float>(wheel_width_scale)*
            wheel_width*wheel_pivot_trans_amount);
        const float wheel_brake_marker_y=wheel<2?front_wheel_brake_marker:rear_wheel_brake_marker;
        PcIdentityMatrix4(&trans_pivot[wheel]);
        PcIdentityMatrix4(&trans_axle[wheel]);
        PcIdentityMatrix4(&brake_trans_pivot[wheel]);
        trans_pivot[wheel].v0.x=trans_pivot[wheel].v2.z=wheel_radius_scale;
        trans_pivot[wheel].v1.y=wheel_width_scale;
        trans_pivot[wheel].v3.y=-pivot_y;
        trans_axle[wheel].v3.y=-(yrender_offset<0.0f?pivot_y+yrender_offset:yrender_offset-pivot_y);
        if (wheel_brake_marker_y!=0.0f)
            brake_trans_pivot[wheel].v3.y=static_cast<float>(
                static_cast<float>(wheel_brake_marker_y)*wheel_width_scale-pivot_y);
        trans_axle[wheel].v3.z=static_cast<float>(0.0f-
            (wheel<2?wheel_camber_push_down_front:wheel_camber_push_down_rear));
        tire_matrices[wheel].v3.y=brake_matrices[wheel].v3.y=0.0f;
    }

    // Camber rotates the basis at the wheel centre. Both passes keep the
    // original translation, with its lateral component already zeroed.
    struct Camber { static bMatrix4* apply(unsigned short wheel_camber_angle_front,unsigned short wheel_camber_angle_rear,int wheel,bMatrix4* source,bMatrix4& result)
    {
        unsigned short angle=wheel<2?wheel_camber_angle_front:wheel_camber_angle_rear;
        if (!angle) return source;
        if (wheel==1 || wheel==2) angle=static_cast<unsigned short>(-angle);
        PcCopyMatrix4(&result,source);
        const bVector3 wheel_offset(result.v3.x, result.v3.y, result.v3.z, 0.0f);
        result.v3.x=0.0f;result.v3.y=0.0f;result.v3.z=0.0f;result.v3.w=1.0f;
        eRotateX(&result,&result,angle);
        result.v3.x=wheel_offset.x;
        result.v3.y=wheel_offset.y;
        result.v3.z=wheel_offset.z;
        return &result;
    } };
    bool tire_visible[4]={};
    eDynamicLightContext* tire_light_context=0;
    if (pRideInfo->Type!=4 && pRideInfo->IsPartEnabled(66) &&
        car_body_lod<=pRideInfo->GetMaxTireLodLevel())
    {
        bMatrix4* tire_local_world=PcAllocateSceneryMatrices(4);
        const float extra_rear_tire_offset=mAttributes.ExtraRearTireOffset();
        bMatrix4* extra_tire_local_world=extra_rear_tire_offset!=0.0f?
            PcAllocateSceneryMatrices(2):0;
        tire_light_context=static_cast<eDynamicLightContext*>(AllocateFrameMemory(4*sizeof(eDynamicLightContext)));
        if (tire_local_world && tire_light_context)
        {
            for (int wheel=0;wheel<4;++wheel)
                tire_visible[wheel]=TheCarPartCuller.IsPartVisible(
                    static_cast<eCullableCarParts>(CULLABLE_CAR_PART_TIRE_FL+wheel));
            int tire_lod=pRideInfo->GetMaxTireLodLevel();
            if (car_tire_lod<=tire_lod) tire_lod=car_tire_lod;
            CarPartModel* front_tire_models=&mCarPartModels[66][0][tire_lod];
            CarPartModel* rear_tire_models=&mCarPartModels[67][0][tire_lod];
            eLightMaterial* light_material_rim=LightMaterial_WheelRim;
            if (light_material_rim)
            {
                // The PC renderer addresses the front model in both passes.
                for (int axle=0;axle<2;++axle)
                {
                    front_tire_models->GetModel()->ReplaceLightMaterial(0x22719FA9u,light_material_rim);
                    front_tire_models->GetModel()->ReplaceLightMaterial(0xFD102A92u,light_material_rim);
                    front_tire_models->GetModel()->ReplaceLightMaterial(0x12049251u,light_material_rim);
                }
            }
            bMatrix4* left_tire_flip=mMirrorLeftWheels?&LeftTireMirrorMatrix:&LeftTireRotateZMatrix;
            const unsigned int extra_mirror_flag=mMirrorLeftWheels?0x40000u:0u;
            __declspec(align(16)) bMatrix4 wobbleMat;
            if (mWheelWobbleEnabled[0] || mWheelWobbleEnabled[1] ||
                mWheelWobbleEnabled[2] || mWheelWobbleEnabled[3])
            {
                PcIdentityMatrix4(&wobbleMat);
                eRotateX(&wobbleMat,&wobbleMat,0x4FA);
            }
            for (int wheel=0;wheel<4;++wheel)
            {
                if (!tire_visible[wheel]) continue;
                const bool left=wheel==0 || wheel==3;
                __declspec(align(16)) bMatrix4 tire_matrix_for_camber,tire;
                bMatrix4* starting_tire_matrix=Camber::apply(wheel_camber_angle_front,wheel_camber_angle_rear,wheel,&tire_matrices[wheel],tire_matrix_for_camber);
                if (left)
                {
                    eMulMatrix(&tire,&trans_pivot[wheel],left_tire_flip);
                    if (mWheelWobbleEnabled[wheel]) eMulMatrix(&tire,&tire,&wobbleMat);
                }
                else if (mWheelWobbleEnabled[wheel]) eMulMatrix(&tire,&trans_pivot[wheel],&wobbleMat);
                else tire=trans_pivot[wheel];
                eMulMatrix(&tire,&tire,starting_tire_matrix);
                eMulMatrix(&tire,&tire,&trans_axle[wheel]);
                eMulMatrix(&tire_local_world[wheel],&tire,biased_local_world);
                elCloneLightContext(&tire_light_context[wheel],&tire_local_world[wheel],
                    &environmentLightingMatrix,&eye,view,&base_light_context);
                CarPartModel* tmpM=wheel<2?front_tire_models:rear_tire_models;
                if (wheel>=2 && !inFE && !INIS::Exists() && tire_lod==mMinLodLevel &&
                    TireFace(&tire_local_world[wheel],view)<TireFacingLodThreshold &&
                    mMinLodLevel+1<=mMaxLodLevel)
                    tmpM=&mCarPartModels[67][0][mMinLodLevel+1];
                const unsigned int flags=body_render_flags|extra_render_flags|disable_env_flag_tires|
                    (left?extra_mirror_flag:0u);
                RenderPart(view,tmpM,&tire_local_world[wheel],&tire_light_context[wheel],flags);
                if (wheel>=2 && extra_tire_local_world)
                {
                    tire.v3.x+=extra_rear_tire_offset;
                    eMulMatrix(&extra_tire_local_world[wheel-2],&tire,biased_local_world);
                    RenderPart(view,tmpM,&extra_tire_local_world[wheel-2],&tire_light_context[wheel],flags);
                }
            }
        }
    }

    if (car_body_lod>pRideInfo->GetMaxBrakeLodLevel() ||
        !reinterpret_cast<eModel*>(mCarPartModels[24][0][mMinLodLevel].mModel & ~3u)) return true;
    bool brakes_visible[4];
    for (int wheel=0;wheel<4;++wheel)
        brakes_visible[wheel]=TheCarPartCuller.IsPartVisible(
            static_cast<eCullableCarParts>(CULLABLE_CAR_PART_BRAKE_FL+wheel));
    if (!brakes_visible[0] && !brakes_visible[1] && !brakes_visible[2] && !brakes_visible[3])
        return true;
    bMatrix4* brake_local_world=PcAllocateSceneryMatrices(4);
    eDynamicLightContext* brake_light_context=static_cast<eDynamicLightContext*>(
        AllocateFrameMemory(4*sizeof(eDynamicLightContext)));
    if (!brake_local_world || !brake_light_context) return true;

    eModel* front_brake_models=reinterpret_cast<eModel*>(mCarPartModels[24][0][car_body_lod].mModel & ~3u);
    eLightMaterial* light_material_caliper=LightMaterial_Caliper;
    if (front_brake_models && light_material_caliper)
    {
        front_brake_models->ReplaceLightMaterial(0xD6640DFFu,light_material_caliper);
        front_brake_models->ReplaceLightMaterial(0xA3186E2Bu,light_material_caliper);
    }
    eModel* rear_brake_models=reinterpret_cast<eModel*>(mCarPartModels[34][0][car_body_lod].mModel & ~3u);
    if (rear_brake_models && light_material_caliper)
    {
        rear_brake_models->ReplaceLightMaterial(0xD6640DFFu,light_material_caliper);
        rear_brake_models->ReplaceLightMaterial(0xA3186E2Bu,light_material_caliper);
    }
    __declspec(align(16)) bMatrix4 mirror;
    PcIdentityMatrix4(&mirror);
    mirror.v1.y=-1.0f;
    for (int wheel=0;wheel<4;++wheel)
    {
        if (!brakes_visible[wheel]) continue;
        const bool left=wheel==0 || wheel==3;
        __declspec(align(16)) bMatrix4 brake_matrix_for_camber,bm;
        bMatrix4* starting_brake_matrix=Camber::apply(wheel_camber_angle_front,wheel_camber_angle_rear,wheel,&brake_matrices[wheel],brake_matrix_for_camber);
        if (left)
        {
            eMulMatrix(&bm,&brake_trans_pivot[wheel],&mirror);
            eMulMatrix(&bm,&bm,starting_brake_matrix);
        }
        else eMulMatrix(&bm,&brake_trans_pivot[wheel],starting_brake_matrix);
        eMulMatrix(&bm,&bm,&trans_axle[wheel]);
        eMulMatrix(&brake_local_world[wheel],&bm,biased_local_world);
        eModel* model=wheel<2?front_brake_models:rear_brake_models;
        if (!model) continue;
        const bool reuse_light=tire_visible[wheel] && TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING;
        model->AttachReplacementTextureTable(left?BrakeLeftReplacementTextureTable:
            BrakeRightReplacementTextureTable,2,0);
        eDynamicLightContext* context;
        if (reuse_light) context=&tire_light_context[wheel];
        else
        {
            context=&brake_light_context[wheel];
            elCloneLightContext(context,&brake_local_world[wheel],&environmentLightingMatrix,
                &eye,view,&base_light_context);
        }
        view->Render(model,&brake_local_world[wheel],context,
            body_render_flags|extra_render_flags|(left?0x40000u:0u),0);
    }
    return true;
}
#pragma inline_depth()
