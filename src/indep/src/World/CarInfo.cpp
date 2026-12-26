#include "../Identifiers/CarRenderingFlags.hpp"
#include "../Identifiers/MediaLimits.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "../Identifiers/Resources.hpp"
#include "../Identifiers/Vehicles.hpp"
#include "CarInfo.hpp"
#include "CarLoader.hpp"
#include "../../bware/inc/bware.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eStreamingPack.hpp"
#include "../ecstasy/Texture.hpp"
#include <cstring>
#include "../generated/attribsys/classes/ecar.h"
#include "../misc/GameFlow.hpp"
#include "../../../pc/src/ecstasy/GraphicsResources.hpp"

#pragma data_seg(push, ".data$900")
#pragma bss_seg(push, ".bss$W45")
bTList<PresetCar> PresetCarList;
#pragma bss_seg(pop)
#pragma data_seg(pop)
unsigned int FEHashUpper(const char* text);

void RideInfo::Init(CarType type,CarRenderUsage usage,int has_dash,int can_be_vertex_damaged)
{
    Type=type;
    HasDash=static_cast<unsigned char>(has_dash);
    CanBeVertexDamaged=static_cast<unsigned char>(can_be_vertex_damaged);
    InstanceIndex=0;
    SkinType=0;
    mCompositeSkinHash=0;
    mMyCarLoaderHandle=0;
    mMyCarRenderUsage=usage;
    mSpecialLODBehavior=0;
    mMinLodLevel=static_cast<CARPART_LOD>(pcMaximumVideoSettingsWords[18]-pcVideoSettingsWords[18]);
    mMinTrafficDiffuseLodLevel=static_cast<CARPART_LOD>(static_cast<unsigned int>(mMinLodLevel)+1u);
    mMaxLodLevel=static_cast<CARPART_LOD>(4);
    mMinFELodLevel=static_cast<CARPART_LOD>(0);
    mMaxFELodLevel=static_cast<CARPART_LOD>(4);
    mMaxLicenseLodLevel=static_cast<CARPART_LOD>(1);
    mMinShadowLodLevel=static_cast<CARPART_LOD>(2);
    mMaxShadowLodLevel=static_cast<CARPART_LOD>(1);
    mMaxTireLodLevel=static_cast<CARPART_LOD>(3);
    mMaxBrakeLodLevel=static_cast<CARPART_LOD>(1);
    mMaxSpoilerLodLevel=static_cast<CARPART_LOD>(4);
    mMaxRoofScoopLodLevel=static_cast<CARPART_LOD>(4);
    mMinReflectionLodLevel=static_cast<CARPART_LOD>(2);
    if (usage==static_cast<CarRenderUsage>(6))
    {
        mMinLodLevel=static_cast<CARPART_LOD>(0);
        mMaxLodLevel=static_cast<CARPART_LOD>(0);
        mMaxTireLodLevel=static_cast<CARPART_LOD>(0);
        mSpecialLODBehavior=2;
    }
    std::memset(mPartsTable,0,sizeof(mPartsTable));
    std::memset(mPartsEnabled,1,sizeof(mPartsEnabled));
    PreviewPart=0;
}

int LoaderFEPresetCars(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_FRONTEND_PRESET_CARS)return 0;
    PresetCar* car=reinterpret_cast<PresetCar*>(chunk+1);
    const unsigned int count=static_cast<unsigned int>(chunk->Size)/sizeof(PresetCar);
    for(unsigned int i=0;i<count;++i)PresetCarList.AddTail(car+i);
    return 1;
}

int UnloaderFEPresetCars(bChunk* chunk)
{
    if (chunk->ID == WORLD_CHUNK_FRONTEND_PRESET_CARS) {
        while(PresetCarList.HeadNode.Next!=&PresetCarList.HeadNode)
            PresetCarList.HeadNode.Next->Remove();
        return 1;
    }
    return 0;
}

int GetNumPresetCars() { return PresetCarList.TraversebList(0); }

PresetCar* GetPresetCarAt(int index) { return static_cast<PresetCar*>(PresetCarList.GetNode(index)); }

PresetCar* FindFEPresetCar(unsigned int hash)
{
    for(bNode* listNode=PresetCarList.HeadNode.Next;listNode!=&PresetCarList.HeadNode;listNode=listNode->Next)
    {
        PresetCar* car=static_cast<PresetCar*>(listNode);
        if(hash==FEHashUpper(car->PresetName))return car;
    }
    return 0;
}

char* GetDriverTypeName(DriverTypeEnum driver_type)
{
    if(driver_type==DRIVER_TYPE_NONE) return const_cast<char*>("DRIVER_TYPE_NONE");
    if(driver_type==DRIVER_TYPE_PLAYER) return const_cast<char*>("DRIVER_TYPE_PLAYER");
    if(driver_type==DRIVER_TYPE_AI_RACER) return const_cast<char*>("DRIVER_TYPE_AI_RACER");
    if(driver_type==DRIVER_TYPE_TRAFFIC_CAR) return const_cast<char*>("DRIVER_TYPE_TRAFFIC_CAR");
    if(driver_type==DRIVER_TYPE_PARKED_CAR) return const_cast<char*>("DRIVER_TYPE_PARKED_CAR");
    if(driver_type==DRIVER_TYPE_COP) return const_cast<char*>("DRIVER_TYPE_COP");
    if(driver_type==DRIVER_TYPE_SUPER_COP) return const_cast<char*>("DRIVER_TYPE_SUPER_COP");
    return const_cast<char*>("DRIVER_TYPE_DUNNO(?)");
}

void RideInfo::SetUpgradePart(CAR_SLOT_ID car_slot_id,int upg_level)
{
    CarPart* part=FindPartWithLevel(Type,car_slot_id,upg_level);
    if(part)SetPart(static_cast<int>(car_slot_id),part,true);
}

#pragma inline_depth(0)
void RideInfo::SetRandomPaint()
{
    const int count=CarPartDB.NewGetNumCarParts(Type,76,0,-1);
    int number=static_cast<int>(bRandom(count))+1;
    CarPart* part=0;
    for(int i=0;i<number;++i)part=CarPartDB.NewGetCarPart(Type,76,0,part,-1);
    mPartsTable[76]=part;
    UpdatePartsEnabled();
    mPartsTable[77]=0;
    std::memset(mPartsEnabled,1,sizeof(mPartsEnabled));
    for(int slot=0;slot<139;++slot)
        if(slot==66)
        {
            const unsigned int caliper=bStringHash("CALIPER");
            const bool isCaliper=PreviewPart&&PreviewPart->PartID==76&&
                                 PreviewPart->GetBrandNameHash()==caliper;
            if(PreviewPart&&(PreviewPart->PartID==66||isCaliper))mPartsEnabled[66]=0;
        }
}
#pragma inline_depth()

const char* GetCarPartNameFromID(int part);
extern unsigned int* DefaultSlotTypeNameTable;
struct CarSlotTypeOverride
{
    unsigned int CarType,SlotId,LookupType[2];
};
extern CarSlotTypeOverride* SlotTypeOverrideTable;
extern int NumSlotTypeOverrides;

CARPART_ID GetCarPartFromSlot(CAR_SLOT_ID slot)
{
    return CarPartSlotMap[static_cast<int>(slot)];
}

