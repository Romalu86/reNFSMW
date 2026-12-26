#pragma once
#include "AIVehiclePursuit.h"

class AIVehicleCopCar : public AIVehiclePursuit
{
    friend struct VehicleFamilyBindings;
public:
    static Behavior* Construct(const BehaviorParams& bp);
    void Update(float dT) ;
    bool CanSeeTarget(AITarget* target) ;
    bool IsTetheredToTarget(UTL::COM::IUnknown* object) ;
    float GetSkill() const ;
    float GetShortcutSkill() const ;
protected:
    AIVehicleCopCar(const BehaviorParams& bp);
    ~AIVehicleCopCar() ;
    void WatchForPerps();
private:
    bool CheckForPursuit(IVehicle* itargetVehicle);
    float mLOSAngleFront;
    bool mPerpHiddenFromMe;
};

inline float AIVehicleCopCar::GetSkill() const { return 1.0f; }
inline float AIVehicleCopCar::GetShortcutSkill() const { return 1.0f; }
