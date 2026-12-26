#pragma once
#include "GRuntimeInstance.h"
#include "../Sim/SimAttachable.h"
#include "../../libs/support/utility/UMath.h"
class GMarker;
class IVehicle;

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
    virtual void OnAttached(IAttachable* pOther);
    virtual void OnDetached(IAttachable* pOther);
    virtual bool Attach(UTL::COM::IUnknown* pOther);
    virtual bool Detach(UTL::COM::IUnknown* pOther);
    virtual bool IsAttached(const UTL::COM::IUnknown* pOther) const;
    virtual const IAttachable::List* GetAttachments() const;
private:
    friend class GManager;
    void SetFlag(unsigned short flag);
    void ClearFlag(unsigned short flag);
    bool IsFlagSet(unsigned short flag) const;
    bool IsFlagClear(unsigned short flag) const;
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

inline void GCharacter::SetFlag(unsigned short flag)
{
    mFlags |= static_cast<unsigned char>(flag);
}

inline void GCharacter::ClearFlag(unsigned short flag)
{
    mFlags &= static_cast<unsigned char>(~flag);
}

inline bool GCharacter::IsFlagSet(unsigned short flag) const
{
    return (mFlags & flag) != 0;
}

inline bool GCharacter::IsFlagClear(unsigned short flag) const
{
    return (mFlags & flag) == 0;
}

inline bool GCharacter::HasStockCar() const
{
    return mVehicle != 0 && IsFlagSet(1);
}
