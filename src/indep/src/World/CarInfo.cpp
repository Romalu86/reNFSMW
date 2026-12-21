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

// PC00739A70. All constants, the usage6 override and the two exact array clears
// come from the PC body; the PS2-specific LOD selection is not used.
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

// PC 00748090 | PS2 LoaderFEPresetCars__FP6bChunk
int LoaderFEPresetCars(bChunk* chunk)
{
    if(chunk->ID!=0x30220u)return 0;
    PresetCar* car=reinterpret_cast<PresetCar*>(chunk+1);
    const unsigned int count=static_cast<unsigned int>(chunk->Size)/sizeof(PresetCar);
    for(unsigned int i=0;i<count;++i)PresetCarList.AddTail(car+i);
    return 1;
}
// PC 007480E0 | PS2 UnloaderFEPresetCars__FP6bChunk
int UnloaderFEPresetCars(bChunk* chunk)
{
    if (chunk->ID == 0x30220u) {
        while(PresetCarList.HeadNode.Next!=&PresetCarList.HeadNode)
            PresetCarList.HeadNode.Next->Remove();
        return 1;
    }
    return 0;
}
// PC 00739E10 | PS2 GetNumPresetCars__Fv
int GetNumPresetCars() { return PresetCarList.TraversebList(0); }
// PC 00748120 | PS2 GetPresetCarAt__Fi
PresetCar* GetPresetCarAt(int index) { return static_cast<PresetCar*>(PresetCarList.GetNode(index)); }
// PC 00748130 | PS2 FindFEPresetCar__FUi
PresetCar* FindFEPresetCar(unsigned int hash)
{
    for(bNode* node=PresetCarList.HeadNode.Next;node!=&PresetCarList.HeadNode;node=node->Next)
    {
        PresetCar* car=static_cast<PresetCar*>(node);
        if(hash==FEHashUpper(car->PresetName))return car;
    }
    return 0;
}
// PC 00739E20 | PS2 GetDriverTypeName__F14DriverTypeEnum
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

// PC 00759470 | PS2 SetUpgradePart__8RideInfo11CAR_SLOT_IDi
void RideInfo::SetUpgradePart(CAR_SLOT_ID car_slot_id,int upg_level)
{
    CarPart* part=FindPartWithLevel(Type,car_slot_id,upg_level);
    if(part)SetPart(static_cast<int>(car_slot_id),part,true);
}

// PC 00759800 | PS2 SetRandomPaint__8RideInfo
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

