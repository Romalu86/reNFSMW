#pragma once
#include "GRuntimeInstance.h"
#include "../Sim/SimAttachable.h"
#include "../../libs/support/utility/UMath.h"
class GMarker;
class IVehicle;
// Partial PC class ABI: original mState/mFlags are bytes in the PC executable.
// Native +0x4E is a real two-byte value reset both during construction and Spawn.
// Its original spelling is unconfirmed; historic COM/STL base layouts remain an ABI gate.
class GCharacter : public GRuntimeInstance, public UTL::COM::Object, public IAttachable
{
public:
    GCharacter(const unsigned int& key);
    virtual ~GCharacter();
    virtual GameplayObjType GetType() const;
    void Spawn(const UMath::Vector3& position, const UMath::Vector3& direction,
               GMarker* target, float speed);
    bool IsSpawned() const;
    void Unspawn();
    void UnspawnWhenOffscreen();
    bool SpawnPending() const;
    bool IsNoLongerUseful() const;
    bool AttemptSpawn();
    IVehicle* GetSpawnedVehicle() const;
    bool HasStockCar() const;
    unsigned int GetName() const;
    virtual void OnAttached(IAttachable* other);
    virtual void OnDetached(IAttachable* other);
    virtual bool Attach(UTL::COM::IUnknown* object);
    virtual bool Detach(UTL::COM::IUnknown* object);
    virtual bool IsAttached(const UTL::COM::IUnknown* object) const;
    virtual const IAttachable::List* GetAttachments() const;
private:
    friend class GManager;
    void SetFlag(unsigned short mask);
    void ClearFlag(unsigned short mask);
    bool IsFlagSet(unsigned short mask) const;
    bool IsFlagClear(unsigned short mask) const;
    void ReleaseVehicle();
    UMath::Vector3 mSpawnPos;
    unsigned char mState;
    unsigned char mFlags;
    unsigned short spawnWord;
    UMath::Vector3 mSpawnDir;
    float mSpawnSpeed;
    UMath::Vector3 mTargetPos;
    IVehicle* mVehicle;
    UMath::Vector3 mTargetDir;
    Sim::Attachments* mAttachments;
};


inline GameplayObjType GCharacter::GetType() const
{
    return kGameplayObjType_Character;
}


inline bool GCharacter::Attach(UTL::COM::IUnknown* pOther)
{
    return mAttachments->Attach(pOther);
}


inline bool GCharacter::Detach(UTL::COM::IUnknown* pOther)
{
    return mAttachments->Detach(pOther);
}


inline bool GCharacter::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments->IsAttached(pOther);
}


inline const IAttachable::List* GCharacter::GetAttachments() const
{
    return &mAttachments->GetList();
}


inline void GCharacter::SetFlag(unsigned short mask)
{
    mFlags |= static_cast<unsigned char>(mask);
}


inline void GCharacter::ClearFlag(unsigned short mask)
{
    mFlags &= static_cast<unsigned char>(~mask);
}


inline bool GCharacter::IsFlagSet(unsigned short mask) const
{
    return (mFlags & mask) != 0;
}


inline bool GCharacter::IsFlagClear(unsigned short mask) const
{
    return (mFlags & mask) == 0;
}

// Native predicate in GManager vehicle-cache query, 005F322B..005F3238.
inline bool GCharacter::HasStockCar() const
{
    return mVehicle != 0 && IsFlagSet(1);
}