#pragma optimize("s", on)
#pragma inline_depth(1)
int ConvertVinylGroupNumberToVinylType(int vinyl_group_number)
{
    switch(vinyl_group_number)
    {
    case 1:case 3:case 6:case 8:case 10:case 13:return 1;
    case 17:return 2;
    case 16:case 18:return 3;
    case 15:return 4;
    default:return 0;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

char GetCarPartLODChar(int car_part_lod)
{
    switch(car_part_lod)
    {
    case 0:return 'A';case 1:return 'B';case 2:return 'C';
    case 3:return 'D';case 4:return 'E';default:return '?';
    }
}

#pragma optimize("s", on)
#pragma inline_depth(1)
CarPartAttribute* CarPart::GetAttribute(unsigned int namehash,CarPartAttribute* prev_attribute)
{
    if(AttributeTableOffset==CAR_PART_NO_TABLE_OFFSET)return 0;
    CarPartAttributeTable* table=reinterpret_cast<CarPartAttributeTable*>(
        reinterpret_cast<short*>(MasterCarPartPack->AttributeTableTable)+AttributeTableOffset);
    int index=0;
    if(prev_attribute)
    {
        while(index<table->NumAttributes)
        {
            CarPartAttribute* attribute=MasterCarPartPack->AttributesTable+table->AttributeOffsetTable[index++];
            if(attribute==prev_attribute)break;
        }
        if(index==table->NumAttributes)return 0;
    }
    for(;index<table->NumAttributes;++index)
    {
        CarPartAttribute* attribute=MasterCarPartPack->AttributesTable+table->AttributeOffsetTable[index];
        if(!namehash||attribute->NameHash==namehash)return attribute;
    }
    return 0;
}
#pragma inline_depth()
#pragma optimize("", on)

CarPartAttribute* CarPart::GetNextAppliedAttribute(unsigned int namehash,CarPartAttribute* prev_attribute)
{
    return GetAttribute(namehash,prev_attribute);
}

unsigned int CarPartModelTable::GetModelNameHash(unsigned int base_namehash,int model_num,int lod)
{
    const char* modelName=ModelNames[model_num][lod];
    if(modelName==reinterpret_cast<const char*>(-1))return 0;
    if(!TemplatedNameHashes)return reinterpret_cast<unsigned int>(modelName);
    char lodSuffix[3]={'_',static_cast<char>('A'+lod),0};
    if(MiddleStringOffset!=CAR_PART_NO_MIDDLE_STRING)
        base_namehash=bStringHash(MasterCarPartPack->StringTable+4*MiddleStringOffset,static_cast<int>(base_namehash));
    return bStringHash(lodSuffix,static_cast<int>(bStringHash(modelName,static_cast<int>(base_namehash))));
}

const char* CarPart::GetName()
{
    return CarPartStringTable+4*NameOffset;
}

unsigned int CarPart::GetCarTypeNameHash()
{
    return CarPartTypeNameHashTable[CarTypeNameHashIndex];
}

unsigned char MapCarTypeNameHashToIndex(unsigned int namehash)
{
    for(unsigned int i=0;i<CarPartTypeNameHashTableSize;++i)
        if(CarPartTypeNameHashTable[i]==namehash)return static_cast<unsigned char>(i);
    return CAR_PART_INVALID_TYPE_INDEX;
}

unsigned int CarPartDatabase::GetCarTypeNameHash(CarType car_type)
{
    unsigned int hash=0;
    if (static_cast<int>(car_type)!=84) {
        CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(car_type);
        if(!info) return 0;
        hash=bStringHash(info->BaseModelName);
    }
    return hash;
}

CarType CarPartDatabase::GetCarType(unsigned int car_type_name_hash)
{
    for (int i=0; i<84; ++i)
    {
        const CarTypeInfo& info = CarTypeInfoArray[i];
        if (bStringHash(info.BaseModelName) == car_type_name_hash)
            return info.Type;
    }
    return static_cast<CarType>(84);
}

CarTypeInfo* GetCarTypeInfoFromHash(unsigned int car_type_hash)
{
    for(int i=0;i<84;++i)if(CarTypeInfoArray[i].CarTypeNameHash==car_type_hash)return CarTypeInfoArray+i;
    return 0;
}

int CarTypeInfo::GetNumAvailableSkins()
{
    return static_cast<int>(UsageType)==1?1:static_cast<signed char>(NumAvailableSkinNumbers);
}

int GetCarSlotAnim(CAR_SLOT_ID slot,int model_num)
{
    return static_cast<signed char>(CarSlotAnimHookupTable[static_cast<int>(slot)+model_num]);
}

int RideInfo::GetSpecialLODRangeForCarSlot(int slot_id,CARPART_LOD* special_minimum,CARPART_LOD* special_maximum,bool in_front_end)
{
    if(slot_id>=70&&slot_id<=75)
    {
        *special_minimum=static_cast<CARPART_LOD>(0);*special_maximum=static_cast<CARPART_LOD>(0);return 1;
    }
    if(slot_id!=28&&slot_id!=43)return 0;
    if(static_cast<int>(mMinLodLevel)!=0)
    {
        if(mSpecialLODBehavior==2)
        {
            *special_minimum=static_cast<CARPART_LOD>(0);*special_maximum=static_cast<CARPART_LOD>(0);return 1;
        }
        *special_minimum=static_cast<CARPART_LOD>(mSpecialLODBehavior==1?0:(in_front_end?1:2));
        *special_maximum=static_cast<CARPART_LOD>(slot_id==43?2:4);return 1;
    }
    if(slot_id!=43)return 0;
    *special_minimum=in_front_end?mMinFELodLevel:static_cast<CARPART_LOD>(0);
    *special_maximum=static_cast<CARPART_LOD>(2);return 1;
}

CarPart* RideInfo::GetPart(int car_slot_id) const
{
    return GetInstalledPart(car_slot_id);
}

unsigned char RideInfo::NumbersInstalled()
{
    return mPartsTable[105]||mPartsTable[113]||mPartsTable[106]||mPartsTable[114];
}

unsigned char RideInfo::VinylsInstalled()
{
    return mPartsTable[77]!=0;
}

void RideInfo::SetCompositeSkinNameHash(unsigned int namehash)
{
    mCompositeSkinHash=CarTypeInfoArray[static_cast<int>(Type)].Skinnable?namehash:0;
}

void RideInfo::SetCompositeWheelNameHash(unsigned int namehash)
{
    mCompositeWheelHash=namehash;
}

unsigned int RideInfo::GetCompositeSpinnerNameHash()
{
    return mCompositeSpinnerHash;
}

void RideInfo::SetCompositeSpinnerNameHash(unsigned int namehash)
{
    mCompositeSpinnerHash=namehash;
}

unsigned int RideInfo::GetDefaultCollisionVolumeNameHash()
{
    CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(Type);
    if (!info) return 0;
    return bStringHash("_CV",static_cast<int>(bStringHash(info->BaseModelName)));
}

int UsedCarTextureAddToTable(unsigned int* used_textures,int num_used_textures,int max_textures,unsigned int texture_name_hash)
{
    if(!texture_name_hash)return 0;
    for(int i=0;i<num_used_textures;++i)if(used_textures[i]==texture_name_hash)return 0;
    if(num_used_textures<max_textures){used_textures[num_used_textures]=texture_name_hash;return 1;}
    return num_used_textures;
}

void GetUsedCarTextureInfo(UsedCarTextureInfo* info,RideInfo* ride_info,int front_end_only)
{
    const char* baseName=CarTypeInfoArray[ride_info->Type].BaseModelName;
    std::memset(info,0,sizeof(*info));
    char name[64];
    bSPrintf(name,"%s_SKIN1",baseName);info->MappedSkinHash=bStringHash(name);
    bSPrintf(name,"%s_SKIN1B",baseName);info->MappedSkinBHash=bStringHash(name);
    info->MappedGlobalHash=bStringHash("GLOBAL_SKIN1");
    CarPart* wheel=ride_info->GetPart(66);
    if(wheel) {
        info->MappedWheelHash=bStringHash("_WHEEL",wheel->GetTextureNameHash());
        info->MappedSpinnerHash=wheel->GetAppliedAttributeUParam(bStringHash("SPINNER_TEXTURE"),0);
    }
    info->MappedSpoilerHash=bStringHash("SPOILER_SKIN1");
    info->MappedRoofScoopHash=bStringHash("ROOF_SKIN");
    if(ride_info->GetCompositeSkinNameHash()) {
        info->ReplaceSkinHash=ride_info->GetCompositeSkinNameHash();
        info->ReplaceWheelHash=ride_info->GetCompositeWheelNameHash();
        info->ReplaceSpinnerHash=ride_info->GetCompositeSpinnerNameHash();
        unsigned int skin=ride_info->GetCompositeSkinNameHash();
        if(!skin) { CarPart* paint=ride_info->GetPart(76);skin=paint ? paint->GetTextureNameHash() : 0; }
        info->ReplaceSpoilerHash=skin;
        skin=ride_info->GetCompositeSkinNameHash();
        if(!skin) { CarPart* paint=ride_info->GetPart(76);skin=paint ? paint->GetTextureNameHash() : 0; }
        info->ReplaceRoofScoopHash=skin;
    } else {
        info->ReplaceSkinHash=info->MappedSkinHash;
        info->ReplaceSpoilerHash=info->MappedSkinHash;
        info->ReplaceWheelHash=info->ReplaceSpinnerHash=0;
        info->ReplaceRoofScoopHash=info->MappedSkinHash;
    }
    info->ReplaceSkinBHash=0;
    info->ReplaceGlobalHash=info->ReplaceSkinHash;
    int count=0;
    if(ride_info->GetCompositeSkinNameHash()) count=UsedCarTextureAddToTable(info->TexturesToLoadPerm,0,87,ride_info->GetCompositeSkinNameHash());
    else {
        if(info->ReplaceSkinHash) count=UsedCarTextureAddToTable(info->TexturesToLoadPerm,0,87,info->ReplaceSkinHash);
        if(info->ReplaceSkinBHash) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceSkinBHash);
    }
    unsigned int texture=ride_info->GetCompositeWheelNameHash();
    if(texture || (texture=info->ReplaceWheelHash)!=0) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    texture=ride_info->GetCompositeSpinnerNameHash();
    if(texture || (texture=info->ReplaceSpinnerHash)!=0) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    const int temporary=GetTempCarSkinTextures(info->TexturesToLoadTemp,0,87,ride_info);
    bSPrintf(name,"%s_SKIN2",baseName);const unsigned int skin2=bStringHash(name);
    bSPrintf(name,"%s_SKIN3",baseName);const unsigned int skin3=bStringHash(name);
    bSPrintf(name,"%s_SKIN4",baseName);const unsigned int skin4=bStringHash(name);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin2);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin3);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin4);
    CarPart* headlight=ride_info->GetPart(64);
    CarPart* brakelight=ride_info->GetPart(65);
    bSPrintf(name,"%s_KIT00_HEADLIGHT",baseName);unsigned int headlightName=bStringHash(name);
    bSPrintf(name,"%s_KIT00_BRAKELIGHT",baseName);unsigned int brakelightName=bStringHash(name);
    if(headlight && headlight->GetTextureNameHash()) headlightName=headlight->GetTextureNameHash();
    if(brakelight && brakelight->GetTextureNameHash()) brakelightName=brakelight->GetTextureNameHash();
    info->MappedLightHash[0]=bStringHash("HEADLIGHT_LEFT");
    info->MappedLightHash[1]=bStringHash("HEADLIGHT_RIGHT");
    info->MappedLightHash[5]=bStringHash("HEADLIGHT_GLASS_LEFT");
    info->MappedLightHash[6]=bStringHash("HEADLIGHT_GLASS_RIGHT");
    info->MappedLightHash[2]=bStringHash("BRAKELIGHT_LEFT");
    info->MappedLightHash[3]=bStringHash("BRAKELIGHT_RIGHT");
    info->MappedLightHash[4]=bStringHash("BRAKELIGHT_CENTRE");
    info->MappedLightHash[7]=bStringHash("BRAKELIGHT_GLASS_LEFT");
    info->MappedLightHash[8]=bStringHash("BRAKELIGHT_GLASS_RIGHT");
    info->MappedLightHash[9]=bStringHash("BRAKELIGHT_GLASS_CENTRE");
    info->MappedLightHash[10]=0;
    const char* states[3]={"_OFF","_ON","_DAMAGE0"};
    const char* glassStates[3]={"_GLASS_OFF","_GLASS_ON","_GLASS_DAMAGE0"};
    for(int state=0;state<3;++state) info->ReplaceHeadlightHash[state]=bStringHash(states[state],headlightName);
    for(int state=0;state<3;++state) info->ReplaceHeadlightGlassHash[state]=bStringHash(glassStates[state],headlightName);
    for(int state=0;state<3;++state) info->ReplaceBrakelightHash[state]=bStringHash(states[state],brakelightName);
    for(int state=0;state<3;++state) info->ReplaceBrakelightGlassHash[state]=bStringHash(glassStates[state],brakelightName);
    for(int state=0;state<3;++state) info->ReplaceReverselightHash[state]=0;
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceHeadlightHash[0]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceHeadlightHash[1]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceHeadlightGlassHash[0]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceHeadlightGlassHash[1]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceBrakelightHash[0]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceBrakelightHash[1]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceBrakelightGlassHash[0]);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceBrakelightGlassHash[1]);
    const char* commonFormats[10]={"%s_MISC","%s_MISC_N","%s_INTERIOR","%s_INTERIOR_N","%s_BADGING","%s_BADGING_N","%s_DRIVER","%s_ENGINE","%s_BADGING_EU","%s_LICENSE_PLATE"};
    unsigned int common[10];
    for(int i=0;i<10;++i) { bSPrintf(name,commonFormats[i],baseName);common[i]=bStringHash(name); }
    info->MappedLicensePlateHash=common[9];info->MappedBadging=common[4];
    const int commonOrder[9]={0,1,2,3,6,7,4,5,8};
    for(int i=0;i<9;++i) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,common[commonOrder[i]]);
    const char* details[3]={"%s_SIDELIGHT","%s_DOOR_HANDLE","%s_LOGO"};
    for(int i=0;i<3;++i) {
        bSPrintf(name,details[i],baseName);texture=bStringHash(name);
        count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    }
    if(TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING)
        count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,bStringHash("AUDIO_SKIN"));
    bSPrintf(name,"%s_SHADOW%s",baseName,front_end_only ? "FE" : "IG");
    info->ShadowHash=bStringHash(name);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ShadowHash);
    bSPrintf(name,"%s_NEON",baseName);texture=bStringHash(name);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    bSPrintf(name,"%s_TIRE",baseName);info->MappedTireHash=bStringHash(name);
    bSPrintf(name,"%s_TIRE_N",baseName);const unsigned int tireNormal=bStringHash(name);
    bSPrintf(name,"%s_RIM",baseName);info->MappedRimHash=bStringHash(name);
    bSPrintf(name,"%s_RIM_BLUR",baseName);info->MappedRimBlurHash=bStringHash(name);
    bSPrintf(name,"%s_TREAD",baseName);const unsigned int tread=bStringHash(name);
    bSPrintf(name,"%s_TREAD_N",baseName);const unsigned int treadNormal=bStringHash(name);
    const unsigned int tireTextures[6]={info->MappedTireHash,info->MappedRimHash,info->MappedRimBlurHash,tireNormal,tread,treadNormal};
    for(int i=0;i<6;++i) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,tireTextures[i]);
    const unsigned int sizeHash=bStringHash("SIZE"),shapeHash=bStringHash("SHAPE");
    bStringHash("SMALL");bStringHash("MEDIUM");bStringHash("LARGE");
    const unsigned int squareHash=bStringHash("SQUARE"),rectHash=bStringHash("RECT"),wideHash=bStringHash("WIDE");
    for(int location=0;location<6;++location) {
        CarPart* panel=ride_info->GetPart(70+location);
        if(!panel || !panel->HasAppliedAttribute(sizeHash) || !panel->HasAppliedAttribute(shapeHash)) continue;
        const unsigned int shape=panel->GetAppliedAttributeIParam(shapeHash,0);
        for(int decal=0;decal<8;++decal) {
            CarPart* part=ride_info->GetPart(83+location*8+decal);
            if(!part) continue;
            texture=part->GetAppliedAttributeUParam(bStringHash("NAME"),0);
            if(shape==squareHash) texture=bStringHash("_SQUARE",texture);
            else if(shape==rectHash) texture=bStringHash("_RECT",texture);
            else if(shape==wideHash) texture=bStringHash("_WIDE",texture);
            count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
        }
    }
    info->NumTexturesToLoadPerm=count;
    info->NumTexturesToLoadTemp=temporary;
}

