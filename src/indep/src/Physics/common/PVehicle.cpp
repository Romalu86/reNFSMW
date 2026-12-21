#include "../PVehicle.h"
#include "../../Main/Event.h"
#include "../../Main/EventDynamicData.h"
struct HSIMABLE__;
class EPerfectLaunch : public Event
{
public:
    // Original nested type record 0x01216F40.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EPerfectLaunch(HSIMABLE__* phSimable, float pBonus);
    virtual ~EPerfectLaunch();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};
// Original generated declaration01217FFC; the existing event body owns allocation.
class EPlayerAirborne : public Event
{
public:
    struct StaticData : public Event::StaticData { HSIMABLE__* fhSimable; };
    EPlayerAirborne(HSIMABLE__* phSimable);
    virtual ~EPlayerAirborne();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../interfaces/simables/IAudible.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IExplosion.h"
#include "../../interfaces/simables/IEffects.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../frontend/database/VehicleDB.hpp"
#include "../../../bware/inc/bMath.hpp"
// Existing original F01997 boundary; declaration only.
float VU0_Atan2(float opposite, float adjacent);
// Original globals: PS2 FDR23 01396460/0139646C; native926164/926168.
float Tweak_TuningAero;
bool Tweak_UseTweakerTunings;
extern int IsSoundEnabled;
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IExplodeable.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../Debug/Debugable.h"
#include "../../../bware/inc/bList.hpp"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../physics/PhysicsUpgrades.hpp"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../AI/AITarget.h"
#include "../../Sim/Simulation.h"
#include "../../Sim/SimSurface.h"
#include "../../World/WWorldPos.h"
#include "../../World/WorldConn.h"
#include "../../world/WCollisionMgr.h"
#include "../../world/CarInfo.hpp"
#include "../../Generated/Messages/MJumpCut.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simentities/IOnlinePlayer.h"
#include "../Bounds.h"
#include "../VehicleBehaviors.h"
#include "../../camera/CameraAI.hpp"
#include "../../../tools/attribsys/runtime/attribhash.h"
#include <new>
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3& vec, const UMath::Vector3* InUp);
UMath::Vector3 Util_GenerateCarTensor(float mass, float width, float height,
                                    float length, const UMath::Vector3& tensorScale);
