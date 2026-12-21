#include "../../../libs/support/utility/UMath.h"
#include "../AISpawnManager.hpp"

#include "../../Sim/SimActivity.h"
#include "../../Sim/SimTypes.h"
#include "../../interfaces/simactivities/ICopMgr.h"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../Sim/Simulation.h"
#include "../../Math/SimRandom.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../speech/SoundAI.h"
#include <cmath>
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Debug/Debugable.h"
#include "../../Input/ActionQueue.h"
#include "../../Generated/Messages/MSetCopsEnabled.h"
#include "../../Generated/Messages/MForcePursuitStart.h"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/support/utility/UStandard.h"
class MSetCopAutoSpawnMode; class AttributeSet;
class MBreakerStopCops;
struct _type_AICopManagerSpawnRequests; struct _type_AICopManagerPursuits;
struct _type_AICopManagerRoadBlocks;
// Original named members; PC base and container geometry is retained.
class AICopManager : public Sim::Activity, public AISpawnManager, public ICopMgr,
                     public IVehicleCache
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
{
    // Keep the debug subobject after the last registered interface.
    struct CopManagerDebug : Debugable {} mDebug;
#else
    , public Debugable {
#endif
    friend struct CopManagerBindings;
public:
    const char* PcGetVehicleCacheName() const ;
    AICopManager(Sim::Param); virtual ~AICopManager();
    static Sim::IActivity* Construct(Sim::Param);
    virtual bool OnTask(HSIMTASK,float);
    virtual eVehicleCacheResult OnQueryVehicleCache(const IVehicle*,const IVehicleCache*) const;
    virtual void OnRemovedVehicleCache(IVehicle*);
    virtual void PursuitIsEvaded(IPursuit*);
    void PcResetAllPursuitBustedTimers() ;
    virtual bool IsCopRequestPending();
    virtual bool IsCopSpawnPending() const;
    virtual bool CanPursueRacers();
    virtual bool IsPlayerPursuitActive();
    virtual void LockoutCops(bool);
    virtual void NoNewPursuitsOrCops();
    virtual bool PlayerPursuitHasCop() const;
    virtual void OnDebugDraw();
    virtual void SpawnCop(UMath::Vector3&,UMath::Vector3&,const char*,bool,bool);
    virtual void PursueAtHeatLevel(int);
    float GetCopLockoutTime() const ;
protected:
    virtual void OnAttached(IAttachable*);
    virtual void OnDetached(IAttachable*);
private:
    virtual void ResetCopsForRestart(bool);
    // PC independently exposes this named operation as a virtual dispatch.
    // The native ICopMgr declaration now includes this actual PC entry.
    virtual bool VehicleSpawningEnabled(bool);
    struct SpawnCopRequest {
        SpawnCopRequest(const UMath::Vector3&,const UMath::Vector3&,const char*,bool,bool);
        UMath::Vector3 InitialPos;
        UMath::Vector3 InitialVec;
        char VehicleName[32];
        bool InPursuit;
        bool InRoadBlock;
    };
    struct BreakerZone {
        BreakerZone(const UMath::Vector3&,float,float);
        UMath::Vector3 position; float endtime; float radius;
    };
    typedef UTL::Std::list<SpawnCopRequest,_type_AICopManagerSpawnRequests> SpawnList;
    typedef UTL::Std::list<BreakerZone,_type_list> BreakerList;
    typedef UTL::Std::list<IPursuit*,_type_AICopManagerPursuits> Pursuits;
    typedef UTL::Std::list<IRoadBlock*,_type_AICopManagerRoadBlocks> RoadBlocks;
    bool TrySpawnCop(const SpawnCopRequest&);
    bool IsPendingSupportVehicle(IVehicle*) const;
    IVehicle* GetAvailableCopVehicleByClass(UCrc32,bool);
    void SpawnVehicleBehindTarget(IPursuit*,IVehicle*);
    bool SpawnCopCarNow(IPursuit*);
    bool SpawnPursuitCar(IPursuit* ipursuit);
    IVehicle* GetActiveCopVehicleFromOutOfView(UCrc32 vehicleClass);
    void RemoveActiveCopVehicle(IVehicle*);
    void MessageSetAutoSpawnMode(const MSetCopAutoSpawnMode&);
    void MessageSetCopsEnabled(const MSetCopsEnabled&);
    void MessageForcePursuitStart(const MForcePursuitStart&);
    IPursuit* GetPursuitActivity(ISimable* simable);
    void MessageBreakerStopCops(const MBreakerStopCops& message);
    bool SpawnPatrolCar();
    void UpdateSpawnRequests();
    void ApplyBreakerZones();
    void UpdatePatrols();
    void UpdatePursuits();
    void UpdateRoadBlocks();
    void UpdateDebug();
    IVehicle* GetAvailableCopVehicleByName(const char* name);
    bool GetSpawnPositionAheadOfTarget(IPursuit* pursuit,UMath::Vector3& position,UMath::Vector3& direction,float distance);
    bool SpawnPursuitIVehicle(IPursuit* pursuit,IVehicle* vehicle);
    bool SpawnPursuitHelicopter(IPursuit* pursuit);
    bool CreateRoadBlock(IPursuit* pursuit,int type,IVehicle* vehicle,IVehicle::List* vehicles);
    bool GetHeavySupportVehicles(GroundSupportRequest* request);
    bool StartHeavySupport(IPursuit* pursuit,GroundSupportRequest* request);
    bool GetLeaderSupportVehicles(GroundSupportRequest* request);
    bool StartLeaderSupport(IPursuit* pursuit,GroundSupportRequest* request);
    void UpdateSupportCops(IPursuit* pursuit);
    void CommitPursuitDetails(IPursuit* pursuit);
    void UpdateCopPriorities(int count);




    SpawnList mSpawnRequests;
    BreakerList mBreakerZones;
    HSIMTASK mSimulateTask;
    int mMaxCopCars,mMaxCopHelicopters,mPlatformBudgetCopCars,mMaxPatrolCopCars;
    int mNumActiveCopCars,mMaxActiveCopCars,mNumActiveCopHelicopters,mMaxActiveCopHelicopters;
    int mPursuitsInARow,mTotalCopsDestroyed;
    float mLockoutTimer,mHeavySupportDelayTimer;
    bool mNoNewPursuitsOrCops;
    int mNumCopsForLatchedRoadblockReq;
    IPursuit* mIPursuitWithLatchedRoadblockReq;
    IVehicle* mPursuitRequestVehicle;
    IVehicle::List mIVehicleList;
    Pursuits mIPursuitList;
    RoadBlocks mRoadBlockList;
    static int mCopCarNow;
    static float mCopMinSpawnDist,mCopMaxSpawnDist;
    ActionQueue* mActionQ;
    Sim::IActivity* mSpeech;
    AttributeSet* mAttributes;
    Hermes::HHANDLER mMessSpawnCop,mMessSetAutoSpawn,mMessSetCopsEnabled,mMessBreakerStopCops,mMessForcePursuitStart;
};
#pragma bss_seg(".bss$114")
int ICopMgr::mDisableCops;
#pragma bss_seg()
float AICopManager::mCopMinSpawnDist=150.0f;
float AICopManager::mCopMaxSpawnDist=400.0f;
AICopManager* TheOneCopManager=0;

#include "../../generated/messages/MSetCopAutoSpawnMode.h"
#include "../../generated/messages/MBreakerStopCops.h"
extern int SkipFE,SkipFEMaxCops,SkipFEHelicopter,SkipFEDisableCops;

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(AICopManager)==0x15C,"Native AICopManager layout");
#endif

AICopManager::AICopManager(Sim::Param params )
    : Sim::Activity(2),AISpawnManager(mCopMinSpawnDist,mCopMaxSpawnDist),
      ICopMgr(this),IVehicleCache(this),mMaxCopCars(8),mMaxCopHelicopters(1),
      mPlatformBudgetCopCars(8),mMaxPatrolCopCars(2),mNumActiveCopCars(0),
      mMaxActiveCopCars(8),mNumActiveCopHelicopters(0),mMaxActiveCopHelicopters(1),
      mPursuitsInARow(0),mTotalCopsDestroyed(0),mLockoutTimer(60.0f),
      mHeavySupportDelayTimer(0.0f),mNoNewPursuitsOrCops(false),
      mNumCopsForLatchedRoadblockReq(0),mIPursuitWithLatchedRoadblockReq(0),
      mPursuitRequestVehicle(0),mSpeech(0)
{
    mSpeech=Sim::IActivity::CreateInstance(UCrc32("SoundAI"),Sim::Param());
    if(mSpeech) Attach(mSpeech);
    mMessSetAutoSpawn=Hermes::Handler::PcCreateMember(
        this,&AICopManager::MessageSetAutoSpawnMode,UCrc32("AICopManager"),0);
    mMessSetCopsEnabled=Hermes::Handler::PcCreateMember(
        this,&AICopManager::MessageSetCopsEnabled,UCrc32("AICopManager"),0);
    mMessBreakerStopCops=Hermes::Handler::PcCreateMember(
        this,&AICopManager::MessageBreakerStopCops,UCrc32("AICopManager"),0);
    mMessForcePursuitStart=Hermes::Handler::PcCreateMember(
        this,&AICopManager::MessageForcePursuitStart,UCrc32("AICopManager"),0);
    // The native constructor makes no store to mMessSpawnCop.
    mIVehicleList.clear();
    mIPursuitList.clear();
    mIVehicleList.reserve(20);
    mSimulateTask=AddTask(UCrc32("AICopManager"),0.5f,0.0f,Sim::TASK_FRAME_FIXED);
    Sim::ProfileTask(mSimulateTask,"AICopManager");
    if(mPlatformBudgetCopCars<mMaxCopCars) mMaxCopCars=mPlatformBudgetCopCars;
    if(SkipFEMaxCops>0 || SkipFEHelicopter>0) {
        mMaxActiveCopCars=SkipFEMaxCops<mMaxCopCars?SkipFEMaxCops:mMaxCopCars;
        mMaxActiveCopHelicopters=SkipFEHelicopter<mMaxCopHelicopters?SkipFEHelicopter:mMaxCopHelicopters;
    }
    ICopMgr::mDisableCops=SkipFE && SkipFEDisableCops ? 1 : 0;
    mActionQ=new ActionQueue(0,0x98C7A2F5u,"AICopManager",false);
    mAttributes=0;
    TheOneCopManager=this;
}

Sim::IActivity* AICopManager::Construct(Sim::Param params)
{
    return new AICopManager(params);
}

Sim::IActivity::Prototype _AICopManager(UCrc32("AICopManager"),&AICopManager::Construct);



void AICopManager::MessageSetAutoSpawnMode(const MSetCopAutoSpawnMode& message )
{
    
}


void AICopManager::MessageSetCopsEnabled(const MSetCopsEnabled& message)
{
    ICopMgr::mDisableCops=message.GetCopsEnabled()==false;
}


void AICopManager::MessageForcePursuitStart(const MForcePursuitStart& message)
{
    PursueAtHeatLevel(message.GetMinHeatLevel());
}


void AICopManager::UpdateDebug()
{
    while (!mActionQ->IsEmpty()) { (void)mActionQ->GetAction(); mActionQ->PopAction(); }
}


void AICopManager::NoNewPursuitsOrCops()
{
    mNoNewPursuitsOrCops=true;
}


void AICopManager::OnDebugDraw()
{
    
}


