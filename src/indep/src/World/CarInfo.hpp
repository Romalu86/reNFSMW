#pragma once
#include "../Identifiers/CarRenderingFlags.hpp"
#include "../Identifiers/Vehicles.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"
class bChunk;
class FECarRecord;

enum CarType;

enum CarUsageType
{
    CAR_USAGE_TYPE_RACING = 0,
    CAR_USAGE_TYPE_COP = 1,
    CAR_USAGE_TYPE_TRAFFIC = 2,
    CAR_USAGE_TYPE_WHEELS = 3,
    CAR_USAGE_TYPE_UNIVERSAL = 4
};
enum CarRenderUsage;
enum CARPART_LOD;
enum CAR_SLOT_ID;
bool CarInfo_IsSkinned(CarType type);
unsigned int CarInfo_GetResourcePool(bool reserveBlock);
int CarInfo_GetMaxCompositingBufferSize();
enum CARPART_ID;

class CarPartAttribute
{
public:
    unsigned int NameHash;
    union { float fParam; int iParam; unsigned int uParam; } Params;
};
class CarPartAttributeTable
{
public:
    short NumAttributes;
    short AttributeOffsetTable[1];
};
class CarPartModelTable
{
public:
    unsigned char TemplatedNameHashes, pad;
    unsigned short MiddleStringOffset;
    const char* ModelNames[1][5];
    unsigned int GetModelNameHash(unsigned int baseNameHash,int model,int lod);
};

class CarPart
{
public:
    unsigned short PartNameHashBot, PartNameHashTop;
    unsigned char PartID, GroupNumber_UpgradeLevel;
    unsigned char BaseModelNameHashSelector, CarTypeNameHashIndex;
    unsigned short NameOffset, AttributeTableOffset, ModelNameHashTableOffset;
    const char* GetName();
    unsigned int GetPartNameHash() { return (static_cast<unsigned int>(PartNameHashTop)<<16)|PartNameHashBot; }

    signed char GetPartID() { return static_cast<signed char>(PartID); }
    signed char GetUpgradeLevel() { return static_cast<signed char>(GroupNumber_UpgradeLevel>>5); }
    signed char GetGroupNumber() { return static_cast<signed char>(GroupNumber_UpgradeLevel&31); }
    signed char GetSpokeCount()
    {
        int count=GetAppliedAttributeIParam(CAR_PART_KEY_SPOKE_COUNT,0);
        if (count<0) count=-count;
        return static_cast<signed char>(count);
    }
    unsigned int GetCarTypeNameHash();
    unsigned int GetModelNameHash(int model_num, int lod);

    unsigned int GetTextureNameHash();
    unsigned int GetAppliedAttributeUParam(unsigned int name, unsigned int defaultValue);
    int GetAppliedAttributeIParam(unsigned int name, int defaultValue);
    float GetAppliedAttributeFParam(unsigned int name, float defaultValue);
    const char* GetAppliedAttributeString(unsigned int name, const char* defaultValue);
    CarPartAttribute* GetFirstAppliedAttribute(unsigned int namehash);
    CarPartAttribute* GetLastAppliedAttribute(unsigned int namehash);
    CarPartAttribute* GetNextAppliedAttribute(unsigned int name,CarPartAttribute* previous);
    CarPartAttribute* GetPrevAppliedAttribute(unsigned int name,CarPartAttribute* next);
    int HasAppliedAttribute(unsigned int namehash);

    unsigned int GetBrandNameHash() { CarPartAttribute* attribute=GetAttribute(CAR_PART_KEY_BRAND_NAME,0); return attribute?attribute->Params.uParam:0; }

    unsigned int GetLightMaterialNameHash() { return GetAppliedAttributeUParam(CAR_PART_KEY_LIGHT_MATERIAL_NAME,0); }
    void Print();
private:
    CarPartAttribute* GetAttribute(unsigned int name,CarPartAttribute* previous);
};

class CarPartPack : public bTNode<CarPartPack>
{
public:
    unsigned int Version;
    const char* StringTable;
    unsigned int StringTableSize;
    CarPartAttributeTable* AttributeTableTable;
    unsigned int NumAttributeTables;
    CarPartAttribute* AttributesTable;
    unsigned int NumAttributes;
    unsigned int* TypeNameTable;
    unsigned int NumTypeNames;
    CarPartModelTable* ModelTable;
    unsigned int NumModelTables;
    CarPart* PartsTable;
    unsigned int NumParts;
};
struct CarPartIndex
{
    CarPart* Part;
    int NumParts;