unsigned int GetCarResourceMemoryPoolNumber(bool allocationOption)
{
    return 3;
}

int CarInfo_GetMaxCompositingBufferSize()
{
    return CAR_COMPOSITING_BUFFER_BYTES;
}

unsigned int CarInfo_GetResourcePool(bool needs_compositing)
{
    if (needs_compositing) return static_cast<unsigned int>(TheCarLoader.GetMemoryPoolSize())-CAR_COMPOSITING_BUFFER_BYTES_UINT;
    return static_cast<unsigned int>(TheCarLoader.GetMemoryPoolSize());
}

#pragma inline_depth(0)
CarPartAttribute* CarPart::GetFirstAppliedAttribute(unsigned int namehash)
{
    return GetAttribute(namehash,0);
}
#pragma inline_depth()

#pragma inline_depth(0)
CarPartAttribute* CarPart::GetPrevAppliedAttribute(unsigned int namehash,CarPartAttribute* next_attribute)
{
    CarPartAttribute* previous=GetAttribute(namehash,0);
    for(CarPartAttribute* current=GetAttribute(namehash,previous);current!=next_attribute;
        current=GetAttribute(namehash,current))previous=current;
    return previous;
}
#pragma inline_depth()

#pragma inline_depth(0)
int CarPart::HasAppliedAttribute(unsigned int namehash)
{
    return GetAttribute(namehash,0)!=0;
}
#pragma inline_depth()

#pragma inline_depth(0)
float CarPart::GetAppliedAttributeFParam(unsigned int namehash,float default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.fParam:default_value;
}
#pragma inline_depth()

#pragma inline_depth(0)
int CarPart::GetAppliedAttributeIParam(unsigned int namehash,int default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.iParam:default_value;
}
#pragma inline_depth()

#pragma inline_depth(0)
unsigned int CarPart::GetAppliedAttributeUParam(unsigned int namehash,unsigned int default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.uParam:default_value;
}
#pragma inline_depth()

const char* CarPartDatabase::GetCarPartIDName(int car_part_id)
{
    return GetCarPartNameFromID(car_part_id);
}