int GetMikeMannBuild();
void bBreak();
bool CarInfo_IsSkinned(CarType type);
unsigned int CarInfo_GetResourceCost(CarType type, bool is_player, bool frontend);
#include "../../Main/AEClient.h"
class ISuspension;class IEngine;class ITransmission;class IArticulatedVehicle;class IAudible;
class ICollisionBody;
namespace CollisionGeometry { struct Bounds; }
struct _type_ID_PVehicleChangeReq;
namespace VehicleClass {
// Original globals01373384/0137339C; native008873F0/00887430 initialization.
#pragma bss_seg(push, ".bss$PV0")
extern const UCrc32 CAR("CAR");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$PV1")
extern const UCrc32 CHOPPER("CHOPPER");
#pragma bss_seg(pop)
// Original global013733F0, native initializer00887510 and storage0092C504.
#pragma bss_seg(push, ".bss$PV2")
extern const UCrc32 TRAILER("TRAILER");
#pragma bss_seg(pop)
// Original global01373420, native initializer00887590 and storage0092C4F0.
#pragma bss_seg(push, ".bss$PV3")
extern const UCrc32 TRACTOR("TRACTOR");
#pragma bss_seg(pop)
}
// Original seven bases and members, with the extra PC cache-name pointer.
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
// Keep the intrusive node after the polymorphic interfaces, as in the PC layout.
class PVehicle : public PhysicsObject, public IVehicle,
    public Debugable, public EventSequencer::IContext, public IExplodeable, public IAttributeable,
    public bTNode<PVehicle> {
#else
class PVehicle : public PhysicsObject, public bTNode<PVehicle>, public IVehicle,
    public Debugable, public EventSequencer::IContext, public IExplodeable, public IAttributeable {
#endif
public:
    struct LaunchState {
        float Time;
        float Amount;
        LaunchState();
        void Clear();
        bool IsSet() const;
        void Set(float);
        void Tick(float);
    };
    struct Resource {
        CarType Type;
        unsigned int Cost,Flags;
        Resource();
        Resource(const Attrib::Gen::pvehicle&,bool,bool);
        bool NeedsCompositing() const;
        bool IsValid() const;
        bool IsSpooled() const;
        void Invalidate();
    };
    // Original nested types01373558/01373594. PC raises the fixed capacity
    // from10 to20; native ManageNode keeps its original24-byte payload.
    struct ManageNode {
        PVehicle* vehicle;
        Resource resource;
        eVehicleCacheResult result;
        unsigned int instancecount;
        static bool sort_remove_resources(const ManageNode& lhs, const ManageNode& rhs);
        static bool sort_remove_instances(const ManageNode& lhs, const ManageNode& rhs);
        static bool sort_by_keep(const ManageNode& lhs, const ManageNode& rhs);
        static bool is_kept(const ManageNode& h);
    };
    class ManagementList : public UTL::FixedVector<ManageNode, 20, 16> {
    public:
        // Complete native inline00687840..00687866; base lifetime follows UTLVector.
        ManagementList() { reserve(20); }
        
    };
    static ISimable* Construct(Sim::Param params);
    static bool MakeRoom(IVehicleCache* whosasking, const UTL::Std::list<Resource>& resources);
    static void CleanResources();
    static unsigned int CountResources();
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    PVehicle(DriverClass carClass, const Attrib::Gen::pvehicle& attributes,
             const UMath::Vector3& initialVec, const UMath::Vector3& initialPos,
             const CollisionGeometry::Bounds* bounds,
             const FECustomizationRecord* customization, const Resource& resource,
             const Physics::Info::Performance* performance, const char* spawnCacheName);
    ~PVehicle() ;
    bool SetDynamicData(const EventSequencer::System*, EventDynamicData*) ;
    void OnAttributeChange(const Attrib::Collection*, unsigned int) ;
    bool OnExplosion(const UMath::Vector3&, const UMath::Vector3&, float, IExplosion*) ;
    void SetBehaviorOverride(UCrc32 mechanic, UCrc32 behavior) ;
    void RemoveBehaviorOverride(UCrc32 mechanic) ;
    void CommitBehaviorOverrides() ;
    void SetPhysicsMode(PhysicsMode mode) ;
    bool SetVehicleOnGround(const UMath::Vector3& resetPos, const UMath::Vector3& initialVec) ;
    void ComputeHeading(UMath::Vector3* vector) ;
    void SetAnimating(bool animate) ;
    const char* GetSpawnCacheName() const ;
    void Kill() ;
    void OnTaskSimulate(float dT) ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
    virtual void DebugObject();
    virtual bool IsLoading() const;
    virtual const Attrib::Gen::pvehicle& GetVehicleAttributes() const;
    virtual const UMath::Vector3& GetLocalVelocity() const;
    virtual const UMath::Vector3& GetPosition() const;
    virtual ISimable* GetSimable();
    virtual const ISimable* GetSimable() const;
    virtual void SetStaging(bool staging);
    virtual void Launch();
    virtual float GetPerfectLaunch() const;
    virtual void SetDriverStyle(DriverStyle style);
    virtual void SetSpeed(float speed);
    virtual const Physics::Tunings* GetTunings() const;
    virtual void SetTunings(const Physics::Tunings& tunings);
    virtual void Reset();
    virtual bool OnTask(HSIMTASK htask,float dT);
    virtual void GlareOn(VehicleFX::ID glare);
    virtual void GlareOff(VehicleFX::ID glare);
    virtual void Activate();
    virtual void Deactivate();
    virtual void OnDebugDraw();
    virtual void ForceStopOn(char bits);
    virtual void ForceStopOff(char bits);
    virtual const UCrc32& GetVehicleClass() const;
    virtual const char* GetVehicleName() const;
    virtual unsigned int GetVehicleKey() const;
    virtual DriverClass GetDriverClass() const;
    virtual char GetForceStop();
    virtual bool IsOffWorld() const;
    virtual float GetOffscreenTime() const;
    virtual float GetOnScreenTime() const;
    virtual bool InShock() const;
    virtual bool IsDestroyed() const;
    virtual float GetAbsoluteSpeed() const;
    virtual float GetSpeedometer() const;
    virtual float GetSpeed() const;
    virtual bool IsCollidingWithSoftBarrier();
    virtual bool IsAnimating() const;
    virtual bool IsActive() const;
    virtual IVehicleAI* GetAIVehiclePtr() const;
    virtual float GetSlipAngle() const;
    virtual const FECustomizationRecord* GetCustomizations() const;
    virtual EventSequencer::IEngine* GetEventSequencer();
    virtual const IModel* GetModel() const;
    virtual IModel* GetModel();
    virtual bool IsGlareOn(VehicleFX::ID glare);
    virtual bool GetPerformance(Physics::Info::Performance& performance) const;
    virtual void SetDriverClass(DriverClass driver);
    virtual DriverStyle GetDriverStyle() const;
    virtual CarType GetModelType() const;
    virtual bool IsSpooled() const;
    virtual bool IsStaging() const;
    virtual PhysicsMode GetPhysicsMode() const;
private:
    void OnDisableModeling();
    void CheckOffWorld();
    void DoStaging(float dT);
    void OnBeginMode(PhysicsMode mode);
    void OnEndMode(PhysicsMode mode);
    void UpdateListing();
    void UpdateLocalVelocities();
    void OnTaskFX(float dT);
    void LoadBehaviors(const UMath::Vector3& pos,const UMath::Matrix4& mat);
    UCrc32 LookupBehaviorSignature(const Attrib::StringKey& mechanic) const;
    void ReloadBehaviors();
    Attrib::Gen::pvehicle mAttributes;
    const FECustomizationRecord* mCustomization;
    IInput* mInput;
    ICollisionBody* mCollisionBody;
    ISuspension* mSuspension;
    IEngine* mEngine;
    IDamageable* mDamage;
    ITransmission* mTranny;
    IVehicleAI* mAI;
    IArticulatedVehicle* mArticulation;
    IRenderable* mRenderable;
    IAudible* mAudible;
    EventSequencer::IEngine* mSequencer;
    HSIMTASK mTaskFX;
    UCrc32 mClass;
    float mSpeed,mAbsSpeed,mSpeedometer,mTimeInAir,mSlipAngle;
    unsigned int mWheelsOnGround;
    UMath::Vector3 mLocalVel;
    DriverClass mDriverClass;
    DriverStyle mDriverStyle;
    unsigned int mGlareState;
    float mStartingNOS,mBrakeTime;
    char mForceStop;
    PhysicsMode mPhysicsMode;
    bool mAnimating,mStaging;
    LaunchState mPerfectLaunch;
    UTL::Std::map<UCrc32, UCrc32, _type_ID_PVehicleChangeReq> mBehaviorOverrides;
    bool mOverrideDirty;
    const CollisionGeometry::Bounds* mBounds;
    bool mIsModeling;
    float mOffScreenTime,mOnScreenTime;
    bool mOffWorld,mHasDyno;
    Resource mResources;
    Physics::Info::Performance mPerformance;
    bool mPerformanceValid;
    const char* mSpawnCacheName;
    static bTList<PVehicle> mInstances;
};

#pragma bss_seg(push, ".bss$W32")
bTList<PVehicle> PVehicle::mInstances;
#pragma bss_seg(pop)

// Original global declaration0137372C; native dynamic initialization008875B0.
// Native registration initializer 008875B0 owns this complete 12-byte node.
#pragma bss_seg(push, ".bss$PV4")
ISimable::Prototype _PVehicle(UCrc32("PVehicle"), &PVehicle::Construct);
#pragma bss_seg(pop)

// Original type01386D58 and static variable01412E28. The PC table has one
// additional remote-driver entry; enum value5 has no spelling in the PS2 type.
struct AIBehaviors
{
    DriverClass dclass;
    UCrc32 vclass;
    UCrc32 signature;
};
static AIBehaviors ai_behaviors[] = {
    {DRIVER_NONE, UCrc32::kNull, UCrc32("AIVehicleEmpty")},
    {static_cast<DriverClass>(5), UCrc32::kNull, UCrc32("AIVehicleEmpty")},
    {DRIVER_RACER, UCrc32::kNull, UCrc32("AIVehicleRacecar")},
    {DRIVER_TRAFFIC, UCrc32::kNull, UCrc32("AIVehicleTraffic")},
    {DRIVER_COP, UCrc32("CHOPPER"), UCrc32("AIVehicleHelicopter")},
    {DRIVER_COP, UCrc32::kNull, UCrc32("AIVehicleCopCar")},
    {DRIVER_HUMAN, UCrc32::kNull, UCrc32("AIVehicleHuman")},
    {DRIVER_REMOTE, UCrc32::kNull, UCrc32("AIVehicleHuman")},
    {DRIVER_NONE, UCrc32::kNull, UCrc32::kNull}
};

// Native00669080..00669113. Cost is not assigned on the invalid-type path.
PVehicle::Resource::Resource(const Attrib::Gen::pvehicle& pvehicle, bool spool, bool is_player)
    : Flags(0)
{
    Type = CarPartDB.GetCarType(bStringHash(pvehicle.MODEL().GetString()));
    if (static_cast<int>(Type) == -1 || static_cast<int>(Type) >= 84)
        return;
    if (CarInfo_IsSkinned(Type))
        Flags |= 4;
    Cost = CarInfo_GetResourceCost(Type, is_player, static_cast<int>(Sim::GetUserMode()) == 1);
    if (spool)
        Flags |= 2;
    if (Cost)
        Flags |= 1;
}

// Native full inline00689A5F..00689A67.
bool PVehicle::Resource::IsValid() const
{
    return (Flags & 1) != 0;
}

// Full native inline0068522C..0068523C.
void PVehicle::Resource::Invalidate()
{
    Flags &= ~1u;
}

// Full native inline00687770..0068777F.
bool PVehicle::Resource::NeedsCompositing() const
{
    return (Flags & 4u) != 0;
}

// Native00668EB0..00668EE3. Preserve the original OR between instance
// priority and resource cost, including the final signed CarType comparison.
bool PVehicle::ManageNode::sort_remove_resources(const ManageNode& lhs, const ManageNode& rhs)
{
    if (rhs.resource.Type != lhs.resource.Type &&
        (lhs.instancecount < rhs.instancecount || lhs.resource.Cost > rhs.resource.Cost))
        return true;
    return lhs.resource.Type < rhs.resource.Type;
}

// Native00668EF0..00668F23.
bool PVehicle::ManageNode::sort_remove_instances(const ManageNode& lhs, const ManageNode& rhs)
{
    if (rhs.resource.Type != lhs.resource.Type &&
        (lhs.instancecount > rhs.instancecount || lhs.resource.Cost > rhs.resource.Cost))
        return true;
    return lhs.resource.Type < rhs.resource.Type;
}

// Native00668F30..00668F65.
bool PVehicle::ManageNode::sort_by_keep(const ManageNode& lhs, const ManageNode& rhs)
{
    if (rhs.resource.Type == lhs.resource.Type) {
        if (lhs.result == VCR_WANT && rhs.result == VCR_DONTCARE) return true;
        return false;
    }
    return lhs.resource.Type < rhs.resource.Type;
}

// Native00668F70..00668F7F.
bool PVehicle::ManageNode::is_kept(const ManageNode& h)
{
    return h.result == VCR_WANT;
}

// Native006701A0..006701EC: retain the next intrusive node across deletion.
void PVehicle::CleanResources()
{
    PVehicle* dirty = mInstances.GetHead();
    while (dirty != mInstances.EndOfList())
    {
        PVehicle* next = dirty->GetNext();
        if (dirty->IsDirty())
            delete dirty;
        dirty = next;
    }
}

// Native00683C80..00683DEB. Only cop/traffic resources share their cost;
// racing resources are charged for every existing vehicle of the same type.
unsigned int PVehicle::CountResources()
{
    unsigned int total_resources = 0;
    UTL::Std::list<Resource> resource_list;
    for (PVehicle* vehicle = mInstances.GetHead(); vehicle != mInstances.EndOfList();
         vehicle = vehicle->GetNext())
    {
        bool found = false;
        for (UTL::Std::list<Resource>::iterator iter = resource_list.begin();
             iter != resource_list.end(); ++iter)
            if (iter->Type == vehicle->mResources.Type)
            {
                found = true;
                break;
            }
        unsigned int cost = 0;
        if (!found ||
            (CarTypeInfoArray[vehicle->mResources.Type].UsageType != CAR_USAGE_TYPE_COP &&
             CarTypeInfoArray[vehicle->mResources.Type].UsageType != CAR_USAGE_TYPE_TRAFFIC))
        {
            resource_list.push_back(vehicle->mResources);
            cost = vehicle->mResources.Cost;
        }
        total_resources += cost;
    }
    return total_resources;
}

// Complete native00687710..00687E38, including all allocation-failure cleanup
// and both selection exits. NativeSort retains the observed MSVC ordering.
bool PVehicle::MakeRoom(IVehicleCache* whosasking, const UTL::Std::list<Resource>& resources)
{
    CleanResources();
    unsigned int newinstances = resources.size();
    unsigned int newresources = 0;
    bool needs_compositing = false;
    for (UTL::Std::list<Resource>::const_iterator res_iter = resources.begin();
         res_iter != resources.end(); ++res_iter)
    {
        if (res_iter->NeedsCompositing())
            needs_compositing = true;
        unsigned int cost = res_iter->Cost;
        for (PVehicle* vehicle = mInstances.GetHead(); vehicle != mInstances.EndOfList();
             vehicle = vehicle->GetNext())
            if (vehicle->mResources.Type == res_iter->Type)
            {
                if (CarTypeInfoArray[res_iter->Type].UsageType == CAR_USAGE_TYPE_COP ||
                    CarTypeInfoArray[res_iter->Type].UsageType == CAR_USAGE_TYPE_TRAFFIC)
                    cost = 0;
                break;
            }
        newresources += cost;
    }
    const unsigned int resource_limit = CarInfo_GetResourcePool(needs_compositing);
    const unsigned int current_resources = CountResources();
    unsigned int needed_resources = 0;
    unsigned int needed_instances = 0;
    if (current_resources + newresources > resource_limit)
        needed_resources = current_resources + newresources - resource_limit;
    if (static_cast<unsigned int>(IVehicle::Count(VEHICLE_ALL)) + newinstances > 20u)
        needed_instances = static_cast<unsigned int>(IVehicle::Count(VEHICLE_ALL)) + newinstances - 20u;
    if (!needed_resources && !needed_instances)
        return true;
    if (!whosasking)
        return false;

    ManagementList vehicle_list;
    for (PVehicle* vehicle = mInstances.GetHead(); vehicle != mInstances.EndOfList();
         vehicle = vehicle->GetNext())
    {
        ManageNode node = {vehicle, vehicle->mResources, VCR_DONTCARE, 0};
        vehicle_list.push_back(node);
    }
    for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
        if (node_iter->result != VCR_WANT)
            node_iter->result = whosasking->OnQueryVehicleCache(node_iter->vehicle, whosasking);

    for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
        if (node_iter->result != VCR_WANT)
            for (IVehicleCache** cache_iter = IVehicleCache::GetList().begin();
                 cache_iter != IVehicleCache::GetList().end(); ++cache_iter)
            {
                IVehicleCache* cache = *cache_iter;
                if (UTL::COM::Comparator(whosasking)(cache))
                    continue;
                if (cache->OnQueryVehicleCache(node_iter->vehicle, whosasking) == VCR_WANT)
                {
                    node_iter->result = VCR_WANT;
                    break;
                }
            }

    UTL::Std::NativeSort(vehicle_list.begin(), vehicle_list.end(), ManageNode::sort_by_keep);
    for (UTL::Std::list<Resource>::const_iterator res_iter = resources.begin();
         res_iter != resources.end(); ++res_iter)
        for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
            if (node_iter->resource.Type == res_iter->Type)
            {
                node_iter->result = VCR_WANT;
                break;
            }
    if (needed_resources)
    {
        CarType type = static_cast<CarType>(-1);
        eVehicleCacheResult pushresult = VCR_DONTCARE;
        for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
        {
            if (node_iter->resource.Type != type)
            {
                pushresult = node_iter->result;
                type = node_iter->resource.Type;
            }
            if (pushresult == VCR_WANT)
                node_iter->result = pushresult;
        }
    }
    vehicle_list.erase(UTL::Std::NativeRemoveIf(vehicle_list.begin(), vehicle_list.end(),
                                               ManageNode::is_kept), vehicle_list.end());
    if (vehicle_list.empty())
        return false;

    typedef UTL::Std::map<CarType, unsigned int> CarTypeMap;
    CarTypeMap type_map;
    for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
        ++type_map[node_iter->resource.Type];
    for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
        node_iter->instancecount = type_map[node_iter->resource.Type];

    unsigned int found_instances = 0;
    ManageNode* end_iter = vehicle_list.begin();
    if (needed_resources)
    {
        UTL::Std::NativeSort(vehicle_list.begin(), vehicle_list.end(), ManageNode::sort_remove_resources);
        unsigned int found_resources = 0;
        CarType type = static_cast<CarType>(-1);
        unsigned int type_cost = 0;
        for (; end_iter != vehicle_list.end(); ++end_iter)
        {
            if (end_iter->resource.Type != type)
            {
                found_resources += type_cost;
                type = end_iter->resource.Type;
            }
            if (found_resources >= needed_resources)
            {
                type_cost = 0;
                break;
            }
            type_cost = end_iter->resource.Cost;
            ++found_instances;
        }
        found_resources += type_cost;
        if (found_resources < needed_resources)
            return false;
    }
    if (found_instances < needed_instances)
    {
        UTL::Std::NativeSort(end_iter, vehicle_list.end(), ManageNode::sort_remove_instances);
        while (end_iter != vehicle_list.end() && found_instances < needed_instances)
        {
            ++end_iter;
            ++found_instances;
        }
        if (found_instances < needed_instances)
            return false;
    }
    if (end_iter != vehicle_list.end())
        vehicle_list.erase(end_iter, vehicle_list.end());
    for (ManageNode* node_iter = vehicle_list.begin(); node_iter != vehicle_list.end(); ++node_iter)
    {
        PVehicle* vehicle = node_iter->vehicle;
        for (IVehicleCache** cache_iter = IVehicleCache::GetList().begin();
             cache_iter != IVehicleCache::GetList().end(); ++cache_iter)
            (*cache_iter)->OnRemovedVehicleCache(vehicle);
        delete vehicle;
    }
    return true;
}

// Native00689820..00689CCB, including all failed-allocation and RAII exits.
#pragma inline_depth(1)
ISimable* PVehicle::Construct(Sim::Param params)
{
    UCrc32 type = VehicleParams::TypeName();
    const Sim::Param* p = 0;
    if (params.GetName() == UCrc32(0xA6B47FACu))
    {
        if (params.GetType() == type)
            p = &params;
        else
            bBreak();
    }
    VehicleParams vp = *static_cast<const VehicleParams*>(p->GetData());
    Attrib::Gen::pvehicle attributes(vp.carType, 0, 0);
    if (!attributes.IsValid())
        return 0;
    const FECustomizationRecord* customizations = vp.customization;
    if (!customizations && attributes.DefaultPresetRide())
    {
        PresetCar* preset = FindFEPresetCar(bStringHashUpper(attributes.DefaultPresetRide()));
        if (preset)
        {
            static FECustomizationRecord temp_record;
            temp_record.Default();
            temp_record.BecomePreset(preset);
            customizations = &temp_record;
        }
    }
    if (customizations && !customizations->WriteRecordIntoPhysics(attributes))
        return 0;
    if (vp.matched && !Physics::Upgrades::MatchPerformance(attributes, *vp.matched))
        return 0;
    if (vp.Flags & 4)
    {
        Physics::Upgrades::RemoveJunkman(attributes, Physics::Upgrades::PUT_NOS);
        Physics::Upgrades::RemovePart(attributes, Physics::Upgrades::PUT_NOS);
    }
    if (GetMikeMannBuild())
        Physics::Upgrades::SetLevel(attributes, Physics::Upgrades::PUT_NOS,
            Physics::Upgrades::GetMaxLevel(attributes, Physics::Upgrades::PUT_NOS));
    if ((vp.Flags & 16) && !Physics::Upgrades::GetLevel(attributes, Physics::Upgrades::PUT_NOS)
        && Physics::Upgrades::GetMaxLevel(attributes, Physics::Upgrades::PUT_NOS) > 0)
        Physics::Upgrades::SetLevel(attributes, Physics::Upgrades::PUT_NOS, 1);
    const CollisionGeometry::Collection* geoms =
        CollisionGeometry::Lookup(UCrc32(attributes.MODEL().GetHash32()));
    if (!geoms || !geoms->GetRoot())
        return 0;
    const bool spooling_resources = (vp.Flags & 1) != 0;
    Resource resource(attributes, spooling_resources, vp.carClass == DRIVER_HUMAN);
    if (!resource.IsValid())
        return 0;
    UTL::Std::list<Resource> resources;
    resources.push_back(resource);
    Attrib::RefSpec trailer_ref(attributes.Trailer());
    if (trailer_ref.GetCollectionKey())
        resources.push_back(Resource(Attrib::Gen::pvehicle(trailer_ref, 0, 0),
                                     spooling_resources, false));
    if (!MakeRoom(vp.VehicleCache, resources))
        return 0;
    resources.clear();
    Physics::Info::Performance perf;
    const Physics::Info::Performance* performance = vp.matched;
    if (!performance && (vp.Flags & 8) && Physics::Info::ComputePerformance(attributes, perf))
        performance = &perf;
    if (!Sim::CanSpawnRigidBody(vp.initialPos, true))
        return 0;
    const char* spawnCacheName = vp.VehicleCache ? vp.VehicleCache->PcGetVehicleCacheName() : 0;
    PVehicle* vehicle = new PVehicle(vp.carClass, attributes, vp.initialVec, vp.initialPos,
        geoms->GetRoot(), customizations, resource, performance, spawnCacheName);
    if (vp.Flags & 2)
        vehicle->SetVehicleOnGround(vp.initialPos, vp.initialVec);
    return vehicle;
}
#pragma inline_depth()

// Native00689020..00689561. The last argument and member are PC additions.
PVehicle::PVehicle(DriverClass carClass, const Attrib::Gen::pvehicle& attributes,
                   const UMath::Vector3& initialVec, const UMath::Vector3& initialPos,
                   const CollisionGeometry::Bounds* bounds,
                   const FECustomizationRecord* customization, const Resource& resource,
                   const Physics::Info::Performance* performance, const char* spawnCacheName)
    : PhysicsObject(attributes, static_cast<SimableType>(1), 0, 24), IVehicle(this),
      EventSequencer::IContext(this), IExplodeable(this), mAttributes(attributes),
      mCustomization(0), mInput(0), mCollisionBody(0), mSuspension(0), mEngine(0),
      mDamage(0), mTranny(0), mAI(0), mArticulation(0), mRenderable(0), mAudible(0),
      mSequencer(0), mTaskFX(0), mClass(0u), mSpeed(0.0f), mAbsSpeed(0.0f),
      mSpeedometer(0.0f), mTimeInAir(0.0f), mSlipAngle(0.0f), mWheelsOnGround(0),
      mLocalVel(UMath::Vector3::kZero), mDriverClass(carClass),
      mDriverStyle(static_cast<DriverStyle>(0)), mGlareState(0), mStartingNOS(1.0f),
      mBrakeTime(0.0f), mForceStop(0), mPhysicsMode(static_cast<PhysicsMode>(1)),
      mAnimating(false), mStaging(false), mOverrideDirty(false), mBounds(bounds),
      mIsModeling(true), mOffScreenTime(0.0f), mOnScreenTime(0.0f), mOffWorld(false),
      mHasDyno(false), mResources(resource), mPerformanceValid(false),
      mSpawnCacheName(spawnCacheName)
{
    if (performance)
    {
        mPerformance = *performance;
        mPerformanceValid = true;
    }
    mInstances.AddTail(this);
    AITarget::Register(this);
    if (customization)
        mCustomization = new FECustomizationRecord(*customization);
    mClass = UCrc32(mAttributes.CLASS().GetHash32());
    IVehicle::AddToList(VEHICLE_ALL);
    UpdateListing();
    switch (mDriverClass)
    {
        case DRIVER_HUMAN:
            mTaskFX = AddTask(UCrc32("FX"), 1.0f, 0.0f, static_cast<Sim::TaskMode>(0));
            break;
        case DRIVER_TRAFFIC:
            mTaskFX = AddTask(UCrc32("FX"), 0.25f, 0.0f, static_cast<Sim::TaskMode>(0));
            break;
        default:
            mTaskFX = AddTask(UCrc32("FX"), 0.5f, 0.0f, static_cast<Sim::TaskMode>(0));
            break;
    }
    Reset();
    if (mDamage)
        mDamage->ResetDamage();
    mGlareState = 0;
    UMath::Matrix4 initMat = Util_GenerateMatrix(initialVec, 0);
    LoadBehaviors(initialPos, initMat);
    SetOwnerObject(this);
    const Attrib::StringKey& seq = mAttributes.EventSequencer();
    if (seq.GetString() && *seq.GetString())
        mSequencer = EventSequencer::Create(this, this, UCrc32(seq.GetString()), Sim::GetTime(), 1.0f);
    OnBeginMode(static_cast<PhysicsMode>(1));
}

// Native constructor stores00689246..00689252.
PVehicle::LaunchState::LaunchState() : Time(0.0f), Amount(0.0f) {}

// Full native inline006862E7..006862EC; original LaunchState declaration.
void PVehicle::LaunchState::Clear()
{
    Time = 0.0f;
    Amount = 0.0f;
}

// Native006862A4..006862BD, complete original predicate consumed by the branch.
bool PVehicle::LaunchState::IsSet() const
{
    return Time > 0.0f;
}

// Native00668FE0..00669005 keeps the unrounded subtraction for the comparison.
void PVehicle::LaunchState::Tick(float dT)
{
    const long double remainingTime = static_cast<long double>(Time) - dT;
    Time = static_cast<float>(remainingTime);
    if (remainingTime <= 0.0L)
    {
        Amount = 0.0f;
        Time = 0.0f;
    }
}

// Native00687E40..00688004. The owning base releases its remaining members afterwards.
PVehicle::~PVehicle()
{
    DetachEntity();
    DetachAll();
    AITarget::UnRegister(this);
    if (mCustomization)
    {
        delete mCustomization;
        mCustomization = 0;
    }
    ReleaseBehaviors();
    if (mTaskFX)
    {
        RemoveTask(mTaskFX);
        mTaskFX = 0;
    }
    if (mSequencer)
    {
        mSequencer->Release();
        mSequencer = 0;
    }
    bNode::Remove();
    CameraAI::RemoveAvoidable(this);
}

// Native0067ECA0..0067EDF9; the all-vehicles list is not removed here.
void PVehicle::UpdateListing()
{
    for (unsigned int i = 1; i < VEHICLE_MAX; ++i)
        IVehicle::UnList(static_cast<eVehicleList>(i));
    switch (static_cast<int>(mDriverClass))
    {
        case DRIVER_HUMAN:
            IVehicle::AddToList(VEHICLE_PLAYERS);
            IVehicle::AddToList(VEHICLE_RACERS);
            break;
        case DRIVER_REMOTE:
            IVehicle::AddToList(VEHICLE_PLAYERS);
            IVehicle::AddToList(VEHICLE_RACERS);
            IVehicle::AddToList(VEHICLE_REMOTE);
            break;
        case DRIVER_COP:
            IVehicle::AddToList(VEHICLE_AI);
            IVehicle::AddToList(VEHICLE_AICOPS);
            break;
        case DRIVER_RACER:
            IVehicle::AddToList(VEHICLE_AI);
            IVehicle::AddToList(VEHICLE_AIRACERS);
            IVehicle::AddToList(VEHICLE_RACERS);
            break;
        case DRIVER_TRAFFIC:
            IVehicle::AddToList(VEHICLE_AI);
            IVehicle::AddToList(VEHICLE_AITRAFFIC);
            break;
    }
    if (!IsActive())
        IVehicle::AddToList(VEHICLE_INACTIVE);
    if (mClass == VehicleClass::TRAILER)
        IVehicle::AddToList(VEHICLE_TRAILERS);
}

// Native006864A0..006865C5, including the exact mechanic resume order.
void PVehicle::OnBeginMode(PhysicsMode mode)
{
    if (mode == PHYSICS_MODE_INACTIVE)
    {
        IVehicle::AddToList(VEHICLE_INACTIVE);
        if (mCollisionBody)
            mCollisionBody->DisableTriggering();
        Reset();
    }
    else if (mode == PHYSICS_MODE_EMULATED)
    {
        return;
    }
    else if (mode == PHYSICS_MODE_SIMULATED)
    {
        if (mCollisionBody)
            mCollisionBody->EnableModeling();
        CameraAI::AddAvoidable(this);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_RESET.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_AUDIO.GetHash32()), false);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_DAMAGE.GetHash32()), false);
    }
}