    CarPartIndex() { Part=0;NumParts=0; }
};
class CarPartDatabase
{
public:
    bTList<CarPartPack> CarPartPackList;
    int NumPacks,NumParts,NumBytes;
    CarPartIndex PaintPart_Gloss[3],PaintPart_Metallic[3],PaintPart_Pearl[3];
    CarPartIndex PaintPart_Vinyl[3],PaintPart_Rims[3],PaintPart_Caliper[3];
    CarPartIndex VinylPart_All[3],VinylPart_Body[3],VinylPart_Hood[3];
    CarPartIndex VinylPart_Side[3],VinylPart_Manufacturer[3];
    const char* GetCarPartIDName(int car_part_id);
    int GetPartIndex(unsigned int type,int part,unsigned int nameHash);
    int GetPartIndex(CarPart* car_part);
    CarPart* GetCarPartByIndex(int index);
    int NewGetNumCarParts(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upgrade_level);
    CarPart* NewGetCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,CarPart* prev_part,int upg_level);
    CarPart* NewGetFirstCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level);
    CarPart* NewGetLastCarPart(CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level);
    CarPart* NewGetPrevCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level);
    CarPart* NewGetNextCarPart(CarPart* car_part,CarType car_type,int car_slot_id,unsigned int car_part_namehash,int upg_level);
    unsigned int GetCarTypeNameHash(CarType car_type);
    CarType GetCarType(unsigned int car_type_name_hash);
};

struct CarTypeInfo
{
    char CarTypeName[16], BaseModelName[16], GeometryFilename[32], ManufacturerName[16];
    unsigned int CarTypeNameHash;
    float HeadlightFOV;
    unsigned char padHighPerformance, NumAvailableSkinNumbers, WhatGame, ConvertableFlag;
    unsigned char WheelOuterRadius, WheelInnerRadiusMin, WheelInnerRadiusMax, pad0;
    bVector4 HeadlightPosition, DriverRenderingOffset, InCarSteeringWheelRenderingOffset;
    CarType Type;
    CarUsageType UsageType;
    unsigned int CarMemTypeHash;
    signed char MaxInstances[5], WantToKeepLoaded[5], pad4[2];
    float MinTimeBetweenUses[5];
    char AvailableSkinNumbers[10];
    unsigned char DefaultSkinNumber, Skinnable;
    int Padding, DefaultBasePaint;

    CarType GetCarType() { return Type; }

    CarUsageType GetCarUsageType() { return UsageType; }
    int GetNumAvailableSkins();
    int GetAvailableSkin(int index);
    int GetRandomSkin(unsigned int* state);
};

class RideInfo
{
public:

    RideInfo() { Init(static_cast<CarType>(-1),static_cast<CarRenderUsage>(0),0,0); }

    RideInfo(CarType valueType,int usageKind,int dash,int damage)
    { Init(valueType,static_cast<CarRenderUsage>(usageKind),dash,damage); }
    CarType Type;
    unsigned char InstanceIndex, HasDash, CanBeVertexDamaged, SkinType;
private:
    CARPART_LOD mMinLodLevel, mMaxLodLevel, mMinFELodLevel, mMaxFELodLevel;
    CARPART_LOD mMaxLicenseLodLevel, mMinTrafficDiffuseLodLevel;
    CARPART_LOD mMinShadowLodLevel, mMaxShadowLodLevel, mMaxTireLodLevel;
    CARPART_LOD mMaxBrakeLodLevel, mMaxSpoilerLodLevel, mMaxRoofScoopLodLevel, mMinReflectionLodLevel;
    unsigned int mCompositeSkinHash, mCompositeWheelHash, mCompositeSpinnerHash;
    CarPart* mPartsTable[139];
    signed char mPartsEnabled[139];
    CarPart* PreviewPart;
    int mMyCarLoaderHandle;
    CarRenderUsage mMyCarRenderUsage;
    unsigned char mSpecialLODBehavior;
public:

    CARPART_LOD GetMinLodLevel() const { return mMinLodLevel; }

    CARPART_LOD GetMaxLodLevel() const { return mMaxLodLevel; }

    CARPART_LOD GetMinFELodLevel() const { return mMinFELodLevel; }

    CARPART_LOD GetMaxFELodLevel() const { return mMaxFELodLevel; }