// PC 00739680 | PS2 GetCarPartFromSlot__F11CAR_SLOT_ID
CARPART_ID GetCarPartFromSlot(CAR_SLOT_ID slot)
{
    return CarPartSlotMap[static_cast<int>(slot)];
}
// PC 00739690 | PS2 ConvertVinylGroupNumberToVinylType__Fi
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
// PC 007396F0 | PS2 GetCarPartLODChar__Fi
char GetCarPartLODChar(int car_part_lod)
{
    switch(car_part_lod)
    {
    case 0:return 'A';case 1:return 'B';case 2:return 'C';
    case 3:return 'D';case 4:return 'E';default:return '?';
    }
}
// PC 00739730 | PS2 GetAttribute__7CarPartUiP16CarPartAttribute
#pragma optimize("s", on)
#pragma inline_depth(1)
CarPartAttribute* CarPart::GetAttribute(unsigned int namehash,CarPartAttribute* prev_attribute)
{
    if(AttributeTableOffset==0xffff)return 0;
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
// PC 007397C0 | PS2 GetNextAppliedAttribute__7CarPartUiP16CarPartAttribute
CarPartAttribute* CarPart::GetNextAppliedAttribute(unsigned int namehash,CarPartAttribute* prev_attribute)
{
    return GetAttribute(namehash,prev_attribute);
}
// PC 007397D0 | PS2 GetModelNameHash__17CarPartModelTableUiii
unsigned int CarPartModelTable::GetModelNameHash(unsigned int base_namehash,int model_num,int lod)
{
    const char* modelName=ModelNames[model_num][lod];
    if(modelName==reinterpret_cast<const char*>(-1))return 0;
    if(!TemplatedNameHashes)return reinterpret_cast<unsigned int>(modelName);
    char lodSuffix[3]={'_',static_cast<char>('A'+lod),0};
    if(MiddleStringOffset!=0xffff)
        base_namehash=bStringHash(MasterCarPartPack->StringTable+4*MiddleStringOffset,static_cast<int>(base_namehash));
    return bStringHash(lodSuffix,static_cast<int>(bStringHash(modelName,static_cast<int>(base_namehash))));
}
// PC 00739850 | PS2 GetName__7CarPart
const char* CarPart::GetName()
{
    return CarPartStringTable+4*NameOffset;
}
// PC 00739860 | PS2 GetCarTypeNameHash__7CarPart
unsigned int CarPart::GetCarTypeNameHash()
{
    return CarPartTypeNameHashTable[CarTypeNameHashIndex];
}
// PC 00739870 | PS2 MapCarTypeNameHashToIndex__FUi
unsigned char MapCarTypeNameHashToIndex(unsigned int namehash)
{
    for(unsigned int i=0;i<CarPartTypeNameHashTableSize;++i)
        if(CarPartTypeNameHashTable[i]==namehash)return static_cast<unsigned char>(i);
    return 0xff;
}
// PC 007398A0 | PS2 GetCarTypeNameHash__15CarPartDatabase7CarType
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
// PC 007398D0 | PS2 GetCarType__15CarPartDatabaseUi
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
// PC 00739940 | PS2 GetCarTypeInfoFromHash__FUi
CarTypeInfo* GetCarTypeInfoFromHash(unsigned int car_type_hash)
{
    for(int i=0;i<84;++i)if(CarTypeInfoArray[i].CarTypeNameHash==car_type_hash)return CarTypeInfoArray+i;
    return 0;
}
// PC 00739970 | PS2 GetNumAvailableSkins__11CarTypeInfo
int CarTypeInfo::GetNumAvailableSkins()
{
    return static_cast<int>(UsageType)==1?1:static_cast<signed char>(NumAvailableSkinNumbers);
}
// PC 007399D0 | PS2 GetCarSlotAnim__F11CAR_SLOT_IDi
int GetCarSlotAnim(CAR_SLOT_ID slot,int model_num)
{
    return static_cast<signed char>(CarSlotAnimHookupTable[static_cast<int>(slot)+model_num]);
}
// PC 00739B40 | PS2 GetSpecialLODRangeForCarSlot__8RideInfoiP11CARPART_LODT2b
int RideInfo::GetSpecialLODRangeForCarSlot(int slot,CARPART_LOD* first,CARPART_LOD* last,bool frontEnd)
{
    if(slot>=70&&slot<=75)
    {
        *first=static_cast<CARPART_LOD>(0);*last=static_cast<CARPART_LOD>(0);return 1;
    }
    if(slot!=28&&slot!=43)return 0;
    if(static_cast<int>(mMinLodLevel)!=0)
    {
        if(mSpecialLODBehavior==2)
        {
            *first=static_cast<CARPART_LOD>(0);*last=static_cast<CARPART_LOD>(0);return 1;
        }
        *first=static_cast<CARPART_LOD>(mSpecialLODBehavior==1?0:(frontEnd?1:2));
        *last=static_cast<CARPART_LOD>(slot==43?2:4);return 1;
    }
    if(slot!=43)return 0;
    *first=frontEnd?mMinFELodLevel:static_cast<CARPART_LOD>(0);
    *last=static_cast<CARPART_LOD>(2);return 1;
}
// PC 00739C70 | PS2 GetPart__C8RideInfoi
CarPart* RideInfo::GetPart(int slot) const
{
    return GetInstalledPart(slot);
}
// PC 00739C90 | PS2 NumbersInstalled__8RideInfo
unsigned char RideInfo::NumbersInstalled()
{
    return mPartsTable[105]||mPartsTable[113]||mPartsTable[106]||mPartsTable[114];
}
// PC 00739CC0 | PS2 VinylsInstalled__8RideInfo
unsigned char RideInfo::VinylsInstalled()
{
    return mPartsTable[77]!=0;
}
// PC 00739D50 | PS2 SetCompositeSkinNameHash__8RideInfoUi
void RideInfo::SetCompositeSkinNameHash(unsigned int namehash)
{
    mCompositeSkinHash=CarTypeInfoArray[static_cast<int>(Type)].Skinnable?namehash:0;
}
// PC 00739D90 | PS2 SetCompositeWheelNameHash__8RideInfoUi
void RideInfo::SetCompositeWheelNameHash(unsigned int namehash)
{
    mCompositeWheelHash=namehash;
}
// PC 00739DA0 | PS2 GetCompositeSpinnerNameHash__8RideInfo
unsigned int RideInfo::GetCompositeSpinnerNameHash()
{
    return mCompositeSpinnerHash;
}
// PC 00739DB0 | PS2 SetCompositeSpinnerNameHash__8RideInfoUi
void RideInfo::SetCompositeSpinnerNameHash(unsigned int namehash)
{
    mCompositeSpinnerHash=namehash;
}
// PC 00739DD0 | PS2 GetDefaultCollisionVolumeNameHash__8RideInfo
unsigned int RideInfo::GetDefaultCollisionVolumeNameHash()
{
    CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(Type);
    if (!info) return 0;
    return bStringHash("_CV",static_cast<int>(bStringHash(info->BaseModelName)));
}
// PC 00739E90 | PS2 UsedCarTextureAddToTable__FPUiiiUi
int UsedCarTextureAddToTable(unsigned int* table,int count,int maximum,unsigned int hash)
{
    if(!hash)return 0;
    for(int i=0;i<count;++i)if(table[i]==hash)return 0;
    if(count<maximum){table[count]=hash;return 1;}
    return count;
}

// PC00751860..007528C1, excluding alignment gaps; own PS2 procedure0185FA98.
void GetUsedCarTextureInfo(UsedCarTextureInfo* info,RideInfo* ride,int frontEnd)
{
    const char* baseName=CarTypeInfoArray[ride->Type].BaseModelName;
    std::memset(info,0,sizeof(*info));
    char name[64];
    bSPrintf(name,"%s_SKIN1",baseName);info->MappedSkinHash=bStringHash(name);
    bSPrintf(name,"%s_SKIN1B",baseName);info->MappedSkinBHash=bStringHash(name);
    info->MappedGlobalHash=bStringHash("GLOBAL_SKIN1");
    CarPart* wheel=ride->GetPart(66);
    if(wheel) {
        info->MappedWheelHash=bStringHash("_WHEEL",wheel->GetTextureNameHash());
        info->MappedSpinnerHash=wheel->GetAppliedAttributeUParam(bStringHash("SPINNER_TEXTURE"),0);
    }
    info->MappedSpoilerHash=bStringHash("SPOILER_SKIN1");
    info->MappedRoofScoopHash=bStringHash("ROOF_SKIN");
    if(ride->GetCompositeSkinNameHash()) {
        info->ReplaceSkinHash=ride->GetCompositeSkinNameHash();
        info->ReplaceWheelHash=ride->GetCompositeWheelNameHash();
        info->ReplaceSpinnerHash=ride->GetCompositeSpinnerNameHash();
        unsigned int skin=ride->GetCompositeSkinNameHash();
        if(!skin) { CarPart* paint=ride->GetPart(76);skin=paint ? paint->GetTextureNameHash() : 0; }
        info->ReplaceSpoilerHash=skin;
        skin=ride->GetCompositeSkinNameHash();
        if(!skin) { CarPart* paint=ride->GetPart(76);skin=paint ? paint->GetTextureNameHash() : 0; }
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
    if(ride->GetCompositeSkinNameHash()) count=UsedCarTextureAddToTable(info->TexturesToLoadPerm,0,87,ride->GetCompositeSkinNameHash());
    else {
        if(info->ReplaceSkinHash) count=UsedCarTextureAddToTable(info->TexturesToLoadPerm,0,87,info->ReplaceSkinHash);
        if(info->ReplaceSkinBHash) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,info->ReplaceSkinBHash);
    }
    unsigned int texture=ride->GetCompositeWheelNameHash();
    if(texture || (texture=info->ReplaceWheelHash)!=0) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    texture=ride->GetCompositeSpinnerNameHash();
    if(texture || (texture=info->ReplaceSpinnerHash)!=0) count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,texture);
    const int temporary=GetTempCarSkinTextures(info->TexturesToLoadTemp,0,87,ride);
    bSPrintf(name,"%s_SKIN2",baseName);const unsigned int skin2=bStringHash(name);
    bSPrintf(name,"%s_SKIN3",baseName);const unsigned int skin3=bStringHash(name);
    bSPrintf(name,"%s_SKIN4",baseName);const unsigned int skin4=bStringHash(name);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin2);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin3);
    count+=UsedCarTextureAddToTable(info->TexturesToLoadPerm,count,87,skin4);
    CarPart* headlight=ride->GetPart(64);
    CarPart* brakelight=ride->GetPart(65);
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
    bSPrintf(name,"%s_SHADOW%s",baseName,frontEnd ? "FE" : "IG");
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
        CarPart* panel=ride->GetPart(70+location);
        if(!panel || !panel->HasAppliedAttribute(sizeHash) || !panel->HasAppliedAttribute(shapeHash)) continue;
        const unsigned int shape=panel->GetAppliedAttributeIParam(shapeHash,0);
        for(int decal=0;decal<8;++decal) {
            CarPart* part=ride->GetPart(83+location*8+decal);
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
// Whole native00739F40..00739F46. Its original identity is unproved; this
// constant return is distinct from CarInfo_GetResourcePool at00739F60.
unsigned int GetCarResourceMemoryPoolNumber(bool)
{
    return 3;
}
// PC 00739F50 | PS2 CarInfo_GetMaxCompositingBufferSize__Fv
int CarInfo_GetMaxCompositingBufferSize()
{
    return 0x80000;
}
// Whole native00739F60..00739F73. Own PS2 procedure018610A0 reads
// TheCarLoader.MemoryPoolSize and conditionally subtracts the compositor cap.
unsigned int CarInfo_GetResourcePool(bool needs_compositing)
{
    if (needs_compositing) return static_cast<unsigned int>(TheCarLoader.GetMemoryPoolSize())-0x80000u;
    return static_cast<unsigned int>(TheCarLoader.GetMemoryPoolSize());
}
// PC 00747A00 | PS2 GetFirstAppliedAttribute__7CarPartUi
#pragma inline_depth(0)
CarPartAttribute* CarPart::GetFirstAppliedAttribute(unsigned int namehash)
{
    return GetAttribute(namehash,0);
}
#pragma inline_depth()
// PC 00747A10 | PS2 GetPrevAppliedAttribute__7CarPartUiP16CarPartAttribute
#pragma inline_depth(0)
CarPartAttribute* CarPart::GetPrevAppliedAttribute(unsigned int namehash,CarPartAttribute* next_attribute)
{
    CarPartAttribute* previous=GetAttribute(namehash,0);
    for(CarPartAttribute* current=GetAttribute(namehash,previous);current!=next_attribute;
        current=GetAttribute(namehash,current))previous=current;
    return previous;
}
#pragma inline_depth()
// PC 00747A50 | PS2 HasAppliedAttribute__7CarPartUi
#pragma inline_depth(0)
int CarPart::HasAppliedAttribute(unsigned int namehash)
{
    return GetAttribute(namehash,0)!=0;
}
#pragma inline_depth()
// PC 00747AA0 | PS2 GetAppliedAttributeFParam__7CarPartUif
#pragma inline_depth(0)
float CarPart::GetAppliedAttributeFParam(unsigned int namehash,float default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.fParam:default_value;
}
#pragma inline_depth()
// PC 00747AC0 | PS2 GetAppliedAttributeIParam__7CarPartUii
#pragma inline_depth(0)
int CarPart::GetAppliedAttributeIParam(unsigned int namehash,int default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.iParam:default_value;
}
#pragma inline_depth()
// PC 00747AE0 | PS2 GetAppliedAttributeUParam__7CarPartUiUi
#pragma inline_depth(0)
unsigned int CarPart::GetAppliedAttributeUParam(unsigned int namehash,unsigned int default_value)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?attribute->Params.uParam:default_value;
}
#pragma inline_depth()

