#pragma once
#include "../Identifiers/GameplayFlags.hpp"
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../bware/inc/bMath.hpp"
#include <stddef.h>

class GManager;
class WorldModel;
class EmitterGroup;

class GIcon
{
public:
    enum Type
    {
        kType_Invalid, kType_RaceSprint, kType_RaceCircuit, kType_RaceDrag,
        kType_RaceKnockout, kType_RaceTollbooth, kType_RaceSpeedtrap,
        kType_RaceRival, kType_GateSafehouse, kType_GateCarLot,
        kType_GateCustomShop, kType_HidingSpot, kType_PursuitBreaker,
        kType_SpeedTrap, kType_Checkpoint, type_Extra, kType_Count
    };
    void Show() { SetFlag(1); }
    void Hide() { ClearFlag(1); }
    void HideUntilRespawn() { ClearFlag(1); }
    void ShowOnMap() { SetFlag(2); }
    void HideOnMap() { ClearFlag(2); }
    void SetGPSing() { SetFlag(GAME_ICON_GPS_ACTIVE); }
    void ClearGPSing() { ClearFlag(GAME_ICON_GPS_ACTIVE); }
    void SnapToGround();
    Type GetType() const { return static_cast<Type>(mType); }
    int GetSectionID() const { return mSectionID; }
    int GetCombinedSectionID() const { return mCombSectionID; }
    bool GetVisibleInWorld() const { return IsFlagSet(1); }
    bool GetVisibleOnMap() const { return GetVisibleInWorld() && IsFlagSet(2); }
    bool GetIsDisposable() const { return IsFlagSet(GAME_ICON_DISPOSABLE); }
    bool GetIsSnapped() const;
    bool GetIsGPSing() const { return IsFlagSet(GAME_ICON_GPS_ACTIVE); }
    const UMath::Vector3& GetPosition() const { return mPosition; }
    void GetPosition2D(bVector2& position);
private:
    friend class GManager;
    struct EffectInfo
    {
        unsigned int mType, mModelHash, mParticleHash;
    };
    static const EffectInfo kEffectInfo[];
    static void* operator new(size_t size)
    {
        return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
    }
    static void operator delete(void* memory, size_t size)
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
    GIcon(Type type, const UMath::Vector3& position, float rotDeg);
    ~GIcon();
    void MarkDisposable() { SetFlag(GAME_ICON_DISPOSABLE); }
    bool GetIsEnabled() const { return IsFlagSet(8); }
    void Spawn();
    void Unspawn();
    void Enable();
    void Disable();
    void FindSection();
    void RefreshEffects();
    void SetFlag(unsigned int mask) { mFlags |= static_cast<unsigned short>(mask); }
    void ClearFlag(unsigned int mask) { mFlags &= static_cast<unsigned short>(~mask); }
    bool IsFlagSet(unsigned int mask) const { return (mFlags & mask) != 0; }
    bool IsFlagClear(unsigned int mask) const { return (mFlags & mask) == 0; }
    EmitterGroup* CreateParticleEffect(unsigned int particleHash);
    void ReleaseParticleEffect();
    WorldModel* CreateGeometry(unsigned int modelHash);
    void ReleaseGeometry();
    void SetPosition();
    static void NotifyEmitterGroupDelete(void* subscriber, EmitterGroup* emitter);

    unsigned short mType;
    unsigned short mFlags;
    short mSectionID;
    short mCombSectionID;
    WorldModel* mModel;
    EmitterGroup* mEmitter;
    UMath::Vector3 mPosition;
    unsigned short mRotation;
    unsigned short mPad;
};