// Native006865D0..00686715, including the exact mechanic pause order.
void PVehicle::OnEndMode(PhysicsMode mode)
{
    if (mode == PHYSICS_MODE_INACTIVE)
    {
        if (mCollisionBody)
            mCollisionBody->EnableTriggering();
        Reset();
        IVehicle::UnList(VEHICLE_INACTIVE);
    }
    else if (mode == PHYSICS_MODE_EMULATED)
    {
        return;
    }
    else if (mode == PHYSICS_MODE_SIMULATED)
    {
        if (mCollisionBody)
            mCollisionBody->DisableModeling();
        CameraAI::RemoveAvoidable(this);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_RESET.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_AUDIO.GetHash32()), true);
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_DAMAGE.GetHash32()), true);
    }
}

// Native00685240..0068577D. Construction and reset order affect behavior callbacks.
void PVehicle::LoadBehaviors(const UMath::Vector3& initialPos, const UMath::Matrix4& initMat)
{
    if (IsDirty())
        return;
    if (mEngine)
        mStartingNOS = mEngine->GetNOSCapacity();
    UMath::Vector3 linearVel = UMath::Vector3::kZero;
    UMath::Vector3 Dimension;
    mBounds->GetHalfDimensions(Dimension);
    unsigned int collision_mask = 0;
    switch (mDriverClass)
    {
        case DRIVER_HUMAN:
        case DRIVER_RACER:
        case DRIVER_REMOTE:
            break;
        case DRIVER_COP:
            collision_mask = 128;
            break;
        default:
            collision_mask = 64;
            break;
    }
    const float mass = mAttributes.MASS();
    UMath::Vector3 initMoment = Util_GenerateCarTensor(mass, Dimension.x,
        Dimension.y, Dimension.z,
        reinterpret_cast<const UMath::Vector3&>(mAttributes.TENSOR_SCALE()));
    const UCrc32 rbclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_RIGIDBODY);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()), rbclass,
        RBComplexParams(initialPos, linearVel, UMath::Vector3::kZero, initMat,
                        mass, initMoment, Dimension, mBounds, true, collision_mask));
    const UCrc32 iclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_INPUT);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_INPUT.GetHash32()), iclass, Sim::Param());
    const UCrc32 engine = LookupBehaviorSignature(BEHAVIOR_MECHANIC_ENGINE);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()), engine, EngineParams());
    const UCrc32 suspclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_SUSPENSION);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()), suspclass, SuspensionParams());
    const UCrc32 damageclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_DAMAGE);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_DAMAGE.GetHash32()), damageclass, DamageParams());
    const UCrc32 drawclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_DRAW);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32()), drawclass, Sim::Param());
    const UCrc32 audioclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_AUDIO);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_AUDIO.GetHash32()), audioclass, Sim::Param());
    const UCrc32 aiclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_AI);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_AI.GetHash32()), aiclass, AIParams());
    const UCrc32 effectsclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_EFFECTS);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()), effectsclass, Sim::Param());
    const UCrc32 resetclass = LookupBehaviorSignature(BEHAVIOR_MECHANIC_RESET);
    LoadBehavior(UCrc32(BEHAVIOR_MECHANIC_RESET.GetHash32()), resetclass, Sim::Param());
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_INPUT.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_DAMAGE.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()));
}

