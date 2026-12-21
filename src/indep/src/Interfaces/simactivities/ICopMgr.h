#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
namespace UMath { struct Vector3; }
class IPursuit;

// PC order: installed table00891900, constructed at0043C9B7.
// R26 resolves the two actual PC additions from their complete method bodies.
class ICopMgr : public UTL::COM::IUnknown, public UTL::Collections::Singleton<ICopMgr>
{
public:
    static void* _IHandle();
    static void EnableCops();
    static void DisableCops();
    static bool AreCopsEnabled();
    virtual bool VehicleSpawningEnabled(bool isdespawn) = 0;
    virtual void ResetCopsForRestart(bool release) = 0;
    virtual void PcResetAllPursuitBustedTimers() = 0;
    virtual void PursuitIsEvaded(IPursuit* pursuit) = 0;
    virtual bool IsCopRequestPending() = 0;
    virtual bool IsCopSpawnPending() const = 0;
    virtual void SpawnCop(UMath::Vector3& position, UMath::Vector3& direction,
                          const char* vehicleName, bool inPursuit, bool roadBlock) = 0;
    virtual bool PlayerPursuitHasCop() const = 0;
    virtual bool CanPursueRacers() = 0;
    virtual bool IsPlayerPursuitActive() = 0;
    virtual void LockoutCops(bool lockout) = 0;
    virtual void NoNewPursuitsOrCops() = 0;
    virtual void PursueAtHeatLevel(int minimumHeatLevel) = 0;
    // Actual PC virtual+0x38; original getter spelling is unavailable.
    virtual float GetCopLockoutTime() const = 0;
    static int mDisableCops;
protected:
    ICopMgr(UTL::COM::Object* owner);
    virtual ~ICopMgr();
private:
    ICopMgr(const ICopMgr&);
    ICopMgr& operator=(const ICopMgr&);
};


inline void* ICopMgr::_IHandle() { return reinterpret_cast<void*>(&ICopMgr::_IHandle); }


inline ICopMgr::ICopMgr(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ICopMgr::~ICopMgr() {}