int CarPartDatabase::GetPartIndex(unsigned int cartype_namehash,int car_part_id,unsigned int car_part_namehash)
{
    unsigned int index=~0u;
    for(bNode* listNode=CarPartPackList.HeadNode.Next;listNode!=&CarPartPackList.HeadNode;listNode=listNode->Next)
    {
        CarPartPack* car_part_pack=static_cast<CarPartPack*>(listNode);
        CarPart* const last_part=car_part_pack->PartsTable+car_part_pack->NumParts;
        for(CarPart* car_part=car_part_pack->PartsTable;car_part<last_part;++car_part)
        {
            ++index;
            if(cartype_namehash&&car_part->GetCarTypeNameHash()!=cartype_namehash)continue;
            if(car_part_id!=-1&&static_cast<signed char>(car_part->PartID)!=car_part_id)continue;
            if(!car_part_namehash || car_part->GetPartNameHash()==car_part_namehash) return index;
        }
    }
    return ~0u;
}

int CarPartDatabase::GetPartIndex(CarPart* car_part)
{
    unsigned int index=0;
    for(bNode* listNode=CarPartPackList.HeadNode.Next;listNode!=&CarPartPackList.HeadNode;listNode=listNode->Next)
    {
        CarPartPack* pack=static_cast<CarPartPack*>(listNode);
        int relative=(reinterpret_cast<int>(car_part)-reinterpret_cast<int>(pack->PartsTable))/14;
        if(relative>=0&&relative<static_cast<int>(pack->NumParts))return index+relative;
        index+=pack->NumParts;
    }
    return ~0u;
}

CarPart* CarPartDatabase::GetCarPartByIndex(int index)
{
    if(index>=0)
    for(bNode* listNode=CarPartPackList.HeadNode.Next;listNode!=&CarPartPackList.HeadNode;listNode=listNode->Next)
    {
        CarPartPack* pack=static_cast<CarPartPack*>(listNode);
        if(index<static_cast<int>(pack->NumParts))return pack->PartsTable+index;
        index-=pack->NumParts;
    }
    return 0;
}

CarPart* CarPartDatabase::NewGetCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,CarPart* prev_part,int upg_level)
{
    unsigned int* types=GetTypesFromSlot(static_cast<CAR_SLOT_ID>(car_slot_id),car_type);
    int partID=static_cast<int>(CarPartSlotMap[car_slot_id]);
    int firstType=0;
    if(prev_part)
    {
        for(;firstType<2;++firstType)if(prev_part->GetCarTypeNameHash()==types[firstType])break;
        if(firstType==2)return 0;
    }
    for(int typeIndex=firstType;typeIndex<2;++typeIndex)
    {
        if(!types[typeIndex])continue;
        for(bNode* listNode=CarPartPackList.HeadNode.Next;listNode!=&CarPartPackList.HeadNode;listNode=listNode->Next)
        {
            CarPartPack* pack=static_cast<CarPartPack*>(listNode);
            CarPart* end=pack->PartsTable+pack->NumParts;
            CarPart* current;
            if(prev_part&&typeIndex==firstType)
            {
                if(prev_part<pack->PartsTable||prev_part>=end)continue;
                current=prev_part+1;
            }
            else
            {
                unsigned char key=MapCarTypeNameHashToIndex(types[typeIndex]);
                current=static_cast<CarPart*>(ScanHashTableKey8(key,pack->PartsTable,pack->NumParts,7,14));
                if(!current)continue;
            }
            for(;current<end;++current)
            {
                if(static_cast<signed char>(current->PartID)!=partID||current->GetCarTypeNameHash()!=types[typeIndex])continue;
                unsigned int hash=(static_cast<unsigned int>(current->PartNameHashTop)<<16)|current->PartNameHashBot;
                if(car_part_namehash&&car_part_namehash!=hash)continue;
                if(static_cast<int>(current->GroupNumber_UpgradeLevel>>5)==upg_level||upg_level==-1)return current;
            }
        }
    }
    return 0;
}

CarPart* CarPartDatabase::NewGetFirstCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    return NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
}

CarPart* CarPartDatabase::NewGetNextCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    return NewGetCarPart(car_type,car_slot_id,car_part_namehash,car_part,upg_level);
}

CarPart* FindPartWithLevel(CarType car_type,CAR_SLOT_ID slot_id,int level)
{
    for(CarPart* part=CarPartDB.NewGetCarPart(car_type,slot_id,0,0,-1);part;
        part=CarPartDB.NewGetCarPart(car_type,slot_id,0,part,-1))
        if(static_cast<signed char>(part->GroupNumber_UpgradeLevel>>5)==level)return part;
    return 0;
}

void RideInfo::SetCompositeNameHash(int skin_number)
{
    if(skin_number>=1 && skin_number<=4) SkinType=1;
    else if(skin_number>=5 && skin_number<=12) SkinType=2;
    else SkinType=0;
    char name[64];
    bSPrintf(name,"DUMMY_SKIN%d",skin_number);
    SetCompositeSkinNameHash(bStringHash(name));
    bSPrintf(name,"DUMMY_WHEEL%d",skin_number);mCompositeWheelHash=bStringHash(name);
    bSPrintf(name,"DUMMY_SPINNER%d",skin_number);mCompositeSpinnerHash=bStringHash(name);
}

unsigned int RideInfo::GetCollisionVolumeNameHash()
{
    CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(Type);
    if(!info)return 0;
    unsigned int hash=bStringHash("_CV",static_cast<int>(bStringHash(info->BaseModelName)));
    CarPart* part=mPartsTable[23];
    if(part&&mPartsEnabled[23])return part->GetAppliedAttributeUParam(bStringHash("CV"),hash);
    return hash;
}

CarPartAttribute* CarPart::GetLastAppliedAttribute(unsigned int namehash)
{
    return GetPrevAppliedAttribute(namehash,0);
}

unsigned int CarPart::GetModelNameHash(int model_num,int lod)
{
    if(ModelNameHashTableOffset==RESOURCE_INDEX_NO_MODEL_NAME_TABLE)return 0;
    CarPartModelTable* table=MasterCarPartPack->ModelTable+ModelNameHashTableOffset;
    unsigned int hash=~0u;
    if(BaseModelNameHashSelector==1)hash=GetCarTypeNameHash();
    else if(BaseModelNameHashSelector!=0)hash=GetBrandNameHash();
    return table->GetModelNameHash(hash,model_num,lod);
}

#pragma optimize("y", off)
void CarPart::Print()
{
    GetCarTypeInfoFromHash(GetCarTypeNameHash());
    for(CarPartAttribute* attribute=GetNextAppliedAttribute(0,0);attribute;
        attribute=GetNextAppliedAttribute(0,attribute)){}
}
#pragma optimize("", on)

int CarPartDatabase::NewGetNumCarParts(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upgrade_level)
{
    int count=0;
    for(CarPart* part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upgrade_level);part;
        part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upgrade_level))++count;
    return count;
}

CarPart* CarPartDatabase::NewGetLastCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    CarPart* part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
    for(;NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upg_level);
        part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upg_level)){}
    return part;
}

CarPart* CarPartDatabase::NewGetPrevCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    CarPart* carPart=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
    if(carPart==car_part)return 0;
    CarPart* next=NewGetCarPart(car_type,car_slot_id,car_part_namehash,carPart,-1);

    while(next&&next!=car_part){}
    NewGetCarPart(car_type,car_slot_id,car_part_namehash,next,-1);
    return next;
}

void RideInfo::UpdatePartsEnabled()
{
    std::memset(mPartsEnabled,1,sizeof(mPartsEnabled));
    unsigned int caliper=bStringHash("CALIPER");
    bool isCaliper=PreviewPart&&PreviewPart->PartID==76&&PreviewPart->GetBrandNameHash()==caliper;
    if(PreviewPart&&(PreviewPart->PartID==66||isCaliper))mPartsEnabled[66]=0;
}

unsigned int RideInfo::GetSkinNameHash()
{
    if(mCompositeSkinHash)return mCompositeSkinHash;
    return mPartsTable[76]?mPartsTable[76]->GetTextureNameHash():0;
}

unsigned int* GetTypesFromSlot(CAR_SLOT_ID slot,CarType car_type)
{
    const unsigned int car_type_name_hash=bStringHash(GetCarTypeName(car_type));
    for(int i=0;i<NumSlotTypeOverrides;++i)
    {
        CarSlotTypeOverride* override=SlotTypeOverrideTable+i;
        if (override->CarType==car_type_name_hash)
            if (override->SlotId==static_cast<unsigned int>(slot)) return override->LookupType;
    }

    static unsigned int type_name_hashes[2];
    type_name_hashes[0]=DefaultSlotTypeNameTable[2*static_cast<int>(slot)];
    type_name_hashes[1]=DefaultSlotTypeNameTable[2*static_cast<int>(slot)+1];
    if(type_name_hashes[0]==~0u)type_name_hashes[0]=car_type_name_hash;
    if(type_name_hashes[1]==~0u)type_name_hashes[1]=car_type_name_hash;
    return type_name_hashes;
}