// Native00688220 reads the cache-name pointer at the final PC object member.
const char* PVehicle::GetSpawnCacheName() const
{
    return mSpawnCacheName;
}

// Native006691B0..006691B3 is an empty override; the base slot is pure.
void PVehicle::OnAttributeChange(const Attrib::Collection*, unsigned int)
{
}

// Native00688370..0068838D.
void PVehicle::CommitBehaviorOverrides()
{
    if (mOverrideDirty)
    {
        mOverrideDirty = false;
        ReloadBehaviors();
    }
}

// Native00688390..006883DD. The trailer receives the mode even if ours is unchanged.
void PVehicle::SetPhysicsMode(PhysicsMode mode)
{
    if (mode != mPhysicsMode)
    {
        OnEndMode(mPhysicsMode);
        mPhysicsMode = mode;
        OnBeginMode(mode);
    }
    if (mArticulation)
    {
        IVehicle* trailer = mArticulation->GetTrailer();
        if (trailer)
            trailer->SetPhysicsMode(mode);
    }
}


void PVehicle::GlareOn(VehicleFX::ID glare)
{
    mGlareState|=static_cast<unsigned int>(glare);
}


void PVehicle::GlareOff(VehicleFX::ID glare)
{
    mGlareState&=~static_cast<unsigned int>(glare);
}


