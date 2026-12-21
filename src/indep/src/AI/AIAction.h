#pragma once
#include "../Sim/SimObject.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
#include "../interfaces/simables/IAI.h"
#include "../../libs/support/utility/UStandard.h"
struct AIActionParams
{
    AIActionParams(ISimable* owner);
    ISimable* mOwner;
};
class AIAction : public Sim::Object
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
{
    // This factory follows the simulation object and precedes the action parameters.
    // Retain its identity and shared prototype list under empty-base optimization.
    struct ActionFactory : UTL::COM::Factory<AIActionParams*, AIAction, UCrc32> {} mFactory;
public:
    typedef ActionFactory::Prototype Prototype;
    static const auto& CreateInstance = ActionFactory::CreateInstance;
#else
    , public UTL::COM::Factory<AIActionParams*, AIAction, UCrc32>
{
#endif
public:
    static void* operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
    class List : public UTL::Std::list<AIAction*, _type_list> {};
    virtual ~AIAction();
    virtual bool CanBeAttempted(float dT) = 0;
    virtual bool IsFinished() = 0;
    virtual void OnBehaviorChange(const UCrc32& mechanic) = 0;
    virtual void BeginAction(float dT) = 0;
    virtual void FinishAction(float dT) = 0;
    virtual void Update(float dT) = 0;
    float GetScore();
    IVehicleAI* GetAI() const;
    IVehicle* GetVehicle() const;
    ISimable* GetOwner() const;
    AIActionParams& GetActionParams() const;
    void SetActionName(const char* name);
    UCrc32 GetActionName();
    const char* GetActionNameString();
protected:
    AIAction(AIActionParams* params, float score);
    virtual bool ShouldRestartWhenFinished();
private:
    AIActionParams mActionParams;
    const char* mActionNameString;
    UCrc32 mActionNameCrc;
    IVehicle* mVehicle;
    IVehicleAI* mAI;
    float mScore;
};
#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(AIAction) == 72, "Base action allocation size");
#endif
class performance_limiter
{
public:
    void init(float speed);
    void update(float speed, float maxspeed, float maxaccel, float dT);
    float get_speed_limit() { return speed_limit; }
private:
    friend class AIActionRam;
    float speed_limit;
};

// PC 00410CD0; explicit original method definition.
inline bool AIAction::ShouldRestartWhenFinished()
{
    return false;
}


inline float AIAction::GetScore()
{
    return mScore;
}


inline IVehicleAI* AIAction::GetAI() const
{
    return mAI;
}


inline IVehicle* AIAction::GetVehicle() const
{
    return mVehicle;
}


inline ISimable* AIAction::GetOwner() const
{
    return mActionParams.mOwner;
}


inline UCrc32 AIAction::GetActionName()
{
    return mActionNameCrc;
}


inline AIActionParams::AIActionParams(ISimable* owner) : mOwner(owner)
{
}

// Original own header line39; native complete non-deleting body410CB0.
inline AIAction::~AIAction() {}

inline void AIAction::SetActionName(const char* name)
{
    mActionNameString=name;
    mActionNameCrc=name;
}