float RideInfo::DecalsInstalledPercent()
{

    static CAR_SLOT_ID DecalsWeCareAbout[16]={
        static_cast<CAR_SLOT_ID>(83),static_cast<CAR_SLOT_ID>(91),static_cast<CAR_SLOT_ID>(99),static_cast<CAR_SLOT_ID>(100),
        static_cast<CAR_SLOT_ID>(101),static_cast<CAR_SLOT_ID>(102),static_cast<CAR_SLOT_ID>(103),static_cast<CAR_SLOT_ID>(104),
        static_cast<CAR_SLOT_ID>(107),static_cast<CAR_SLOT_ID>(108),static_cast<CAR_SLOT_ID>(109),static_cast<CAR_SLOT_ID>(110),
        static_cast<CAR_SLOT_ID>(111),static_cast<CAR_SLOT_ID>(112),static_cast<CAR_SLOT_ID>(115),static_cast<CAR_SLOT_ID>(123)
    };
    unsigned int foundCount=0;
    for(unsigned int i=0;i<16;++i)if(mPartsTable[DecalsWeCareAbout[i]])++foundCount;
    return static_cast<float>(foundCount)*0.0625f;
}

struct CarMemoryInfo
{
    char* CarMemType;
    int Sizes[5];
    static int GetPlatformIndex();
};
CarMemoryInfo CarMemoryInfoTable[6]={
    {const_cast<char*>("Player"),{800,670,969,6397,6880}},
    {const_cast<char*>("Racing"),{800,630,969,6397,6880}},
    {const_cast<char*>("Cop"),{790,460,663,1023,1227}},
    {const_cast<char*>("Traffic"),{120,65,153,375,438}},
    {const_cast<char*>("BigTraffic"),{220,105,251,472,570}},
    {const_cast<char*>("HugeTraffic"),{370,205,251,472,570}},
};

#pragma optimize("s", on)
#pragma inline_depth(1)
unsigned int CarInfo_GetResourceCost(CarType type,bool is_player,bool split_screen)
{
    unsigned int mem_type_hash=CarTypeInfoArray[static_cast<int>(type)].CarMemTypeHash;
    if(is_player)mem_type_hash=bStringHash("Player");
    for(int i=0;i<6;++i)
        if(bStringHash(CarMemoryInfoTable[i].CarMemType)==mem_type_hash)
            return static_cast<unsigned int>(CarMemoryInfoTable[i].Sizes[3])<<10;
    return 0;
}
#pragma inline_depth()
#pragma optimize("", on)

#pragma bss_seg(push, ".bss$7B0")
CarPartDatabase CarPartDB;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B1")
CarTypeInfo* CarTypeInfoArray;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B2")
int CarTypeInfoArrayUpdated;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B3")
CarPartPack* MasterCarPartPack;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B4")
const char* CarPartStringTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B5")
unsigned int CarPartStringTableSize;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B6")
unsigned int* CarPartTypeNameHashTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B7")
unsigned int CarPartTypeNameHashTableSize;
#pragma bss_seg(pop)
CarPart* CarPartPartsTable;
#pragma bss_seg(push, ".bss$7B8")
CarPartModelTable* CarPartModelsTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7B9")
signed char* CarSlotAnimHookupTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BA")
unsigned int* CarSlotAnimHideOpenTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BB")
unsigned int* CarSlotAnimHideClosedTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BC")
unsigned int* DefaultSlotTypeNameTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BD")
CarSlotTypeOverride* SlotTypeOverrideTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BE")
int NumSlotTypeOverrides;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$904")
CARPART_ID CarPartSlotMap[139]={
    static_cast<CARPART_ID>(0),static_cast<CARPART_ID>(1),static_cast<CARPART_ID>(2),static_cast<CARPART_ID>(3),static_cast<CARPART_ID>(4),static_cast<CARPART_ID>(5),static_cast<CARPART_ID>(6),static_cast<CARPART_ID>(7),
    static_cast<CARPART_ID>(8),static_cast<CARPART_ID>(9),static_cast<CARPART_ID>(10),static_cast<CARPART_ID>(11),static_cast<CARPART_ID>(12),static_cast<CARPART_ID>(13),static_cast<CARPART_ID>(14),static_cast<CARPART_ID>(15),
    static_cast<CARPART_ID>(16),static_cast<CARPART_ID>(17),static_cast<CARPART_ID>(18),static_cast<CARPART_ID>(19),static_cast<CARPART_ID>(20),static_cast<CARPART_ID>(21),static_cast<CARPART_ID>(22),static_cast<CARPART_ID>(23),
    static_cast<CARPART_ID>(24),static_cast<CARPART_ID>(25),static_cast<CARPART_ID>(26),static_cast<CARPART_ID>(27),static_cast<CARPART_ID>(28),static_cast<CARPART_ID>(29),static_cast<CARPART_ID>(30),static_cast<CARPART_ID>(31),
    static_cast<CARPART_ID>(32),static_cast<CARPART_ID>(33),static_cast<CARPART_ID>(34),static_cast<CARPART_ID>(35),static_cast<CARPART_ID>(36),static_cast<CARPART_ID>(37),static_cast<CARPART_ID>(38),static_cast<CARPART_ID>(39),
    static_cast<CARPART_ID>(40),static_cast<CARPART_ID>(41),static_cast<CARPART_ID>(42),static_cast<CARPART_ID>(43),static_cast<CARPART_ID>(44),static_cast<CARPART_ID>(45),static_cast<CARPART_ID>(46),static_cast<CARPART_ID>(47),
    static_cast<CARPART_ID>(48),static_cast<CARPART_ID>(49),static_cast<CARPART_ID>(50),static_cast<CARPART_ID>(51),static_cast<CARPART_ID>(52),static_cast<CARPART_ID>(53),static_cast<CARPART_ID>(54),static_cast<CARPART_ID>(55),
    static_cast<CARPART_ID>(56),static_cast<CARPART_ID>(57),static_cast<CARPART_ID>(58),static_cast<CARPART_ID>(59),static_cast<CARPART_ID>(60),static_cast<CARPART_ID>(61),static_cast<CARPART_ID>(62),static_cast<CARPART_ID>(63),
    static_cast<CARPART_ID>(64),static_cast<CARPART_ID>(65),static_cast<CARPART_ID>(67),static_cast<CARPART_ID>(67),static_cast<CARPART_ID>(68),static_cast<CARPART_ID>(69),static_cast<CARPART_ID>(70),static_cast<CARPART_ID>(71),
    static_cast<CARPART_ID>(72),static_cast<CARPART_ID>(73),static_cast<CARPART_ID>(74),static_cast<CARPART_ID>(75),static_cast<CARPART_ID>(76),static_cast<CARPART_ID>(79),static_cast<CARPART_ID>(78),static_cast<CARPART_ID>(77),
    static_cast<CARPART_ID>(77),static_cast<CARPART_ID>(77),static_cast<CARPART_ID>(77),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),
    static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(80),static_cast<CARPART_ID>(81),static_cast<CARPART_ID>(82),static_cast<CARPART_ID>(83),static_cast<CARPART_ID>(83),static_cast<CARPART_ID>(83),
    static_cast<CARPART_ID>(84),static_cast<CARPART_ID>(85),static_cast<CARPART_ID>(86)
};
#pragma data_seg(pop)

int UnloaderCarInfo(bChunk* chunk)
{
    if(chunk->ID==WORLD_CHUNK_CAR_TYPES){CarTypeInfoArray=0;return 1;}
    if(chunk->ID==WORLD_CHUNK_CAR_PART_PACK)
    {
        CarPartPack* pack=reinterpret_cast<CarPartPack*>(chunk+2);
        pack->Remove();
        --CarPartDB.NumPacks;
        CarPartDB.NumParts-=pack->NumParts;
        CarPartDB.NumBytes-=chunk->Size;
        return 1;
    }
    return 0;
}

