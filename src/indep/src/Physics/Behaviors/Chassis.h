#pragma once
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../generated/attribsys/classes/chassis.h"
class WCollider;
class ICollisionBody; class IInput; class IEngine; class ITransmission; class IDragTransmission; class IEngineDamage; class ISpikeable;
namespace Physics { struct Tunings; }
class Chassis : public VehicleBehavior, public ISuspension {
public:
    struct State {
        UMath::Matrix4 matrix;
        UMath::Vector3 local_vel; float gas_input;
        UMath::Vector3 linear_vel; float brake_input;
        UMath::Vector3 angular_vel; float ground_effect;
        UMath::Vector3 cog; float ebrake_input;
        UMath::Vector3 dimension; float steer_input;
        UMath::Vector3 local_angular_vel; float slipangle;
        UMath::Vector3 inertia; float mass;
        UMath::Vector3 world_cog; float speed;
        float time; int flags;
        short driver_style; short driverClass;
        short gear; short blown_tires;
        float nos_boost; float shift_boost;
        const WCollider* collider;
        enum Flags { IS_STAGING=1,IS_DESTROYED=2 };
    };
    enum SleepState { SS_NONE=0,SS_ALL=1,SS_LATERAL=2 };
    ~Chassis() ;
protected:
    Chassis(const BehaviorParams&);
    void SetCOG(float,float);
    float ComputeMaxSlip(const State&) const; float ComputeLateralGripScale(const State&) const;
    float ComputeTractionScale(const State&) const; void ComputeState(float,State&) const;
    void DoTireHeat(const State&);
    void DoAerodynamics(const State&,float,float,float,float,const Physics::Tunings*);
    void DoJumpStabilizer(const State&);
    void ComputeAckerman(float,const State&,UMath::Vector4*,UMath::Vector4*) const;
    SleepState DoSleep(const State&);
    void OnBehaviorChange(const UCrc32&) ; void OnTaskSimulate(float) ;
    float GuessCompression(unsigned int,float) const ;
    float GetRideHeight(unsigned int) const ;
    float CalculateUndersteerFactor() const ;
    float CalculateOversteerFactor() const ;
    float GetRenderMotion() const ;
private:
    ICollisionBody* mRBComplex; IInput* mInput; IEngine* mEngine; ITransmission* mTransmission;
    IDragTransmission* mDragTrany; IEngineDamage* mEngineDamage; ISpikeable* mSpikeDamage;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mAttributes;
    float mJumpTime; float mJumpAlititude; float mTireHeat;
};

// Native0069D0A0 performs only attribute, interface and base destruction.
inline Chassis::~Chassis() {}
