#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"
class bChunk;
class FECarRecord;

enum CarType;
// Original FDR23 raw0136ABB8; native CarTypeInfo+94 retains this enum.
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
static_assert(sizeof(CarType) == 4 && sizeof(CarUsageType) == 4, "Car type widths");
static_assert(sizeof(CarRenderUsage) == 4 && sizeof(CARPART_LOD) == 4, "Car render widths");
static_assert(sizeof(CAR_SLOT_ID) == 4 && sizeof(CARPART_ID) == 4, "Car ID widths");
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

// Original declarations from CarInfo.hpp. The PC accesses below use the
// fourteen-byte packed part record, 208-byte type record, and 784-byte ride.
class CarPart
{
public:
    unsigned short PartNameHashBot, PartNameHashTop;
    unsigned char PartID, GroupNumber_UpgradeLevel;
    unsigned char BaseModelNameHashSelector, CarTypeNameHashIndex;
    unsigned short NameOffset, AttributeTableOffset, ModelNameHashTableOffset;
    const char* GetName();
    unsigned int GetPartNameHash() { return (static_cast<unsigned int>(PartNameHashTop)<<16)|PartNameHashBot; }
    // PC00747D60..00747D64, original header line801.
    signed char GetPartID() { return static_cast<signed char>(PartID); }
    signed char GetUpgradeLevel() { return static_cast<signed char>(GroupNumber_UpgradeLevel>>5); }
    signed char GetGroupNumber() { return static_cast<signed char>(GroupNumber_UpgradeLevel&31); }
    signed char GetSpokeCount()
    {
        int count=GetAppliedAttributeIParam(0x1B0EA1A9u,0);
        if (count<0) count=-count;
        return static_cast<signed char>(count);
    }
    unsigned int GetCarTypeNameHash();
    unsigned int GetModelNameHash(int model, int lod);
    // PC 0074D0D0; original header scope 0185D4B8, line 792.
    unsigned int GetTextureNameHash();
    unsigned int GetAppliedAttributeUParam(unsigned int name, unsigned int defaultValue);
    int GetAppliedAttributeIParam(unsigned int name, int defaultValue);
    float GetAppliedAttributeFParam(unsigned int name, float defaultValue);
    const char* GetAppliedAttributeString(unsigned int name, const char* defaultValue);
    CarPartAttribute* GetFirstAppliedAttribute(unsigned int name);
    CarPartAttribute* GetLastAppliedAttribute(unsigned int name);
    CarPartAttribute* GetNextAppliedAttribute(unsigned int name,CarPartAttribute* previous);
    CarPartAttribute* GetPrevAppliedAttribute(unsigned int name,CarPartAttribute* next);
    int HasAppliedAttribute(unsigned int name);
    // PC 0074D070; original header scope 0185570C, line 791.
    unsigned int GetBrandNameHash() { CarPartAttribute* attribute=GetAttribute(0xEBB03E66u,0); return attribute?attribute->Params.uParam:0; }
    // PC 0074D130; original header scope 017F7224, line 793.
    unsigned int GetLightMaterialNameHash() { return GetAppliedAttributeUParam(0x6BA02C05u,0); }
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
    // Original own header line907; PC00756909..0075690F, repeated33 times.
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
    const char* GetCarPartIDName(int part);
    int GetPartIndex(unsigned int type,int part,unsigned int nameHash);
    int GetPartIndex(CarPart* part);
    CarPart* GetCarPartByIndex(int index);
    int NewGetNumCarParts(CarType type,int slot,unsigned int nameHash,int level);
    CarPart* NewGetCarPart(CarType type,int slot,unsigned int nameHash,CarPart* previous,int level);
    CarPart* NewGetFirstCarPart(CarType type,int slot,unsigned int nameHash,int level);
    CarPart* NewGetLastCarPart(CarType type,int slot,unsigned int nameHash,int level);
    CarPart* NewGetPrevCarPart(CarPart* part,CarType type,int slot,unsigned int nameHash,int level);
    CarPart* NewGetNextCarPart(CarPart* part,CarType type,int slot,unsigned int nameHash,int level);
    unsigned int GetCarTypeNameHash(CarType type);
    CarType GetCarType(unsigned int nameHash);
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
    // PC00739911..00739917, original header line1014.
    CarType GetCarType() { return Type; }
    // PC0075F909..0075F90F, original header line1015.
    CarUsageType GetCarUsageType() { return UsageType; }
    int GetNumAvailableSkins();
    int GetAvailableSkin(int index);
    int GetRandomSkin(unsigned int* state);
};