bool AICopManager::VehicleSpawningEnabled(bool isdespawn)
{
    if (mNoNewPursuitsOrCops && !isdespawn) return false;
    if (mLockoutTimer>0.0f) return false;
    if (ICopMgr::mDisableCops) return false;
    if (INIS::Exists() && (!isdespawn || !INIS::Get()->IsWorldMomement())) return false;
    return true;
}


bool AICopManager::IsCopSpawnPending() const
{
    return mSpawnRequests.size()!=0;
}


bool AICopManager::IsCopRequestPending()
{
    if (!VehicleSpawningEnabled(false)) return false;
    if (!mSpawnRequests.empty()) return true;
    if (mIPursuitWithLatchedRoadblockReq) return true;
    for (Pursuits::const_iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it) {
        IPursuit* pursuit=*it;
        if (!pursuit->ShouldEnd()) {
            if (mNumActiveCopCars<mMaxActiveCopCars && pursuit->CopRequest()) return true;
            if (pursuit->PendingRoadBlockRequest()) return true;
        }
    }
    return false;
}


bool AICopManager::IsPlayerPursuitActive()
{
    for (Pursuits::const_iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it)
        if ((*it)->IsPlayerPursuit()) return true;
    return false;
}


bool AICopManager::PlayerPursuitHasCop() const
{
    for (Pursuits::const_iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it)
    {
        IPursuit* pursuit=*it;
        if (pursuit->IsPlayerPursuit() && pursuit->ContingentHasActiveCops()) return true;
    }
    return false;
}


void AICopManager::UpdateSpawnRequests()
{
    for (SpawnList::iterator it=mSpawnRequests.begin();it!=mSpawnRequests.end();) {
        if (TrySpawnCop(*it)) { SpawnList::iterator removed=it++; mSpawnRequests.erase(removed); }
        else ++it;
    }
}


bool AICopManager::OnTask(HSIMTASK htask,float dT)
{
    mLockoutTimer-=dT;
    if (htask==mSimulateTask) {
        UpdateDebug();
        mPursuitRequestVehicle=0;
        ApplyBreakerZones(); UpdatePatrols(); UpdatePursuits(); UpdateRoadBlocks(); UpdateSpawnRequests();
        mHeavySupportDelayTimer-=dT;
    }
    return true;
}


void AICopManager::SpawnCop(UMath::Vector3& InitialPos,UMath::Vector3& InitialVec,const char* VehicleName,bool InPursuit,bool RoadBlock)
{
    mSpawnRequests.push_back(SpawnCopRequest(InitialPos,InitialVec,VehicleName,InPursuit,RoadBlock));
}


AICopManager::SpawnCopRequest::SpawnCopRequest(const UMath::Vector3& pos,const UMath::Vector3& direction,const char* name,bool pursuit,bool roadblock)
    : InitialPos(pos),InitialVec(direction),InPursuit(pursuit),InRoadBlock(roadblock)
{ bStrCpy(VehicleName,name); }

// Original CPP-local declarations, FDR0 00707D38..00707D50. The
// original arrays are independently bound data dependencies, not new bodies.
enum RBElementType { kNone=0,kCar=1,kBarrier=2,kSpikeStrip=3 };
struct RoadblockElement {
    RoadblockElement(RBElementType,float,float,float);
    enum StoredState { PreserveFields };
    RoadblockElement(StoredState,RBElementType elementType,float offsetX,float offsetZ,float angle)
        : mElementType(elementType),mOffsetX(offsetX),mOffsetZ(offsetZ),mAngle(angle) {}
    RBElementType mElementType;
    float mOffsetX,mOffsetZ,mAngle;
};
struct RoadblockSetup {
    float mMinimumWidthRequired;
    int mRequiredVehicles;
    RoadblockElement mContents[6];
};
// Exact native DATA arrays; PS2 FDR0 007DD890/007DD89C.
static_assert(sizeof(RoadblockElement)==16 && sizeof(RoadblockSetup)==104,"Native roadblock record geometry");
static_assert(offsetof(RoadblockSetup,mContents)==8,"Native roadblock element array");
RoadblockSetup RoadblockCandidateList[16]={
    {8.0f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-3.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),2.0f,-0.3499999940395355224609375f,0.2700000107288360595703125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {12.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-5.19999980926513671875f,-2.0f,0.875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,-2.0f,0.119999997317790985107421875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.5f,-1.0f,0.87000000476837158203125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-2.900000095367431640625f,0.20000000298023223876953125f,0.4799999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {5.5f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-2.0f,0.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),2.0f,5.0f,0.4799999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),1.5f,1.7000000476837158203125f,0.61000001430511474609375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {6.5f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-2.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),3.0f,4.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),1.5f,1.7000000476837158203125f,0.61000001430511474609375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {8.5f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-0.89999997615814208984375f,0.0f,0.7200000286102294921875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,0.0f,0.319999992847442626953125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-4.80000019073486328125f,-0.800000011920928955078125f,0.540000021457672119140625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {15.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-5.0f,0.0f,0.709999978542327880859375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),1.0f,0.0f,0.2899999916553497314453125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.0f,6.0f,0.23999999463558197021484375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),8.0f,2.0f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.099999904632568359375f,-1.39999997615814208984375f,0.569999992847442626953125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),6.099999904632568359375f,-1.39999997615814208984375f,0.430000007152557373046875f),
    }},
    {13.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.0f,1.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-0.89999997615814208984375f,-4.19999980926513671875f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.0f,-4.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-3.2999999523162841796875f,-2.2000000476837158203125f,0.4000000059604644775390625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-5.0f,-4.0f,0.4600000083446502685546875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {11.3999996185302734375f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.400000095367431640625f,-1.2000000476837158203125f,0.64999997615814208984375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,2.400000095367431640625f,0.23999999463558197021484375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.400000095367431640625f,-1.2000000476837158203125f,0.3499999940395355224609375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),0.0f,-2.7000000476837158203125f,0.4900000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),2.099999904632568359375f,0.0f,0.3499999940395355224609375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-2.099999904632568359375f,0.0f,0.64999997615814208984375f),
    }},
    {12.1000003814697265625f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.5f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),1.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,4.5f,0.7200000286102294921875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.30000019073486328125f,-1.2000000476837158203125f,0.4799999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.900000095367431640625f,0.300000011920928955078125f,0.039999999105930328369140625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {10.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.5f,0.0f,0.2700000107288360595703125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-0.300000011920928955078125f,-4.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.19999980926513671875f,-4.0f,0.23999999463558197021484375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,0.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-4.900000095367431640625f,-5.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-4.19999980926513671875f,-3.2999999523162841796875f,0.5299999713897705078125f),
    }},
    {14.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.5f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),1.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,5.400000095367431640625f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.30000019073486328125f,5.400000095367431640625f,0.2199999988079071044921875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-2.0f,2.2000000476837158203125f,0.37000000476837158203125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),5.400000095367431640625f,-0.20000000298023223876953125f,0.5299999713897705078125f),
    }},
    {12.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.30000019073486328125f,0.0f,0.7400000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-5.0f,4.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.20000000298023223876953125f,4.0f,0.2700000107288360595703125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-0.699999988079071044921875f,-1.0f,0.3549999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),0.699999988079071044921875f,-1.0f,0.6349999904632568359375f),
    }},
    {22.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-9.0f,0.0f,0.7400000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-3.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),3.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),9.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),0.0f,-3.0f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {15.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-5.900000095367431640625f,0.0f,0.7400000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.900000095367431640625f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),3.0f,-2.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {28.0f,5,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-12.0f,0.0f,0.7400000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-6.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),6.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),12.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-3.0f,-3.400000095367431640625f,0.5f),
    }},
    {0.0f,0,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
};

RoadblockSetup SPIKES_RoadblockCandidateList[10]={
    {8.0f,1,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-3.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),2.0f,-0.3499999940395355224609375f,0.519999980926513671875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {15.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-5.0f,0.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),1.0f,0.0f,0.2899999916553497314453125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.0f,6.0f,0.23999999463558197021484375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),8.0f,2.0f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.099999904632568359375f,-1.39999997615814208984375f,0.569999992847442626953125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),6.099999904632568359375f,-1.39999997615814208984375f,0.430000007152557373046875f),
    }},
    {15.0f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.0f,1.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-0.89999997615814208984375f,-4.19999980926513671875f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),5.0f,-4.0f,0.519999980926513671875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-3.2999999523162841796875f,-2.2000000476837158203125f,0.4000000059604644775390625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-5.0f,-4.0f,0.4600000083446502685546875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {14.1000003814697265625f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-4.80000019073486328125f,0.0f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),1.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,4.5f,0.7200000286102294921875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.30000019073486328125f,-1.2000000476837158203125f,0.4799999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),4.900000095367431640625f,0.300000011920928955078125f,0.039999999105930328369140625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {12.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-4.0f,0.0f,0.2700000107288360595703125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-0.300000011920928955078125f,-4.400000095367431640625f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.80000019073486328125f,-4.0f,0.23999999463558197021484375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,0.0f,0.2599999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-4.900000095367431640625f,-5.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-4.19999980926513671875f,-3.2999999523162841796875f,0.5299999713897705078125f),
    }},
    {13.0f,3,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-4.0f,0.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-5.0f,4.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.20000000298023223876953125f,4.0f,0.2700000107288360595703125f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),4.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),-0.699999988079071044921875f,-1.0f,0.3549999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),0.699999988079071044921875f,-1.0f,0.6349999904632568359375f),
    }},
    {21.0f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-9.0f,0.0f,0.4799999892711639404296875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-3.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),3.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),9.0f,0.0f,0.519999980926513671875f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),0.0f,-3.0f,0.5f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {15.0f,2,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-5.19999980926513671875f,0.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),0.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.900000095367431640625f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(2),3.0f,-2.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {28.0f,4,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-12.0f,0.0f,0.7400000095367431640625f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),-6.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(3),-1.0f,0.0f,0.5099999904632568359375f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),5.0f,0.0f,0.75f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(1),11.0f,0.0f,0.25f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
    {0.0f,0,{
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
        RoadblockElement(RoadblockElement::PreserveFields,static_cast<RBElementType>(0),0.0f,0.0f,0.0f),
    }},
};

// PC 004063D0. The positive-width test uses the unrounded difference;
// the closest-candidate comparison uses its observed float store.
RoadblockSetup* PickRoadblockSetup(float widthToCover,int numCarsAvailable,bool bSpikeStrips)
{
    RoadblockSetup* best=0;
    float bestScore=340282346638528859811704183484516925440.0f;
    RoadblockSetup* rbs=bSpikeStrips?SPIKES_RoadblockCandidateList:RoadblockCandidateList;
    while(rbs->mMinimumWidthRequired>0.1f) {
        const float scoreWide=static_cast<float>(widthToCover)-rbs->mMinimumWidthRequired;
        float score=static_cast<float>(scoreWide);
        if(scoreWide>0.0f && numCarsAvailable>=rbs->mRequiredVehicles && score<bestScore) {
            best=rbs;
            bestScore=score;
        }
        ++rbs;
    }
    return best;
}

// Original qualified ELF objects, bound by independent named caller references.
namespace VehicleClass { extern const UCrc32 CAR; extern const UCrc32 CHOPPER; }
extern "C" float rsqrt(float);

// PC 004062B0; incoming original IVehicleCache receiver is full this+0x5C.
void AICopManager::OnRemovedVehicleCache(IVehicle* ivehicle)
{
    if(ivehicle->IsActive()) {
        if(ivehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue())
            --mNumActiveCopHelicopters;
        else --mNumActiveCopCars;
    }
}