void PVehicle::Activate()
{
    if(mPhysicsMode==static_cast<PhysicsMode>(0)) SetPhysicsMode(static_cast<PhysicsMode>(1));
}


void PVehicle::Deactivate()
{
    SetPhysicsMode(static_cast<PhysicsMode>(0));
}


void PVehicle::OnDebugDraw()
{
    
}


void PVehicle::ForceStopOn(char bits)
{
    mForceStop|=bits;
    if(mInput) mInput->ClearInput();
}


void PVehicle::ForceStopOff(char bits)
{
    mForceStop&=static_cast<char>(~bits);
    if(mInput) mInput->ClearInput();
}


const UCrc32& PVehicle::GetVehicleClass() const
{
    return mClass;
}


const char* PVehicle::GetVehicleName() const
{
    return mAttributes.CollectionName();
}


unsigned int PVehicle::GetVehicleKey() const
{
    return mAttributes.GetCollection();
}


DriverClass PVehicle::GetDriverClass() const
{
    return mDriverClass;
}


char PVehicle::GetForceStop()
{
    return mForceStop;
}


bool PVehicle::IsOffWorld() const
{
    return mOffWorld;
}


float PVehicle::GetOffscreenTime() const
{
    return mOffScreenTime;
}


float PVehicle::GetOnScreenTime() const
{
    return mOnScreenTime;
}


bool PVehicle::InShock() const
{
    return mDamage && mDamage->InShock()>0.0f;
}


bool PVehicle::IsDestroyed() const
{
    return mDamage ? mDamage->IsDestroyed() : false;
}


float PVehicle::GetAbsoluteSpeed() const
{
    return mAbsSpeed;
}


float PVehicle::GetSpeedometer() const
{
    return mSpeedometer;
}


float PVehicle::GetSpeed() const
{
    return mSpeed;
}


bool PVehicle::IsCollidingWithSoftBarrier()
{
    return false;
}


bool PVehicle::IsAnimating() const
{
    return mAnimating;
}


bool PVehicle::IsActive() const
{
    return mPhysicsMode!=static_cast<PhysicsMode>(0);
}


IVehicleAI* PVehicle::GetAIVehiclePtr() const
{
    return mAI;
}


float PVehicle::GetSlipAngle() const
{
    return mSlipAngle;
}


const FECustomizationRecord* PVehicle::GetCustomizations() const
{
    return mCustomization;
}


EventSequencer::IEngine* PVehicle::GetEventSequencer()
{
    return mSequencer;
}


const IModel* PVehicle::GetModel() const
{
    return mRenderable ? static_cast<const IRenderable*>(mRenderable)->GetModel() : 0;
}


IModel* PVehicle::GetModel()
{
    return mRenderable ? const_cast<IModel*>(static_cast<const IRenderable*>(mRenderable)->GetModel()) : 0;
}


bool PVehicle::IsGlareOn(VehicleFX::ID glare)
{
    return (mGlareState&static_cast<unsigned int>(glare))!=0;
}


bool PVehicle::GetPerformance(Physics::Info::Performance& performance) const
{
    performance=mPerformance;
    return mPerformanceValid;
}


void PVehicle::SetDriverClass(DriverClass cclass)
{
    if(mDriverClass!=cclass) { mDriverClass=cclass;UpdateListing();ReloadBehaviors(); }
}


DriverStyle PVehicle::GetDriverStyle() const
{
    return mDriverStyle;
}


CarType PVehicle::GetModelType() const
{
    return mResources.Type;
}


bool PVehicle::IsSpooled() const
{
    return (mResources.Flags&2u)!=0;
}


bool PVehicle::IsStaging() const
{
    return mStaging!=false;
}


PhysicsMode PVehicle::GetPhysicsMode() const
{
    return mPhysicsMode;
}


bool PVehicle::IsLoading() const
{
    if (mRenderable && !mRenderable->IsRenderable()) return true;
    if (mAudible && !mAudible->IsAudible()) return true;
    if (mArticulation)
    {
        IVehicle* trailer = mArticulation->GetTrailer();
        if (trailer) return trailer->IsLoading();
    }
    return false;
}


void PVehicle::DebugObject() { GetRigidBody()->Debug(); }


void PVehicle::ReloadBehaviors()
{
    UMath::Vector3 pos = GetRigidBody()->GetPosition();
    UMath::Matrix4 mat;
    GetRigidBody()->GetMatrix4(mat);
    LoadBehaviors(pos,mat);
}

// Native0067F0D0..0067F4B3, with PC-specific remote-driver branches intact.
UCrc32 PVehicle::LookupBehaviorSignature(const Attrib::StringKey& mechanic) const
{
    if (mechanic == BEHAVIOR_MECHANIC_AUDIO && !IsSoundEnabled)
        return UCrc32::kNull;

    const UTL::Std::map<UCrc32, UCrc32, _type_ID_PVehicleChangeReq>::const_iterator overrideEntry = mBehaviorOverrides.find(UCrc32(mechanic.GetHash32()));
    if (overrideEntry != mBehaviorOverrides.end())
        return overrideEntry->second;

    if (mAnimating)
    {
        if (mClass != VehicleClass::CHOPPER)
        {
            if (mechanic == BEHAVIOR_MECHANIC_SUSPENSION)
                return UCrc32("SuspensionSpline");
            if (mechanic == BEHAVIOR_MECHANIC_ENGINE)
                return UCrc32("EngineSpline");
        }
        if (mechanic == BEHAVIOR_MECHANIC_RESET)
            return UCrc32::kNull;
        if (mechanic == BEHAVIOR_MECHANIC_INPUT)
            return UCrc32("InputNIS");
    }

    if (mechanic == BEHAVIOR_MECHANIC_RIGIDBODY && mDriverClass == DRIVER_REMOTE)
        return UCrc32("RBRemote");
    if (mechanic == BEHAVIOR_MECHANIC_INPUT && mDriverClass == DRIVER_HUMAN)
    {
        if (static_cast<int>(mDriverStyle) == 1)
            return UCrc32("InputPlayerDrag");
        return UCrc32("InputPlayer");
    }
    if (mechanic == BEHAVIOR_MECHANIC_DAMAGE && static_cast<int>(mDriverStyle) == 1)
        return UCrc32("DamageDragster");
    if (mechanic == BEHAVIOR_MECHANIC_ENGINE && mClass == VehicleClass::CAR &&
        static_cast<int>(mDriverStyle) == 1)
        return UCrc32("EngineDragster");
    if (mechanic == BEHAVIOR_MECHANIC_SUSPENSION && mClass == VehicleClass::CAR)
    {
        switch (mDriverClass)
        {
        case DRIVER_RACER:
        case DRIVER_NONE:
        case DRIVER_REMOTE:
            return UCrc32("SuspensionSimple");
        }
    }

    if (mechanic == BEHAVIOR_MECHANIC_AI)
    {
        AIBehaviors* aibehavior = ai_behaviors;
        UCrc32 signature = aibehavior->signature;
        for (; aibehavior->signature != UCrc32::kNull; ++aibehavior)
        {
            if (mDriverClass == aibehavior->dclass &&
                (mClass == aibehavior->vclass || aibehavior->vclass == UCrc32::kNull))
            {
                signature = aibehavior->signature;
                break;
            }
        }
        return signature;
    }
    if (mechanic == BEHAVIOR_MECHANIC_EFFECTS && (mDriverClass == DRIVER_HUMAN || IsPlayer()))
        return UCrc32("EffectsPlayer");

    Attrib::Instance instance(0, 0, 0);
    Attrib::StringKey behaviourKey;
    Attrib::Attribute atr = mAttributes.Get(mechanic.GetHash32());
    const Attrib::StringKey* resultptr = static_cast<const Attrib::StringKey*>(atr.mDataPointer);
    if (!resultptr)
        resultptr = static_cast<const Attrib::StringKey*>(atr.GetInternalPointer(0));
    if (resultptr)
    {
        behaviourKey.mString = resultptr->mString;
        behaviourKey.mHash64 = resultptr->mHash64;
        behaviourKey.mHash32 = resultptr->mHash32;
    }
    if (!resultptr)
        return UCrc32::kNull;

    return UCrc32(behaviourKey.GetHash32());
}

