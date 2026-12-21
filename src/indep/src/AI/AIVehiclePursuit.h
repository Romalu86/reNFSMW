#pragma once
#include "AIVehicle.h"
#include "../misc/Timer.hpp"
// Original named storage; full inherited PC layout remains pending.
class AIVehiclePursuit : public AIVehiclePid, public IPursuitAI {
    friend struct VehicleFamilyBindings;
  public:
    // Overrides: AIVehicle
    void Update(float dT);

    // Overrides: IPursuitAI
    void StartPatrol();
    void StartRoadBlock();
    void StartFlee();

    // Overrides: IPursuitAI
    void SetInPursuit(bool inPursuit);

    // Overrides: IPursuitAI
    bool GetInPursuit();

    // Overrides: IPursuitAI
    void StartPursuit(AITarget *target, ISimable *itargetSimable);
    void DoInPositionGoal();
    void EndPursuit();
    AITarget *GetPursuitTarget();
    bool StartSupportGoal();
    AITarget *PursuitRequest();

    // Overrides: IPursuitAI
    void SetInFormation(bool inFormation);

    // Overrides: IPursuitAI
    bool GetInFormation();

    // Overrides: IPursuitAI
    void SetInPosition(bool inPosition);

    // Overrides: IPursuitAI
    bool GetInPosition();

    // Overrides: IPursuitAI
    void SetPursuitOffset(const UMath::Vector3 &offset);

    // Overrides: IPursuitAI
    const UMath::Vector3 &GetPursuitOffset() const;

    // Overrides: IPursuitAI
    void SetInPositionOffset(const UMath::Vector3 &offset);

    // Overrides: IPursuitAI
    const UMath::Vector3 &GetInPositionOffset() const;

    // Overrides: IPursuitAI
    void SetInPositionGoal(const UCrc32 &ipg);

    // Overrides: IPursuitAI
    const UCrc32 &GetInPositionGoal() const;

    // Overrides: IPursuitAI
    void SetBreaker(bool breaker);

    // Overrides: IPursuitAI
    bool GetBreaker();

    // Overrides: IPursuitAI
    void SetChicken(bool chicken);

    // Overrides: IPursuitAI
    bool GetChicken();

    // Overrides: IPursuitAI
    void SetDamagedByPerp(bool damaged);

    // Overrides: IPursuitAI
    bool GetDamagedByPerp();

    // Overrides: IPursuitAI
    Sound::SirenState GetSirenState() const;

    // Overrides: IPursuitAI
    float GetTimeSinceTargetSeen() const;

    // Overrides: IPursuitAI
    void ZeroTimeSinceTargetSeen();

    // Overrides: IPursuitAI
    const UCrc32 &GetSupportGoal() const;

    // Overrides: IPursuitAI
    void SetSupportGoal(UCrc32 sg);

    // Overrides: IPursuitAI
    void SetWithinEngagementRadius();

    // Overrides: IPursuitAI
    bool WasWithinEngagementRadius() const;

  protected:
    AIVehiclePursuit(const BehaviorParams &bp);
    ~AIVehiclePursuit();

    // Overrides: AIVehicle

    void ResetInternals();

    virtual void UpdateSiren(float dT);

  private:
    bool mInPursuit;
    bool mBreaker;
    bool mChicken;
    bool mDamagedByPerp;
    Sound::SirenState mSirenState;
    bool mSirenInit;
    Timer mT_siren[3];
    bool mInFormation;
    bool mInPosition;
    bool mWithinEngagementRadius;
    UMath::Vector3 mPursuitOffset;
    UMath::Vector3 mInPositionOffset;

    static float mStagger;

    UCrc32 mInPositionGoal;
    float mTimeSinceTargetSeen;
    float mVisibiltyTestTimer;
    UCrc32 mSupportGoal;
};


inline void AIVehiclePursuit::SetInPursuit(bool inPursuit)
{
    mInPursuit = inPursuit;
}


inline bool AIVehiclePursuit::GetInPursuit()
{
    return mInPursuit;
}


inline void AIVehiclePursuit::SetInFormation(bool inFormation)
{
    mInFormation = inFormation;
}


inline bool AIVehiclePursuit::GetInFormation()
{
    return mInFormation;
}


inline void AIVehiclePursuit::SetInPosition(bool inPosition)
{
    mInPosition = inPosition;
}


inline bool AIVehiclePursuit::GetInPosition()
{
    return mInPosition;
}


inline void AIVehiclePursuit::SetPursuitOffset(const UMath::Vector3& offset)
{
    mPursuitOffset = offset;
}


inline const UMath::Vector3& AIVehiclePursuit::GetPursuitOffset() const
{
    return mPursuitOffset;
}


inline void AIVehiclePursuit::SetInPositionOffset(const UMath::Vector3& offset)
{
    mInPositionOffset = offset;
}


inline const UMath::Vector3& AIVehiclePursuit::GetInPositionOffset() const
{
    return mInPositionOffset;
}


inline void AIVehiclePursuit::SetInPositionGoal(const UCrc32& ipg)
{
    mInPositionGoal = ipg;
}


inline const UCrc32& AIVehiclePursuit::GetInPositionGoal() const
{
    return mInPositionGoal;
}


inline void AIVehiclePursuit::SetBreaker(bool breaker)
{
    mBreaker = breaker;
}


inline bool AIVehiclePursuit::GetBreaker()
{
    return mBreaker;
}


inline void AIVehiclePursuit::SetChicken(bool chicken)
{
    mChicken = chicken;
}


inline bool AIVehiclePursuit::GetChicken()
{
    return mChicken;
}


inline void AIVehiclePursuit::SetDamagedByPerp(bool damaged)
{
    mDamagedByPerp = damaged;
}


inline bool AIVehiclePursuit::GetDamagedByPerp()
{
    return mDamagedByPerp;
}


inline Sound::SirenState AIVehiclePursuit::GetSirenState() const
{
    return mSirenState;
}


inline float AIVehiclePursuit::GetTimeSinceTargetSeen() const
{
    return mTimeSinceTargetSeen;
}


inline void AIVehiclePursuit::ZeroTimeSinceTargetSeen()
{
    mTimeSinceTargetSeen = 0.0f;
}


inline const UCrc32& AIVehiclePursuit::GetSupportGoal() const
{
    return mSupportGoal;
}


inline void AIVehiclePursuit::SetWithinEngagementRadius()
{
    mWithinEngagementRadius = true;
}


inline bool AIVehiclePursuit::WasWithinEngagementRadius() const
{
    return mWithinEngagementRadius;
}