    CARPART_LOD GetMaxLicenseLodLevel() const { return mMaxLicenseLodLevel; }

    CARPART_LOD GetMinReflectionLodLevel() const { return mMinReflectionLodLevel; }

    CARPART_LOD GetMaxTireLodLevel() const { return mMaxTireLodLevel; }

    CARPART_LOD GetMaxBrakeLodLevel() const { return mMaxBrakeLodLevel; }

    CARPART_LOD GetMaxSpoilerLodLevel() const { return mMaxSpoilerLodLevel; }

    CARPART_LOD GetMaxRoofScoopLodLevel() const { return mMaxRoofScoopLodLevel; }
    CarPart* GetPart(int car_slot_id) const;
    CarPart* GetInstalledPart(int slot) const { return mPartsTable[slot]; }
    int GetSpecialLODRangeForCarSlot(int slot_id, CARPART_LOD* special_minimum, CARPART_LOD* special_maximum, bool in_front_end);
    int IsPartEnabled(int car_part_id);
    int IsUsingCompositeSkin();
    unsigned int GetCompositeSkinNameHash();
    unsigned int GetCompositeWheelNameHash();
    unsigned int GetCompositeSpinnerNameHash();
    void SetCompositeNameHash(int skin_number);
    void SetCompositeSkinNameHash(unsigned int namehash);
    void SetCompositeWheelNameHash(unsigned int namehash);
    void SetCompositeSpinnerNameHash(unsigned int namehash);
    unsigned char NumbersInstalled();
    unsigned char VinylsInstalled();
    float DecalsInstalledPercent();
    unsigned int GetSkinNameHash();
    unsigned int GetCollisionVolumeNameHash();
    unsigned int GetDefaultCollisionVolumeNameHash();
    void UpdatePartsEnabled();
    CarPart* SetPart(int car_slot_id,CarPart* car_part,bool update_enabled);
    void SetUpgradePart(CAR_SLOT_ID car_slot_id,int upg_level);
    void SetStockParts();
    void SetRandomParts();
    void SetRandomPart(CAR_SLOT_ID slot,int upgrade_level);
    void SetRandomPaint();
    void FillWithPreset(unsigned int preset_name_hash);
    void DumpForPreset(FECarRecord* car);

    CarRenderUsage GetCarRenderUsage() { return mMyCarRenderUsage; }

    int GetCarLoaderHandle() { return mMyCarLoaderHandle; }

    void SetCarLoaderHandle(int handle) { mMyCarLoaderHandle=handle; }

    CarPart* GetPreviewPart() { return PreviewPart; }
    void Init(CarType type,CarRenderUsage usage,int has_dash,int can_be_vertex_damaged);
};

struct UsedCarTextureInfo
{
    unsigned int TexturesToLoadPerm[87],TexturesToLoadTemp[87];
    int NumTexturesToLoadPerm,NumTexturesToLoadTemp;
    unsigned int MappedSkinHash,MappedSkinBHash,MappedGlobalHash,MappedWheelHash;
    unsigned int MappedSpinnerHash,MappedBadging,MappedSpoilerHash,MappedRoofScoopHash,MappedDashSkinHash;
    unsigned int MappedLightHash[11];
    unsigned int MappedTireHash,MappedRimHash,MappedRimBlurHash,MappedLicensePlateHash;
    unsigned int ReplaceSkinHash,ReplaceSkinBHash,ReplaceGlobalHash,ReplaceWheelHash;
    unsigned int ReplaceSpinnerHash,ReplaceSpoilerHash,ReplaceRoofScoopHash,ReplaceDashSkinHash;
    unsigned int ReplaceHeadlightHash[3],ReplaceHeadlightGlassHash[3];
    unsigned int ReplaceBrakelightHash[3],ReplaceBrakelightGlassHash[3],ReplaceReverselightHash[3];
    unsigned int ShadowHash;
};
struct __declspec(align(8)) PresetCar : public bTNode<PresetCar>
{
    char CarTypeName[32],PresetName[32];
    unsigned __int64 FEKey,VehicleKey;
    unsigned int FilterBits;
    int PhysicsLevel;
    int PartNameHashes[139];
};
enum DriverTypeEnum
{
    DRIVER_TYPE_NONE,DRIVER_TYPE_PLAYER,DRIVER_TYPE_AI_RACER,DRIVER_TYPE_TRAFFIC_CAR,
    DRIVER_TYPE_PARKED_CAR,DRIVER_TYPE_COP,DRIVER_TYPE_SUPER_COP
};
class ReplaySnapshot;