class RideInfo
{
public:
    // Original CarInfo.hpp line1122, PC00748174..00748188.
    RideInfo() { Init(static_cast<CarType>(-1),static_cast<CarRenderUsage>(0),0,0); }
    // Original CarInfo.hpp line1123, exact overload(CarType,int,int,int).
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
    // PC0075F8B0; original own CarInfo.hpp line1127.
    CARPART_LOD GetMinLodLevel() const { return mMinLodLevel; }
    // PC0075F8B9; original own CarInfo.hpp line1128.
    CARPART_LOD GetMaxLodLevel() const { return mMaxLodLevel; }
    // PC0075F8A2; original own CarInfo.hpp line1125.
    CARPART_LOD GetMinFELodLevel() const { return mMinFELodLevel; }
    // PC0075F8AB; original own CarInfo.hpp line1126.
    CARPART_LOD GetMaxFELodLevel() const { return mMaxFELodLevel; }
    // PC0074ECB8; original own CarInfo.hpp line1130.
    CARPART_LOD GetMaxLicenseLodLevel() const { return mMaxLicenseLodLevel; }
    // PC0075F8C5; original own CarInfo.hpp line1132.
    CARPART_LOD GetMinReflectionLodLevel() const { return mMinReflectionLodLevel; }
    // PC0074F388; original own CarInfo.hpp line1138.
    CARPART_LOD GetMaxTireLodLevel() const { return mMaxTireLodLevel; }
    // PC0074FCB6; original own CarInfo.hpp line1139.
    CARPART_LOD GetMaxBrakeLodLevel() const { return mMaxBrakeLodLevel; }
    // PC0074ED8E; original own CarInfo.hpp line1140.
    CARPART_LOD GetMaxSpoilerLodLevel() const { return mMaxSpoilerLodLevel; }
    // PC0074EE90; original own CarInfo.hpp line1141.
    CARPART_LOD GetMaxRoofScoopLodLevel() const { return mMaxRoofScoopLodLevel; }
    CarPart* GetPart(int slot) const;
    CarPart* GetInstalledPart(int slot) const { return mPartsTable[slot]; }
    int GetSpecialLODRangeForCarSlot(int slot, CARPART_LOD* first, CARPART_LOD* last, bool frontEnd);
    int IsPartEnabled(int slot);
    int IsUsingCompositeSkin();
    unsigned int GetCompositeSkinNameHash();
    unsigned int GetCompositeWheelNameHash();
    unsigned int GetCompositeSpinnerNameHash();
    void SetCompositeNameHash(int index);
    void SetCompositeSkinNameHash(unsigned int hash);
    void SetCompositeWheelNameHash(unsigned int hash);
    void SetCompositeSpinnerNameHash(unsigned int hash);
    unsigned char NumbersInstalled();
    unsigned char VinylsInstalled();
    float DecalsInstalledPercent();
    unsigned int GetSkinNameHash();
    unsigned int GetCollisionVolumeNameHash();
    unsigned int GetDefaultCollisionVolumeNameHash();
    void UpdatePartsEnabled();
    CarPart* SetPart(int slot,CarPart* part,bool updateEnabled);
    void SetUpgradePart(CAR_SLOT_ID slot,int level);
    void SetStockParts();
    void SetRandomParts();
    void SetRandomPart(CAR_SLOT_ID slot,int level);
    void SetRandomPaint();
    void FillWithPreset(unsigned int hash);
    void DumpForPreset(FECarRecord*);
    // PC0075C6D6..0075C6DC, original own header line1161.
    CarRenderUsage GetCarRenderUsage() { return mMyCarRenderUsage; }
    // PC0075C4E4..0075C4EA, original own header line1158.
    int GetCarLoaderHandle() { return mMyCarLoaderHandle; }
    // PC0075D1C9..0075D1CF, original own header line1157.
    void SetCarLoaderHandle(int handle) { mMyCarLoaderHandle=handle; }
    // PC00742CEC..00742CF2, original header line1191.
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
// Original FDR30 type017B4648. PC ctor proves the full named864-byte layout;
// StartCoordinate is aligned16 at+340, not the upstream guessed+338.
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
    DriverInfo(int,DriverTypeEnum,RideInfo*,const char*,int,int,int);
    void DoSnapshot(ReplaySnapshot*);
    signed char GetSkillLevel();
    // Original own header line1407, PC007481CE..007481D9/+1E3..+1E9.
    void SetRideInfo(RideInfo* new_ride_info)
    {
        CurrentRideInfo=*new_ride_info;
        DesiredCarType=CurrentRideInfo.Type;
    }
};
static_assert(sizeof(DriverInfo)==864,"PC named driver storage through StartAngle+350");
void GetUsedCarTextureInfo(UsedCarTextureInfo* info,RideInfo* ride,int frontEnd);
int UsedCarTextureAddToTable(unsigned int* table,int count,int maximum,unsigned int hash);
int GetTempCarSkinTextures(unsigned int* hashes,int count,int maximum,RideInfo* ride);
int LoaderFEPresetCars(bChunk* chunk);
int UnloaderFEPresetCars(bChunk* chunk);
int GetNumPresetCars();
PresetCar* GetPresetCarAt(int index);
PresetCar* FindFEPresetCar(unsigned int hash);
char* GetDriverTypeName(DriverTypeEnum type);
static_assert(sizeof(UsedCarTextureInfo)==896,"PC texture-info storage 0x380");
static_assert(sizeof(PresetCar)==656,"PC preset chunk stride 0x290");

