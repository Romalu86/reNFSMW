#pragma once
#include "attribsys.h"
struct CopFormationRecord;
// Original global record, raw0:006F8378. Native cops records have24-byte stride;
// CopType occupies the first16 bytes. This consumer placement is provisional.
struct CopCountRecord {
    Attrib::StringKey CopType;
    unsigned int Count;
    unsigned int Chance;
};
static_assert(sizeof(CopCountRecord) == 24, "PC cops record stride");

namespace Attrib { namespace Gen {

class pursuitlevels : public Instance {
public:
    // Original allocation overloads; declarations only, no new definition credit.
    // Native00402D50..00402D77.
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        return size > 0 ? AttribAlloc::Allocate(static_cast<unsigned int>(size), 0) : 0;
    }
    // Native00402D80..00402DAD.
    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), false);
        if (memory && size > 0)
            AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
    }
    float& roadblockhelichance() const;
    float& SearchModeHwyMPH() const
    {
        unsigned char* layoutSuffix = static_cast<unsigned char*>(mLayoutPtr) + 80;
        return reinterpret_cast<_LayoutStruct*>(layoutSuffix)->SearchModeHwyMPH;
    }
    unsigned int Num_cops() const;
    CopCountRecord& cops(unsigned int index) const;
    // Original copy overload, declaration-only; authored own-copy scope remains pending.
    // Native00402DB0..00402E0A copies the Instance then establishes its default layout.
    pursuitlevels(const pursuitlevels& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(200);
    }
    void Change(const Collection* c);
    pursuitlevels(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    pursuitlevels(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    pursuitlevels(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    float& EventWinHeatAdjust() const;
    float& MilestoneCompleteHeatAdjust() const;
    float& EvadeSuccessHeatAdjust() const;
    // Partial layout: PC named fields below begin 80 bytes later than PS2.
    // PC default layout is 200 bytes. This type is a partial named suffix view,
    // reached at byte offset80; unknown prefix/tail remain unnamed. Its sizeof
    // is not the native full layout size and establishes no allocating ABI.
    struct _LayoutStruct
    {
        float heliLOSdistance;
        float roadblockhelichance;
        float SirenMaxYelpTime;
        float roadblockprobability;
        float MilestoneCompleteHeatAdjust;
        float SirenMaxScreamTime;
        float SearchModeRoadblockChance;
        float HeliFuelTime;
        int FullEngagementCopCount;
        float TimeBetweenHeliActive;
        float TimePerHeatLevel;
        float SirenWailPeriod;
        float TimeBetweenCopSpawn;
        float EventWinHeatAdjust;
        int RepPointsPerMinute;
        float SearchModeCityMPH;
        float evadetimeout;
        float SearchModeHwyMPH;
        float FullEngagementRadius;
        int NumCopsToTriggerBackup;
        float BackupCallTimer;
        float SirenInitVariation;
        float EvadeSuccessHeatAdjust;
        float SirenInitMinPeriod;
        float frontLOSdistance;
        float TimeToHideInZone;
        float rearLOSdistance;
        float SirenScreamPeriod;
        float SearchModeRoadblockRadius;
    };
    float& evadetimeout() const
    {
        unsigned char* layoutSuffix = static_cast<unsigned char*>(mLayoutPtr) + 80;
        return reinterpret_cast<_LayoutStruct*>(layoutSuffix)->evadetimeout;
    }
    // PC 00402E90.
    static unsigned int ClassKey() { return 0x551E22B3u; }
    // PC 00704030.
    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }
    // PC 00402EB0; original own-header definition scope retained.
    float& BoxinDuration() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x858B1097u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402ED0; original own-header definition scope retained.
    float& BoxinTightness() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x67A15750u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402EF0; original own-header definition scope retained.
    float& BustSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x769E8D9Eu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402F10; original own-header definition scope retained.
    float& CollapseAggression() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x594E1492u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402F30; original own-header definition scope retained.
    int& CollapseInnerRadius() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x1E0AF662u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402F50; original own-header definition scope retained.
    float& CollapseOuterRadius() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x947542F2u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402F70; original own-header definition scope retained.
    float& CollapseSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xDB66950Cu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FEA00; original own-header definition scope retained.
    int& CTSFor911() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xA00DE933u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403080; original own-header definition scope retained.
    float& DestroyCopBonusTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xBEF78612u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403100; original own-header definition scope retained.
    float& HiddenZoneTimeMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x7FCEE250u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FEA20; original own-header definition scope retained.
    float& Lifetime911() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x0E823327u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403120; original own-header definition scope retained.
    int& MaxCopsCollapsing() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x0C77D463u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403140; original own-header definition scope retained.
    float& MeterDeadZoneBustedDistance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x8CE3219Fu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403160; original own-header definition scope retained.
    float& MeterDeadZoneEvadeDist() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xEDA0E29Cu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FEA40; original own-header definition scope retained.
    signed char& NumCiviHitsFor911() const
    {
        signed char* value = static_cast<signed char*>(GetAttributePointer(0x6E590F57u, 0));
        if (!value)
            value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403190; original own-header definition scope retained.
    int& NumPatrolCars() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x24F7A1BCu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004031E0; original own-header definition scope retained.
    float& roadblockspikechance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x5A318AF6u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403200; original own-header definition scope retained.
    float& RollingBlockDuration() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x5C9F5F55u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403220; original own-header definition scope retained.
    float& RollingBlockTightness() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xC146FC03u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403270; original own-header definition scope retained.
    float& SearchModeHeliSpawnChance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x3F11FBFCu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403320; original own-header definition scope retained.
    float& SpeedReactionTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x0F575B64u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403340; original own-header definition scope retained.
    float& StaggerFormationTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x7648C884u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403370; original own-header definition scope retained.
    float& TimeBetweenFirstFourSpawn() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x9BF0F433u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004033A0; original own-header definition scope retained.
    float& TimeInactiveFor911() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x06CB70D5u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00402F90; original own-header definition scope retained.
    CopFormationRecord& CopFormations(unsigned int index) const
    {
        CopFormationRecord* value = static_cast<CopFormationRecord*>(GetAttributePointer(0x5C2A7972u, index));
        if (!value)
            value = static_cast<CopFormationRecord*>(DefaultDataArea(12));
        return *value;
    }

    // PC 00402FB0.
    unsigned int Num_CopFormations() const { return Get(0x5C2A7972u).GetLength(); }

    // PC 00403240; original own-header definition scope retained.
    float& ScaleEscalationPerBucket(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x80DEB840u, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004030B0: actual layout field +0xB0; complete layout remains open.
    float& rearLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->rearLOSdistance; }

    float& frontLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->frontLOSdistance; }

    // PC 004030C0: actual layout field +0x70; complete layout remains open.
    int& FullEngagementCopCount() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->FullEngagementCopCount; }

    // PC 004030D0: actual layout field +0x98; complete layout remains open.
    float& FullEngagementRadius() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->FullEngagementRadius; }

    // PC 004030E0: actual layout field +0x6C; complete layout remains open.
    float& HeliFuelTime() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->HeliFuelTime; }

    // PC 004030F0: actual layout field +0x50; complete layout remains open.
    float& heliLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->heliLOSdistance; }

    // PC 00403180: actual layout field +0x9C; complete layout remains open.
    int& NumCopsToTriggerBackup() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->NumCopsToTriggerBackup; }

    // PC 004031C0: actual layout field +0x88; complete layout remains open.
    int& RepPointsPerMinute() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->RepPointsPerMinute; }

    // PC 004031D0: actual layout field +0x5C; complete layout remains open.
    float& roadblockprobability() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->roadblockprobability; }

    // PC 00403260: actual layout field +0x8C; complete layout remains open.
    float& SearchModeCityMPH() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeCityMPH; }

    // PC 004032B0: actual layout field +0xC0; complete layout remains open.
    float& SearchModeRoadblockRadius() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeRoadblockRadius; }

    // PC 004032E0: actual layout field +0x64; complete layout remains open.
    float& SirenMaxScreamTime() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenMaxScreamTime; }

    // PC 00403300: actual layout field +0xBC; complete layout remains open.
    float& SirenScreamPeriod() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenScreamPeriod; }

    // PC 00403310: actual layout field +0x7C; complete layout remains open.
    float& SirenWailPeriod() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenWailPeriod; }

    float& SirenInitVariation() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenInitVariation; }

    float& SirenInitMinPeriod() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenInitMinPeriod; }

    float& SirenMaxYelpTime() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenMaxYelpTime; }

    // PC 00403360: actual layout field +0x80; complete layout remains open.
    float& SearchModeRoadblockChance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeRoadblockChance; }
    float& BackupCallTimer() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->BackupCallTimer; }
    float& TimeBetweenCopSpawn() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimeBetweenCopSpawn; }

    // PC 00403390: actual layout field +0x74; complete layout remains open.
    float& TimeBetweenHeliActive() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimeBetweenHeliActive; }

    // PC 004033C0: actual layout field +0x78; complete layout remains open.
    float& TimePerHeatLevel() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimePerHeatLevel; }

    // PC 00402E80; explicit original destructor calls the Instance base destructor.
    ~pursuitlevels() {}

};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::pursuitlevels::pursuitlevels(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::pursuitlevels::pursuitlevels(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::pursuitlevels::pursuitlevels(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::pursuitlevels::EventWinHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->EventWinHeatAdjust;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::pursuitlevels::EvadeSuccessHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->EvadeSuccessHeatAdjust;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::pursuitlevels::MilestoneCompleteHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->MilestoneCompleteHeatAdjust;
}

// PC 00704045; R24 independent native audit in evidence.
inline void Attrib::Gen::pursuitlevels::Change(const Collection* c)
{
    Instance::Change(c);
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::pursuitlevels::Num_cops() const
{
    return static_cast<const Attrib::Private*>(mLayoutPtr)->GetLength();
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::pursuitlevels::roadblockhelichance() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->roadblockhelichance;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline CopCountRecord& Attrib::Gen::pursuitlevels::cops(unsigned int index) const
{
    const unsigned int nativeLength = static_cast<const Attrib::Private*>(mLayoutPtr)->GetLength();
    if (index < nativeLength)
        return reinterpret_cast<CopCountRecord*>(static_cast<unsigned char*>(mLayoutPtr) + 8)[index];
    return *static_cast<CopCountRecord*>(Attrib::DefaultDataArea(24));
}