class DriverInfo
{
public:
    signed char nEliminatedRank,UniqueDriverNumber,Pad,StartingPosition;
    DriverTypeEnum DriverType;
    RideInfo CurrentRideInfo;
    signed char bOnlineDriver,SkillLevel,PersonalityType;
    float ReputationStars;
    CarType DesiredCarType;
    char DriverName[16];
    bool UseStartCoordinate;
    __declspec(align(16)) bVector3 StartCoordinate;
    unsigned short StartAngle;
    DriverInfo(int unique_driver_number,DriverTypeEnum driver_type,RideInfo* ride_info,const char* character_name,int skill_level,int personality_type,int starting_position);
    void DoSnapshot(ReplaySnapshot* snapshot);
    signed char GetSkillLevel();

    void SetRideInfo(RideInfo* new_ride_info)
    {
        CurrentRideInfo=*new_ride_info;
        DesiredCarType=CurrentRideInfo.Type;
    }
};

void GetUsedCarTextureInfo(UsedCarTextureInfo* info,RideInfo* ride,int frontEnd);
int UsedCarTextureAddToTable(unsigned int* table,int count,int maximum,unsigned int hash);
int GetTempCarSkinTextures(unsigned int* hashes,int count,int maximum,RideInfo* ride);
int LoaderFEPresetCars(bChunk* chunk);
int UnloaderFEPresetCars(bChunk* chunk);
int GetNumPresetCars();
PresetCar* GetPresetCarAt(int index);
PresetCar* FindFEPresetCar(unsigned int hash);
char* GetDriverTypeName(DriverTypeEnum type);

extern CarTypeInfo* CarTypeInfoArray;
extern CarPartDatabase CarPartDB;
extern CarPartPack* MasterCarPartPack;
inline unsigned int CarPart::GetTextureNameHash()
{
    if (AttributeTableOffset == CAR_PART_NO_TABLE_OFFSET) return 0;
    const CarPartAttributeTable* table = reinterpret_cast<const CarPartAttributeTable*>(
        reinterpret_cast<const short*>(MasterCarPartPack->AttributeTableTable) + AttributeTableOffset);
    for (int i = 0; i < table->NumAttributes; ++i)
    {
        const CarPartAttribute* attribute = MasterCarPartPack->AttributesTable + table->AttributeOffsetTable[i];
        if (attribute->NameHash == CAR_PART_KEY_TEXTURE_NAME)
            return attribute->Params.uParam;
    }
    return 0;
}

extern const char* CarPartStringTable;
extern unsigned int CarPartStringTableSize;
extern unsigned int* CarPartTypeNameHashTable;
extern unsigned int CarPartTypeNameHashTableSize;
extern CarPart* CarPartPartsTable;
extern CarPartModelTable* CarPartModelsTable;
extern CARPART_ID CarPartSlotMap[139];
extern signed char* CarSlotAnimHookupTable;
CARPART_ID GetCarPartFromSlot(CAR_SLOT_ID slot);
int ConvertVinylGroupNumberToVinylType(int group);
char GetCarPartLODChar(int lod);
unsigned char MapCarTypeNameHashToIndex(unsigned int hash);
char* GetCarTypeName(CarType type);
CarTypeInfo* GetCarTypeInfoFromHash(unsigned int hash);
int GetCarSlotAnim(CAR_SLOT_ID slot,int anim);
unsigned int* GetTypesFromSlot(CAR_SLOT_ID slot,CarType type);
CarPart* FindPartWithLevel(CarType type,CAR_SLOT_ID slot,int level);

inline int RideInfo::IsPartEnabled(int slot)
{
    return mPartsEnabled[slot];
}

inline unsigned int RideInfo::GetCompositeSkinNameHash()
{
    return mCompositeSkinHash;
}

inline unsigned int RideInfo::GetCompositeWheelNameHash()
{
    return mCompositeWheelHash;
}

inline int RideInfo::IsUsingCompositeSkin()
{
    return mCompositeSkinHash!=0;
}

inline const char* CarPart::GetAppliedAttributeString(unsigned int namehash,const char* default_string)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?CarPartStringTable+4*attribute->Params.uParam:default_string;
}

inline char* GetCarTypeName(CarType car_type)
{
    return CarTypeInfoArray[static_cast<int>(car_type)].CarTypeName;
}