// Native0067EED0..0067F0C1. Refresh only interfaces owned by the changed mechanic.
#pragma optimize("s", on)
#pragma inline_depth(1)
void PVehicle::OnBehaviorChange(const UCrc32& mechanic)
{
    PhysicsObject::OnBehaviorChange(mechanic);
    if (mechanic == UCrc32(BEHAVIOR_MECHANIC_AI.GetHash32()))
    {
        mAI = static_cast<ISimable*>(this)->PcQueryInterface<IVehicleAI>();
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_INPUT.GetHash32()))
    {
        mInput = static_cast<ISimable*>(this)->PcQueryInterface<IInput>();
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()))
    {
        mCollisionBody = static_cast<ISimable*>(this)->PcQueryInterface<ICollisionBody>();
        if (mCollisionBody)
            mCollisionBody->SetAnimating(mAnimating);
        mArticulation = static_cast<ISimable*>(this)->PcQueryInterface<IArticulatedVehicle>();
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32()))
    {
        mRenderable = static_cast<ISimable*>(this)->PcQueryInterface<IRenderable>();
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_AUDIO.GetHash32()))
    {
        static_cast<ISimable*>(this)->PcQueryInterface(&mAudible);
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()))
    {
        if (static_cast<ISimable*>(this)->PcQueryInterface(&mSuspension) && mCollisionBody)
        {
            const UMath::Vector3& velocity = GetRigidBody()->GetLinearVelocity();
            const UMath::Vector3& forward = mCollisionBody->GetForwardVector();
            mSuspension->MatchSpeed(PcDotUMathVector3(forward, velocity));
        }
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()))
    {
        static_cast<ISimable*>(this)->PcQueryInterface(&mTranny);
        if (static_cast<ISimable*>(this)->PcQueryInterface(&mEngine))
        {
            mEngine->ChargeNOS(mStartingNOS - mEngine->GetNOSCapacity());
            if (mCollisionBody)
            {
                const UMath::Vector3& velocity = GetRigidBody()->GetLinearVelocity();
                const UMath::Vector3& forward = mCollisionBody->GetForwardVector();
                mEngine->MatchSpeed(PcDotUMathVector3(forward, velocity));
            }
        }
    }
    else if (mechanic == UCrc32(BEHAVIOR_MECHANIC_DAMAGE.GetHash32()))
    {
        static_cast<ISimable*>(this)->PcQueryInterface(&mDamage);
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// Native006857A0..00685808.
#pragma optimize("y", off)
#pragma inline_depth(0)
void PVehicle::SetBehaviorOverride(UCrc32 mechanic, UCrc32 behavior)
{
    Behavior* beh = FindBehavior(mechanic);
    if (!beh || beh->GetSignature() != behavior)
    {
        mBehaviorOverrides[mechanic] = behavior;
        mOverrideDirty = true;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// Native00683500..00683542.
void PVehicle::RemoveBehaviorOverride(UCrc32 mechanic)
{
    UTL::Std::map<UCrc32, UCrc32, _type_ID_PVehicleChangeReq>::iterator iter = mBehaviorOverrides.find(mechanic);
    if (iter != mBehaviorOverrides.end())
    {
        mBehaviorOverrides.erase(iter);
        mOverrideDirty = true;
    }
}

// Native00686410..0068649A; the existing dirty flag is not cleared here.
void PVehicle::SetAnimating(bool animate)
{
    if (animate != mAnimating)
    {
        mBehaviorOverrides.clear();
        mAnimating = animate;
        ReloadBehaviors();
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_AI.GetHash32()), animate);
        if (mCollisionBody)
            mCollisionBody->SetAnimating(mAnimating);
    }
}

// Native006851D0..0068523F.
void PVehicle::Kill()
{
    PhysicsObject::Kill();
    ReleaseBehavior(UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32()));
    ReleaseBehavior(UCrc32(BEHAVIOR_MECHANIC_AUDIO.GetHash32()));
    mResources.Invalidate();
}

// Native006704B0..0067061B; absent body/model fields retain their caller values.
bool PVehicle::SetDynamicData(const EventSequencer::System* system , EventDynamicData* data)
{
    if (IsDirty())
        return false;
    data->fhSimable = reinterpret_cast<unsigned int>(GetInstanceHandle());
    data->fWorldID = GetWorldID();
    const IRigidBody* body = this->GetRigidBody();
    if (body)
    {
        const UMath::Vector3& position = body->GetPosition();
        { const UMath::Vector4 value = {position.x, position.y, position.z, 0.0f}; data->fPosition = value; }
        UMath::Vector3 dir;
        body->GetForwardVector(dir);
        { const UMath::Vector4 value = {dir.x, dir.y, dir.z, 0.0f}; data->fVector = value; }
        const UMath::Vector3& velocity = body->GetLinearVelocity();
        { const UMath::Vector4 value = {velocity.x, velocity.y, velocity.z, 1.0f}; data->fVelocity = value; }
        const UMath::Vector3& angularVelocity = body->GetAngularVelocity();
        { const UMath::Vector4 value = {angularVelocity.x, angularVelocity.y, angularVelocity.z, 1.0f}; data->fAngularVelocity = value; }
    }
    if (mRenderable)
        data->fhModel = reinterpret_cast<unsigned int>(mRenderable->GetModelHandle());
    return true;
}

// Native00676E20..00676FC1; original causality is notified before the impulse.
bool PVehicle::OnExplosion(const UMath::Vector3& normal, const UMath::Vector3& position,
                          float dT, IExplosion* explosion)
{
    const unsigned int targets = explosion->GetTargets();
    if (!(targets & 2u))
        return false;
    if (IsPlayer() && !(targets & 4u))
        return false;
    if (!GetCausality() && explosion->GetCausality())
    {
        ICause* cause = ICause::FindInstance(explosion->GetCausality());
        if (cause)
            cause->OnCausedExplosion(explosion, this);
    }
    IRigidBody* irb = GetRigidBody();
    const float factor = static_cast<float>(800.0f / irb->GetMass());
    const float targetspeed = static_cast<float>((explosion->GetExpansionSpeed()) * factor);
    UMath::Vector3 point_velocity;
    irb->GetPointVelocity(position, point_velocity);
    const float along = ((point_velocity.x) * normal.x +
                               (point_velocity.y) * normal.y) +
                               (point_velocity.z) * normal.z;
    if (along < targetspeed)
    {
        const float deltaspeed = (targetspeed) - along;
        UMath::Vector3 impactvel;
        impactvel.x = static_cast<float>(deltaspeed * normal.x);
        impactvel.y = static_cast<float>(deltaspeed * normal.y);
        impactvel.z = static_cast<float>(deltaspeed * normal.z);
        const float scaleby = (irb->GetMass()) / dT;
        UMath::Vector3 force;
        force.x = static_cast<float>((impactvel.x) * scaleby);
        force.y = static_cast<float>((impactvel.y) * scaleby);
        force.z = static_cast<float>((impactvel.z) * scaleby);
        irb->ResolveForce(force, position);
    }
    if (mSequencer)
    {
        mSequencer->ProcessStimulus(0xAB556D39u, Sim::GetTime(), 0, EventSequencer::QUEUE_ALLOW);
        if (explosion->HasDamage())
            mSequencer->ProcessStimulus(0xFFCD8A63u, Sim::GetTime(), 0, EventSequencer::QUEUE_ALLOW);
    }
    return true;
}

// Native00670700..006707FF; normalized velocity is blended over the first1m/s.
void PVehicle::ComputeHeading(UMath::Vector3* v)
{
    const IRigidBody* rigid_body = GetRigidBody();
    const float speed = rigid_body->GetSpeed();
    UMath::Vector3 forward;
    rigid_body->GetForwardVector(forward);
    UMath::Vector3 velocity = rigid_body->GetLinearVelocity();
    if (speed > 0.01f)
        PcNormalizeUMathVector3Threshold(velocity, velocity);
    float velocity_blend = speed;
    if (!(speed < 1.0f))
        velocity_blend = 1.0f;
    else if (speed < 0.0f)
        velocity_blend = 0.0f;
    const float forward_blend = 1.0f - velocity_blend;
    const float forward_x = (forward.x) * forward_blend;
    forward.y = static_cast<float>((forward.y) * forward_blend);
    forward.z = static_cast<float>((forward.z) * forward_blend);
    forward.x = static_cast<float>(forward_x + (velocity.x) * velocity_blend);
    forward.y = static_cast<float>((forward.y) + (velocity.y) * velocity_blend);
    forward.z = static_cast<float>((forward.z) + (velocity.z) * velocity_blend);
    PcNormalizeUMathVector3Threshold(forward, *v);
}

// Full native inline00686148..00686160, original own OnDisableModeling procedure.
void PVehicle::OnDisableModeling()
{
    IEffects* effects = static_cast<ISimable*>(this)->PcQueryInterface<IEffects>();
    if (effects)
        effects->Purge();
}