// PC 00406450. Cache and support callbacks retain their original ordering.
void AICopManager::RemoveActiveCopVehicle(IVehicle* ivehicle)
{
    IVehicleAI* ivehicleAI=ivehicle->GetAIVehiclePtr();
    IPursuit* pursuit=ivehicleAI->GetPursuit();
    if(pursuit) pursuit->RemoveVehicle(ivehicle);
    else if(ivehicle->GetAIVehiclePtr()->GetRoadBlock())
        ivehicle->GetAIVehiclePtr()->GetRoadBlock()->RemoveVehicle(ivehicle);
    const bool isChopper=ivehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue();
    ivehicleAI->UnSpawn();
    if(isChopper) --mNumActiveCopHelicopters;
    else --mNumActiveCopCars;
}

// Select an available patrol car and place it behind the current target.
bool AICopManager::SpawnCopCarNow(IPursuit* ipursuit)
{
    IVehicle* availableCopCar=GetAvailableCopVehicleByClass(VehicleClass::CAR,false);
    if(!availableCopCar) return false;
    SpawnVehicleBehindTarget(ipursuit,availableCopCar);
    return true;
}

// PC 00410D90. The existing original Comparator owns private COM identity access.
eVehicleCacheResult AICopManager::OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking) const
{
    if (!IsAttached(removethis)) {
        return VCR_DONTCARE;
    } else {
        if(removethis->IsActive() || removethis->IsLoading()
           || IsPendingSupportVehicle(const_cast<IVehicle*>(removethis)))
        {
            if(UTL::COM::Comparator(ITrafficMgr::Get())(whosasking)) return VCR_WANT;
            return whosasking==static_cast<const IVehicleCache*>(this)?VCR_WANT:VCR_DONTCARE;
        }
        return VCR_DONTCARE;
    }
}

// PC 00406340; original public random inline boundaries, no private access.
UMath::Vector3 rand_point_in_circle()
{
    const float rf=Sim::GetRandom()._SimRandom_FloatRange(6.2831854820251465f);
    const float temp=Sim::GetRandom()._SimRandom_Float();
    const long double radiusWide=rsqrt(temp);
    const long double angleWide=static_cast<long double>(rf)*1.0f;
    UMath::Vector3 r;
    r.x=static_cast<float>(std::sin(angleWide)*radiusWide);
    r.y=0.0f;
    r.z=static_cast<float>(std::cos(angleWide)*radiusWide);
    return r;
}

// Reject a spawn position that overlaps a simulated vehicle.
bool DoesSpotOverlapCar(const UMath::Vector3& checkPos,float radius)
{
    for(IVehicle** iter=IVehicle::GetList(VEHICLE_ALL).begin();
        iter!=IVehicle::GetList(VEHICLE_ALL).end();++iter) {
        IVehicle* ivehicle=*iter;
        if(ivehicle->GetPhysicsMode()!=static_cast<PhysicsMode>(1)) continue;
        ISimable* isimable=ivehicle->GetSimable();
        if(isimable && isimable->GetRigidBody()) {
            const float vradius=static_cast<float>((static_cast<float>(isimable->GetRigidBody()->GetRadius())+radius)+2.0f);
            const UMath::Vector3& p1=isimable->GetRigidBody()->GetPosition();
            const float deltaX=static_cast<float>(checkPos.x)-p1.x;
            const float deltaY=static_cast<float>(checkPos.y)-p1.y;
            const float deltaZ=static_cast<float>(checkPos.z)-p1.z;
            if(static_cast<float>(vradius)*vradius>(deltaX*deltaX+deltaY*deltaY)+deltaZ*deltaZ)
                return true;
        }
    }
    return false;
}

// PC 00411410; native PC includes the generated pursuit tuning path.
void AICopManager::LockoutCops(bool lockout)
{
    if (lockout == true) {
        mLockoutTimer=60.0f;
        if (mSpeech &&
            ((GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming) ||
             (GRaceDatabase::Exists() && !GRaceDatabase::Get().GetStartupRace()))) {
            Attrib::Gen::pursuitlevels pursuitSpecs(SoundAI::Get()->GetPursuitSpecs());
            if(pursuitSpecs.mCollection) mLockoutTimer=pursuitSpecs.TimeInactiveFor911();
        }
    } else {
        mLockoutTimer=0.0f;
        mNoNewPursuitsOrCops=false;
    }
}

// Full original lifecycle; automatic list/interface cleanup follows this body.
AICopManager::~AICopManager()
{
    if(mMessSpawnCop) Hermes::Handler::Destroy(mMessSpawnCop);
    if(mMessSetAutoSpawn) Hermes::Handler::Destroy(mMessSetAutoSpawn);
    if(mMessSetCopsEnabled) Hermes::Handler::Destroy(mMessSetCopsEnabled);
    if(mMessBreakerStopCops) Hermes::Handler::Destroy(mMessBreakerStopCops);
    if(mMessForcePursuitStart) Hermes::Handler::Destroy(mMessForcePursuitStart);
    RemoveTask(mSimulateTask);
    if(mActionQ)
    {
        delete mActionQ;
        mActionQ=0;
    }
    if(mSpeech) mSpeech->Release();
}

bool AICopManager::IsPendingSupportVehicle(IVehicle* vehicle) const
{
    IPursuitAI* pursuit=vehicle->PcQueryInterface<IPursuitAI>();
    if (!pursuit) return false;
    return static_cast<bool>(pursuit->GetSupportGoal().GetValue()!=0);
}

#include "../AITarget.h"
#include "../../generated/messages/MBreakerStopCops.h"

void AICopManager::OnAttached(IAttachable* other)
{
    IVehicle* vehicle;
    other->PcQueryInterface(&vehicle);
    if(vehicle) {
        mIVehicleList.push_back(vehicle);
        if(mSpeech) mSpeech->Attach(vehicle);
        return;
    }
    IPursuit* pursuit;
    other->PcQueryInterface(&pursuit);
    if(pursuit) {
        mIPursuitList.push_back(pursuit);
        return;
    }
    IRoadBlock* roadBlock;
    other->PcQueryInterface(&roadBlock);
    if(roadBlock) mRoadBlockList.push_back(roadBlock);
}

IPursuit* AICopManager::GetPursuitActivity(ISimable* simable)
{
    for(Pursuits::iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it) {
        IPursuit* pursuit=*it;
        AITarget* target=pursuit->GetTarget();
        if(target && PcCompareCOMIdentity(target->GetSimable(),simable)) return pursuit;
    }
    Sim::IActivity* activity=Sim::IActivity::CreateInstance(UCrc32("AIPursuit"),Sim::Param());
    IPursuit* pursuit;
    activity->PcQueryInterface(&pursuit);
    Attach(pursuit);
    IAttachable* attachable;
    simable->PcQueryInterface(&attachable);
    if(attachable) attachable->Attach(activity);
    return pursuit;
}

void AICopManager::MessageBreakerStopCops(const MBreakerStopCops& message)
{
    const float radius=message.GetRadius();
    const float duration=message.GetDuration();
    const UMath::Vector3 position=message.GetInitialPos();
    const BreakerZone zone(position,duration,radius);
    mBreakerZones.push_back(zone);
}

bool AICopManager::SpawnPatrolCar()
{
    IVehicle* vehicle=GetAvailableCopVehicleByClass(VehicleClass::CAR,true);
    if(vehicle) {
        short segment=0;
        char lane=0;
        float time=0.0f;
        if(GetSpawnLocation(segment,lane,time)) {
            IVehicleAI* ai=vehicle->GetAIVehiclePtr();
            IPursuitAI* pursuit;
            ai->PcQueryInterface<IPursuitAI>(&pursuit);
            if(pursuit) {
                vehicle->Activate();
                ai->ResetVehicleToRoadNav(segment,lane,time);
                ai->SetSpawned();
                pursuit->StartPatrol();
                ++mNumActiveCopCars;
                return true;
            }
        }
    }
    return false;
}

bool AICopManager::CanPursueRacers()
{
    if(!GRaceStatus::Exists()) return false;
    GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
    if(!parameters || parameters->GetNumOpponents()<=0) return false;
    for(Pursuits::iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it) {
        ISimable* simable=(*it)->GetTarget()->GetSimable();
        if(simable) {
            IVehicle* vehicle;
            simable->PcQueryInterface(&vehicle);
            if(vehicle && vehicle->GetDriverClass()==DRIVER_RACER) return false;
        }
    }
    return true;
}


#include "../../Gameplay/GManager.h"
#include "../AITarget.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../Generated/Messages/MControlPathfinder.h"
#include "../../Generated/Messages/MPerpEscaped.h"
#include "../../Main/Event.h"
#include <new>
void AdjustStableImpound_EvadePursuit(int player);
void AdjustStableHeat_EvadePursuit(int player);
// Native00426820..00426848, installed ICopMgr+0C. No argument is consumed.
void AICopManager::PcResetAllPursuitBustedTimers()
{
    for(Pursuits::iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it)
        (*it)->PcResetBustedTimer();
}

// Native00411070..00411239, installed ICopMgr+10.
void AICopManager::PursuitIsEvaded(IPursuit* ipursuit)
{
    if(ipursuit->IsPlayerPursuit())
    {
        ++mPursuitsInARow;
        GManager::Get().TrackValue("pursuits_in_a_row",static_cast<float>(mPursuitsInARow));
        GManager::Get().TrackValue("pursuit_evasion_time",ipursuit->GetPursuitDuration());
        GManager::Get().NotifyPursuitEnded(true);
        AdjustStableImpound_EvadePursuit(0);
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
        {
            if(SoundAI::Exists() && SoundAI::Get()->IsMusicActive())
            {
                const UCrc32 eventPort("Event");
                MControlPathfinder message(false,14,0,0);
                message.Send(eventPort);
            }
            void* eventStorage=Event::operator new(sizeof(EShowMilestones));
            if(eventStorage) ::new(eventStorage) EShowMilestones(ipursuit->GetEnterSafehouseOnDone());
        }
    }
    AITarget* target=ipursuit->GetTarget();
    if(target)
    {
        ISimable* simable=target->GetSimable();
        if(simable)
        {
            const UCrc32 port(0x20D60DBFu);
            MPerpEscaped message(simable->GetOwnerHandle());
            message.Post(port);
            IPlayer* iplayer=simable->GetPlayer();
            if(iplayer)
            {
                const int plrIndex=iplayer->GetSettingsIndex();
                if(plrIndex==0 || plrIndex==1)
                {
                    AdjustStableHeat_EvadePursuit(plrIndex);
                    simable->PcQueryInterface<IPerpetrator>();
                }
            }
        }
    }
}


#include "../../interfaces/simables/IRenderable.h"
#include "../../Generated/Messages/MUnspawnCop.h"
#include "../../eaxsound/Stream/SpeechManager.hpp"
#include "../../eaxsound/Stream/SpeechModule.hpp"