// PC 00747B00 | PS2 GetCarPartIDName__15CarPartDatabasei
const char* CarPartDatabase::GetCarPartIDName(int car_part_id)
{
    return GetCarPartNameFromID(car_part_id);
}
// PC 00747B10 | PS2 GetPartIndex__15CarPartDatabaseUiiUi
int CarPartDatabase::GetPartIndex(unsigned int cartype_namehash,int car_part_id,unsigned int car_part_namehash)
{
    unsigned int index=~0u;
    for(bNode* node=CarPartPackList.HeadNode.Next;node!=&CarPartPackList.HeadNode;node=node->Next)
    {
        CarPartPack* car_part_pack=static_cast<CarPartPack*>(node);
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
// PC 00747BB0 | PS2 GetPartIndex__15CarPartDatabaseP7CarPart
int CarPartDatabase::GetPartIndex(CarPart* part)
{
    unsigned int index=0;
    for(bNode* node=CarPartPackList.HeadNode.Next;node!=&CarPartPackList.HeadNode;node=node->Next)
    {
        CarPartPack* pack=static_cast<CarPartPack*>(node);
        int relative=(reinterpret_cast<int>(part)-reinterpret_cast<int>(pack->PartsTable))/14;
        if(relative>=0&&relative<static_cast<int>(pack->NumParts))return index+relative;
        index+=pack->NumParts;
    }
    return ~0u;
}
// PC 00747C00 | PS2 GetCarPartByIndex__15CarPartDatabasei
CarPart* CarPartDatabase::GetCarPartByIndex(int index)
{
    if(index>=0)
    for(bNode* node=CarPartPackList.HeadNode.Next;node!=&CarPartPackList.HeadNode;node=node->Next)
    {
        CarPartPack* pack=static_cast<CarPartPack*>(node);
        if(index<static_cast<int>(pack->NumParts))return pack->PartsTable+index;
        index-=pack->NumParts;
    }
    return 0;
}
// PC 00747C40 | PS2 NewGetCarPart__15CarPartDatabase7CarTypeiUiP7CarParti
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
        for(bNode* node=CarPartPackList.HeadNode.Next;node!=&CarPartPackList.HeadNode;node=node->Next)
        {
            CarPartPack* pack=static_cast<CarPartPack*>(node);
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
// PC 00747E10 | PS2 NewGetFirstCarPart__15CarPartDatabase7CarTypeiUii
CarPart* CarPartDatabase::NewGetFirstCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    return NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
}
// PC 00747E30 | PS2 NewGetNextCarPart__15CarPartDatabaseP7CarPart7CarTypeiUii
CarPart* CarPartDatabase::NewGetNextCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    return NewGetCarPart(car_type,car_slot_id,car_part_namehash,car_part,upg_level);
}
// PC 00747EC0 | PS2 FindPartWithLevel__F7CarType11CAR_SLOT_IDi
CarPart* FindPartWithLevel(CarType car_type,CAR_SLOT_ID slot_id,int level)
{
    for(CarPart* part=CarPartDB.NewGetCarPart(car_type,slot_id,0,0,-1);part;
        part=CarPartDB.NewGetCarPart(car_type,slot_id,0,part,-1))
        if(static_cast<signed char>(part->GroupNumber_UpgradeLevel>>5)==level)return part;
    return 0;
}
// PC 00747F10 | PS2 SetCompositeNameHash__8RideInfoi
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
// PC 00747FC0 | PS2 GetCollisionVolumeNameHash__8RideInfo
unsigned int RideInfo::GetCollisionVolumeNameHash()
{
    CarTypeInfo* info=CarTypeInfoArray+static_cast<int>(Type);
    if(!info)return 0;
    unsigned int hash=bStringHash("_CV",static_cast<int>(bStringHash(info->BaseModelName)));
    CarPart* part=mPartsTable[23];
    if(part&&mPartsEnabled[23])return part->GetAppliedAttributeUParam(bStringHash("CV"),hash);
    return hash;
}
// PC 00751530 | PS2 GetLastAppliedAttribute__7CarPartUi
CarPartAttribute* CarPart::GetLastAppliedAttribute(unsigned int namehash)
{
    return GetPrevAppliedAttribute(namehash,0);
}
// PC 00751540 | PS2 GetModelNameHash__7CarPartii
unsigned int CarPart::GetModelNameHash(int model_num,int lod)
{
    if(ModelNameHashTableOffset==0xffff)return 0;
    CarPartModelTable* table=MasterCarPartPack->ModelTable+ModelNameHashTableOffset;
    unsigned int hash=~0u;
    if(BaseModelNameHashSelector==1)hash=GetCarTypeNameHash();
    else if(BaseModelNameHashSelector!=0)hash=GetBrandNameHash();
    return table->GetModelNameHash(hash,model_num,lod);
}
// PC 007515D0 | PS2 Print__7CarPart
#pragma optimize("y", off)
void CarPart::Print()
{
    GetCarTypeInfoFromHash(GetCarTypeNameHash());
    for(CarPartAttribute* attribute=GetNextAppliedAttribute(0,0);attribute;
        attribute=GetNextAppliedAttribute(0,attribute)){}
}
#pragma optimize("", on)
// PC 00751670 | PS2 NewGetNumCarParts__15CarPartDatabase7CarTypeiUii
int CarPartDatabase::NewGetNumCarParts(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upgrade_level)
{
    int count=0;
    for(CarPart* part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upgrade_level);part;
        part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upgrade_level))++count;
    return count;
}
// PC 007516C0 | PS2 NewGetLastCarPart__15CarPartDatabase7CarTypeiUii
CarPart* CarPartDatabase::NewGetLastCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    CarPart* part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
    for(;NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upg_level);
        part=NewGetCarPart(car_type,car_slot_id,car_part_namehash,part,upg_level)){}
    return part;
}
// PC 00751740 | PS2 NewGetPrevCarPart__15CarPartDatabaseP7CarPart7CarTypeiUii
CarPart* CarPartDatabase::NewGetPrevCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level)
{
    CarPart* first=NewGetCarPart(car_type,car_slot_id,car_part_namehash,0,upg_level);
    if(first==car_part)return 0;
    CarPart* next=NewGetCarPart(car_type,car_slot_id,car_part_namehash,first,-1);
    // The original PC loop at 00751780 does not advance this pointer.
    while(next&&next!=car_part){}
    NewGetCarPart(car_type,car_slot_id,car_part_namehash,next,-1);
    return next;
}
// PC 007517D0 | PS2 UpdatePartsEnabled__8RideInfo
void RideInfo::UpdatePartsEnabled()
{
    std::memset(mPartsEnabled,1,sizeof(mPartsEnabled));
    unsigned int caliper=bStringHash("CALIPER");
    bool isCaliper=PreviewPart&&PreviewPart->PartID==76&&PreviewPart->GetBrandNameHash()==caliper;
    if(PreviewPart&&(PreviewPart->PartID==66||isCaliper))mPartsEnabled[66]=0;
}
// PC 00751840 | PS2 GetSkinNameHash__8RideInfo
unsigned int RideInfo::GetSkinNameHash()
{
    if(mCompositeSkinHash)return mCompositeSkinHash;
    return mPartsTable[76]?mPartsTable[76]->GetTextureNameHash():0;
}

