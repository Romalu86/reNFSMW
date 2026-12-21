#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/FastMem.h"
class ISimable;
namespace UTL { namespace COM { class IUnknown; } }
// Original raw AITarget type 00707C0C. PC00418000/00423830 prove
// the complete 64-byte x86 payload: polymorphic bTNode base plus named fields.
class AITarget : public bTNode<AITarget>
{
public:
    // Host allocation binding for the observed64-byte native allocation and
    // deleting destructor. This adds no original authored allocation identity.
    static void* operator new(std::size_t size) noexcept
    {
        return gFastMem.Alloc(static_cast<unsigned int>(size),0);
    }
    static void operator delete(void* memory,std::size_t size) noexcept
    {
        if (memory)
            gFastMem.Free(memory,static_cast<unsigned int>(size),0);
    }
    static void Register(ISimable* who);
    static void UnRegister(ISimable* who);
    static void TrackAll();
    static void Track(const ISimable* who);
    static bool CanAquire(const ISimable* who);
    AITarget(ISimable* owner);
    virtual ~AITarget();
    bool IsValid() const;
    void Aquire(ISimable* target);
    void Aquire(const UMath::Vector3& position);
    void Aquire(const UMath::Vector3& position, const UMath::Vector3& direction);
    void Aquire(const AITarget* aitarget);
    void Clear();
    bool IsTarget(const UTL::COM::IUnknown* object) const;
    bool IsTarget(const AITarget* aitarget) const;
    bool IsSimable() const;
    ISimable* GetSimable() const;
    const UMath::Vector3& GetPosition() const;
    const UMath::Vector3& GetDirection() const;
    void GetForwardVector(UMath::Vector3& dir) const;
    float GetSpeed() const;
    const UMath::Vector3& GetLinearVelocity() const;
    const UMath::Vector3& GetDirTo() const;
    float GetDistTo() const;
private:
    void TrackInternal();
    ISimable* mOwner;
    UMath::Vector3 mTargetPosition;
    ISimable* mTargetSimable;
    UMath::Vector3 mTargetDirection;
    bool mValid;
    UMath::Vector3 mDirTo;
    float mDistTo;
};


inline bool AITarget::IsValid() const
{
    return mValid;
}


inline bool AITarget::IsSimable() const
{
    return mTargetSimable != 0;
}


inline ISimable* AITarget::GetSimable() const
{
    return mTargetSimable;
}


inline const UMath::Vector3& AITarget::GetPosition() const
{
    return mTargetPosition;
}


inline const UMath::Vector3& AITarget::GetDirection() const
{
    return mTargetDirection;
}


inline void AITarget::GetForwardVector(UMath::Vector3& dir) const
{
    dir = mTargetDirection;
}

// Native x86 target-relative cached direction and distance.
inline const UMath::Vector3& AITarget::GetDirTo() const { return mDirTo; }
inline float AITarget::GetDistTo() const { return mDistTo; }
