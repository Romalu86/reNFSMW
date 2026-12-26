#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"
#include "../../../Gameplay/GReflected.h"

class GCollectionKey;

namespace Attrib { namespace Gen {

class gameplay : public Instance {
public:
    bool PcReadArrestSpeechFlag() const;
    bool FilterBlocks(Attrib::Blob& nativeOutput, unsigned int nativeIndex) const;
    bool& ForcePreload() const;
    bool Radius(float& nativeOutput) const;
    bool& OneShot() const;
    const char*& UpgradeType() const;
    const char*& IntroNIS() const;
    unsigned int Num_RewardsForWinner() const;
    GCollectionKey& RewardsForWinner(unsigned int nativeIndex) const;
    GCollectionKey& RespawnMarker() const;
    int& ForceTrafficDensity() const;
    const char*& CopSpawnType() const;
    GCollectionKey& ForceStartPosition() const;
    float& MinimumAIPerformance() const;
    unsigned int Num_UnlockRaces() const;
    GCollectionKey& UnlockRaces(unsigned int nativeIndex) const;
    int& UpgradeLevel() const;
    const char*& UpgradePartName() const;
    const char*& UpgradePartID() const;
    const char*& RewardMarkerType() const;
    float& CashReward() const;
    ~gameplay();
    float& ShortcutMinChance() const;
    float& ShortcutMaxChance() const;
    int& SkillLevel() const;
    GCollectionKey& Checkpoints(unsigned int index) const
    {
        GCollectionKey* value=static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_CHECKPOINT,index));
        if (!value) value=static_cast<GCollectionKey*>(DefaultDataArea(4));
        return *value;
    }
    gameplay(const Collection* collection, unsigned int flags, UTL::COM::IUnknown* owner)
        : Instance(collection, flags, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(8);
    }
    gameplay(unsigned int key, unsigned int flags, UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(), key), flags, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(8);
    }
    const char*& CollectionName() const
    {
        return *static_cast<const char**>(mLayoutPtr);
    }
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size),true);
        return size?AttribAlloc::Allocate(static_cast<unsigned int>(size),0):0;
    }
    static void operator delete(void* memory, size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size),false);
        if (memory && size) AttribAlloc::Free(memory,static_cast<unsigned int>(size),0);
    }
    unsigned int& message_id() const
    { return static_cast<unsigned int*>(mLayoutPtr)[1]; }
    GCollectionKey& Boss() const;
    GCollectionKey& racestart() const;
    bool Set_racestart(const GCollectionKey& value)
    {
        Attribute attribute = GetWritableCollectionKeyAttribute(ATTR_KEY_RACE_START);
        return attribute.IsValid() && attribute.Set(0, value);
    }
    bool Set_racefinish(const GCollectionKey& value)
    {
        Attribute attribute = GetWritableCollectionKeyAttribute(ATTR_KEY_RACE_FINISH);
        return attribute.IsValid() && attribute.Set(0, value);
    }
    GCollectionKey& Checkpoint(unsigned int index) const;
    int& BossReputation() const;
    int& BustedLives() const;
    bool& DoPhotofinish() const;
    float& KnockoutTime() const;
    GCollectionKey& JumpRaces(unsigned int index) const;
    unsigned int Num_JumpRaces() const;
    bool& RollingStart() const;
    const char*& SpeedTrapCamera() const;

    unsigned int Num_SpeedTrapList() const
    {
        return Get(ATTR_KEY_SPEED_TRAP_LIST).GetLength();
    }

    GCollectionKey& SpeedTrapList(unsigned int index) const
    {
        void* value = GetAttributePointer(ATTR_KEY_SPEED_TRAP_LIST, index);
        if (!value)
            value = DefaultDataArea(4);
        return *static_cast<GCollectionKey*>(value);
    }

    static unsigned int ClassKey() { return GAMEPLAY_ATTRIBUTE_KEY_GAMEPLAY; }

    bool Modify(unsigned int dynamicCollectionKey, unsigned int spaceForAdditionalAttributes) { return ModifyInternal(ClassKey(), dynamicCollectionKey, LocalAttribCount() + spaceForAdditionalAttributes); }
    unsigned int GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const;

    bool& AllowInvisibleSpawn() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_ALLOW_INVISIBLE_SPAWN, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AutoStart() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_AUTO_START, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AvailableOnline() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_AVAILABLE_ONLINE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AvailableQR() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_AVAILABLE_QR, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& BarrierExemptions(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_BARRIER_EXEMPTIONS, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BarrierExemptions() const
    {
        return Get(ATTR_KEY_BARRIER_EXEMPTIONS).GetLength();
    }

    const char*& Barriers(unsigned int index) const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_BARRIERS, index));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Barriers() const
    {
        return Get(ATTR_KEY_BARRIERS).GetLength();
    }

    GCollectionKey& BaselineUnlocks(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_BASELINE_UNLOCKS, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BaselineUnlocks() const
    {
        return Get(ATTR_KEY_BASELINE_UNLOCKS).GetLength();
    }

    float& BaseOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_BASE_OPEN_WORLD_HEAT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& BinIndex() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_BIN_INDEX, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& BossRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_BOSS_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& BossRaces(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_BOSS_RACES, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BossRaces() const
    {
        return Get(ATTR_KEY_BOSS_RACES).GetLength();
    }

    int& Bounty() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_BOUNTY, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool bytecode(Attrib::Blob& value) const
    {
        const Attrib::Blob* data = static_cast<const Attrib::Blob*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_BYTECODE, 0));
        if (data) {
            value = *data;
            return true;
        }
        return false;
    }

    const char*& CarType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_CAR_TYPE, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CashValue() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_CASH_VALUE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CatchUp() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_CATCH_UP, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CatchUpDerivative() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_CATCH_UP_DERIVATIVE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CatchUpIntegral() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_CATCH_UP_INTEGRAL, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CatchUpOverride() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_CATCH_UP_OVERRIDE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& CatchUpSkill() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_CATCH_UP_SKILL, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& CatchUpSpread() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_CATCH_UP_SPREAD, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& ChallengeSeriesRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_CHALLENGE_SERIES_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Checkpoint() const
    {
        return Get(ATTR_KEY_CHECKPOINT).GetLength();
    }

    bool& CheckpointsVisible() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_CHECKPOINTS_VISIBLE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Children(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_CHILDREN, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Children() const
    {
        return Get(GAMEPLAY_ATTRIBUTE_KEY_CHILDREN).GetLength();
    }

    int& CopDensity() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_COP_DENSITY, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CopsInRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_COPS_IN_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& DDayRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_D_DAY_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& DifficultyLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_DIFFICULTY_LEVEL, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool Dimensions(UMath::Vector3& value) const
    {
        const UMath::Vector3* data = static_cast<const UMath::Vector3*>(GetAttributePointer(ATTR_KEY_DIMENSIONS, 0));
        if (data)
        {
            value = *data;
            return true;
        }
        return false;
    }

    const char*& EventIconType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_EVENT_ICON_TYPE, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& EventID() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_EVENT_ID, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_FilterBlocks() const
    {
        return Get(GAMEPLAY_ATTRIBUTE_KEY_FILTER_BLOCKS).GetLength();
    }

    bool& FilterModePassAll() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_FILTER_MODE_PASS_ALL, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& FinishCamera() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_FINISH_CAMERA, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& FireOnExit() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_FIRE_ON_EXIT, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& FlareSpacing() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_FLARE_SPACING, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& ForceHeatLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_FORCE_HEAT_LEVEL, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& FreeRoamOnly() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_FREE_ROAM_ONLY, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& gameplayvault() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_GAMEPLAY_VAULT, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& GoalEasy() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_GOAL_EASY, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& handler_owner() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_HANDLER_OWNER, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& InitiallyUnlocked() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_INITIALLY_UNLOCKED, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& InitialPlayerSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_INITIAL_PLAYER_SPEED, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& IsLoopingRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_IS_LOOPING_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& IsMarkerRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_IS_MARKER_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& KnockoutsPerLap() const
    {
        int* value = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_KNOCKOUTS_PER_LAP, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& LocalizationTag() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_LOCALIZATION_TAG, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MaxHeatLevel() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_MAX_HEAT_LEVEL, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MaxOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_MAX_OPEN_WORLD_HEAT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& MilestoneName() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_MILESTONE_NAME, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& Name() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_NAME, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& NeverInQuickRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_NEVER_IN_QUICK_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& NoPostRaceScreen() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_NO_POST_RACE_SCREEN, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& NumLaps() const
    {
        int* value = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_NUM_LAPS, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& OpenWorldSpeedTrap() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_OPEN_WORLD_SPEED_TRAP, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Opponents(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_OPPONENTS, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Opponents() const
    {
        return Get(GAMEPLAY_ATTRIBUTE_KEY_OPPONENTS).GetLength();
    }

    int& OvertimePenaltyPerSec() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_OVERTIME_PENALTY_PER_SEC, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& ParticleEffect() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_PARTICLE_EFFECT, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& Persistent() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_PERSISTENT, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& PlayerCarPerformance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_PLAYER_CAR_PERFORMANCE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PlayerCarType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_PLAYER_CAR_TYPE, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    UMath::Vector3& Position() const
    {
        UMath::Vector3* value = static_cast<UMath::Vector3*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_POSITION, 0));
        if (!value)
            value = static_cast<UMath::Vector3*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& PostRaceActivity() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_POST_RACE_ACTIVITY, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PostRaceScreenTexture() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_POST_RACE_SCREEN_TEXTURE, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PresetRide() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_PRESET_RIDE, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& PursuitRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_PURSUIT_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racefinish() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_RACE_FINISH, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racefinishReverse() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_RACEFINISH_REVERSE, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RaceLength() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_RACE_LENGTH, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& RacerName() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_RACER_NAME, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racestartReverse() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_RACESTART_REVERSE, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& RankPlayersByDistance() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_RANK_PLAYERS_BY_DISTANCE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& RankPlayersByPoints() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_RANK_PLAYERS_BY_POINTS, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& Region() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_REGION, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& Reputation() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_REPUTATION, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredBounty() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_REQUIRED_BOUNTY, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredChallenges() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_REQUIRED_CHALLENGES, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredRacesWon() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_REQUIRED_RACES_WON, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RivalBestTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_RIVAL_BEST_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Rotation() const
    {
        float* value = static_cast<float*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_ROTATION, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ScaleOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_SCALE_OPEN_WORLD_HEAT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& ScriptedCopsInRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_SCRIPTED_COPS_IN_RACE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Shortcuts(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_SHORTCUTS, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Shortcuts() const
    {
        return Get(ATTR_KEY_SHORTCUTS).GetLength();
    }

    GCollectionKey& SpawnPoint() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_SPAWN_POINT, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& StartPercent() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_START_PERCENT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& StartTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_START_TIME, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& stateref() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_STATE_REF, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& TargetActivity() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_TARGET_ACTIVITY, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& Template() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_TEMPLATE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& templateref() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_TEMPLATE_REF, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ThreshholdSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_THRESHHOLD_SPEED, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ThreshholdValue() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_THRESHHOLD_VALUE, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TimeLimit() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_TIME_LIMIT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TOD() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_TIME_OF_DAY, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& TrafficLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_TRAFFIC_LEVEL, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& TrafficPattern() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(ATTR_KEY_TRAFFIC_PATTERN, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& UseWorldHeat() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_USE_WORLD_HEAT, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Width() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_WIDTH, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& WorldRaces(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_WORLD_RACES, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_WorldRaces() const
    {
        return Get(ATTR_KEY_WORLD_RACES).GetLength();
    }
};

} }

inline unsigned int Attrib::Gen::gameplay::GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const
{
    return GUKeyInternal(ClassKey(), nativeText, nativeRegisterName);
}

inline int& Attrib::Gen::gameplay::SkillLevel() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(ATTR_KEY_SKILL_LEVEL, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline float& Attrib::Gen::gameplay::ShortcutMaxChance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(ATTR_KEY_SHORTCUT_MAX_CHANCE, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline float& Attrib::Gen::gameplay::ShortcutMinChance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(ATTR_KEY_SHORTCUT_MIN_CHANCE, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline Attrib::Gen::gameplay::~gameplay()
{

}

inline GCollectionKey& Attrib::Gen::gameplay::Boss() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_BOSS, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline int& Attrib::Gen::gameplay::BossReputation() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(ATTR_KEY_BOSS_REPUTATION, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

inline int& Attrib::Gen::gameplay::BustedLives() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_BUSTED_LIVES, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

inline bool& Attrib::Gen::gameplay::DoPhotofinish() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(ATTR_KEY_DO_PHOTOFINISH, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(1));
    return *nativeValue;
}

inline float& Attrib::Gen::gameplay::KnockoutTime() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_KNOCKOUT_TIME, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

inline bool& Attrib::Gen::gameplay::RollingStart() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(ATTR_KEY_ROLLING_START, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(1));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::SpeedTrapCamera() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_SPEED_TRAP_CAMERA, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::JumpRaces(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_JUMP_RACES, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::racestart() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_RACE_START, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::Checkpoint(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_CHECKPOINT, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline float& Attrib::Gen::gameplay::CashReward() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(ATTR_KEY_CASH_REWARD, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::RewardMarkerType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_REWARD_MARKER_TYPE, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::UpgradePartID() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_UPGRADE_PART_ID, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::UpgradePartName() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_UPGRADE_PART_NAME, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline int& Attrib::Gen::gameplay::UpgradeLevel() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(ATTR_KEY_UPGRADE_LEVEL, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::UnlockRaces(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_UNLOCK_RACES, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline unsigned int Attrib::Gen::gameplay::Num_JumpRaces() const
{
    return Get(ATTR_KEY_JUMP_RACES).GetLength();
}

inline unsigned int Attrib::Gen::gameplay::Num_UnlockRaces() const
{
    return Get(ATTR_KEY_UNLOCK_RACES).GetLength();
}

inline float& Attrib::Gen::gameplay::MinimumAIPerformance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(ATTR_KEY_MINIMUM_AI_PERFORMANCE, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::ForceStartPosition() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_FORCE_START_POSITION, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::CopSpawnType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_COP_SPAWN_TYPE, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline int& Attrib::Gen::gameplay::ForceTrafficDensity() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(ATTR_KEY_FORCE_TRAFFIC_DENSITY, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::RespawnMarker() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_RESPAWN_MARKER, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

inline GCollectionKey& Attrib::Gen::gameplay::RewardsForWinner(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(ATTR_KEY_REWARDS_FOR_WINNER, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline unsigned int Attrib::Gen::gameplay::Num_RewardsForWinner() const
{
    return Get(ATTR_KEY_REWARDS_FOR_WINNER).GetLength();
}

inline const char*& Attrib::Gen::gameplay::IntroNIS() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_INTRO_NIS, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

inline const char*& Attrib::Gen::gameplay::UpgradeType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(ATTR_KEY_UPGRADE_TYPE, 0));
    if (!nativeValue) nativeValue = reinterpret_cast<const char**>(gDefaultDataArea);
    return *nativeValue;
}

inline bool Attrib::Gen::gameplay::FilterBlocks(Attrib::Blob& nativeOutput, unsigned int nativeIndex) const
{
    const Attrib::Blob* nativeData = static_cast<const Attrib::Blob*>(GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_FILTER_BLOCKS, nativeIndex));
    if (nativeData) {
        nativeOutput = *nativeData;
        return true;
    }
    return false;
}

inline bool& Attrib::Gen::gameplay::ForcePreload() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(ATTR_KEY_FORCE_PRELOAD, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline bool Attrib::Gen::gameplay::Radius(float& nativeOutput) const
{
    const float* nativeData = static_cast<const float*>(GetAttributePointer(ATTR_KEY_RADIUS, 0));
    if (nativeData)
    {
        nativeOutput = *nativeData;
        return true;
    }
    return false;
}

inline bool& Attrib::Gen::gameplay::OneShot() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(ATTR_KEY_ONE_SHOT, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

inline bool Attrib::Gen::gameplay::PcReadArrestSpeechFlag() const
{
    const bool* nativeValue = static_cast<const bool*>(GetAttributePointer(ATTR_KEY_ARREST_SPEECH_FLAG, 0));
    if (!nativeValue) nativeValue = static_cast<const bool*>(DefaultDataArea(1));
    return *nativeValue;
}