extern CarTypeInfo* CarTypeInfoArray;
extern CarPartDatabase CarPartDB;
extern CarPartPack* MasterCarPartPack;
inline unsigned int CarPart::GetTextureNameHash()
{
    if (AttributeTableOffset == 0xffff) return 0;
    const CarPartAttributeTable* table = reinterpret_cast<const CarPartAttributeTable*>(
        reinterpret_cast<const short*>(MasterCarPartPack->AttributeTableTable) + AttributeTableOffset);
    for (int i = 0; i < table->NumAttributes; ++i)
    {
        const CarPartAttribute* attribute = MasterCarPartPack->AttributesTable + table->AttributeOffsetTable[i];
        if (attribute->NameHash == 0x10C98090u)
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
static_assert(sizeof(CarPart) == 14, "PC part record");
static_assert(sizeof(CarPartPack)==60,"PC part-pack fields through NumParts at +0x38");
static_assert(sizeof(CarTypeInfo) == 208, "PC type stride 0xD0");
static_assert(sizeof(RideInfo) == 784, "PC ride copy: 0xC4 dwords");

static_assert(sizeof(CarPartDatabase)==284,"PC paint/vinyl indexes at +0x14..+0x11B");

// PC 00739C80 | PS2 IsPartEnabled__8RideInfoi
inline int RideInfo::IsPartEnabled(int slot)
{
    return mPartsEnabled[slot];
}

// PC 00739D40 | PS2 GetCompositeSkinNameHash__8RideInfo
inline unsigned int RideInfo::GetCompositeSkinNameHash()
{
    return mCompositeSkinHash;
}

// PC 00739D80 | PS2 GetCompositeWheelNameHash__8RideInfo
inline unsigned int RideInfo::GetCompositeWheelNameHash()
{
    return mCompositeWheelHash;
}

// PC 00739DC0 | PS2 IsUsingCompositeSkin__8RideInfo
inline int RideInfo::IsUsingCompositeSkin()
{
    return mCompositeSkinHash!=0;
}

// PC 00747A70 | PS2 GetAppliedAttributeString__7CarPartUiPCc
inline const char* CarPart::GetAppliedAttributeString(unsigned int namehash,const char* default_string)
{
    CarPartAttribute* attribute=GetAttribute(namehash,0);
    return attribute?CarPartStringTable+4*attribute->Params.uParam:default_string;
}

// PC 00739920 | PS2 GetCarTypeName__F7CarType
inline char* GetCarTypeName(CarType car_type)
{
    return CarTypeInfoArray[static_cast<int>(car_type)].CarTypeName;
}
