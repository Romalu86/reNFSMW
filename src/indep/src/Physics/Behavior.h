#pragma once
#include <cstddef>
#include "../Sim/SimObject.h"
#include "../interfaces/simables/ISimable.h"
#include "../../libs/support/utility/UCrc.h"
#include "../Main/AttribSupport.h"
class ISimable; class IAttachable; class PhysicsObject;
namespace Sim { class Param; }
struct HSIMPROFILE__; typedef HSIMPROFILE__* HSIMPROFILE;
struct BehaviorParams
{
    BehaviorParams(const Sim::Param& params, PhysicsObject* owner,
                   const UCrc32& signature, const UCrc32& mechanic)
        : fparams(params), fowner(owner), fSig(signature), fMechanic(mechanic) {}
    const Sim::Param& fparams;
    PhysicsObject* fowner;
    const UCrc32& fSig;
    const UCrc32& fMechanic;
};
class Behavior : public Sim::Object,
    public UTL::COM::Factory<const BehaviorParams&, Behavior, UCrc32>
{
    // Native vehicle-AI construction explicitly resets the inherited profile.
    friend class AIVehicle;
public:
    // Original public destruction contract; the virtual destructor is protected.
    static void Destroy(Behavior* b);
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    const UCrc32& GetMechanic() const;
    const UCrc32& GetSignature() const;
    bool IsPaused() const;
    void Pause(bool pause);
    void DoSimulate(float dT);
    void BehaviorChanged(const UCrc32& mechanic);
    ISimable* GetOwner() const;
    virtual void Reset() = 0;
    virtual int GetPriority() const;
    virtual void OnOwnerAttached(IAttachable* other);
    virtual void OnOwnerDetached(IAttachable* other);
protected:
    void EnableProfile(const char* name);
    virtual void OnTaskSimulate(float dT);
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    virtual void OnPause();
    virtual void OnUnPause();
    Behavior(const BehaviorParams& params, unsigned int num_interfaces);
    virtual ~Behavior();
private:
    bool mPaused;
    PhysicsObject* mOwner;
    ISimable* mIOwner;
    const UCrc32 mMechanic;
    const UCrc32 mSignature;
    int mPriority;
    HSIMPROFILE mProfile;
};

// Native00410500..00410512; original Behavior.h destructor has no own cleanup.
inline Behavior::~Behavior()
{
}

// Full native inline0067DD28..0067DD34.
inline void Behavior::Destroy(Behavior* b)
{
    delete b;
}

// Native inline00684BD5..00684BDA reads the original signature at+3C.
inline const UCrc32& Behavior::GetSignature() const
{
    return mSignature;
}

extern Attrib::StringKey BEHAVIOR_MECHANIC_AI;
extern Attrib::StringKey BEHAVIOR_MECHANIC_RIGIDBODY;
extern Attrib::StringKey BEHAVIOR_MECHANIC_INPUT;
extern Attrib::StringKey BEHAVIOR_MECHANIC_SUSPENSION;
extern Attrib::StringKey BEHAVIOR_MECHANIC_ENGINE;
extern Attrib::StringKey BEHAVIOR_MECHANIC_DAMAGE;
extern Attrib::StringKey BEHAVIOR_MECHANIC_DRAW;
extern Attrib::StringKey BEHAVIOR_MECHANIC_AUDIO;
extern Attrib::StringKey BEHAVIOR_MECHANIC_EFFECTS;
extern Attrib::StringKey BEHAVIOR_MECHANIC_RESET;

// PC 00403BF0; explicit original method definition.
inline void Behavior::OnOwnerAttached(IAttachable* other )
{
    
}

// PC 00403C00; explicit original method definition.
inline void Behavior::OnOwnerDetached(IAttachable* other )
{
    
}

// PC 00403C20; explicit original method definition.
inline void Behavior::OnBehaviorChange(const UCrc32& mechanic )
{
    
}

// PC 00410520; explicit original method definition.
inline int Behavior::GetPriority() const
{
    return mPriority;
}

// PC 00410530; explicit original method definition.
inline void Behavior::OnTaskSimulate(float dT )
{
    
}

// PC 00410540; explicit original method definition.
inline void Behavior::OnPause()
{
    
}

// PC 00410550; explicit original method definition.
inline void Behavior::OnUnPause()
{
    
}


inline ISimable* Behavior::GetOwner() const
{
    return mIOwner;
}

template<class T> class BehaviorSpecsPtr : public AttributeStructPtr<T> {
public:
    BehaviorSpecsPtr(Behavior*,int);
    BehaviorSpecsPtr(ISimable*,int);
private:
    unsigned int LookupKey(const ISimable*,int);
};


inline void Behavior::DoSimulate(float dT) { if (!mPaused) OnTaskSimulate(dT); }


inline void Behavior::BehaviorChanged(const UCrc32& mechanic) { OnBehaviorChange(mechanic); }


inline bool Behavior::IsPaused() const { return mPaused; }


template<class T> BehaviorSpecsPtr<T>::BehaviorSpecsPtr(Behavior* behavior,int index)
    : AttributeStructPtr<T>(LookupKey(behavior->GetOwner(),index)) {}

template<class T> BehaviorSpecsPtr<T>::BehaviorSpecsPtr(ISimable* owner,int index)
    : AttributeStructPtr<T>(LookupKey(owner,index))
{}

// Native00674C40..00674D20. The attribute's copied reference, when present,
// selects a collection key; an absent reference uses the owner's own key.
template<class T>
unsigned int BehaviorSpecsPtr<T>::LookupKey(const ISimable* owner,int index)
{
    const Attrib::Instance& owneratr=owner->GetAttributes();
    if (!owneratr.IsValid())
        return 0xEEC2271Au;
    Attrib::Attribute attrib=owneratr.Get(AttributeStructPtr<T>::GetClassKey());
    Attrib::RefSpec refspec;
    if (attrib.Get(static_cast<unsigned int>(index),refspec))
        return refspec.GetCollectionKey();
    return owneratr.GetCollection();
}

// Original Behavior.h line130; the PC release build clears the profile handle.
inline void Behavior::EnableProfile(const char* name )
{
    mProfile=0;
}