// Native00410E70..00410F88. Both thresholds are strict native comparisons.
#pragma optimize("s", on)
#pragma inline_depth(1)
IVehicle* AICopManager::GetActiveCopVehicleFromOutOfView(UCrc32 vehicleClass)
{
    if(!VehicleSpawningEnabled(false)) return 0;
    IVehicle* bestChoice=0;
    float bestScore=0.0f;
    for(IVehicle** iter=mIVehicleList.begin();iter!=mIVehicleList.end();++iter)
    {
        IVehicle* ivehicle=*iter;
        if(ivehicle->GetVehicleClass().GetValue()==vehicleClass.GetValue() &&
           ivehicle->IsActive() && ivehicle->GetOffscreenTime()>5.0f)
        {
            IRenderable* renderable=ivehicle->PcQueryInterface<IRenderable>();
            if(renderable)
            {
                const float score=renderable->DistanceToView();
                if(score>bestScore && score>100.0f)
                {
                    bestScore=static_cast<float>(score);
                    bestChoice=ivehicle;
                }
            }
        }
    }
    if(bestChoice)
    {
        RemoveActiveCopVehicle(bestChoice);
        ISimable* simable=bestChoice->GetSimable();
        const UCrc32 port("SoundAI");
        MUnspawnCop message(simable->GetOwnerHandle(),5);
        message.Send(port);
    }
    return bestChoice;
}
#pragma inline_depth()
#pragma optimize("", on)

// Native0042EBF0..0042EDAA. The player list access is the observed unchecked front.
void AICopManager::PursueAtHeatLevel(int minHeatLevel)
{
    IPlayer* player=IPlayer::GetList(PLAYER_LOCAL).front();
    if(!player) return;
    bool alreadyPursued=false;
    IPursuit* playerPursuit=0;
    for(Pursuits::iterator iter=mIPursuitList.begin();iter!=mIPursuitList.end();++iter)
    {
        IPursuit* ipursuit=*iter;
        if(ipursuit->GetTarget()->GetSimable()==player->GetSimable())
        {
            playerPursuit=ipursuit;
            alreadyPursued=true;
            break;
        }
    }
    IPerpetrator* perpetrator;
    player->GetSimable()->PcQueryInterface(&perpetrator);
    if(perpetrator)
    {
        const float minimumHeat=static_cast<float>(minHeatLevel);
        if(perpetrator->GetHeat()<minimumHeat)
        {
            const long double currentHeat=perpetrator->GetHeat();
            perpetrator->SetHeat(currentHeat<minimumHeat ? minimumHeat : static_cast<float>(currentHeat));
            if(playerPursuit) playerPursuit->LockInPursuitAttribs();
        }
    }
    if(!alreadyPursued)
    {
        Sim::IActivity* ipursuitActivity=Sim::IActivity::CreateInstance(UCrc32("AIPursuit"),Sim::Param());
        IPursuit* ipursuit;
        ipursuitActivity->PcQueryInterface(&ipursuit);
        Attach(ipursuit);
        IAttachable* attachable;
        player->GetSimable()->PcQueryInterface(&attachable);
        if(attachable) attachable->Attach(ipursuit);
        ipursuitActivity->PcQueryInterface(&ipursuit);
        if(ipursuit)
        {
            ISimable* target=player->GetSimable();
            ipursuit->GetTarget()->Aquire(target);
            SpawnPursuitCar(ipursuit);
        }
    }
    else if(!PlayerPursuitHasCop()) SpawnPursuitCar(playerPursuit);
}

// Native0043A200..0043A6FB. Local kill lists preserve mutation-safe native ordering.
void AICopManager::ResetCopsForRestart(bool release)
{
    mLockoutTimer=60.0f;
    if(GRaceStatus::Exists())
    {
        GRaceParameters* raceParms=GRaceStatus::Get().GetRaceParameters();
        if(raceParms && static_cast<int>(raceParms->GetRaceType())==8) mLockoutTimer=0.0f;
    }
    if(mSpeech)
    {
        SoundAI* sound=SoundAI::Get();
        if((GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming) ||
           (GRaceDatabase::Exists() && !GRaceDatabase::Get().GetStartupRace()))
        {
            Attrib::Gen::pursuitlevels pursuitSpecs(sound->GetPursuitSpecs());
            if(pursuitSpecs.mCollection) mLockoutTimer=pursuitSpecs.TimeInactiveFor911();
        }
        sound->ResetPursuit(true);
        Speech::Manager::ClearPlayback();
        Speech::Module* module=Speech::Manager::GetSpeechModule(1);
        if(module) module->ReleaseResource();
    }
    Pursuits killPursuitList;
    RoadBlocks killRoadBlockList;
    for(RoadBlocks::iterator iter=mRoadBlockList.begin();iter!=mRoadBlockList.end();++iter)
        killRoadBlockList.push_back(*iter);
    for(RoadBlocks::iterator iter=killRoadBlockList.begin();iter!=killRoadBlockList.end();++iter)
    {
        IRoadBlock* iroadblock=*iter;
        iroadblock->ReleaseAllSmackables();
        Sim::IActivity* activity=iroadblock->PcQueryInterface<Sim::IActivity>();
        if(activity) activity->Release();
        Detach(iroadblock);
    }
    for(Pursuits::iterator iter=mIPursuitList.begin();iter!=mIPursuitList.end();++iter)
        killPursuitList.push_back(*iter);
    for(Pursuits::iterator iter=killPursuitList.begin();iter!=killPursuitList.end();++iter)
    {
        IPursuit* ipursuit=*iter;
        Detach(ipursuit);
        if(ipursuit->GetTarget() && ipursuit->GetTarget()->GetSimable())
        {
            IAttachable* attachable;
            ipursuit->GetTarget()->GetSimable()->PcQueryInterface(&attachable);
            if(attachable)
            {
                IPerpetrator* perpetrator;
                ipursuit->GetTarget()->GetSimable()->PcQueryInterface(&perpetrator);
                if(perpetrator) perpetrator->ClearPendingRepPoints();
                attachable->Detach(ipursuit);
            }
        }
        for(IVehicle** vehicleIter=mIVehicleList.begin();vehicleIter!=mIVehicleList.end();++vehicleIter)
        {
            IVehicle* ivehicle=*vehicleIter;
            IPursuit* carspursuit=ivehicle->GetAIVehiclePtr()->GetPursuit();
            if(carspursuit && PcCompareCOMIdentity(carspursuit,ipursuit)) ipursuit->RemoveVehicle(ivehicle);
        }
        Sim::IActivity* activity=ipursuit->PcQueryInterface<Sim::IActivity>();
        if(activity) activity->Release();
    }
    for(IVehicle** iter=mIVehicleList.begin();iter!=mIVehicleList.end();++iter)
    {
        IVehicle* ivehicle=*iter;
        if(ivehicle->IsActive())
        {
            if(ivehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue()) --mNumActiveCopHelicopters;
            else --mNumActiveCopCars;
            ivehicle->GetAIVehiclePtr()->UnSpawn();
            ISimable* simable=ivehicle->GetSimable();
            const UCrc32 port("SoundAI");
            MUnspawnCop message(simable->GetOwnerHandle(),0);
            message.Send(port);
        }
    }
    if(release)
    {
        IVehicle** const last=mIVehicleList.end();
        for(IVehicle** iter=mIVehicleList.begin();iter!=last;++iter)
        {
            ISimable* simable=(*iter)->PcQueryInterface<ISimable>();
            if(simable) simable->Kill();
        }
        mIVehicleList.clear();
    }
    mNoNewPursuitsOrCops=false;
}


// Native00430D10..00430D16; installed IVehicleCache table008918F0, entry+4.
const char* AICopManager::PcGetVehicleCacheName() const
{
    return "AICopManager";
}

// PC00430D20..00430D24, ICopMgr receiver+0x58 = complete object+0xAC.
float AICopManager::GetCopLockoutTime() const
{
    return mLockoutTimer;
}

// Police-manager vehicle placement, support and pursuit lifetimes.
#include "../VehicleBehaviorBindings.hpp"
#include "../AIMath.h"
#include "../../Physics/PVehicle.h"
#include "../../interfaces/simmodels/IPlaceableScenery.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/IFengHud.h"
#include "../../Generated/Messages/MNotifyPlayerRep.h"
#include "../../Generated/Messages/MReqRoadBlock.h"
#include "../../Generated/Messages/MReqBackup.h"
#include "../../../libs/support/utility/FastMem.h"
#include <cstring>
#include <stdexcept>
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3&,const UMath::Vector3*);
Attrib::Gen::pursuitlevels* GetGlobalPursuitLevelAttrib();
bool IsValidPursuitCarName(const char*);
const char* GetRandomValidCopCar();
extern AIVehicleHelicopter* gHeliVehicle;

// Complete original inline zone initialization used by the breaker message.
AICopManager::BreakerZone::BreakerZone(const UMath::Vector3& point,float duration,float zoneRadius)
    : position(point),endtime(Sim::GetTime()+duration),radius(zoneRadius) {}

void AICopManager::OnDetached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle) {
        for(IVehicle** it=mIVehicleList.begin();it!=mIVehicleList.end();++it)
            if(*it==vehicle) { mIVehicleList.erase(it);break; }
        if(mSpeech) mSpeech->Detach(vehicle);
    } else {
        IPursuit* pursuit=other->PcQueryInterface<IPursuit>();
        if(pursuit) {
            for(Pursuits::iterator it=mIPursuitList.begin();it!=mIPursuitList.end();++it)
                if(*it==pursuit) { mIPursuitList.erase(it);break; }
        } else {
            IRoadBlock* roadblock=other->PcQueryInterface<IRoadBlock>();
            if(roadblock)
                for(RoadBlocks::iterator it=mRoadBlockList.begin();it!=mRoadBlockList.end();++it)
                    if(*it==roadblock) { mRoadBlockList.erase(it);break; }
        }
    }
    if(mSpeech && PcCompareCOMIdentity(mSpeech,other)) mSpeech=0;
}

void AICopManager::ApplyBreakerZones()
{
    if(mBreakerZones.empty()) return;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        if(vehicle->IsDestroyed() || !vehicle->GetAIVehiclePtr()) continue;
        IPursuitAI* pursuit=vehicle->PcQueryInterface<IPursuitAI>();
        if(!pursuit) continue;
        for(BreakerList::iterator it=mBreakerZones.begin();it!=mBreakerZones.end();++it) {
            const UMath::Vector3& position=vehicle->GetPosition();
            const long double x=static_cast<long double>(position.x)-it->position.x;
            const long double z=static_cast<long double>(position.z)-it->position.z;
            const float distanceSquared=static_cast<float>(x*x+z*z);
            if(rsqrt(distanceSquared)<it->radius) {
                IDamageable* damage=vehicle->PcQueryInterface<IDamageable>();
                if(damage) damage->Destroy();
                break;
            }
        }
    }
    for(BreakerList::iterator it=mBreakerZones.begin();it!=mBreakerZones.end();) {
        BreakerList::iterator current=it++;
        if(Sim::GetTime()>current->endtime) mBreakerZones.erase(current);
    }
}

IVehicle* AICopManager::GetAvailableCopVehicleByName(const char* name)
{
    if(!VehicleSpawningEnabled(false) || !name) return 0;
    const unsigned int key=stringhash32(name);
    IVehicle* selected=0;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        if(vehicle->IsActive()) continue;
        IPursuitAI* pursuit=vehicle->PcQueryInterface<IPursuitAI>();
        if(pursuit && pursuit->GetSupportGoal().GetValue()!=0) continue;
        if(stringhash32(vehicle->GetVehicleName())==key) { selected=vehicle;break; }
    }
    if(!selected) {
        const UMath::Vector3 forward={0.0f,0.0f,1.0f};
        const UMath::Vector3 position={0.0f,0.0f,0.0f};
        const VehicleParams params(this,DRIVER_COP,Attrib::StringToKey(name),forward,position,0,0,0);
        ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
        if(!simable) return 0;
        Attach(simable);
        selected=simable->PcQueryInterface<IVehicle>();
        if(!selected) return 0;
        selected->GetAIVehiclePtr()->UnSpawn();
        const UCrc32 port("SoundAI");
        MUnspawnCop message(simable->GetOwnerHandle(),4);
        message.Send(port);
    }
    return selected->IsLoading()?0:selected;
}