int LoaderCarInfo(bChunk* chunk)
{
    if(chunk->ID==WORLD_CHUNK_CAR_TYPES)
    {
        CarTypeInfoArray=reinterpret_cast<CarTypeInfo*>((reinterpret_cast<unsigned int>(chunk)+23u)&~15u);
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_SLOT_ANIMATION_HOOKUPS){CarSlotAnimHookupTable=reinterpret_cast<signed char*>(chunk+1);return 1;}
    if(chunk->ID==WORLD_CHUNK_SLOT_ANIMATION_VISIBILITY)
    {
        CarSlotAnimHideOpenTable=reinterpret_cast<unsigned int*>(chunk+1);
        CarSlotAnimHideClosedTable=CarSlotAnimHideOpenTable+32;
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_CAR_SLOT_TYPES)
    {
        DefaultSlotTypeNameTable=reinterpret_cast<unsigned int*>(chunk+1);
        SlotTypeOverrideTable=reinterpret_cast<CarSlotTypeOverride*>(DefaultSlotTypeNameTable+278);
        NumSlotTypeOverrides=(static_cast<unsigned int>(chunk->Size)-1112u)>>4;
        return 1;
    }
    if(chunk->ID!=WORLD_CHUNK_CAR_PART_PACK)return 0;
    bChunk* packChunk=chunk+1;
    CarPartPack* pack=reinterpret_cast<CarPartPack*>(packChunk+1);
    bChunk* strings=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(packChunk+1)+packChunk->Size);
    bChunk* attributeTables=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(strings+1)+strings->Size);
    bChunk* attributes=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(attributeTables+1)+attributeTables->Size);
    bChunk* models=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(attributes+1)+attributes->Size);
    bChunk* types=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(models+1)+models->Size);
    bChunk* parts=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(types+1)+types->Size);
    pack->Next=pack->Prev=pack;
    pack->StringTable=reinterpret_cast<const char*>(strings+1);
    pack->StringTableSize=strings->Size;
    pack->AttributeTableTable=reinterpret_cast<CarPartAttributeTable*>(attributeTables+1);
    pack->AttributesTable=reinterpret_cast<CarPartAttribute*>(attributes+1);
    pack->ModelTable=reinterpret_cast<CarPartModelTable*>(models+1);
    pack->TypeNameTable=reinterpret_cast<unsigned int*>(types+1);
    pack->PartsTable=reinterpret_cast<CarPart*>(parts+1);
    MasterCarPartPack=pack;
    CarPartStringTable=pack->StringTable;
    CarPartStringTableSize=strings->Size;
    CarPartTypeNameHashTable=pack->TypeNameTable;
    CarPartTypeNameHashTableSize=pack->NumTypeNames;
    CarPartPartsTable=pack->PartsTable;
    CarPartModelsTable=pack->ModelTable;
    CarPartAttributeTable* table=pack->AttributeTableTable;
    const unsigned int end=reinterpret_cast<unsigned int>(table)+attributeTables->Size;
    while(reinterpret_cast<unsigned int>(table)<end)
        table=reinterpret_cast<CarPartAttributeTable*>(reinterpret_cast<short*>(table)+table->NumAttributes+1);
    for(unsigned int i=0;i<pack->NumModelTables;++i)
    {
        CarPartModelTable& model=pack->ModelTable[i];
        if(model.TemplatedNameHashes)
            for(int lod=0;lod<5;++lod)
                if(model.ModelNames[0][lod]!=reinterpret_cast<const char*>(-1))
                    model.ModelNames[0][lod]=CarPartStringTable+4*reinterpret_cast<unsigned int>(model.ModelNames[0][lod]);
    }
    for(unsigned int i=0;i<pack->NumParts;++i)
    {
        CarPart* part=pack->PartsTable+i;
        int id=static_cast<signed char>(part->PartID);
        unsigned int brand=part->GetBrandNameHash();
        int level=(part->GroupNumber_UpgradeLevel>>5)-1;
        if(level<=0)level=0;else if(level>2)level=2;
        CarPartIndex* index=0;
        CarPartIndex* all=0;
        if(id==76)
        {
            switch(brand)
            {
            case CAR_PART_KEY_GLOSS:index=&CarPartDB.PaintPart_Gloss[level];break;
            case CAR_PART_KEY_METAL:index=&CarPartDB.PaintPart_Metallic[level];break;
            case CAR_PART_KEY_PEARL:index=&CarPartDB.PaintPart_Pearl[level];break;
            case FE_KEY_VINYL:index=&CarPartDB.PaintPart_Vinyl[level];break;
            case CAR_PART_KEY_RIM:index=&CarPartDB.PaintPart_Rims[level];break;
            case CAR_PART_KEY_CALIPER:index=&CarPartDB.PaintPart_Caliper[level];break;
            }
        }
        else if(id==79)
        {
            int type=ConvertVinylGroupNumberToVinylType(part->GroupNumber_UpgradeLevel&31);
            switch(type)
            {
            case 0:index=&CarPartDB.VinylPart_Side[level];break;
            case 1:index=&CarPartDB.VinylPart_Hood[level];break;
            case 2:index=&CarPartDB.VinylPart_Body[level];break;
            case 3:index=&CarPartDB.VinylPart_Manufacturer[level];break;
            }
            all=&CarPartDB.VinylPart_All[level];
        }
        if(index){if(!index->Part)index->Part=part;++index->NumParts;}
        if(all){if(!all->Part)all->Part=part;++all->NumParts;}
    }
    CarPartDB.CarPartPackList.AddTail(pack);
    ++CarPartDB.NumPacks;
    CarPartDB.NumParts+=pack->NumParts;
    CarPartDB.NumBytes+=chunk->Size;
    return 1;
}

enum eLanguages;
eLanguages GetCurrentLanguage();
bool GetIsCollectorsEdition();
const char* GetCarSlotNameFromID(int car_slot_id);

int CarTypeInfo::GetAvailableSkin(int index)
{
    if (static_cast<int>(UsageType)==1)
        return static_cast<int>(GetCurrentLanguage())!=0?2:1;
    return static_cast<signed char>(AvailableSkinNumbers[index%static_cast<signed char>(NumAvailableSkinNumbers)]);
}

int CarTypeInfo::GetRandomSkin(unsigned int* pseed)
{
    if (!pseed) pseed=&bDefaultSeed;
    if (static_cast<int>(UsageType)==1)
        return static_cast<int>(GetCurrentLanguage())!=0?2:1;
    if (!NumAvailableSkinNumbers) return 0;
    return static_cast<signed char>(AvailableSkinNumbers[bRandom(static_cast<signed char>(NumAvailableSkinNumbers),pseed)]);
}

void GenerateMissingCarParts()
{
}

void PrintUsedCarTextureInfo(UsedCarTextureInfo* info)
{
    for (int i=0;i<info->NumTexturesToLoadPerm;++i)
        GetTextureInfo(info->TexturesToLoadPerm[i],0,0);
    for (int i=0;i<info->NumTexturesToLoadTemp;++i)
        GetTextureInfo(info->TexturesToLoadTemp[i],0,0);
}

bool CarInfo_IsSkinned(CarType type)
{
    CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(type);
    if (info)
    {
        Attrib::Gen::ecar attributes(Attrib::StringToLowerCaseKey(info->CarTypeName),0,0);
        return attributes.IsSkinned();
    }
    return false;
}

void RideInfo::DumpForPreset(FECarRecord* car )
{
    for (int i=0;i<139;++i) GetCarSlotNameFromID(i);
}

