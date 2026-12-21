#pragma once
#include "AIVehiclePursuit.h"

// Original named inheritance, methods and fields; complete aggregate ABI pending.
class AIVehicleCopCar : public AIVehiclePursuit
{
    friend struct VehicleFamilyBindings;
public:
    static Behavior* Construct(const BehaviorParams&);
    void Update(float dT) ;
    bool CanSeeTarget(AITarget*) ;
    bool IsTetheredToTarget(UTL::COM::IUnknown*) ;
    float GetSkill() const ;
    float GetShortcutSkill() const ;
protected:
    AIVehicleCopCar(const BehaviorParams&);
    ~AIVehicleCopCar() ;
    void WatchForPerps();
private:
    bool CheckForPursuit(IVehicle*);
    float mLOSAngleFront;
    bool mPerpHiddenFromMe;
};

inline float AIVehicleCopCar::GetSkill() const { return 1.0f; }
inline float AIVehicleCopCar::GetShortcutSkill() const { return 1.0f; }