IVehicle* AICopManager::GetAvailableCopVehicleByClass(UCrc32 vehicleClass,bool support)
{
    if(!VehicleSpawningEnabled(false)) return 0;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    ISimable* simable=player->GetSimable();
    IPerpetrator* perpetrator=simable?simable->PcQueryInterface<IPerpetrator>():0;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        if(vehicle->GetVehicleClass().GetValue()!=vehicleClass.GetValue() || vehicle->IsActive()) continue;
        const char* name=vehicle->GetVehicleName();
        if(!support || !perpetrator || IsValidPursuitCarName(name))
            return vehicle->IsLoading()?0:vehicle;
    }
    if(vehicleClass.GetValue()==VehicleClass::CHOPPER.GetValue()) return GetAvailableCopVehicleByName("copheli");
    const char* name=perpetrator?GetRandomValidCopCar():0;
    return GetAvailableCopVehicleByName(name?name:"copmidsize");
}

void AICopManager::SpawnVehicleBehindTarget(IPursuit* pursuit,IVehicle* vehicle)
{
    vehicle->Activate();
    ISimable* target=IPlayer::First(PLAYER_LOCAL)->GetSimable();
    UMath::Vector3 position=target->GetRigidBody()->GetPosition();
    target=IPlayer::First(PLAYER_LOCAL)->GetSimable();
    UMath::Vector3 direction;
    target->GetRigidBody()->GetForwardVector(direction);
    position.x=static_cast<float>(static_cast<long double>(direction.x)*-15.0f+position.x);
    position.y=static_cast<float>(static_cast<long double>(direction.y)*-15.0f+position.y);
    position.z=static_cast<float>(static_cast<long double>(direction.z)*-15.0f+position.z);
    vehicle->SetVehicleOnGround(position,direction);
    vehicle->GetAIVehiclePtr()->SetSpawned();
    if(pursuit) pursuit->AddVehicle(vehicle);
    else {
        IPursuitAI* ai=vehicle->PcQueryInterface<IPursuitAI>();
        if(ai) ai->StartPatrol();
    }
    ++mNumActiveCopCars;
}

struct CopManagerBindings
{
    static bool UseCloseSpawnDistance()
    { return GManager::Get().mWarping || GManager::Get().mStartFreeRoamPursuit; }
    static int NextRandom() { return Sim::GetRandom().SimRandom_Generate(); }
#if defined(_MSC_VER) && defined(_M_IX86)
    static_assert(offsetof(GManager,mWarping)==0x2B4,"Pursuit warp state");
    static_assert(offsetof(GManager,mStartFreeRoamPursuit)==0x111,"Queued pursuit state");
#endif
};

void AICopManager::UpdateCopPriorities(int count)
{
    if(count<=mPlatformBudgetCopCars) return;
    const UMath::Vector3 position=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetPosition();
    UMath::Vector3 forward;
    IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody()->GetForwardVector(forward);
    bool found=false;
    int selectedIndex=0;
    int index=0;
    float leastPriority=0.0f;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt,++index) {
        IVehicle* vehicle=*vehicleIt;
        if(!vehicle->IsActive()) continue;
        UMath::Vector3 direction;
        PcSubtractUMathVector3(vehicle->GetPosition(),position,direction);
        PcNormalizeUMathVector3InPlace(direction);
        float priority=static_cast<float>(static_cast<long double>(forward.z)*direction.z+
            static_cast<long double>(forward.y)*direction.y+static_cast<long double>(direction.x)*forward.x);
        IRenderable* renderable=vehicle->PcQueryInterface<IRenderable>();
        if(renderable && renderable->InView()) priority=static_cast<float>(static_cast<long double>(priority)+1.0f);
        if(!found || priority<leastPriority) {
            leastPriority=priority;
            found=true;
            selectedIndex=index;
        }
    }
    index=0;
    for(IVehicle** it=mIVehicleList.begin();it!=mIVehicleList.end();++it,++index) {
        IVehicle* selected=*it;
        if(!selected->IsActive() || index!=selectedIndex) continue;
        IPursuit* pursuit=selected->GetAIVehiclePtr()->GetPursuit();
        if(pursuit) pursuit->RemoveVehicle(selected);
        else if(selected->GetAIVehiclePtr()->GetRoadBlock())
            selected->GetAIVehiclePtr()->GetRoadBlock()->RemoveVehicle(selected);
        selected->GetAIVehiclePtr()->UnSpawn();
        ISimable* simable=selected->GetSimable();
        const UCrc32 port("SoundAI");
        MUnspawnCop message(simable->GetOwnerHandle(),1);
        message.Send(port);
        if(selected->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue()) --mNumActiveCopHelicopters;
        else --mNumActiveCopCars;
        return;
    }
}

bool AICopManager::TrySpawnCop(const SpawnCopRequest& request)
{
    UMath::Vector3 position=request.InitialPos;
    const UMath::Vector3 direction=request.InitialVec;
    const char* vehicleName=request.VehicleName;
    UpdateCopPriorities(mNumActiveCopCars+1);
    IVehicle* vehicle=GetAvailableCopVehicleByName(vehicleName);
    IPursuitAI* pursuitAI=vehicle ? vehicle->PcQueryInterface<IPursuitAI>() : 0;
    if(!pursuitAI) return false;
    ISimable* simable=vehicle->GetSimable();
    if(!simable || !simable->GetRigidBody()) return false;
    if(DoesSpotOverlapCar(position,simable->GetRigidBody()->GetRadius())) return false;
    position.y=static_cast<float>(static_cast<long double>(position.y)+1.0f);
    const bool placed=vehicle->SetVehicleOnGround(position,direction);
    vehicle->Activate();
    IVehicleAI* ai=vehicle->GetAIVehiclePtr();
    ai->SetSpawned();
    if(!placed) {
        WRoadNav nav;
        nav.InitAtPoint(position,direction,false,0.0f);
        position.y=static_cast<float>(static_cast<long double>(nav.GetPosition().y)+1.0f);
        ai->EnableSimplePhysics();
    }
    if(request.InPursuit) {
        ISimable* target=IPlayer::First(PLAYER_LOCAL)->GetSimable();
        IPursuit* pursuit=GetPursuitActivity(target);
        pursuitAI->StartPursuit(0,target);
        pursuit->AddVehicle(vehicle);
    } else if(request.InRoadBlock) pursuitAI->StartRoadBlock();
    else pursuitAI->StartPatrol();
    ++mNumActiveCopCars;
    return true;
}

bool AICopManager::GetSpawnPositionAheadOfTarget(IPursuit* pursuit,UMath::Vector3& position,UMath::Vector3& direction,float distance)
{
    AITarget* target=pursuit->GetTarget();
    if(!target) return false;
    direction=target->GetDirection();
    if(distance<0.0f) {
        direction.x=-direction.x;direction.y=-direction.y;direction.z=-direction.z;
        distance=-distance;
    }
    WRoadNav nav;
    ISimable* simable=target->GetSimable();
    if(simable) {
        IPerpetrator* perpetrator=simable->PcQueryInterface<IPerpetrator>();
        if(perpetrator) {
            if(perpetrator->IsRacing()) nav.SetRaceFilter(true);
            else { nav.SetRaceFilter(false);nav.SetTrafficFilter(false);nav.SetCopFilter(true); }
        }
    }
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.InitAtPoint(target->GetPosition(),direction,false,0.0f);
    if(!nav.IsValid()) {
        if(!nav.GetCopFilter()) return false;
        nav.SetCopFilter(false);
        nav.InitAtPoint(target->GetPosition(),direction,false,0.0f);
        if(!nav.IsValid()) return false;
    }
    nav.IncNavPosition(distance,direction,0.0f);
    position=nav.GetPosition();
    direction=nav.GetForwardVector();
    const bool checkDistance=!CopManagerBindings::UseCloseSpawnDistance();
    if(!CheckSpawnPosition(position,false,0,0,checkDistance)) return false;
    if(!checkDistance) { direction.x=-direction.x;direction.y=-direction.y;direction.z=-direction.z; }
    return true;
}

bool AICopManager::SpawnPursuitCar(IPursuit* pursuit)
{
    IVehicle* vehicle=GetAvailableCopVehicleByClass(VehicleClass::CAR,true);
    const float distance=!CopManagerBindings::UseCloseSpawnDistance()?
        mCopMaxSpawnDist-60.0f:80.0f;
    if(!vehicle) vehicle=GetActiveCopVehicleFromOutOfView(VehicleClass::CAR);
    if(!vehicle) return false;
    UMath::Vector3 position,direction;
    if(GetSpawnPositionAheadOfTarget(pursuit,position,direction,distance)) {
        vehicle->Activate();
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        ai->ResetVehicleToRoadPos(position,direction);
        ai->SetSpawned();
        IPursuitAI* pursuitAI;
        if(ai->PcQueryInterface(&pursuitAI)) pursuitAI->ZeroTimeSinceTargetSeen();
        pursuit->AddVehicle(vehicle);
        ++mNumActiveCopCars;
        return true;
    }
    if(pursuit->GetTarget()) SpawnCopCarNow(pursuit);
    return false;
}

void AICopManager::UpdatePatrols()
{
    Attrib::Gen::pursuitlevels* attributes=GetGlobalPursuitLevelAttrib();
    int desired=attributes?attributes->NumPatrolCars():1;
    if(mIPursuitList.size()>1) desired=0;
    else if(mIPursuitList.size()==1) {
        desired=0;
        if(GRaceStatus::Exists()) {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if(race && race->GetNumOpponents()>0) desired=1;
        }
    }
    if(!mSpawnRequests.empty()) desired=0;
    static const UCrc32 patrolGoal("AIGoalPatrol");
    int patrols=0;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        if(ai && ai->GetGoalName().GetValue()==patrolGoal.GetValue()) ++patrols;
    }
    if(desired>patrols) SpawnPatrolCar();
    for(IVehicle** nextVehicle=mIVehicleList.begin();nextVehicle!=mIVehicleList.end();++nextVehicle) {
        IVehicle* vehicle=*nextVehicle;
        if(!vehicle->IsActive()) continue;
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        IPursuitAI* pursuitAI=ai->PcQueryInterface<IPursuitAI>();
        if(!pursuitAI) continue;
        const UMath::Vector3 position=vehicle->GetSimable()->GetPosition();
        const bool available=RespawnAvailable(position,0.0f);
        const bool canRespawn=vehicle->GetAIVehiclePtr()->CanRespawn(available);
        bool despawn=canRespawn && available;
        const bool helicopter=vehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue();
        if(vehicle->IsDestroyed()) {
            if(canRespawn && vehicle->GetOffscreenTime()>3.0f) despawn=true;
        } else if(despawn) {
            IPursuit* pursuit=ai->GetPursuit();
            if(pursuit) {
                const UMath::Vector3 targetPosition=pursuit->GetTarget()->GetPosition();
                UMath::Vector3 direction;
                ISimable* simable=pursuit->GetTarget()->GetSimable();
                if(simable && simable->GetRigidBody()->GetSpeedXZ()>1.0f) {
                    simable=pursuit->GetTarget()->GetSimable();
                    direction=simable?simable->GetRigidBody()->GetLinearVelocity():UMath::Vector3::kZero;
                } else direction=pursuit->GetTarget()->GetDirection();
                PcNormalizeUMathVector3InPlace(direction);
                UMath::Vector3 predicted;
                predicted.x=static_cast<float>(static_cast<long double>(direction.x)*75.0f+targetPosition.x);
                predicted.y=static_cast<float>(static_cast<long double>(direction.y)*75.0f+targetPosition.y);
                predicted.z=static_cast<float>(static_cast<long double>(direction.z)*75.0f+targetPosition.z);
                const long double x=static_cast<long double>(position.x)-predicted.x;
                const long double y=static_cast<long double>(position.y)-predicted.y;
                const long double z=static_cast<long double>(position.z)-predicted.z;
                const float squared=static_cast<float>(z*z+y*y+x*x);
                if(rsqrt(squared)<(helicopter?600.0f:375.0f)) despawn=false;
            }
        }
        const bool offWorld=helicopter?false:vehicle->IsOffWorld();
        if(VehicleSpawningEnabled(true) && !despawn) {
            if(!offWorld && !vehicle->IsDestroyed() && pursuitAI->PursuitRequest()) {
                mPursuitRequestVehicle=vehicle;
                return;
            }
        } else {
            RemoveActiveCopVehicle(vehicle);
            ISimable* simable=vehicle->GetSimable();
            const UCrc32 port("SoundAI");
            MUnspawnCop message(simable->GetOwnerHandle(),6);
            message.Send(port);
        }
    }
}