// Native006703B0..006704AF. The existing INIS singleton is native009885C8.
void PVehicle::OnTaskFX(float dT)
{
    static_cast<const ISimable*>(this)->GetRigidBody();
    if (!INIS::Exists())
        GlareOn(static_cast<VehicleFX::ID>(7));
    const bool do_brake = mInput && mInput->GetControls().fBrake > 0.0f;
    if (!IsPlayer())
    {
        if (do_brake)
            mBrakeTime += dT;
        else
            mBrakeTime = 0.0f;
        if (mBrakeTime > 0.5f)
            GlareOn(static_cast<VehicleFX::ID>(0x38));
        else
            GlareOff(static_cast<VehicleFX::ID>(0x38));
    }
    else if (do_brake)
        GlareOn(static_cast<VehicleFX::ID>(0x38));
    else
        GlareOff(static_cast<VehicleFX::ID>(0x38));
    if (mTranny && mTranny->IsReversing())
        GlareOn(static_cast<VehicleFX::ID>(0xC0));
    else
        GlareOff(static_cast<VehicleFX::ID>(0xC0));
}

// Native006702D0..006703A4.
void PVehicle::DoStaging(float dT )
{
    if (mPerfectLaunch.Time > 0.0f)
        return;
    mPerfectLaunch.Amount = 0.0f;
    if (!mEngine)
        return;
    IRaceEngine* engine;
    mEngine->PcQueryInterface(&engine);
    if (engine) {
        float range = 0.0f;
        float peak_rpm = engine->GetPerfectLaunchRange(range);
        if (range > 0.0f && peak_rpm > 0.0f)
        {
            const float unroundedDistance = (mEngine->GetRPM()) - peak_rpm;
            const float dist = static_cast<float>(unroundedDistance);
            if (unroundedDistance < range && dist > 0.0f)
                mPerfectLaunch.Amount = static_cast<float>(((dist) / range + 1.0f) * 0.5f);
        }
    }
    return;
}

// Native00680840..0068094B.
void PVehicle::CheckOffWorld()
{
    if (IsBehaviorActive(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())))
    {
        if (static_cast<ISimable*>(this)->GetWPos().GetSurface() == SimSurface::kNull.GetConstCollection())
        {
            if (mSuspension)
            {
                unsigned int invalid_tires = 0;
                for (unsigned int i = 0; i < mSuspension->GetNumWheels(); ++i)
                    if (mSuspension->GetWheelRoadSurface(i).GetConstCollection() == SimSurface::kNull.GetConstCollection())
                        ++invalid_tires;
                mOffWorld = invalid_tires >= 2;
            }
            else
                mOffWorld = true;
        }
        else
            mOffWorld = false;
    }
    else
    {
        float worldHeight = 0.0f;
        WCollisionMgr collision(0, 3);
        mOffWorld = !collision.GetWorldHeightAtPointRigorous(GetPosition(), worldHeight, 0);
    }
}

// Native00686060..006863A4, including both real collision-model state queries.
void PVehicle::OnTaskSimulate(float dT)
{
    if (IsBehaviorActive(UCrc32(BEHAVIOR_MECHANIC_DRAW.GetHash32())) && mRenderable && mRenderable->IsRenderable())
    {
        if (mRenderable->InView())
        {
            mOffScreenTime = 0.0f;
            mOnScreenTime += dT;
        }
        else
        {
            mOffScreenTime += dT;
            mOnScreenTime = 0.0f;
        }
    }
    else
    {
        mOffScreenTime = 0.0f;
        mOnScreenTime = 0.0f;
    }
    CommitBehaviorOverrides();
    if (mCollisionBody)
    {
        const bool changed = mCollisionBody->IsModeling() != mIsModeling;
        mIsModeling = mCollisionBody->IsModeling();
        if (changed && !mIsModeling)
            OnDisableModeling();
    }
    if (static_cast<int>(mPhysicsMode) != 0)
    {
        UpdateLocalVelocities();
        CheckOffWorld();
    }
    if (static_cast<int>(mPhysicsMode) == 1)
    {
        PauseBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()),
                      mCollisionBody->IsSleeping() && IsDestroyed());
        if (mTranny)
        {
            if (!mTranny->IsGearChanging())
                mSpeedometer = mTranny->GetSpeedometer();
        }
        else
            mSpeedometer = mAbsSpeed;
        if (mSuspension)
        {
            const unsigned int num_onground = mSuspension->GetNumWheelsOnGround();
            if (!num_onground && mWheelsOnGround && mDriverClass == DRIVER_HUMAN)
                new EPlayerAirborne(GetInstanceHandle());
            mWheelsOnGround = num_onground;
        }
        if (mSuspension && mWheelsOnGround)
            mTimeInAir = 0.0f;
        else
            mTimeInAir += dT;
        if (IsStaging())
        {
            DoStaging(dT);
            return;
        }
        if (mPerfectLaunch.IsSet() && mTranny)
        {
            if (!mTranny->IsGearChanging())
                mPerfectLaunch.Tick(dT);
            else if (static_cast<int>(mDriverStyle) == 1)
                mPerfectLaunch.Clear();
            if (GetSpeed() > 26.821800231933594f)
                mPerfectLaunch.Clear();
        }
        return;
    }
    mTimeInAir = 0.0f;
    if (static_cast<int>(mPhysicsMode) == 2)
    {
        mWheelsOnGround = mSuspension ? mSuspension->GetNumWheels() : 0;
        mSpeedometer = mAbsSpeed;
    }
    else
    {
        mWheelsOnGround = 0;
        mSpeedometer = 0.0f;
    }
}

// Native00685810..00686054. The dispatch at ISimable+54 supplies the body;
// this placement path then uses its mutating rigid-body interface methods.
bool PVehicle::SetVehicleOnGround(const UMath::Vector3& resetPos, const UMath::Vector3& initialVec)
{
    IRigidBody* rigid_body = GetRigidBody();
    if (!rigid_body || !mCollisionBody)
        return false;

    MJumpCut msg(GetWorldID());
    msg.Send(UCrc32("CameraMessagePort"));
    const UMath::Vector3 dim = rigid_body->GetDimension();
    UMath::Vector3 position = resetPos;
    position.y += dim.y;
    UMath::Matrix4 orientMat = Util_GenerateMatrix(initialVec, 0);
    rigid_body->SetLinearVelocity(UMath::Vector3::kZero);
    rigid_body->SetAngularVelocity(UMath::Vector3::kZero);
    bool success = true;
    float load = mCollisionBody->GetGravity();
    load = static_cast<float>((rigid_body->GetMass()) * load);
    float worldHeight;
    WCollisionMgr collision(0, 3);
    if (!collision.GetWorldHeightAtPointRigorous(position, worldHeight, 0))
    {
        position = resetPos;
        success = false;
    }
    else if (!mSuspension)
    {
        position = resetPos;
        position.y = worldHeight + dim.y;
    }
    else
    {
        WWorldPos wpos(0.025f);
        wpos.SetTolerance(dim.y);
        position.y = worldHeight;
        UMath::Vector4 plane[4];
        UMath::Vector4 axle_center = UMath::Vector4::kZero;
        UMath::Vector4 p4 = {position.x, position.y, position.z, 1.0f};
        for (unsigned int i = 0; i < 4; ++i)
        {
            const UMath::Vector3& wheel_local = mSuspension->GetWheelLocalPos(i);
            UMath::Vector4 res = {wheel_local.x, wheel_local.y, wheel_local.z, 0.0f};
            plane[i] = res;
            axle_center.x = static_cast<float>((plane[i].x) * 0.25f + axle_center.x);
            plane[i].y = 0.0f;
            axle_center.z = static_cast<float>((plane[i].z) * 0.25f + axle_center.z);
            axle_center.w = static_cast<float>((plane[i].w) * 0.25f + axle_center.w);
            PcRotateVector4XYZ(reinterpret_cast<const bVector4*>(&plane[i]),
                              reinterpret_cast<const bMatrix4*>(&orientMat),
                              reinterpret_cast<bVector4*>(&plane[i]));
            plane[i].x = p4.x + plane[i].x;
            plane[i].y = p4.y + plane[i].y;
            plane[i].z = p4.z + plane[i].z;
            plane[i].w = p4.w + plane[i].w;
            wpos.FindClosestFace(reinterpret_cast<const UMath::Vector3&>(plane[i]), true);
            if (wpos.OnValidFace())
            {
                const float compression = mSuspension->GuessCompression(i, load);
                const float ride = static_cast<float>(
                    mSuspension->GetRideHeight(i) - compression);
                plane[i].y = static_cast<float>(
                    ((wpos.HeightAtPoint(
                        reinterpret_cast<const UMath::Vector3&>(plane[i]))) + ride) + dim.y);
            }
            else
                success = false;
        }
        if (!success)
            position = resetPos;
        else
        {
            UMath::Vector4 front = {
                static_cast<float>(((plane[1].x) + plane[0].x) * 0.5f),
                static_cast<float>(((plane[1].y) + plane[0].y) * 0.5f),
                static_cast<float>(((plane[1].z) + plane[0].z) * 0.5f), 0.0f};
            UMath::Vector4 rear = {
                static_cast<float>(((plane[2].x) + plane[3].x) * 0.5f),
                static_cast<float>(((plane[3].y) + plane[2].y) * 0.5f),
                static_cast<float>(((plane[3].z) + plane[2].z) * 0.5f), 0.0f};
            UMath::Vector4 left = {
                static_cast<float>(((plane[2].x) + plane[0].x) * 0.5f),
                static_cast<float>(((plane[2].y) + plane[0].y) * 0.5f),
                static_cast<float>(((plane[2].z) + plane[0].z) * 0.5f), 0.0f};
            UMath::Vector4 right = {
                static_cast<float>(((plane[3].x) + plane[1].x) * 0.5f),
                static_cast<float>(((plane[3].y) + plane[1].y) * 0.5f),
                static_cast<float>(((plane[3].z) + plane[1].z) * 0.5f), 0.0f};
            orientMat.v2.x = front.x - rear.x;
            orientMat.v2.y = front.y - rear.y;
            orientMat.v2.z = front.z - rear.z;
            PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(orientMat.v2),
                                   reinterpret_cast<UMath::Vector3&>(orientMat.v2));
            orientMat.v0.x = right.x - left.x;
            orientMat.v0.y = right.y - left.y;
            orientMat.v0.z = right.z - left.z;
            PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(orientMat.v0),
                                   reinterpret_cast<UMath::Vector3&>(orientMat.v0));
            PcNormalizedCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(orientMat.v2),
                                         reinterpret_cast<const UMath::Vector3&>(orientMat.v0),
                                         reinterpret_cast<UMath::Vector3&>(orientMat.v1));
            PcNormalizedCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(orientMat.v1),
                                         reinterpret_cast<const UMath::Vector3&>(orientMat.v2),
                                         reinterpret_cast<UMath::Vector3&>(orientMat.v0));
            UMath::Vector4 world_axle;
            PcRotateVector4XYZ(reinterpret_cast<const bVector4*>(&axle_center),
                              reinterpret_cast<const bMatrix4*>(&orientMat),
                              reinterpret_cast<bVector4*>(&world_axle));

            // The native x87 path retains three midpoint components in
            // registers; the remaining components are explicitly spilled.
            UMath::Vector4 p0, p1;
            const float p0_x = ((rear.x) + front.x) * 0.5f;
            const float p0_y = ((rear.y) + front.y) * 0.5f;
            p0.z = static_cast<float>(((rear.z) + front.z) * 0.5f);
            const float p1_x = ((right.x) + left.x) * 0.5f;
            p1.y = static_cast<float>(((right.y) + left.y) * 0.5f);
            p1.z = static_cast<float>(((right.z) + left.z) * 0.5f);
            p4.x = static_cast<float>((p1_x + p0_x) * 0.5f);
            position.x = static_cast<float>((p4.x) - world_axle.x);
            position.y = static_cast<float>(((p1.y) + p0_y) * 0.5f - world_axle.y);
            position.z = static_cast<float>(((p1.z) + p0.z) * 0.5f - world_axle.z);
        }
    }
    rigid_body->PlaceObject(orientMat, position);
    UMath::Matrix4 matrix = orientMat;
    { const UMath::Vector4 value = {position.x, position.y, position.z, 1.0f}; matrix.v3 = value; }
    WorldConn::Pkt_Body_Send packet(GetWorldID(), matrix);
    Sim::SendService(UCrc32(0x998C21C0u), &packet);
    IPlayer* player = GetPlayer();
    if (player)
        if (IOnlinePlayer* online = player->PcQueryInterface<IOnlinePlayer>())
            online->Reposition();
    if (mArticulation && !mArticulation->Pose())
        success = false;
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_ENGINE.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_AI.GetHash32()));
    ResetBehavior(UCrc32(BEHAVIOR_MECHANIC_RESET.GetHash32()));
    SetSpeed(0.0f);
    mOffWorld = !success;
    AITarget::Track(this);
    return success;
}


