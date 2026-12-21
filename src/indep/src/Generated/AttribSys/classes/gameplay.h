#pragma once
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
        GCollectionKey* value=static_cast<GCollectionKey*>(GetAttributePointer(0x34AAE3FCu,index));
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
        Attribute attribute = GetWritableCollectionKeyAttribute(0xE43B2CCCu);
        return attribute.IsValid() && attribute.Set(0, value);
    }
    bool Set_racefinish(const GCollectionKey& value)
    {
        Attribute attribute = GetWritableCollectionKeyAttribute(0xB0A24ADCu);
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
    // PC 00603BD0; StringToKey("SpeedTrapList") is0x822179D1.
    unsigned int Num_SpeedTrapList() const
    {
        return Get(0x822179D1u).GetLength();
    }
    // PC 0060A8E2..0060A8FD; preserve indexed lookup and4-byte fallback.
    GCollectionKey& SpeedTrapList(unsigned int index) const
    {
        void* value = GetAttributePointer(0x822179D1u, index);
        if (!value)
            value = DefaultDataArea(4);
        return *static_cast<GCollectionKey*>(value);
    }
    // PC 005D94E0.
    static unsigned int ClassKey() { return 0x5CEA9D46u; }
    // PC 005E2600.
    bool Modify(unsigned int dynamicCollectionKey, unsigned int spaceForAdditionalAttributes) { return ModifyInternal(ClassKey(), dynamicCollectionKey, LocalAttribCount() + spaceForAdditionalAttributes); }
    unsigned int GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const;
// R07 generated accessor definitions.
    bool& AllowInvisibleSpawn() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xA1009A23u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AutoStart() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x883C65E3u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AvailableOnline() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x39509746u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& AvailableQR() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xB39ED8C3u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& BarrierExemptions(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xF380286Bu, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BarrierExemptions() const
    {
        return Get(0xF380286Bu).GetLength();
    }

    const char*& Barriers(unsigned int index) const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xE244F26Bu, index));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Barriers() const
    {
        return Get(0xE244F26Bu).GetLength();
    }

    GCollectionKey& BaselineUnlocks(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xBAF89280u, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BaselineUnlocks() const
    {
        return Get(0xBAF89280u).GetLength();
    }

    float& BaseOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x8F186AC4u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& BinIndex() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x6CE23062u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& BossRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xFF5EE5D6u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& BossRaces(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xD5A174AAu, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BossRaces() const
    {
        return Get(0xD5A174AAu).GetLength();
    }

    int& Bounty() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x8E1904C7u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool bytecode(Attrib::Blob& value) const
    {
        const Attrib::Blob* data = static_cast<const Attrib::Blob*>(GetAttributePointer(0x9A4A020Au, 0));
        if (data) {
            value = *data;
            return true;
        }
        return false;
    }

    const char*& CarType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xF833C06Fu, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CashValue() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xD8BAA07Bu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CatchUp() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x10DB04E6u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CatchUpDerivative() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x515AA4E4u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& CatchUpIntegral() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x4545AB74u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CatchUpOverride() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x9EB17C1Eu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& CatchUpSkill() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x8069B5A9u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& CatchUpSpread() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xA18A07BAu, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& ChallengeSeriesRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x1C650104u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Checkpoint() const
    {
        return Get(0x34AAE3FCu).GetLength();
    }

    bool& CheckpointsVisible() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x2AD67092u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Children(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x916E0E78u, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Children() const
    {
        return Get(0x916E0E78u).GetLength();
    }

    int& CopDensity() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xDBC08D32u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CopsInRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x3918E889u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& DDayRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x8CB01ABFu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& DifficultyLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x88A7E3BEu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool Dimensions(UMath::Vector3& value) const
    {
        const UMath::Vector3* data = static_cast<const UMath::Vector3*>(GetAttributePointer(0x6D9E21ADu, 0));
        if (data)
        {
            value = *data;
            return true;
        }
        return false;
    }

    const char*& EventIconType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x0F6BCDE1u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& EventID() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xA78403ECu, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_FilterBlocks() const
    {
        return Get(0x56E1436Du).GetLength();
    }

    bool& FilterModePassAll() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x0D038CFAu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& FinishCamera() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x62DFC259u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& FireOnExit() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xB2AC32C7u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& FlareSpacing() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x394ABBC6u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& ForceHeatLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xE4211F4Fu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& FreeRoamOnly() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xAA0135E9u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& gameplayvault() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x93FD9FDAu, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& GoalEasy() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x8445AF47u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& handler_owner() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x857FE432u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& InitiallyUnlocked() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xEA855EAFu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& InitialPlayerSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x3A0E4B19u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& IsLoopingRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x6A9A6F5Bu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& IsMarkerRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xF2FE50D7u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& KnockoutsPerLap() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x181462DAu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& LocalizationTag() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xDB89AB5Cu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MaxHeatLevel() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xF5A03629u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& MaxOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xE8C24416u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& MilestoneName() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x704F72E8u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& Name() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x3E225EC1u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& NeverInQuickRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xA4E6FCFDu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& NoPostRaceScreen() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x40F9929Fu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& NumLaps() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x0EBDC165u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& OpenWorldSpeedTrap() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x1BB16F14u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Opponents(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x5839FA1Au, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Opponents() const
    {
        return Get(0x5839FA1Au).GetLength();
    }

    int& OvertimePenaltyPerSec() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x26FD42B0u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& ParticleEffect() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x5EF34802u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& Persistent() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xE4542E9Bu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& PlayerCarPerformance() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xFB42C0B9u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PlayerCarType() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xC0EEB909u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    UMath::Vector3& Position() const
    {
        UMath::Vector3* value = static_cast<UMath::Vector3*>(GetAttributePointer(0x9F743A0Eu, 0));
        if (!value)
            value = static_cast<UMath::Vector3*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& PostRaceActivity() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x64273C71u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PostRaceScreenTexture() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x038A3B53u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& PresetRide() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x416A8409u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& PursuitRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x2B1F54F6u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racefinish() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xB0A24ADCu, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racefinishReverse() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x7C7CF20Fu, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RaceLength() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x7C11C52Eu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& RacerName() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xBEAB64C5u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& racestartReverse() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xFD945479u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& RankPlayersByDistance() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x9E7A18CEu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& RankPlayersByPoints() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x5EC1880Fu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& Region() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0xCB01E454u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& Reputation() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x477EC5AAu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredBounty() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xD3657D92u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredChallenges() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x6DD4B98Bu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& RequiredRacesWon() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xD617FEDCu, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& RivalBestTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xF9120D73u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Rotation() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x5A6A57C6u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ScaleOpenWorldHeat() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x1823B89Eu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& ScriptedCopsInRace() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x0E47FE63u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& Shortcuts(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x7B6D296Eu, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_Shortcuts() const
    {
        return Get(0x7B6D296Eu).GetLength();
    }

    GCollectionKey& SpawnPoint() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xDDF411F5u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& StartPercent() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xE0D01505u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& StartTime() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x839602ABu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& stateref() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x918C796Eu, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& TargetActivity() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0x277566F3u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& Template() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x3E9156CAu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& templateref() const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xA0697302u, 0));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ThreshholdSpeed() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xC3710777u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ThreshholdValue() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x4E90219Du, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TimeLimit() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x7585F041u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& TOD() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x9DFF3C3Du, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& TrafficLevel() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xC64BC341u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    const char*& TrafficPattern() const
    {
        const char** value = static_cast<const char**>(GetAttributePointer(0x6319B692u, 0));
        if (!value)
            value = static_cast<const char**>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& UseWorldHeat() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x45F2AD6Cu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& Width() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x5816C1FCu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    GCollectionKey& WorldRaces(unsigned int index) const
    {
        GCollectionKey* value = static_cast<GCollectionKey*>(GetAttributePointer(0xA7EF40EFu, index));
        if (!value)
            value = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_WorldRaces() const
    {
        return Get(0xA7EF40EFu).GetLength();
    }
};

} }

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::gameplay::GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const
{
    return GUKeyInternal(ClassKey(), nativeText, nativeRegisterName);
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::gameplay::SkillLevel() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(0x3B798AA2u, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::gameplay::ShortcutMaxChance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(0x16FABA11u, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::gameplay::ShortcutMinChance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(0x4EFB950Au, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::gameplay::~gameplay()
{

}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::Boss() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0xA5F39DC7u, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::gameplay::BossReputation() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(0x1D33241Au, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::gameplay::BustedLives() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(0x462F2E36u, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline bool& Attrib::Gen::gameplay::DoPhotofinish() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(0xEDE6017Eu, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(1));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::gameplay::KnockoutTime() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(0x777ECE27u, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline bool& Attrib::Gen::gameplay::RollingStart() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(0xB809D19Cu, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(1));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::SpeedTrapCamera() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0xCBD7ADF9u, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::JumpRaces(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0xB671ABB6u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::racestart() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0xE43B2CCCu, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::Checkpoint(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0x34AAE3FCu, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::gameplay::CashReward() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(0xAB0179F4u, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::RewardMarkerType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0x06A077D5u, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::UpgradePartID() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0x3C2FDAABu, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::UpgradePartName() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0xC385F75Du, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::gameplay::UpgradeLevel() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(0xD267FACCu, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::UnlockRaces(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0xFC8995C8u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::gameplay::Num_JumpRaces() const
{
    return Get(0xB671ABB6u).GetLength();
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::gameplay::Num_UnlockRaces() const
{
    return Get(0xFC8995C8u).GetLength();
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::gameplay::MinimumAIPerformance() const
{
    float* nativeValue = static_cast<float*>(GetAttributePointer(0xB1ECE070u, 0));
    if (!nativeValue) nativeValue = static_cast<float*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::ForceStartPosition() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0xFB84BE75u, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::CopSpawnType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0xD686D61Eu, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::gameplay::ForceTrafficDensity() const
{
    int* nativeValue = static_cast<int*>(GetAttributePointer(0x5E161BBAu, 0));
    if (!nativeValue) nativeValue = static_cast<int*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::RespawnMarker() const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0x2241F4CDu, 0));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline GCollectionKey& Attrib::Gen::gameplay::RewardsForWinner(unsigned int nativeIndex) const
{
    GCollectionKey* nativeValue = static_cast<GCollectionKey*>(GetAttributePointer(0x50104D90u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<GCollectionKey*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::gameplay::Num_RewardsForWinner() const
{
    return Get(0x50104D90u).GetLength();
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::IntroNIS() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0xDEC18D3Eu, 0));
    if (!nativeValue) nativeValue = static_cast<const char**>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::gameplay::UpgradeType() const
{
    const char** nativeValue = static_cast<const char**>(GetAttributePointer(0x0E0113FEu, 0));
    if (!nativeValue) nativeValue = reinterpret_cast<const char**>(gDefaultDataArea);
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline bool Attrib::Gen::gameplay::FilterBlocks(Attrib::Blob& nativeOutput, unsigned int nativeIndex) const
{
    const Attrib::Blob* nativeData = static_cast<const Attrib::Blob*>(GetAttributePointer(0x56E1436Du, nativeIndex));
    if (nativeData) {
        nativeOutput = *nativeData;
        return true;
    }
    return false;
}

// R24 native effect and original own header definition scope.
inline bool& Attrib::Gen::gameplay::ForcePreload() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(0x9652AF0Fu, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline bool Attrib::Gen::gameplay::Radius(float& nativeOutput) const
{
    const float* nativeData = static_cast<const float*>(GetAttributePointer(0x39BF8002u, 0));
    if (nativeData)
    {
        nativeOutput = *nativeData;
        return true;
    }
    return false;
}

// R24 native effect and original own header definition scope.
inline bool& Attrib::Gen::gameplay::OneShot() const
{
    bool* nativeValue = static_cast<bool*>(GetAttributePointer(0xCE4261ACu, 0));
    if (!nativeValue) nativeValue = static_cast<bool*>(DefaultDataArea(sizeof(*nativeValue)));
    return *nativeValue;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline bool Attrib::Gen::gameplay::PcReadArrestSpeechFlag() const
{
    const bool* nativeValue = static_cast<const bool*>(GetAttributePointer(0x4393F69Bu, 0));
    if (!nativeValue) nativeValue = static_cast<const bool*>(DefaultDataArea(1));
    return *nativeValue;
}