enum HeavySupportStrategy { E_BRAKE=1,COORDINATED_E_BRAKE=2,RAM=3,HEAVY_ROADBLOCK=4 };
enum LeaderSupportStrategy { CROSS_FOLLOW=5,CROSS_BRAKE=6,CROSS_PLUS_V_BLOCK=7 };
struct HeavySupport {
    HeavySupportStrategy HeavyStrategy;
    unsigned int Chance;
    float Duration;
    unsigned int ChanceBigSUV;
};
struct LeaderSupport {
    LeaderSupportStrategy LeaderStrategy;
    unsigned int Chance;
    float Duration;
    unsigned int PriorityChance;
    float PriorityTime;
};
static_assert(sizeof(HeavySupport)==16 && sizeof(LeaderSupport)==20,"Support attribute records");

bool AICopManager::GetHeavySupportVehicles(GroundSupportRequest* request)
{
    static const char* const goals[]={"AIGoalPursuit","AIGoalPursuit","AIGoalPursuit",
        "AIGoalHeadOnRam","AIGoalHeadOnRam","AIGoalStaticRoadBlock","AIGoalStaticRoadBlock",
        "AIGoalStaticRoadBlock","AIGoalStaticRoadBlock"};
    int first=0,required=0;
    switch(request->mHeavySupport->HeavyStrategy) {
        case E_BRAKE:first=0;required=1;break;
        case COORDINATED_E_BRAKE:first=1;required=2;break;
        case RAM:first=3;required=2;break;
        case HEAVY_ROADBLOCK:first=5;required=4;break;
    }
    int index=static_cast<int>(request->mIVehicleList.size());
    const unsigned int chance=request->mHeavySupport->ChanceBigSUV;
    for(;index<required;++index) {
        const int roll=(CopManagerBindings::NextRandom()*100)>>16;
        IVehicle* vehicle=GetAvailableCopVehicleByName(roll<static_cast<int>(chance)?"copsuv":"copsuvl");
        if(!vehicle) break;
        request->mIVehicleList.push_back(vehicle);
        IPursuitAI* ai=vehicle->PcQueryInterface<IPursuitAI>();
        if(ai) ai->SetSupportGoal(UCrc32(goals[first+index]));
        if(request->mHeavySupport->HeavyStrategy==RAM) {
            mHeavySupportDelayTimer=3.0f;
            if(index==required-1) {
                MReqBackup message(16);
                message.Send(UCrc32("Request"));
            }
        }
    }
    return mHeavySupportDelayTimer<0.0f && index==required;
}

bool AICopManager::GetLeaderSupportVehicles(GroundSupportRequest* request)
{
    static const char* const names[]={"copcross","copsporthench","copsporthench"};
    static const UMath::Vector3 offsets[]={{0,0,-20},{-4,0,-24},{4,0,-24}};
    int required=0;
    switch(request->mLeaderSupport->LeaderStrategy) {
        case CROSS_FOLLOW:
        case CROSS_BRAKE:required=1;break;
        case CROSS_PLUS_V_BLOCK:required=3;break;
    }
    int index=static_cast<int>(request->mIVehicleList.size());
    for(;index<required;++index) {
        IVehicle* vehicle=GetAvailableCopVehicleByName(names[index]);
        if(!vehicle) break;
        request->mIVehicleList.push_back(vehicle);
        IPursuitAI* ai=vehicle->PcQueryInterface<IPursuitAI>();
        if(ai) {
            ai->SetSupportGoal(UCrc32("AIGoalPursuit"));
            ai->SetPursuitOffset(offsets[index]);
            ai->SetInPositionGoal(UCrc32(0u));
        }
    }
    return index==required;
}

bool AICopManager::StartHeavySupport(IPursuit* pursuit,GroundSupportRequest* request)
{
    UMath::Vector3 positions[4],directions[4];
    float offset=60.0f;
    for(unsigned int index=0;index<request->mIVehicleList.size();++index) {
        bool found=false;
        for(int attempt=0;attempt<8;++attempt) {
            const float distance=static_cast<float>(static_cast<long double>(mCopMaxSpawnDist)-offset);
            offset=static_cast<float>(static_cast<long double>(offset)+10.0f);
            if(GetSpawnPositionAheadOfTarget(pursuit,positions[index],directions[index],distance)) { found=true;break; }
        }
        if(!found) return false;
    }
    for(unsigned int index=0;index<request->mIVehicleList.size();++index) {
        IVehicle* vehicle=request->mIVehicleList[index];
        vehicle->Activate();
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        UMath::Vector3& direction=directions[index];
        direction.x=-direction.x;direction.y=-direction.y;direction.z=-direction.z;
        ai->ResetVehicleToRoadPos(positions[index],direction);
        ai->SetSpawned();
        pursuit->AddVehicle(vehicle);
        ++mNumActiveCopCars;
    }
    request->mSupportRequestStatus=GroundSupportRequest::ACTIVE;
    request->mSupportTimer=request->mHeavySupport->Duration;
    return true;
}

bool AICopManager::StartLeaderSupport(IPursuit* pursuit,GroundSupportRequest* request)
{
    UMath::Vector3 positions[3],directions[3];
    float offset=0.0f;
    for(unsigned int index=0;index<request->mIVehicleList.size();++index) {
        bool found=false;
        for(int attempt=0;attempt<8;++attempt) {
            const float distance=static_cast<float>(-(static_cast<long double>(mCopMinSpawnDist)+offset));
            offset=static_cast<float>(static_cast<long double>(offset)+10.0f);
            if(GetSpawnPositionAheadOfTarget(pursuit,positions[index],directions[index],distance)) { found=true;break; }
        }
        if(!found) return false;
    }
    for(unsigned int index=0;index<request->mIVehicleList.size();++index) {
        IVehicle* vehicle=request->mIVehicleList[index];
        vehicle->Activate();
        IVehicleAI* ai=vehicle->GetAIVehiclePtr();
        UMath::Vector3& direction=directions[index];
        direction.x=-direction.x;direction.y=-direction.y;direction.z=-direction.z;
        ai->ResetVehicleToRoadPos(positions[index],direction);
        IPursuitAI* pursuitAI=ai->PcQueryInterface<IPursuitAI>();
        const UMath::Vector3 pursuitOffset=pursuitAI->GetPursuitOffset();
        ai->SetSpawned();
        pursuitAI->SetPursuitOffset(pursuitOffset);
        pursuitAI->SetInFormation(true);
        pursuit->AddVehicle(vehicle);
        ++mNumActiveCopCars;
    }
    request->mSupportRequestStatus=GroundSupportRequest::ACTIVE;
    request->mSupportTimer=request->mLeaderSupport->Duration;
    return true;
}

bool AICopManager::SpawnPursuitHelicopter(IPursuit* pursuit)
{
    if(gHeliVehicle) return false;
    IVehicle* vehicle=GetAvailableCopVehicleByClass(VehicleClass::CHOPPER,false);
    if(!vehicle) return false;
    AITarget* target=pursuit->GetTarget();
    if(!target) return false;
    const UMath::Vector3 targetPosition=target->GetPosition();
    const UMath::Vector3 targetDirection=target->GetDirection();
    const UMath::Vector3 backwards={-targetDirection.x,-targetDirection.y,-targetDirection.z};
    WRoadNav nav;
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.InitAtPoint(targetPosition,backwards,false,0.0f);
    UMath::Vector3 position,direction;
    if(nav.IsValid()) {
        nav.IncNavPosition(250.0f,backwards,0.0f);
        position=nav.GetPosition();
        direction=nav.GetForwardVector();
        PcNormalizeUMathVector3InPlace(direction);
    } else { position=targetPosition;direction=targetDirection; }
    position.y=static_cast<float>(static_cast<long double>(position.y)+20.0f);
    vehicle->Activate();
    const UMath::Matrix4 orientation=Util_GenerateMatrix(direction,0);
    const IRigidBody* rigidBody=vehicle->GetSimable()->GetRigidBody();
    const_cast<IRigidBody*>(rigidBody)->PlaceObject(orientation,position);
    vehicle->GetAIVehiclePtr()->SetSpawned();
    pursuit->AddVehicle(vehicle);
    ++mNumActiveCopHelicopters;
    return true;
}

void AICopManager::UpdateSupportCops(IPursuit* pursuit)
{
    GroundSupportRequest* request=pursuit->RequestGroundSupport();
    if(!request || request->mSupportRequestStatus!=GroundSupportRequest::PENDING) return;
    if(request->mHeavySupport) {
        if(!GetHeavySupportVehicles(request)) return;
        if(request->mHeavySupport->HeavyStrategy==HEAVY_ROADBLOCK) {
            if(pursuit->GetRoadBlock()) return;
            const bool created=CreateRoadBlock(pursuit,4,0,&request->mIVehicleList);
            if(created) {
                request->mSupportRequestStatus=GroundSupportRequest::ACTIVE;
                request->mSupportTimer=request->mHeavySupport->Duration;
            }
            MReqRoadBlock message(created?1:0);
            message.Send(UCrc32("Created"));
        } else if(!StartHeavySupport(pursuit,request)) {
            MReqBackup message(16);
            message.Send(UCrc32("ReqDenied"));
        }
    } else {
        if(!GetLeaderSupportVehicles(request)) return;
        const bool started=StartLeaderSupport(pursuit,request);
        MReqBackup message(64);
        message.Send(UCrc32(started?"Request":"ReqDenied"));
    }
}

