#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
struct CopFormationRecord;

struct CopCountRecord {
    Attrib::StringKey CopType;
    unsigned int Count;
    unsigned int Chance;
};

namespace Attrib { namespace Gen {

class pursuitlevels : public Instance {
public:

    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size), true);
        return size > 0 ? AttribAlloc::Allocate(static_cast<unsigned int>(size), 0) : 0;
    }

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

    static unsigned int ClassKey() { return ATTR_CLASS_PURSUIT_LEVELS; }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    float& BoxinDuration() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_BOXIN_DURATION, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& BoxinTightness() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_BOXIN_TIGHTNESS, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& BustSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_BUST_SPEED, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CollapseAggression() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_COLLAPSE_AGGRESSION, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& CollapseInnerRadius() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_COLLAPSE_INNER_RADIUS, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CollapseOuterRadius() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_COLLAPSE_OUTER_RADIUS, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CollapseSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_COLLAPSE_SPEED, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& CTSFor911() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_CTS_FOR911, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& DestroyCopBonusTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_DESTROY_COP_BONUS_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& HiddenZoneTimeMultiplier() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_HIDDEN_ZONE_TIME_MULTIPLIER, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Lifetime911() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_LIFETIME911, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& MaxCopsCollapsing() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_MAX_COPS_COLLAPSING, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MeterDeadZoneBustedDistance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_METER_DEAD_ZONE_BUSTED_DISTANCE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MeterDeadZoneEvadeDist() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_METER_DEAD_ZONE_EVADE_DIST, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    signed char& NumCiviHitsFor911() const
    {
        signed char* value = static_cast<signed char*>(GetAttributePointer(ATTR_KEY_NUM_CIVI_HITS_FOR911, 0));
        if (!value)
            value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& NumPatrolCars() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_NUM_PATROL_CARS, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& roadblockspikechance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_ROADBLOCK_SPIKE_CHANCE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RollingBlockDuration() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_ROLLING_BLOCK_DURATION, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RollingBlockTightness() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_ROLLING_BLOCK_TIGHTNESS, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& SearchModeHeliSpawnChance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SEARCH_MODE_HELI_SPAWN_CHANCE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& SpeedReactionTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SPEED_REACTION_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& StaggerFormationTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_STAGGER_FORMATION_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TimeBetweenFirstFourSpawn() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_TIME_BETWEEN_FIRST_FOUR_SPAWN, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TimeInactiveFor911() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_TIME_INACTIVE_FOR911, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    CopFormationRecord& CopFormations(unsigned int index) const
    {
        CopFormationRecord* value = static_cast<CopFormationRecord*>(GetAttributePointer(ATTR_KEY_COP_FORMATIONS, index));
        if (!value)
            value = static_cast<CopFormationRecord*>(DefaultDataArea(12));
        return *value;
    }

    unsigned int Num_CopFormations() const { return Get(ATTR_KEY_COP_FORMATIONS).GetLength(); }

    float& ScaleEscalationPerBucket(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SCALE_ESCALATION_PER_BUCKET, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& rearLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->rearLOSdistance; }

    float& frontLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->frontLOSdistance; }

    int& FullEngagementCopCount() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->FullEngagementCopCount; }

    float& FullEngagementRadius() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->FullEngagementRadius; }

    float& HeliFuelTime() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->HeliFuelTime; }

    float& heliLOSdistance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->heliLOSdistance; }

    int& NumCopsToTriggerBackup() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->NumCopsToTriggerBackup; }

    int& RepPointsPerMinute() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->RepPointsPerMinute; }

    float& roadblockprobability() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->roadblockprobability; }

    float& SearchModeCityMPH() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeCityMPH; }

    float& SearchModeRoadblockRadius() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeRoadblockRadius; }

    float& SirenMaxScreamTime() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenMaxScreamTime; }

    float& SirenScreamPeriod() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenScreamPeriod; }

    float& SirenWailPeriod() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenWailPeriod; }

    float& SirenInitVariation() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenInitVariation; }

    float& SirenInitMinPeriod() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenInitMinPeriod; }

    float& SirenMaxYelpTime() const
    { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SirenMaxYelpTime; }

    float& SearchModeRoadblockChance() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->SearchModeRoadblockChance; }
    float& BackupCallTimer() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->BackupCallTimer; }
    float& TimeBetweenCopSpawn() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimeBetweenCopSpawn; }

    float& TimeBetweenHeliActive() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimeBetweenHeliActive; }

    float& TimePerHeatLevel() const { return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->TimePerHeatLevel; }

    ~pursuitlevels() {}

};

} }

inline Attrib::Gen::pursuitlevels::pursuitlevels(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

inline Attrib::Gen::pursuitlevels::pursuitlevels(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

inline Attrib::Gen::pursuitlevels::pursuitlevels(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(200);
}

inline float& Attrib::Gen::pursuitlevels::EventWinHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->EventWinHeatAdjust;
}

inline float& Attrib::Gen::pursuitlevels::EvadeSuccessHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->EvadeSuccessHeatAdjust;
}

inline float& Attrib::Gen::pursuitlevels::MilestoneCompleteHeatAdjust() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->MilestoneCompleteHeatAdjust;
}

inline void Attrib::Gen::pursuitlevels::Change(const Collection* c)
{
    Instance::Change(c);
}

inline unsigned int Attrib::Gen::pursuitlevels::Num_cops() const
{
    return static_cast<const Attrib::Private*>(mLayoutPtr)->GetLength();
}

inline float& Attrib::Gen::pursuitlevels::roadblockhelichance() const
{
    return reinterpret_cast<_LayoutStruct*>(static_cast<unsigned char*>(mLayoutPtr) + 80)->roadblockhelichance;
}

inline CopCountRecord& Attrib::Gen::pursuitlevels::cops(unsigned int index) const
{
    const unsigned int nativeLength = static_cast<const Attrib::Private*>(mLayoutPtr)->GetLength();
    if (index < nativeLength)
        return reinterpret_cast<CopCountRecord*>(static_cast<unsigned char*>(mLayoutPtr) + 8)[index];
    return *static_cast<CopCountRecord*>(Attrib::DefaultDataArea(24));
}