#pragma optimize("y", off)
CarPart* RideInfo::SetPart(int car_slot_id,CarPart* car_part,bool update_enabled)
{
    switch (car_slot_id)
    {
        case 46: case 47: case 48: case 49: case 50: case 51:
        case 67: case 72: case 73: case 74: case 75:
            return mPartsTable[car_slot_id];
        default: break;
    }
    if (car_slot_id==23)
    {
        if (!car_part)
        {
            mPartsTable[46]=0; mPartsTable[49]=0;
            mPartsTable[47]=0; mPartsTable[48]=0;
            mPartsTable[50]=0; mPartsTable[51]=0;
            mPartsTable[72]=0; mPartsTable[73]=0;
            mPartsTable[74]=0; mPartsTable[75]=0;
        }
        else
        {
            char buffer[64];
            int kit_number=car_part->GetAppliedAttributeIParam(CAR_PART_KEY_KIT_NUMBER,0);
            bSPrintf(buffer,"%s_KIT%02d_",CarTypeInfoArray[static_cast<int>(Type)].CarTypeName,kit_number);
            unsigned int base_hash=bStringHash(buffer);
            mPartsTable[46]=CarPartDB.NewGetCarPart(Type,46,bStringHash("DAMAGE0_FRONT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[49]=CarPartDB.NewGetCarPart(Type,49,bStringHash("DAMAGE0_REAR",static_cast<int>(base_hash)),0,-1);
            mPartsTable[47]=CarPartDB.NewGetCarPart(Type,47,bStringHash("DAMAGE0_FRONTLEFT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[48]=CarPartDB.NewGetCarPart(Type,48,bStringHash("DAMAGE0_FRONTRIGHT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[50]=CarPartDB.NewGetCarPart(Type,50,bStringHash("DAMAGE0_REARLEFT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[51]=CarPartDB.NewGetCarPart(Type,51,bStringHash("DAMAGE0_REARRIGHT",static_cast<int>(base_hash)),0,-1);
            kit_number=car_part->GetAppliedAttributeIParam(CAR_PART_KEY_KIT_NUMBER,0);
            bSPrintf(buffer,"%s_KIT%02d_",CarTypeInfoArray[static_cast<int>(Type)].CarTypeName,kit_number);
            base_hash=bStringHash(buffer);
            CarPart* leftDoor=CarPartDB.NewGetCarPart(Type,72,bStringHash("DECAL_LEFT_DOOR_RECT_MEDIUM",static_cast<int>(base_hash)),0,-1);
            CarPart* rightDoor=CarPartDB.NewGetCarPart(Type,73,bStringHash("DECAL_RIGHT_DOOR_RECT_MEDIUM",static_cast<int>(base_hash)),0,-1);
            CarPart* leftQuarter=CarPartDB.NewGetCarPart(Type,74,bStringHash("DECAL_LEFT_QUARTER_RECT_MEDIUM",static_cast<int>(base_hash)),0,-1);
            CarPart* rightQuarter=CarPartDB.NewGetCarPart(Type,75,bStringHash("DECAL_RIGHT_QUARTER_RECT_MEDIUM",static_cast<int>(base_hash)),0,-1);
            mPartsTable[72]=leftDoor; mPartsTable[73]=rightDoor;
            mPartsTable[74]=leftQuarter; mPartsTable[75]=rightQuarter;
        }
    }
    CarPart* previous_part=mPartsTable[car_slot_id];
    mPartsTable[car_slot_id]=car_part;
    if (update_enabled) UpdatePartsEnabled();
    return previous_part;
}
#pragma optimize("", on)

void RideInfo::SetStockParts()
{
    for (int slot=0;slot<139;++slot)
    {
        if (static_cast<int>(Type)==4 && slot==58) continue;
        if (slot==77 || (slot>=83 && slot<=130)) continue;
        switch (slot)
        {
        case 76:
        {
            CarPart* part=CarPartDB.NewGetCarPart(Type,76,CarTypeInfoArray[static_cast<int>(Type)].DefaultBasePaint,0,-1);
            if (part) { mPartsTable[76]=part; UpdatePartsEnabled(); }
            break;
        }
        case 133: case 134: case 135:
        {
            const char* name=slot==135?"WHITE":"ORANGE";
            CarPart* part=CarPartDB.NewGetCarPart(Type,slot,bStringHash(name),0,-1);
            if (part) { mPartsTable[slot]=part; UpdatePartsEnabled(); }
            else SetUpgradePart(static_cast<CAR_SLOT_ID>(slot),0);
            break;
        }
        default:
        {
            CarPart* part=FindPartWithLevel(Type,static_cast<CAR_SLOT_ID>(slot),0);
            if (part) SetPart(slot,part,true);
            break;
        }
        }
    }
    unsigned int colours[4];
    colours[0]=bStringHash("VINYL_L1_COLOR01");
    colours[1]=bStringHash("VINYL_L1_COLOR03");
    colours[2]=bStringHash("VINYL_L2_COLOR11");
    colours[3]=bStringHash("VINYL_L1_COLOR01");
    for (int i=0;i<4;++i)
        SetPart(79+i,CarPartDB.NewGetCarPart(Type,79+i,colours[i],0,-1),true);
}

struct MissingCarPart { short Type,Slot; unsigned int PartNameHash; };
#pragma data_seg(push, ".data$905")
MissingCarPart MissingCarPartTable[330]={
    {0,23,MISSING_PART_CAR911_TURBO_BODY_KIT05},
    {1,23,MISSING_PART_CARRERAGT_BODY_KIT03},
    {1,23,MISSING_PART_CARRERAGT_BODY_KIT04},
    {1,23,MISSING_PART_CARRERAGT_BODY_KIT05},
    {2,23,MISSING_PART_VIPER_BODY_KIT05},
    {2,44,MISSING_PART_VIPER_SPOILER},
    {5,44,MISSING_PART_RX8_SPOILER},
    {9,23,MISSING_PART_CAMARO_BODY_KIT01},
    {9,23,MISSING_PART_CAMARO_BODY_KIT02},
    {9,23,MISSING_PART_CAMARO_BODY_KIT03},
    {9,23,MISSING_PART_CAMARO_BODY_KIT04},
    {9,23,MISSING_PART_CAMARO_BODY_KIT05},
    {9,44,MISSING_PART_CAMARO_SPOILER},
    {9,63,MISSING_PART_CAMARO_KIT00_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE06_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE07_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE13_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE16_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE17_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE20_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE02_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE03_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE04_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE23_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE26_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE32_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE06_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE07_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE13_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE16_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE17_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE20_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE05_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE09_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE10_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE21_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE31_HOOD},
    {9,63,MISSING_PART_CAMARO_STYLE02_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE03_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE04_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE23_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE26_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE32_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE05_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE09_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE21_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE10_HOOD_CF},
    {9,63,MISSING_PART_CAMARO_STYLE31_HOOD_CF},
    {12,23,MISSING_PART_SLR_BODY_KIT03},
    {12,23,MISSING_PART_SLR_BODY_KIT04},
    {12,23,MISSING_PART_SLR_BODY_KIT05},
    {12,44,MISSING_PART_SLR_SPOILER},
    {15,23,MISSING_PART_CORVETTE_BODY_KIT05},
    {15,44,MISSING_PART_CORVETTE_SPOILER},
    {21,44,MISSING_PART_A3_SPOILER},
    {22,23,MISSING_PART_BMWM3_GTR_BODY_KIT01},
    {22,23,MISSING_PART_BMWM3_GTR_BODY_KIT02},
    {22,23,MISSING_PART_BMWM3_GTR_BODY_KIT03},
    {22,23,MISSING_PART_BMWM3_GTR_BODY_KIT04},
    {22,23,MISSING_PART_BMWM3_GTR_BODY_KIT05},
    {22,44,MISSING_PART_BMWM3_GTR_SPOILER},
    {22,63,MISSING_PART_BMWM3_GTR_KIT00_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE06_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE07_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE13_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE16_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE17_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE20_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE02_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE03_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE04_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE23_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE26_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE32_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE06_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE07_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE13_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE16_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE17_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE20_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE05_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE09_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE10_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE21_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE31_HOOD},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE02_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE03_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE04_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE23_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE26_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE32_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE05_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE09_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE21_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE10_HOOD_CF},
    {22,63,MISSING_PART_BMWM3_GTR_STYLE31_HOOD_CF},
    {23,44,MISSING_PART_SL500_SPOILER},
    {40,23,MISSING_PART_CAR911_GT2_BODY_KIT01},
    {40,23,MISSING_PART_CAR911_GT2_BODY_KIT02},
    {40,23,MISSING_PART_CAR911_GT2_BODY_KIT03},
    {40,23,MISSING_PART_CAR911_GT2_BODY_KIT04},
    {40,23,MISSING_PART_CAR911_GT2_BODY_KIT05},
    {40,44,MISSING_PART_CAR911_GT2_SPOILER},
    {40,63,MISSING_PART_CAR911_GT2_KIT00_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE06_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE07_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE13_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE16_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE17_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE20_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE02_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE03_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE04_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE23_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE26_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE32_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE06_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE07_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE13_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE16_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE17_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE20_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE05_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE09_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE10_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE21_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE31_HOOD},
    {40,63,MISSING_PART_CAR911_GT2_STYLE02_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE03_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE04_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE23_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE26_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE32_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE05_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE09_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE21_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE10_HOOD_CF},
    {40,63,MISSING_PART_CAR911_GT2_STYLE31_HOOD_CF},
    {41,23,MISSING_PART_BMWM3_GTRE46_BODY_KIT01},
    {41,23,MISSING_PART_BMWM3_GTRE46_BODY_KIT02},
    {41,23,MISSING_PART_BMWM3_GTRE46_BODY_KIT03},
    {41,23,MISSING_PART_BMWM3_GTRE46_BODY_KIT04},
    {41,23,MISSING_PART_BMWM3_GTRE46_BODY_KIT05},
    {41,44,MISSING_PART_BMWM3_GTRE46_SPOILER},
    {41,63,MISSING_PART_BMWM3_GTRE46_KIT00_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE06_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE07_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE13_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE16_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE17_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE20_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE02_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE03_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE04_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE23_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE26_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE32_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE06_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE07_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE13_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE16_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE17_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE20_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE05_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE09_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE10_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE21_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE31_HOOD},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE02_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE03_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE04_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE23_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE26_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE32_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE05_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE09_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE21_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE10_HOOD_CF},
    {41,63,MISSING_PART_BMWM3_GTRE46_STYLE31_HOOD_CF},
    {47,23,MISSING_PART_IS300_BODY_KIT05},
    {47,44,MISSING_PART_IS300_SPOILER},
    {49,23,MISSING_PART_SL65_BODY_KIT01},
    {49,23,MISSING_PART_SL65_BODY_KIT02},
    {49,23,MISSING_PART_SL65_BODY_KIT03},
    {49,23,MISSING_PART_SL65_BODY_KIT04},
    {49,23,MISSING_PART_SL65_BODY_KIT05},
    {49,44,MISSING_PART_SL65_SPOILER},
    {49,63,MISSING_PART_SL65_KIT00_HOOD},
    {49,63,MISSING_PART_SL65_STYLE06_HOOD},
    {49,63,MISSING_PART_SL65_STYLE07_HOOD},
    {49,63,MISSING_PART_SL65_STYLE13_HOOD},
    {49,63,MISSING_PART_SL65_STYLE16_HOOD},
    {49,63,MISSING_PART_SL65_STYLE17_HOOD},
    {49,63,MISSING_PART_SL65_STYLE20_HOOD},
    {49,63,MISSING_PART_SL65_STYLE02_HOOD},
    {49,63,MISSING_PART_SL65_STYLE03_HOOD},
    {49,63,MISSING_PART_SL65_STYLE04_HOOD},
    {49,63,MISSING_PART_SL65_STYLE23_HOOD},
    {49,63,MISSING_PART_SL65_STYLE26_HOOD},
    {49,63,MISSING_PART_SL65_STYLE32_HOOD},
    {49,63,MISSING_PART_SL65_STYLE06_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE07_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE13_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE16_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE17_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE20_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE05_HOOD},
    {49,63,MISSING_PART_SL65_STYLE09_HOOD},
    {49,63,MISSING_PART_SL65_STYLE10_HOOD},
    {49,63,MISSING_PART_SL65_STYLE21_HOOD},
    {49,63,MISSING_PART_SL65_STYLE31_HOOD},
    {49,63,MISSING_PART_SL65_STYLE02_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE03_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE04_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE23_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE26_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE32_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE05_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE09_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE21_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE10_HOOD_CF},
    {49,63,MISSING_PART_SL65_STYLE31_HOOD_CF},
    {50,44,MISSING_PART_ELISE_SPOILER},
    {52,23,MISSING_PART_FORDGT_BODY_KIT03},
    {52,23,MISSING_PART_FORDGT_BODY_KIT04},
    {52,23,MISSING_PART_FORDGT_BODY_KIT05},
    {55,23,MISSING_PART_CORVETTEC6_R_BODY_KIT01},
    {55,23,MISSING_PART_CORVETTEC6_R_BODY_KIT02},
    {55,23,MISSING_PART_CORVETTEC6_R_BODY_KIT03},
    {55,23,MISSING_PART_CORVETTEC6_R_BODY_KIT04},
    {55,23,MISSING_PART_CORVETTEC6_R_BODY_KIT05},
    {55,44,MISSING_PART_CORVETTEC6_R_SPOILER},
    {55,63,MISSING_PART_CORVETTEC6_R_KIT00_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE06_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE07_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE13_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE16_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE17_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE20_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE02_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE03_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE04_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE23_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE26_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE32_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE06_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE07_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE13_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE16_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE17_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE20_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE05_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE09_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE10_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE21_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE31_HOOD},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE02_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE03_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE04_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE23_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE26_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE32_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE05_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE09_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE21_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE10_HOOD_CF},
    {55,63,MISSING_PART_CORVETTEC6_R_STYLE31_HOOD_CF},
    {58,23,MISSING_PART_RX8_SPEEDT_BODY_KIT01},
    {58,23,MISSING_PART_RX8_SPEEDT_BODY_KIT02},
    {58,23,MISSING_PART_RX8_SPEEDT_BODY_KIT03},
    {58,23,MISSING_PART_RX8_SPEEDT_BODY_KIT04},
    {58,23,MISSING_PART_RX8_SPEEDT_BODY_KIT05},
    {58,44,MISSING_PART_RX8_SPEEDT_SPOILER},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE06_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE07_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE13_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE16_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE17_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE20_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE02_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE03_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE04_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE23_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE26_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE32_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE06_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE07_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE13_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE16_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE17_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE20_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE05_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE09_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE10_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE21_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE31_HOOD},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE02_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE03_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE04_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE23_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE26_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE32_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE05_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE09_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE21_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE10_HOOD_CF},
    {58,63,MISSING_PART_RX8_SPEEDT_STYLE31_HOOD_CF},
    {59,23,MISSING_PART_MURCIELAGO_BODY_KIT03},
    {59,23,MISSING_PART_MURCIELAGO_BODY_KIT04},
    {59,23,MISSING_PART_MURCIELAGO_BODY_KIT05},
    {59,44,MISSING_PART_MURCIELAGO_SPOILER},
    {60,44,MISSING_PART_A4_SPOILER},
    {62,23,MISSING_PART_GTI_BODY_KIT05},
    {65,23,MISSING_PART_CTS_BODY_KIT05},
    {65,44,MISSING_PART_CTS_SPOILER},
    {66,44,MISSING_PART_DB9_SPOILER},
    {67,23,MISSING_PART_GALLARDO_BODY_KIT05},
    {69,23,MISSING_PART_BMWM3_BODY_KIT01},
    {69,23,MISSING_PART_BMWM3_BODY_KIT02},
    {69,23,MISSING_PART_BMWM3_BODY_KIT03},
    {69,23,MISSING_PART_BMWM3_BODY_KIT04},
    {69,23,MISSING_PART_BMWM3_BODY_KIT05},
    {69,44,MISSING_PART_BMWM3_SPOILER},
    {69,63,MISSING_PART_BMWM3_STYLE32_HOOD},
    {69,63,MISSING_PART_BMWM3_STYLE31_HOOD},
    {69,63,MISSING_PART_BMWM3_STYLE32_HOOD_CF},
    {69,63,MISSING_PART_BMWM3_STYLE31_HOOD_CF},
    {70,44,MISSING_PART_CLIO_SPOILER},
    {74,23,MISSING_PART_PUNTO_BODY_KIT05},
    {74,44,MISSING_PART_PUNTO_SPOILER},
};
#pragma data_seg(pop)

void RideInfo::SetRandomPart(CAR_SLOT_ID slot,int upgrade_level)
{
    int num_parts=CarPartDB.NewGetNumCarParts(Type,static_cast<int>(slot),0,upgrade_level);
    CarPart* part=0;
    int attempt=0;
    while (++attempt<16)
    {
        int part_number=static_cast<int>(bRandom(num_parts))+1;
        for (int i=0;i<part_number;++i)
            part=CarPartDB.NewGetCarPart(Type,static_cast<int>(slot),0,part,upgrade_level);
        if (!part) continue;
        if (static_cast<int>(slot)==77)
        {
            if (part->GetGroupNumber()==8) continue;
            unsigned int brand=part->GetBrandNameHash();
            if (brand==bStringHash("CEO") && !GetIsCollectorsEdition()) continue;
        }
        else if (static_cast<int>(slot)==76 && static_cast<int>(mMyCarRenderUsage)==2)
        {
            if (part->GetBrandNameHash()==CAR_PART_KEY_PEARL) continue;
        }
        bool part_missing=false;
        for (int n=0;n<330;++n)
        {
            if (MissingCarPartTable[n].Type==static_cast<int>(Type) &&
                MissingCarPartTable[n].Slot==static_cast<int>(slot) &&
                MissingCarPartTable[n].PartNameHash==part->GetPartNameHash())
            {
                part_missing=true;
                break;
            }
        }
        if (part_missing) continue;
        SetPart(static_cast<int>(slot),part,true);
        break;
    }
}

void RideInfo::SetRandomParts()
{
    SetStockParts();
    switch (bRandom(3))
    {
    case 2:
        SetRandomPart(static_cast<CAR_SLOT_ID>(23),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(44),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(66),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(78),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(131),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(62),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(63),-1);

    case 1:
        SetRandomPart(static_cast<CAR_SLOT_ID>(76),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(77),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(79),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(80),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(81),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(82),-1);
        break;
    case 0:
        SetRandomPart(static_cast<CAR_SLOT_ID>(23),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(44),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(76),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(66),-1);
        SetRandomPart(static_cast<CAR_SLOT_ID>(78),-1);
        break;
    }
}

void RideInfo::FillWithPreset(unsigned int preset_name_hash)
{
    PresetCar* car=FindFEPresetCar(preset_name_hash);
    if (!car) return;
    SkinType=1;
    CarType type=GetCarTypeInfoFromHash(FEHashUpper(car->CarTypeName))->Type;
    if (type!=Type)
    {
        Init(type,static_cast<CarRenderUsage>(0),0,0);
        SetStockParts();
    }
    for (int slot=0;slot<139;++slot)
    {
        unsigned int partHash=static_cast<unsigned int>(car->PartNameHashes[slot]);
        if (partHash==1) continue;
        CarPart* part=partHash?CarPartDB.NewGetCarPart(type,slot,partHash,0,-1):0;
        SetPart(slot,part,true);
    }
}

DriverInfo::DriverInfo(int unique_driver_number,DriverTypeEnum driver_type,RideInfo* ride_info,
                       const char* character_name,int skill_level,int personality_type,int starting_position)
{
    StartingPosition=static_cast<signed char>(starting_position);
    UniqueDriverNumber=static_cast<signed char>(unique_driver_number);
    PersonalityType=static_cast<signed char>(personality_type);
    SkillLevel=static_cast<signed char>(skill_level);
    DriverType=driver_type;
    nEliminatedRank=0;
    bOnlineDriver=0;
    ReputationStars=0.0f;
    SetRideInfo(ride_info);
    bStrNCpy(DriverName,character_name,16);
    StartCoordinate.x=0.0f;
    StartCoordinate.y=0.0f;
    StartCoordinate.z=0.0f;
    StartAngle=0;
    UseStartCoordinate=false;
}