void AICopManager::CommitPursuitDetails(IPursuit* pursuit)
{
    if(GRaceStatus::Exists()) {
        GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
        if(race && race->GetIsChallengeSeriesRace()) return;
    }
    AITarget* target=pursuit->GetTarget();
    if(!target) return;
    ISimable* simable=target->GetSimable();
    if(!simable) return;
    IPlayer* player=simable->GetPlayer();
    if(!player) return;
    const int playerIndex=player->GetSettingsIndex();
    if(playerIndex!=0 && playerIndex!=1) return;
    UserProfile* profile=FEDatabase->GetUserProfile(playerIndex);
    CareerSettings* career=profile->GetCareer();
    if(!career) return;
    FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(playerIndex);
    if(!cars) return;
    FECarRecord* car=cars->GetCarByIndex(career->GetCurrentCar());
    if(!car) return;
    FECareerRecord* record=cars->GetCareerRecordByHandle(car->CareerHandle);
    if(!record) return;
    IPerpetrator* perpetrator;
    if(!simable->PcQueryInterface(&perpetrator)) return;
    unsigned int bounty=static_cast<unsigned int>(perpetrator->GetPendingRepPointsFromCopDestruction());
    bounty+=static_cast<unsigned int>(perpetrator->GetPendingRepPointsNormal());
    perpetrator->ClearPendingRepPoints();
    profile->CommitPursuitInfo(pursuit,car->FEKey,bounty,GInfractionManager::Get().GetNumInfractions());
    const unsigned int infractions=GInfractionManager::Get().GetInfractions();
    record->CommitPursuitCarData(infractions,bounty,!pursuit->IsPerpBusted());
    IHud* hud=player->GetHud();
    IReputation* reputation;
    if(hud->PcQueryInterface(&reputation)) reputation->SetReputationCareer(static_cast<int>(cars->GetTotalBounty()));
    if(!pursuit->IsPerpBusted()) {
        MNotifyPlayerRep(simable->GetInstanceHandle(),static_cast<int>(record->GetBounty())).Post(UCrc32(0x20D60DBFu));
    }
}

void AICopManager::UpdateRoadBlocks()
{
    RoadBlocks expired;
    for (RoadBlocks::iterator roadblockIt=mRoadBlockList.begin(), roadblockEnd=mRoadBlockList.end(); roadblockIt!=roadblockEnd; ++roadblockIt) {
        IRoadBlock* roadblock = *roadblockIt;
        if(roadblock->GetNumCops()==0) expired.push_back(roadblock);
        if(roadblock->GetDodged()) continue;
        IPursuit* pursuit=roadblock->GetPursuit();
        if(!pursuit) continue;
        AITarget* target=pursuit->GetTarget();
        if(!target) continue;
        const UMath::Vector3 targetPosition=target->GetPosition();
        const UMath::Vector3 centre=roadblock->GetRoadBlockCentre();
        const UMath::Vector3 direction=roadblock->GetRoadBlockDir();
        UMath::Vector3 toward;
        PcSubtractUMathVector3(centre,targetPosition,toward);
        PcNormalizeUMathVector3Threshold(toward,toward);
        const long double alignment=static_cast<long double>(direction.z)*toward.z+
            static_cast<long double>(direction.y)*toward.y+static_cast<long double>(toward.x)*direction.x;
        if(!(alignment<0.0L)) continue;
        roadblock->SetDodged(true);
        pursuit->NotifyRoadblockDodged();
        GManager::Get().IncValue("roadblocks_dodged");
        MReqRoadBlock message(0);
        message.Send(UCrc32("Dodged"));
        if(roadblock->GetNumSpikeStrips()>0) {
            float previous=GManager::Get().GetValue("tire_spikes_dodged");
            if(previous<0.0f) previous=0.0f;
            bool commit=true;
            if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing) {
                GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
                commit=race && race->GetIsPursuitRace();
            }
            if(commit) GManager::Get().TrackValue("tire_spikes_dodged",
                static_cast<float>(static_cast<long double>(roadblock->GetNumSpikeStrips())+previous));
            pursuit->NotifySpikeStripsDodged(roadblock->GetNumSpikeStrips());
        }
    }
    for (RoadBlocks::iterator roadblockIt=expired.begin(), roadblockEnd=expired.end(); roadblockIt!=roadblockEnd; ++roadblockIt) {
        IRoadBlock* roadblock = *roadblockIt;
        roadblock->ReleaseAllSmackables();
        Sim::IActivity* activity=roadblock->PcQueryInterface<Sim::IActivity>();
        if(activity) activity->Release();
        Detach(roadblock);
    }
}

void AICopManager::UpdatePursuits()
{
    IVehicle* helicopter=0;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        const bool damaged=vehicle->IsDestroyed();
        if(vehicle->IsActive() && !damaged) {
            if(vehicle->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue()) helicopter=vehicle;
            continue;
        }
        bool removed=false;
        IPursuit* pursuit=vehicle->GetAIVehiclePtr()->GetPursuit();
        if(pursuit) { pursuit->RemoveVehicle(vehicle);removed=true; }
        else {
            if(vehicle->GetAIVehiclePtr()->GetRoadBlock()) {
                if(damaged) {
                    IPursuit* owner=vehicle->GetAIVehiclePtr()->GetRoadBlock()->GetPursuit();
                    if(owner) owner->IncNumCopsDestroyed(vehicle);
                }
                vehicle->GetAIVehiclePtr()->GetRoadBlock()->RemoveVehicle(vehicle);
                removed=true;
            }
        }
        bool commit=true;
        if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing) {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            commit=race && race->GetIsPursuitRace();
        }
        if(damaged && removed && commit) {
            ++mTotalCopsDestroyed;
            GManager::Get().TrackValue("cops_destroyed",static_cast<float>(mTotalCopsDestroyed));
        }
    }
    Pursuits ended;
    AITarget* requestedTarget=0;
    if(mPursuitRequestVehicle) {
        IPursuitAI* ai=mPursuitRequestVehicle->PcQueryInterface<IPursuitAI>();
        if(ai) requestedTarget=ai->PursuitRequest();
    }
    bool attemptedRoadblock=false;
    for(Pursuits::iterator pursuitIt=mIPursuitList.begin();pursuitIt!=mIPursuitList.end();++pursuitIt) {
        IPursuit* pursuit = *pursuitIt;
        if(mPursuitRequestVehicle && requestedTarget && pursuit->IsTarget(requestedTarget)) {
            pursuit->AddVehicle(mPursuitRequestVehicle);
            mPursuitRequestVehicle=0;
        }
        if(pursuit->ShouldEnd()) {
            ended.push_back(pursuit);
            if(pursuit->IsPerpBusted()) {
                mPursuitsInARow=0;
                GManager::Get().NotifyPursuitEnded(false);
            }
            if(!pursuit->IsPerpBusted()) PursuitIsEvaded(pursuit);
            CommitPursuitDetails(pursuit);
            continue;
        }
        UpdateSupportCops(pursuit);
        if(mNumActiveCopCars<mMaxActiveCopCars && !mIPursuitWithLatchedRoadblockReq) {
            const char* name=pursuit->CopRequest();
            if(name) {
                if(stringhash32(name)==stringhash32("copheli")) SpawnPursuitHelicopter(pursuit);
                else {
                    IVehicle* vehicle=GetAvailableCopVehicleByName(name);
                    if(vehicle) SpawnPursuitIVehicle(pursuit,vehicle);
                }
            }
        }
        if(!mIPursuitWithLatchedRoadblockReq) {
            const int type=pursuit->RequestRoadBlock();
            if(type>0) { mNumCopsForLatchedRoadblockReq=type;mIPursuitWithLatchedRoadblockReq=pursuit; }
        }
        if(mIPursuitWithLatchedRoadblockReq==pursuit && !pursuit->GetRoadBlock()) {
            attemptedRoadblock=true;
            const bool created=CreateRoadBlock(pursuit,mNumCopsForLatchedRoadblockReq,helicopter,0);
            MReqRoadBlock message(created?1:0);
            message.Send(UCrc32("Created"));
            if(created) { mIPursuitWithLatchedRoadblockReq=0;mNumCopsForLatchedRoadblockReq=0; }
        }
    }
    if(!attemptedRoadblock) { mIPursuitWithLatchedRoadblockReq=0;mNumCopsForLatchedRoadblockReq=0; }
    for (Pursuits::iterator pursuitIt=ended.begin(), pursuitEnd=ended.end(); pursuitIt!=pursuitEnd; ++pursuitIt) {
        IPursuit* pursuit = *pursuitIt;
        Detach(pursuit);
        AITarget* target=pursuit->GetTarget();
        if(target->IsValid()) {
            IAttachable* attachable=pursuit->PcQueryInterface<IAttachable>();
            if(attachable) attachable->Detach(pursuit->GetTarget()->GetSimable());
        }
        for(IVehicle** nextVehicle=mIVehicleList.begin();nextVehicle!=mIVehicleList.end();++nextVehicle) {
            IVehicle* vehicle=*nextVehicle;
            IPursuit* owner=vehicle->GetAIVehiclePtr()->GetPursuit();
            if(owner && PcCompareCOMIdentity(owner,pursuit)) {
                pursuit->RemoveVehicle(vehicle);
                IPursuitAI* ai=vehicle->PcQueryInterface<IPursuitAI>();
                if(ai) ai->StartFlee();
            }
        }
        Sim::IActivity* activity=pursuit->PcQueryInterface<Sim::IActivity>();
        if(activity) activity->Release();
    }
    if(mPursuitRequestVehicle) {
        Sim::IActivity* activity=Sim::IActivity::CreateInstance(UCrc32("AIPursuit"),Sim::Param());
        IPursuit* pursuit=activity->PcQueryInterface<IPursuit>();
        Attach(pursuit);
        ISimable* simable=requestedTarget->GetSimable();
        if(simable) {
            IAttachable* attachable=simable->PcQueryInterface<IAttachable>();
            if(attachable) attachable->Attach(pursuit);
        }
        IAttachable* attachable=pursuit->PcQueryInterface<IAttachable>();
        if(attachable) attachable->Attach(requestedTarget->GetSimable());
        pursuit->AddVehicle(mPursuitRequestVehicle);
    }
}