void PVehicle::UpdateLocalVelocities()
{
    IRigidBody* rigidbody = GetRigidBody();
    if (rigidbody && mCollisionBody)
    {
        mLocalVel = rigidbody->GetLinearVelocity();
        rigidbody->ConvertWorldToLocal(mLocalVel,false);
        float a = mLocalVel.z;
        if (a < 0.0f) a = -a;
        mSlipAngle = VU0_Atan2(mLocalVel.x,a);
        mSpeed = rigidbody->GetSpeed();
        const UMath::Vector3& linearVelocity = rigidbody->GetLinearVelocity();
        const UMath::Vector3& forward = mCollisionBody->GetForwardVector();
        float result = (forward.z * linearVelocity.z + forward.y * linearVelocity.y)
            + forward.x * linearVelocity.x;
        if (result < 0.0f) mSpeed = -mSpeed;
        a = mSpeed;
        if (a < 0.0f) a = -a;
        mAbsSpeed = a;
    }
    else
    {
        mLocalVel.x = 0.0f;
        mLocalVel.y = 0.0f;
        mLocalVel.z = 0.0f;
        mSlipAngle = 0.0f;
        mSpeed = 0.0f;
        mAbsSpeed = 0.0f;
    }
}


void PVehicle::Reset()
{
    PhysicsObject::Reset();
    mTimeInAir = 0.0f;
    mWheelsOnGround = 0;
    mBrakeTime = 0.0f;
}


#pragma optimize("s", on)
#pragma inline_depth(1)
bool PVehicle::OnTask(HSIMTASK htask,float dT)
{
    if (htask == mTaskFX)
    {
        OnTaskFX(dT);
        return true;
    }
    return PhysicsObject::OnTask(htask,dT);
}
#pragma inline_depth()
#pragma optimize("", on)


const Physics::Tunings* PVehicle::GetTunings() const
{
    if (GetDriverClass() != static_cast<DriverClass>(0)) return 0;
    if (Tweak_UseTweakerTunings)
    {
        static Physics::Tunings tunings;
        tunings.Default();
        tunings.Value[Physics::Tunings::AERODYNAMICS] = Tweak_TuningAero;
        return &tunings;
    }
    return mCustomization ? mCustomization->GetTunings() : 0;
}


void PVehicle::SetTunings(const Physics::Tunings& tunings)
{
    if (mCustomization)
        for (unsigned int i = 0; i < Physics::Tunings::MAX_TUNINGS; ++i)
            const_cast<FECustomizationRecord*>(mCustomization)->SetTuning(
                static_cast<Physics::Tunings::Path>(i),tunings.Value[i]);
}


void PVehicle::SetSpeed(float speed)
{
    mSpeed = speed;
    mPerfectLaunch.Time = 0.0f;
    mPerfectLaunch.Amount = 0.0f;
    if (mCollisionBody)
    {
        const UMath::Vector3& forward = mCollisionBody->GetForwardVector();
        UMath::Vector3 vel;
        vel.x = speed * forward.x;
        vel.y = speed * forward.y;
        vel.z = speed * forward.z;
        GetRigidBody()->SetLinearVelocity(vel);
        if (mSuspension) mSuspension->MatchSpeed(speed);
        if (mEngine) mEngine->MatchSpeed(speed);
        UpdateLocalVelocities();
        if (mArticulation && mArticulation->GetTrailer())
            mArticulation->GetTrailer()->SetSpeed(speed);
    }
}


const Attrib::Gen::pvehicle& PVehicle::GetVehicleAttributes() const { return mAttributes; }


const UMath::Vector3& PVehicle::GetLocalVelocity() const { return mLocalVel; }


const UMath::Vector3& PVehicle::GetPosition() const { return PhysicsObject::GetPosition(); }


ISimable* PVehicle::GetSimable() { return this; }


const ISimable* PVehicle::GetSimable() const { return this; }


void PVehicle::SetStaging(bool staging)
{
    if (staging != mStaging)
    {
        mStaging = staging;
        if (staging) SetSpeed(0.0f);
    }
}


float PVehicle::GetPerfectLaunch() const
{
    if (!IsStaging() && mPerfectLaunch.Time > 0.0f) return mPerfectLaunch.Amount;
    return 0.0f;
}


void PVehicle::Launch()
{
    if (mEngine && !(mPerfectLaunch.Time > 0.0f))
    {
        if (mDriverClass == static_cast<DriverClass>(0))
        {
            if (mPerfectLaunch.Amount > 0.0f)
            {
                mPerfectLaunch.Time = 4.5f;
                new EPerfectLaunch(GetInstanceHandle(), mPerfectLaunch.Amount);
            }
        }
        else
        {
            mPerfectLaunch.Time = 0.0f;
            mPerfectLaunch.Amount = 0.0f;
        }
    }
}


void PVehicle::SetDriverStyle(DriverStyle style)
{
    if (mDriverStyle != style)
    {
        mDriverStyle = style;
        ReloadBehaviors();
        if (mDriverStyle == static_cast<DriverStyle>(0) && mEngine)
            mEngine->MatchSpeed(mLocalVel.z);
    }
}


VehicleParams::VehicleParams(IVehicleCache* cache, DriverClass driver, unsigned int type, const UMath::Vector3& vector, const UMath::Vector3& position, unsigned int flags, const FECustomizationRecord* customizationRecord, const Physics::Info::Performance* performance)
    : Sim::Param(TypeName(),UCrc32(0xA6B47FACu),this),
      carClass(driver),carType(type),initialVec(vector),initialPos(position),
      customization(customizationRecord),VehicleCache(cache),matched(performance),Flags(flags)
{
}
