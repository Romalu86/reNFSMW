#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UCrc.h"
#include "ISimable.h"
namespace UMath { struct Vector3; }
namespace Attrib { namespace Gen { class pvehicle; } }
namespace Physics { struct Tunings; namespace Info { struct Performance; } }
namespace VehicleFX { enum ID; }
enum DriverStyle { STYLE_RACING=0, STYLE_DRAG=1 };
enum DriverClass;
enum PhysicsMode { PHYSICS_MODE_INACTIVE=0,PHYSICS_MODE_SIMULATED=1,PHYSICS_MODE_EMULATED=2 };
enum CarType;
class FECustomizationRecord;
class IVehicleAI;
enum eVehicleList { VEHICLE_ALL, VEHICLE_PLAYERS, VEHICLE_AI, VEHICLE_AIRACERS,
    VEHICLE_AICOPS, VEHICLE_AITRAFFIC, VEHICLE_RACERS, VEHICLE_REMOTE,
    VEHICLE_INACTIVE, VEHICLE_TRAILERS, VEHICLE_MAX };

// Original virtual method declarations only. No guessed PC vtable slots.
class IVehicle : public UTL::COM::IUnknown, public UTL::Collections::ListableSet<IVehicle, 20, eVehicleList, VEHICLE_MAX>
{
public:
    static void* _IHandle();
    virtual const ISimable *GetSimable() const = 0;
    virtual ISimable *GetSimable() = 0;
    virtual const UMath::Vector3 &GetPosition() const = 0;
    virtual void SetBehaviorOverride(UCrc32 mechanic, UCrc32 behavior) = 0;
    virtual void RemoveBehaviorOverride(UCrc32 mechanic) = 0;
    virtual void CommitBehaviorOverrides() = 0;
    virtual void SetStaging(bool staging) = 0;
    virtual bool IsStaging() const = 0;
    virtual void Launch() = 0;
    virtual float GetPerfectLaunch() const = 0;
    virtual void SetDriverStyle(DriverStyle style) = 0;
    virtual DriverStyle GetDriverStyle() const = 0;
    virtual void SetPhysicsMode(PhysicsMode mode) = 0;
    virtual PhysicsMode GetPhysicsMode() const = 0;
    virtual CarType GetModelType() const = 0;
    virtual bool IsSpooled() const = 0;
    virtual const UCrc32 &GetVehicleClass() const = 0;
    virtual const Attrib::Gen::pvehicle &GetVehicleAttributes() const = 0;
    virtual const char *GetVehicleName() const = 0;
    virtual unsigned int GetVehicleKey() const = 0;
    virtual void SetDriverClass(DriverClass dc) = 0;
    virtual DriverClass GetDriverClass() const = 0;
    virtual bool IsLoading() const = 0;
    virtual float GetOffscreenTime() const = 0;
    virtual float GetOnScreenTime() const = 0;
    virtual bool SetVehicleOnGround(const UMath::Vector3 &resetPos, const UMath::Vector3 &initialVec) = 0;
    virtual void ForceStopOn(char forceStopBits) = 0;
    virtual void ForceStopOff(char forceStopBits) = 0;
    virtual char GetForceStop() = 0;
    virtual bool InShock() const = 0;
    virtual bool IsDestroyed() const = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual bool IsActive() const = 0;
    virtual float GetSpeedometer() const = 0;
    virtual float GetSpeed() const = 0;
    virtual void SetSpeed(float speed) = 0;
    virtual float GetAbsoluteSpeed() const = 0;
    virtual bool IsGlareOn(VehicleFX::ID glare) = 0;
    virtual void GlareOn(VehicleFX::ID glare) = 0;
    virtual void GlareOff(VehicleFX::ID glare) = 0;
    virtual bool IsCollidingWithSoftBarrier() = 0;
    virtual IVehicleAI *GetAIVehiclePtr() const = 0;
    virtual float GetSlipAngle() const = 0;
    virtual const UMath::Vector3 &GetLocalVelocity() const = 0;
    virtual void ComputeHeading(UMath::Vector3 *v) = 0;
    virtual bool IsAnimating() const = 0;
    virtual void SetAnimating(bool animate) = 0;
    virtual bool IsOffWorld() const = 0;
    virtual const class FECustomizationRecord *GetCustomizations() const = 0; // TODO remove "struct"?
    virtual const Physics::Tunings *GetTunings() const = 0;
    virtual void SetTunings(const Physics::Tunings &tunings) = 0;
    virtual bool GetPerformance(Physics::Info::Performance &performance) const = 0;
    // Additional PC slot+D8; native PVehicle returns its spawn-cache name.
    virtual const char* GetSpawnCacheName() const = 0;
protected:
    IVehicle(UTL::COM::Object* owner);
    virtual ~IVehicle();
private:
    IVehicle(const IVehicle&);
    IVehicle& operator=(const IVehicle&);
};


inline void* IVehicle::_IHandle() { return reinterpret_cast<void*>(&IVehicle::_IHandle); }


inline IVehicle::IVehicle(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IVehicle::~IVehicle() {}