bool AICopManager::SpawnPursuitIVehicle(IPursuit* pursuit,IVehicle* vehicle)
{
    const bool racing=GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing;
    IVehicleAI* ai=vehicle->GetAIVehiclePtr();
    CopManagerBindings::NextRandom();
    if(pursuit->GetPursuitStatus()==PS_COOL_DOWN) {
        short segment=0;
        char lane=0;
        float time=0.0f;
        if(!GetSpawnLocation(segment,lane,time)) return false;
        if(!ai->PcQueryInterface<IPursuitAI>()) return false;
        ai->ResetVehicleToRoadNav(segment,lane,time);
        {
                vehicle->Activate();
                ai->SetSpawned();
                pursuit->AddVehicle(vehicle);
                ++mNumActiveCopCars;
                return true;
        }
    }
    if(racing) {
        UMath::Vector3 position,direction;
        const float distance=static_cast<float>(static_cast<long double>(mCopMinSpawnDist)+80.0f);
        if(!GetSpawnPositionAheadOfTarget(pursuit,position,direction,distance)) return false;
        if(!ai->ResetVehicleToRoadPos(position,direction)) return false;
        {
                vehicle->Activate();
                ai->SetSpawned();
                pursuit->AddVehicle(vehicle);
                ++mNumActiveCopCars;
                return true;
        }
    }
    AITarget* target=pursuit->GetTarget();
    ISimable* simable=target->GetSimable();
    IVehicleAI* targetAI=simable?simable->PcQueryInterface<IVehicleAI>():0;
    IPursuit* targetPursuit=targetAI->GetPursuit();
    bool copFilter=targetPursuit && targetPursuit->GetPursuitStatus()==PS_COOL_DOWN;
    if(!GManager::Get().GetIsWarping()) {
        const UMath::Vector3 ahead=targetAI->GetSeekAheadPosition();
        UMath::Vector3 delta;
        PcSubtractUMathVector3(target->GetPosition(),ahead,delta);
        const float distance=PcMagnitudeUMathVector3(delta);
        float turn=0.1666666716337204f;
        if(static_cast<long double>(CopManagerBindings::NextRandom())*0.0000152587890625f>0.5f) turn=-turn;
        AI::Math::PcRotateDirectionTurnsY(turn,delta,delta);
        WRoadNav nav;
        nav.SetPathType(WRoadNav::kPathCop);
        nav.SetNavType(WRoadNav::kTypeDirection);
        if(!copFilter) {
            WRoadNav* current=targetAI->GetCurrentRoad();
            copFilter=current && current->GetSegment()->ShouldCopsConsider();
        }
        nav.SetCopFilter(copFilter);
        nav.InitAtPoint(ahead,delta,false,0.0f);
        if(nav.IsValid()) {
            nav.SetCopFilter(nav.GetSegment()->ShouldCopsConsider());
            nav.IncNavPosition(distance,delta,0.0f);
            const UMath::Vector3 position=nav.GetPosition();
            if(CheckSpawnPosition(position,false,0,0,true)) {
                nav.Reverse();
                if(ai->ResetVehicleToRoadNav(&nav)) {
                        vehicle->Activate();
                        ai->SetSpawned();
                        pursuit->AddVehicle(vehicle);
                        ++mNumActiveCopCars;
                        return true;
                }
            }
        }
    }
    target=targetPursuit->GetTarget();
    const UMath::Vector3 targetPosition=target->GetPosition();
    simable=target->GetSimable();
    UMath::Vector3 direction=simable?simable->GetRigidBody()->GetLinearVelocity():UMath::Vector3::kZero;
    direction.y=0.0f;
    IRigidBody* rigidBody=0;
    if(PcMagnitudeUMathVector3(direction)<1.0f) {
        simable=target->GetSimable();
        if(simable) rigidBody=simable->PcQueryInterface<IRigidBody>();
    }
    if(rigidBody) rigidBody->GetForwardVector(direction);
    else PcNormalizeUMathVector3InPlace(direction);
    UMath::Vector3 centre;
    PcMultiplyAddUMathVector3(direction,200.0f,targetPosition,centre);
    const UMath::Vector3 random=rand_point_in_circle();
    UMath::Vector3 position;
    position.x=static_cast<float>(static_cast<long double>(random.x)*190.0f+centre.x);
    position.y=static_cast<float>(static_cast<long double>(random.y)*190.0f+centre.y);
    position.z=static_cast<float>(static_cast<long double>(random.z)*190.0f+centre.z);
    WRoadNav nav;
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.SetCopFilter(copFilter);
    nav.InitAtPoint(position,direction,false,0.0f);
    if(!nav.IsValid() || !CheckSpawnPosition(nav.GetPosition(),false,0,0,true)) return false;
    if(!ai->ResetVehicleToRoadNav(&nav)) return false;
    {
            vehicle->Activate();
            ai->SetSpawned();
            pursuit->AddVehicle(vehicle);
            ++mNumActiveCopCars;
            return true;
    }
}

struct _type_CopRoadblockVehicles;

bool AICopManager::CreateRoadBlock(IPursuit* pursuit,int type ,IVehicle* vehicle ,IVehicle::List* supplied)
{
    AITarget* target=pursuit->GetTarget();
    ISimable* targetSimable=target->GetSimable();
    if(!targetSimable) return false;
    IPerpetrator* perpetrator=targetSimable->PcQueryInterface<IPerpetrator>();
    if(!perpetrator) return false;
    Attrib::Gen::pursuitlevels* attributes=perpetrator->GetPursuitLevelAttrib();
    if(!attributes) return false;
    const UMath::Vector3 targetPosition=target->GetPosition();
    const UMath::Vector3 targetDirection=target->GetDirection();
    WRoadNav nav;
    nav.SetCookieTrail(true);
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.InitAtPoint(targetPosition,targetDirection,false,0.0f);
    if(!nav.IsValid()) return false;
    nav.IncNavPosition(250.0f,UMath::Vector3::kZero,0.0f);
    const WRoadSegment* segment=nav.GetSegment();
    if(!segment || !segment->IsTrafficAllowed() || segment->IsDecision() || segment->GetLength()<40.0f) return false;
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(*segment,nav.GetNodeInd());
    if(!profile || profile->GetNumLanes(true)+profile->GetNumLanes(false)==0) return false;
    const UMath::Vector3 left=nav.GetLeftPosition(),right=nav.GetRightPosition();
    const float roadWidth=PcDistanceUMathVector3(right,left);
    const float width=static_cast<float>(static_cast<long double>(roadWidth)+1.0f);
    int category=static_cast<int>(static_cast<long double>(width)*0.25f);
    if(category>6) category=6;
    static const int vehicleCounts[]={2,2,3,3,4,4,5};
    const int wanted=vehicleCounts[category]+1;
    UTL::Std::vector<IVehicle*,_type_CopRoadblockVehicles> vehicles;
    vehicles.reserve(wanted);
    if(supplied) {
        for(IVehicle** it=supplied->begin();it!=supplied->end();++it) {
            IVehicle* candidate=*it;
            IPursuitAI* ai=candidate->PcQueryInterface<IPursuitAI>();
            if(ai) ai->SetSupportGoal(UCrc32(0u));
            candidate->Activate();
            vehicles.push_back(candidate);
        }
    } else {
        for(int index=0;index<wanted;++index) {
            IVehicle* candidate=GetAvailableCopVehicleByClass(VehicleClass::CAR,true);
            if(candidate) { candidate->Activate();vehicles.push_back(candidate); }
        }
    }
    for(int copIndex=0;copIndex<static_cast<int>(vehicles.size());++copIndex) {
        vehicles[copIndex]->GetAIVehiclePtr()->UnSpawn();
        ISimable* simable=vehicles[copIndex]->GetSimable();
        const UCrc32 port("SoundAI");
        MUnspawnCop message(simable->GetOwnerHandle(),3);
        message.Send(port);
    }
    const int missing=wanted-static_cast<int>(vehicles.size());
    for(int index=0;index<missing;++index) {
        IVehicle* candidate=GetActiveCopVehicleFromOutOfView(VehicleClass::CAR);
        if(candidate) vehicles.push_back(candidate);
    }
    if(static_cast<int>(vehicles.size())<wanted-1) return false;
    bool spikes=static_cast<long double>(CopManagerBindings::NextRandom())*100.0f*0.0000152587890625f<attributes->roadblockspikechance();
    if(pursuit->GetPursuitStatus()==PS_COOL_DOWN) spikes=false;
    RoadblockSetup* setup=PickRoadblockSetup(width,static_cast<int>(vehicles.size()),spikes);
    if(!setup) return false;
    UMath::Vector3 across;
    const UMath::Vector3* edge;
    const long double lx=static_cast<long double>(left.x)-targetPosition.x;
    const long double ly=static_cast<long double>(left.y)-targetPosition.y;
    const long double lz=static_cast<long double>(left.z)-targetPosition.z;
    const long double rx=static_cast<long double>(right.x)-targetPosition.x;
    const long double ry=static_cast<long double>(right.y)-targetPosition.y;
    const long double rz=static_cast<long double>(right.z)-targetPosition.z;
    if(lx*lx+ly*ly+lz*lz>rx*rx+ry*ry+rz*rz) {
        edge=&right;PcSubtractUMathVector3(left,right,across);
    } else { edge=&left;PcSubtractUMathVector3(right,left,across); }
    const float fraction=static_cast<float>((static_cast<long double>(setup->mMinimumWidthRequired)/roadWidth)*0.5f);
    UMath::Vector3 centre;
    PcMultiplyAddUMathVector3(across,fraction,*edge,centre);
    const float ratio=static_cast<float>(static_cast<long double>(width)/setup->mMinimumWidthRequired);
    const float stretch=ratio>1.0f?(ratio>1.1399999856948853f?1.1399999856948853f:ratio):1.0f;
    Sim::IActivity* activity=Sim::IActivity::CreateInstance(UCrc32("AIRoadBlock"),Sim::Param());
    IRoadBlock* roadblock=activity->PcQueryInterface<IRoadBlock>();
    Attach(roadblock);
    pursuit->AddRoadBlock(roadblock);
    roadblock->SetPursuit(pursuit);
    const UMath::Vector3 forward=nav.GetForwardVector();
    roadblock->SetRoadBlockCentre(centre,forward);
    const UMath::Matrix4 orientation=Util_GenerateMatrix(forward,0);
    unsigned int selected=0;
    for(int index=0;index<6;++index) {
        const RoadblockElement& element=setup->mContents[index];
        if(element.mElementType==kNone) break;
        UMath::Vector3 offset={static_cast<float>(static_cast<long double>(stretch)*element.mOffsetX),0.0f,element.mOffsetZ};
        PcRotateVector3ByMatrix4(offset,orientation,offset);
        const long double radians=static_cast<long double>(element.mAngle)*6.2831854820251465f;
        const float sine=static_cast<float>(std::sin(radians));
        const long double cosine=std::cos(radians);
        UMath::Vector3 direction=forward;
        direction.x=static_cast<float>(static_cast<long double>(forward.x)*cosine-static_cast<long double>(forward.z)*sine);
        direction.z=static_cast<float>(static_cast<long double>(forward.z)*cosine+static_cast<long double>(forward.x)*sine);
        UMath::Vector3 position={static_cast<float>(static_cast<long double>(offset.x)+centre.x),
            static_cast<float>(static_cast<long double>(offset.y)+centre.y),static_cast<float>(static_cast<long double>(offset.z)+centre.z)};
        if(element.mElementType==kCar) {
            IVehicle* candidate=vehicles[selected++];
            candidate->Activate();
            IVehicleAI* ai=candidate->GetAIVehiclePtr();
            ai->ResetVehicleToRoadPos(position,direction);
            ai->SetSpawned();
            roadblock->AddVehicle(candidate);
            ++mNumActiveCopCars;
        } else if(element.mElementType==kBarrier || element.mElementType==kSpikeStrip) {
            IPlaceableScenery* scenery;
            if(element.mElementType==kBarrier) scenery=IPlaceableScenery::CreateInstance("XO_Sawhorse_1b_00",0x9663AD06u);
            else {
                scenery=IPlaceableScenery::CreateInstance("XO_SpikeBelt_1b_DW_00",0xCA89EF8Fu);
                MReqRoadBlock message(static_cast<int>(element.mOffsetX));
                message.Send(UCrc32("Position"));
            }
            if(scenery) {
                WCollisionMgr collision(0,3);
                float height;
                UMath::Vector3 normal;
                UMath::Matrix4 transform;
                if(collision.GetWorldHeightAtPointRigorous(position,height,&normal)) {
                    if(normal.y<0.0f) { normal.x=-normal.x;normal.y=-normal.y;normal.z=-normal.z; }
                    transform=Util_GenerateMatrix(direction,&normal);
                } else transform=Util_GenerateMatrix(direction,0);
                roadblock->AddSmackable(scenery,element.mElementType==kSpikeStrip);
                pursuit->NotifySpikeStripDeployed();
                transform.v3.x=position.x;transform.v3.y=position.y;transform.v3.z=position.z;
                scenery->Place(transform,true);
            }
        }
    }
    pursuit->NotifyRoadblockDeployed();
    return true;
}
