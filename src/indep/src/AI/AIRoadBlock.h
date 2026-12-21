#pragma once
#include "../Sim/SimActivity.h"
#include "../interfaces/simables/IAI.h"
#include "../../libs/support/utility/UMath.h"

// Original class/type and own methods. PC IRoadBlock receiver is full object+48;
// named storage is recovered, while inherited/container ABI remains partial.
class AIRoadBlock : public Sim::Activity, public IRoadBlock
{
public:
    AIRoadBlock(Sim::Param params);
    ~AIRoadBlock() ;
    static Sim::IActivity* Construct(Sim::Param params);
    bool AddVehicle(IVehicle* vehicle) ;
    void AddSmackable(IPlaceableScenery* smackable, bool isSpikeStrip) ;
    bool RemoveVehicle(IVehicle* vehicle) ;
    void ReleaseAllSmackables() ;
    void SetPursuit(IPursuit* pursuit) ;
    IPursuit* GetPursuit() ;
    int GetNumCops() ;
    void SetDodged(bool dodged) ;
    bool GetDodged() ;
    void IncNumCopsDestroyed() ;
    short GetNumCopsDestroyed() ;
    void IncNumCopsDamaged() ;
    short GetNumCopsDamaged() ;
    const UMath::Vector3& GetRoadBlockCentre() ;
    const UMath::Vector3& GetRoadBlockDir() ;
    void SetRoadBlockCentre(const UMath::Vector3& centre, const UMath::Vector3& dir) ;
    float GetMinDistanceToTarget(float dT, float& distxz, IVehicle** minDistVehicle) ;
    short GetNumSpikeStrips() ;
    const Vehicles& GetVehicles() const ;
    const Smackables& GetSmackables() const ;
    IVehicle* IsComprisedOf(HSIMABLE obj) ;
    bool IsPerpCheating() const ;
protected:
    void OnAttached(IAttachable* pOther) ;
    void OnDetached(IAttachable* pOther) ;
    Vehicles VehicleList;
    Smackables RoadblockSmackableList;
    IPursuit* Pursuit;
    bool mDodged;
    short mNumCopsDamaged;
    short mNumCopsDestroyed;
    short mNumSpikeStrips;
    UMath::Vector3 mRoadBlockCentre;
    UMath::Vector3 mRoadBlockDir;
    UMath::Vector3 mPerpCheatPoint;
    float mPerpCheatTime;
    bool mPerpCheating;
};

inline void AIRoadBlock::SetPursuit(IPursuit* pursuit)
{
    if (Pursuit != pursuit) {
        if (Pursuit) {
            Detach(Pursuit);
            Pursuit = 0;
        }
        Attach(pursuit);
        Pursuit = pursuit;
    }
}
inline IPursuit* AIRoadBlock::GetPursuit() { return Pursuit; }
inline void AIRoadBlock::SetDodged(bool dodged) { mDodged = dodged; }
inline bool AIRoadBlock::GetDodged() { return mDodged; }
inline void AIRoadBlock::IncNumCopsDestroyed() { ++mNumCopsDestroyed; }
inline short AIRoadBlock::GetNumCopsDestroyed() { return mNumCopsDestroyed; }
inline void AIRoadBlock::IncNumCopsDamaged() { ++mNumCopsDamaged; }
inline short AIRoadBlock::GetNumCopsDamaged() { return mNumCopsDamaged; }
inline const UMath::Vector3& AIRoadBlock::GetRoadBlockCentre() { return mRoadBlockCentre; }
inline const UMath::Vector3& AIRoadBlock::GetRoadBlockDir() { return mRoadBlockDir; }
inline void AIRoadBlock::SetRoadBlockCentre(const UMath::Vector3& centre, const UMath::Vector3& dir)
{
    mRoadBlockCentre=centre;
    mRoadBlockDir=dir;
}
inline short AIRoadBlock::GetNumSpikeStrips() { return mNumSpikeStrips; }
inline const IRoadBlock::Vehicles& AIRoadBlock::GetVehicles() const { return VehicleList; }
inline const IRoadBlock::Smackables& AIRoadBlock::GetSmackables() const { return RoadblockSmackableList; }
inline bool AIRoadBlock::IsPerpCheating() const { return mPerpCheating; }