// PC 007399F0 | PS2 GetTypesFromSlot__F11CAR_SLOT_ID7CarType
unsigned int* GetTypesFromSlot(CAR_SLOT_ID slot,CarType car_type)
{
    const unsigned int car_type_name_hash=bStringHash(GetCarTypeName(car_type));
    for(int i=0;i<NumSlotTypeOverrides;++i)
    {
        CarSlotTypeOverride* override=SlotTypeOverrideTable+i;
        if (override->CarType==car_type_name_hash)
            if (override->SlotId==static_cast<unsigned int>(slot)) return override->LookupType;
    }
    // PC has one shared two-word result buffer at 0x009AF270. Its local name
    // is reconstructed; no additional function or dynamic allocation is used.
    static unsigned int type_name_hashes[2];
    type_name_hashes[0]=DefaultSlotTypeNameTable[2*static_cast<int>(slot)];
    type_name_hashes[1]=DefaultSlotTypeNameTable[2*static_cast<int>(slot)+1];
    if(type_name_hashes[0]==~0u)type_name_hashes[0]=car_type_name_hash;
    if(type_name_hashes[1]==~0u)type_name_hashes[1]=car_type_name_hash;
    return type_name_hashes;
}
// PC 00739CD0 | PS2 DecalsInstalledPercent__8RideInfo
float RideInfo::DecalsInstalledPercent()
{
    // Local static name: PS2 raw record 0x0185D3F8; contents: PC 0x00905CA0.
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

// Original CarMemoryInfo declaration 0x01861004 and data name 0x01861010.
// All initializer values below come from the PC table at 0x00904448.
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
// PC 00739F80 | PS2 CarInfo_GetResourceCost__F7CarTypebb
#pragma optimize("s", on)
#pragma inline_depth(1)
unsigned int CarInfo_GetResourceCost(CarType type,bool is_player,bool)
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

// Original global declarations: raw PS2 0x01854710..0x018549EC. Pointer and
// counter initial values are PC BSS; the slot map comes from PC 0x009036A0.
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

// PC 00747990 | PS2 UnloaderCarInfo__FP6bChunk
int UnloaderCarInfo(bChunk* chunk)
{
    if(chunk->ID==0x34600u){CarTypeInfoArray=0;return 1;}
    if(chunk->ID==0x80034602u)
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
// PC 00756A90 | PS2 LoaderCarInfo__FP6bChunk
int LoaderCarInfo(bChunk* chunk)
{
    if(chunk->ID==0x34600u)
    {
        CarTypeInfoArray=reinterpret_cast<CarTypeInfo*>((reinterpret_cast<unsigned int>(chunk)+23u)&~15u);
        return 1;
    }
    if(chunk->ID==0x34608u){CarSlotAnimHookupTable=reinterpret_cast<signed char*>(chunk+1);return 1;}
    if(chunk->ID==0x34609u)
    {
        CarSlotAnimHideOpenTable=reinterpret_cast<unsigned int*>(chunk+1);
        CarSlotAnimHideClosedTable=CarSlotAnimHideOpenTable+32;
        return 1;
    }
    if(chunk->ID==0x34607u)
    {
        DefaultSlotTypeNameTable=reinterpret_cast<unsigned int*>(chunk+1);
        SlotTypeOverrideTable=reinterpret_cast<CarSlotTypeOverride*>(DefaultSlotTypeNameTable+278);
        NumSlotTypeOverrides=(static_cast<unsigned int>(chunk->Size)-1112u)>>4;
        return 1;
    }
    if(chunk->ID!=0x80034602u)return 0;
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
            case 0x02daab07u:index=&CarPartDB.PaintPart_Gloss[level];break;
            case 0x03437a52u:index=&CarPartDB.PaintPart_Metallic[level];break;
            case 0x03797533u:index=&CarPartDB.PaintPart_Pearl[level];break;
            case 0x03e871f1u:index=&CarPartDB.PaintPart_Vinyl[level];break;
            case 0x0000da27u:index=&CarPartDB.PaintPart_Rims[level];break;
            case 0xd6640dffu:index=&CarPartDB.PaintPart_Caliper[level];break;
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


// Original external declarations; no callee definition credit in this file.
enum eLanguages;
eLanguages GetCurrentLanguage();
bool GetIsCollectorsEdition();
const char* GetCarSlotNameFromID(int);

// PC00739990..007399C3.
int CarTypeInfo::GetAvailableSkin(int index)
{
    if (static_cast<int>(UsageType)==1)
        return static_cast<int>(GetCurrentLanguage())!=0?2:1;
    return static_cast<signed char>(AvailableSkinNumbers[index%static_cast<signed char>(NumAvailableSkinNumbers)]);
}
// PC00747E60..00747EB2.
int CarTypeInfo::GetRandomSkin(unsigned int* state)
{
    if (!state) state=&bDefaultSeed;
    if (static_cast<int>(UsageType)==1)
        return static_cast<int>(GetCurrentLanguage())!=0?2:1;
    if (!NumAvailableSkinNumbers) return 0;
    return static_cast<signed char>(AvailableSkinNumbers[bRandom(static_cast<signed char>(NumAvailableSkinNumbers),state)]);
}
// PC007517C0..007517C1. Original PC body is an actual empty source procedure.
void GenerateMissingCarParts()
{
}
// PC00739ED0..00739F31. Original release build retains both resource lookups.
void PrintUsedCarTextureInfo(UsedCarTextureInfo* info)
{
    for (int i=0;i<info->NumTexturesToLoadPerm;++i)
        GetTextureInfo(info->TexturesToLoadPerm[i],0,0);
    for (int i=0;i<info->NumTexturesToLoadTemp;++i)
        GetTextureInfo(info->TexturesToLoadTemp[i],0,0);
}
// PC00748230..007482D0.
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
// PC00748040..0074808B. Release PC retains the original slot-name traversal.
void RideInfo::DumpForPreset(FECarRecord* car )
{
    for (int i=0;i<139;++i) GetCarSlotNameFromID(i);
}

// PC00756E90..007571FD, including the two out-of-line attribute success tails.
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
            int kit_number=car_part->GetAppliedAttributeIParam(0x796C0CB0u,0);
            bSPrintf(buffer,"%s_KIT%02d_",CarTypeInfoArray[static_cast<int>(Type)].CarTypeName,kit_number);
            unsigned int base_hash=bStringHash(buffer);
            mPartsTable[46]=CarPartDB.NewGetCarPart(Type,46,bStringHash("DAMAGE0_FRONT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[49]=CarPartDB.NewGetCarPart(Type,49,bStringHash("DAMAGE0_REAR",static_cast<int>(base_hash)),0,-1);
            mPartsTable[47]=CarPartDB.NewGetCarPart(Type,47,bStringHash("DAMAGE0_FRONTLEFT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[48]=CarPartDB.NewGetCarPart(Type,48,bStringHash("DAMAGE0_FRONTRIGHT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[50]=CarPartDB.NewGetCarPart(Type,50,bStringHash("DAMAGE0_REARLEFT",static_cast<int>(base_hash)),0,-1);
            mPartsTable[51]=CarPartDB.NewGetCarPart(Type,51,bStringHash("DAMAGE0_REARRIGHT",static_cast<int>(base_hash)),0,-1);
            kit_number=car_part->GetAppliedAttributeIParam(0x796C0CB0u,0);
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

// PC007594A0..0075968F. Exact PC skipped slots and fallback order.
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

// Original MissingCarPart and table names: FDR30 0185BC94/0185BCA0.
// This PC table uses signed16-bit Type/Slot and an eight-byte stride.
struct MissingCarPart { short Type,Slot; unsigned int PartNameHash; };
#pragma data_seg(push, ".data$905")
MissingCarPart MissingCarPartTable[330]={
    {0,23,0xE8D2E5FFu},
    {1,23,0xE956A4F1u},
    {1,23,0xE956A4F2u},
    {1,23,0xE956A4F3u},
    {2,23,0x8F168B7Eu},
    {2,44,0xD9ABD542u},
    {5,44,0xC784955Eu},
    {9,23,0x2BD81027u},
    {9,23,0x2BD81028u},
    {9,23,0x2BD81029u},
    {9,23,0x2BD8102Au},
    {9,23,0x2BD8102Bu},
    {9,44,0x3B1AD10Fu},
    {9,63,0x991CEE62u},
    {9,63,0x7F1053D1u},
    {9,63,0x81657C72u},
    {9,63,0xC50B16AFu},
    {9,63,0xCC0A9092u},
    {9,63,0xCE5FB933u},
    {9,63,0x0B05D98Du},
    {9,63,0x75BBB14Du},
    {9,63,0x7810D9EEu},
    {9,63,0x7A66028Fu},
    {9,63,0x12055370u},
    {9,63,0x1904CD53u},
    {9,63,0x5CAA6790u},
    {9,63,0x1307AB39u},
    {9,63,0x87841C3Au},
    {9,63,0xB99CE957u},
    {9,63,0x17123C5Au},
    {9,63,0x8B8EAD5Bu},
    {9,63,0x60322775u},
    {9,63,0x7CBB2B30u},
    {9,63,0x860FCDB4u},
    {9,63,0xBE0B9CCCu},
    {9,63,0x0D5B022Eu},
    {9,63,0x5A553EEFu},
    {9,63,0x4115E735u},
    {9,63,0xB5925836u},
    {9,63,0x2A0EC937u},
    {9,63,0xBDA77A78u},
    {9,63,0x1B1CCD7Bu},
    {9,63,0x4D359A98u},
    {9,63,0x9E8B3A38u},
    {9,63,0x707CFE3Cu},
    {9,63,0xD4AE9876u},
    {9,63,0x5C279654u},
    {9,63,0xD8B92997u},
    {12,23,0xB2C9E987u},
    {12,23,0xB2C9E988u},
    {12,23,0xB2C9E989u},
    {12,44,0xF105F72Du},
    {15,23,0xABA9EEC4u},
    {15,44,0xB58A8E48u},
    {21,44,0x1807EFB0u},
    {22,23,0x8E197287u},
    {22,23,0x8E197288u},
    {22,23,0x8E197289u},
    {22,23,0x8E19728Au},
    {22,23,0x8E19728Bu},
    {22,44,0x74304F6Fu},
    {22,63,0xFB5E50C2u},
    {22,63,0x7733CE31u},
    {22,63,0x7988F6D2u},
    {22,63,0xBD2E910Fu},
    {22,63,0xC42E0AF2u},
    {22,63,0xC6833393u},
    {22,63,0x032953EDu},
    {22,63,0x6DDF2BADu},
    {22,63,0x7034544Eu},
    {22,63,0x72897CEFu},
    {22,63,0x0A28CDD0u},
    {22,63,0x112847B3u},
    {22,63,0x54CDE1F0u},
    {22,63,0x7F658999u},
    {22,63,0xF3E1FA9Au},
    {22,63,0x25FAC7B7u},
    {22,63,0x83701ABAu},
    {22,63,0xF7EC8BBBu},
    {22,63,0xCC9005D5u},
    {22,63,0x74DEA590u},
    {22,63,0x7E334814u},
    {22,63,0xB62F172Cu},
    {22,63,0x057E7C8Eu},
    {22,63,0x5278B94Fu},
    {22,63,0xAD73C595u},
    {22,63,0x21F03696u},
    {22,63,0x966CA797u},
    {22,63,0x2A0558D8u},
    {22,63,0x877AABDBu},
    {22,63,0xB99378F8u},
    {22,63,0x0AE91898u},
    {22,63,0xDCDADC9Cu},
    {22,63,0x410C76D6u},
    {22,63,0xC88574B4u},
    {22,63,0x451707F7u},
    {23,44,0xA03CC930u},
    {40,23,0x46E0B5BCu},
    {40,23,0x46E0B5BDu},
    {40,23,0x46E0B5BEu},
    {40,23,0x46E0B5BFu},
    {40,23,0x46E0B5C0u},
    {40,44,0x903256C4u},
    {40,63,0xB42593F7u},
    {40,63,0x7ED8B2A6u},
    {40,63,0x812DDB47u},
    {40,63,0xC4D37584u},
    {40,63,0xCBD2EF67u},
    {40,63,0xCE281808u},
    {40,63,0x0ACE3862u},
    {40,63,0x75841022u},
    {40,63,0x77D938C3u},
    {40,63,0x7A2E6164u},
    {40,63,0x11CDB245u},
    {40,63,0x18CD2C28u},
    {40,63,0x5C72C665u},
    {40,63,0x91D015EEu},
    {40,63,0x064C86EFu},
    {40,63,0x3865540Cu},
    {40,63,0x95DAA70Fu},
    {40,63,0x0A571810u},
    {40,63,0xDEFA922Au},
    {40,63,0x7C838A05u},
    {40,63,0x85D82C89u},
    {40,63,0xBDD3FBA1u},
    {40,63,0x0D236103u},
    {40,63,0x5A1D9DC4u},
    {40,63,0xBFDE51EAu},
    {40,63,0x345AC2EBu},
    {40,63,0xA8D733ECu},
    {40,63,0x3C6FE52Du},
    {40,63,0x99E53830u},
    {40,63,0xCBFE054Du},
    {40,63,0x1D53A4EDu},
    {40,63,0xEF4568F1u},
    {40,63,0x5377032Bu},
    {40,63,0xDAF00109u},
    {40,63,0x5781944Cu},
    {41,23,0x804DA256u},
    {41,23,0x804DA257u},
    {41,23,0x804DA258u},
    {41,23,0x804DA259u},
    {41,23,0x804DA25Au},
    {41,44,0x6452F99Eu},
    {41,63,0xED928091u},
    {41,63,0xC7332DC0u},
    {41,63,0xC9885661u},
    {41,63,0x0D2DF09Eu},
    {41,63,0x142D6A81u},
    {41,63,0x16829322u},
    {41,63,0x5328B37Cu},
    {41,63,0xBDDE8B3Cu},
    {41,63,0xC033B3DDu},
    {41,63,0xC288DC7Eu},
    {41,63,0x5A282D5Fu},
    {41,63,0x6127A742u},
    {41,63,0xA4CD417Fu},
    {41,63,0x776AF2C8u},
    {41,63,0xEBE763C9u},
    {41,63,0x1E0030E6u},
    {41,63,0x7B7583E9u},
    {41,63,0xEFF1F4EAu},
    {41,63,0xC4956F04u},
    {41,63,0xC4DE051Fu},
    {41,63,0xCE32A7A3u},
    {41,63,0x062E76BBu},
    {41,63,0x557DDC1Du},
    {41,63,0xA27818DEu},
    {41,63,0xA5792EC4u},
    {41,63,0x19F59FC5u},
    {41,63,0x8E7210C6u},
    {41,63,0x220AC207u},
    {41,63,0x7F80150Au},
    {41,63,0xB198E227u},
    {41,63,0x02EE81C7u},
    {41,63,0xD4E045CBu},
    {41,63,0x3911E005u},
    {41,63,0xC08ADDE3u},
    {41,63,0x3D1C7126u},
    {47,23,0x97C932E7u},
    {47,44,0xD2748D4Bu},
    {49,23,0x3D86CE7Eu},
    {49,23,0x3D86CE7Fu},
    {49,23,0x3D86CE80u},
    {49,23,0x3D86CE81u},
    {49,23,0x3D86CE82u},
    {49,44,0x80F756C6u},
    {49,63,0xAACBACB9u},
    {49,63,0xB76803E8u},
    {49,63,0xB9BD2C89u},
    {49,63,0xFD62C6C6u},
    {49,63,0x046240A9u},
    {49,63,0x06B7694Au},
    {49,63,0x435D89A4u},
    {49,63,0xAE136164u},
    {49,63,0xB0688A05u},
    {49,63,0xB2BDB2A6u},
    {49,63,0x4A5D0387u},
    {49,63,0x515C7D6Au},
    {49,63,0x950217A7u},
    {49,63,0x608DF7F0u},
    {49,63,0xD50A68F1u},
    {49,63,0x0723360Eu},
    {49,63,0x64988911u},
    {49,63,0xD914FA12u},
    {49,63,0xADB8742Cu},
    {49,63,0xB512DB47u},
    {49,63,0xBE677DCBu},
    {49,63,0xF6634CE3u},
    {49,63,0x45B2B245u},
    {49,63,0x92ACEF06u},
    {49,63,0x8E9C33ECu},
    {49,63,0x0318A4EDu},
    {49,63,0x779515EEu},
    {49,63,0x0B2DC72Fu},
    {49,63,0x68A31A32u},
    {49,63,0x9ABBE74Fu},
    {49,63,0xEC1186EFu},
    {49,63,0xBE034AF3u},
    {49,63,0x2234E52Du},
    {49,63,0xA9ADE30Bu},
    {49,63,0x263F764Eu},
    {50,44,0xCFEF89CEu},
    {52,23,0xFD1F047Cu},
    {52,23,0xFD1F047Du},
    {52,23,0xFD1F047Eu},
    {55,23,0x3AD7B64Bu},
    {55,23,0x3AD7B64Cu},
    {55,23,0x3AD7B64Du},
    {55,23,0x3AD7B64Eu},
    {55,23,0x3AD7B64Fu},
    {55,44,0x3CDB89B3u},
    {55,63,0xA81C9486u},
    {55,63,0x4C9212F5u},
    {55,63,0x4EE73B96u},
    {55,63,0x928CD5D3u},
    {55,63,0x998C4FB6u},
    {55,63,0x9BE17857u},
    {55,63,0xD88798B1u},
    {55,63,0x433D7071u},
    {55,63,0x45929912u},
    {55,63,0x47E7C1B3u},
    {55,63,0xDF871294u},
    {55,63,0xE6868C77u},
    {55,63,0x2A2C26B4u},
    {55,63,0xE5B8C7DDu},
    {55,63,0x5A3538DEu},
    {55,63,0x8C4E05FBu},
    {55,63,0xE9C358FEu},
    {55,63,0x5E3FC9FFu},
    {55,63,0x32E34419u},
    {55,63,0x4A3CEA54u},
    {55,63,0x53918CD8u},
    {55,63,0x8B8D5BF0u},
    {55,63,0xDADCC152u},
    {55,63,0x27D6FE13u},
    {55,63,0x13C703D9u},
    {55,63,0x884374DAu},
    {55,63,0xFCBFE5DBu},
    {55,63,0x9058971Cu},
    {55,63,0xEDCDEA1Fu},
    {55,63,0x1FE6B73Cu},
    {55,63,0x713C56DCu},
    {55,63,0x432E1AE0u},
    {55,63,0xA75FB51Au},
    {55,63,0x2ED8B2F8u},
    {55,63,0xAB6A463Bu},
    {58,23,0x6267CEFBu},
    {58,23,0x6267CEFCu},
    {58,23,0x6267CEFDu},
    {58,23,0x6267CEFEu},
    {58,23,0x6267CEFFu},
    {58,44,0xDA42E063u},
    {58,63,0x988B17A5u},
    {58,63,0x9AE04046u},
    {58,63,0xDE85DA83u},
    {58,63,0xE5855466u},
    {58,63,0xE7DA7D07u},
    {58,63,0x24809D61u},
    {58,63,0x8F367521u},
    {58,63,0x918B9DC2u},
    {58,63,0x93E0C663u},
    {58,63,0x2B801744u},
    {58,63,0x327F9127u},
    {58,63,0x76252B64u},
    {58,63,0xDDA3CE8Du},
    {58,63,0x52203F8Eu},
    {58,63,0x84390CABu},
    {58,63,0xE1AE5FAEu},
    {58,63,0x562AD0AFu},
    {58,63,0x2ACE4AC9u},
    {58,63,0x9635EF04u},
    {58,63,0x9F8A9188u},
    {58,63,0xD78660A0u},
    {58,63,0x26D5C602u},
    {58,63,0x73D002C3u},
    {58,63,0x0BB20A89u},
    {58,63,0x802E7B8Au},
    {58,63,0xF4AAEC8Bu},
    {58,63,0x88439DCCu},
    {58,63,0xE5B8F0CFu},
    {58,63,0x17D1BDECu},
    {58,63,0x69275D8Cu},
    {58,63,0x3B192190u},
    {58,63,0x9F4ABBCAu},
    {58,63,0x26C3B9A8u},
    {58,63,0xA3554CEBu},
    {59,23,0x5C7E635Eu},
    {59,23,0x5C7E635Fu},
    {59,23,0x5C7E6360u},
    {59,44,0x74D5E864u},
    {60,44,0x8C8460B1u},
    {62,23,0xAE31399Cu},
    {65,23,0xAAB1F8E2u},
    {65,44,0x300B9D26u},
    {66,44,0x9806A3FBu},
    {67,23,0x6EA1C69Eu},
    {69,23,0x544EDD9Au},
    {69,23,0x544EDD9Bu},
    {69,23,0x544EDD9Cu},
    {69,23,0x544EDD9Du},
    {69,23,0x544EDD9Eu},
    {69,44,0x14D85B62u},
    {69,63,0x7E0A5DC3u},
    {69,63,0x7BB53522u},
    {69,63,0x6D35C7EBu},
    {69,63,0xF8B956EAu},
    {70,44,0x932DC043u},
    {74,23,0x8A67D06Eu},
    {74,44,0x1D49C032u},
};
#pragma data_seg(pop)

// PC007596E0..007597F1. At most15 attempts; the selected part pointer
// persists between attempts exactly as in the original PC loop.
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
            if (part->GetBrandNameHash()==0x03797533u) continue;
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

// PC0075B220..0075B312. Case2 deliberately falls through into case1.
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

// PC007598D0..0075998B. No new null guard for an invalid preset car type:
// the original PC dereferences the failed CarTypeInfo lookup as well.
void RideInfo::FillWithPreset(unsigned int hash)
{
    PresetCar* car=FindFEPresetCar(hash);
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

// PC00748170..0074821C. CurrentRideInfo invokes its original default constructor.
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
