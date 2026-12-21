#include "../../Sim/SimActivity.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../Debug/Debugable.h"
#include "../../Input/ActionQueue.h"
#include "../../generated/attribsys/classes/trafficpattern.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../misc/mwattribusertypes.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../world/WRoadNetwork.h"
#include "../../world/RaceParameters.hpp"
#include "../../Misc/Table.hpp"
#include "../../../libs/support/utility/UStandard.h"
#include "../../../bware/inc/bware.hpp"
#include <algorithm>
extern "C" void bMemSet(void* destination,unsigned char pattern,unsigned int size);
struct _type_TrafficList;
struct _type_AITrafficManager_PatternMap;
class ITrafficCenter; class WRoadNav;
struct PartChecker : public IModel::Enumerator {
    bool Valid;
    PartChecker(); virtual ~PartChecker(); virtual bool OnModel(IModel*);
};
class AITrafficManager : public Sim::Activity,public ITrafficMgr,public IVehicleCache
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
{
    // Keep the debug subobject after the last registered interface.
    struct TrafficManagerDebug : Debugable {} mDebug;
#else
    , public Debugable {
#endif
    friend struct TrafficManagerBindings;
public:
    const char* PcGetVehicleCacheName() const ;
    struct TypeCounter {
        unsigned int Key; bool ActiveOnly; unsigned int Count;
        TypeCounter(unsigned int,bool);
        void operator()(IVehicle*);
    };
    typedef UTL::Std::list<IVehicle*,_type_TrafficList> TrafficList;
    AITrafficManager(Sim::Param); virtual ~AITrafficManager();
    static Sim::IActivity* Construct(Sim::Param);
    virtual bool OnTask(HSIMTASK,float);
    virtual eVehicleCacheResult OnQueryVehicleCache(const IVehicle*,const IVehicleCache*) const;
    virtual void OnRemovedVehicleCache(IVehicle*);
    virtual void FlushAllTraffic(bool);
protected:
    virtual void OnAttached(IAttachable*); virtual void OnDetached(IAttachable*);
    virtual void OnDebugDraw();
private:
    struct PatternKey {
        int BHash;
        unsigned int CollectionKey;
        bool operator<(const PatternKey&) const;
    };
    class PatternMap : public UTL::Std::vector<PatternKey,_type_AITrafficManager_PatternMap> {
    public:
        unsigned int Find(int) const;
    };
    bool FindSpawnPoint(WRoadNav&) const;
    bool FindCollisions(const UMath::Vector3&) const;
    bool ChoosePattern();
    void SetTrafficPattern(unsigned int);
    void Update(float);
    unsigned int NextSpawn();
    IVehicle* GetAvailableTrafficVehicle(unsigned int,bool);
    bool CheckRace(const WRoadNav&) const;
    bool ValidateVehicle(IVehicle*,float) const;
    bool SpawnTraffic();
    bool NeedsTraffic() const;
    float ComputeDensity() const;
    void UpdateDebug();
    HSIMTASK mTask;
    unsigned int mSpawnIdx;
    float mPatternTimer[10];
    float mNewInstanceTimer;
    TrafficList mVehicles;
    static float mTrafficMinSpawnDist,mTrafficMaxSpawnDist;
    ActionQueue* mActionQ;
    eTrafficDensity mDensity;
    PatternMap mPatternMap;
    WRoadNav mNav;
    // WRoadNav ends at39C in the native PC object.
    float mOncommingChance;
    Attrib::Gen::trafficpattern mPattern;
};
#include "../../Sim/SimTypes.h"
#include "../../Sim/Simulation.h"
extern int SkipFE,SkipFEDisableTraffic;

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(AITrafficManager)==0x3B4,"Native AITrafficManager layout");
#endif

AITrafficManager::AITrafficManager(Sim::Param params )
    : Sim::Activity(2),ITrafficMgr(this),IVehicleCache(this),mSpawnIdx(0),
      mNewInstanceTimer(0.0f),mOncommingChance(0.5f),
      mPattern(static_cast<const Attrib::Collection*>(0),0,0)
{
    for(unsigned int index=0;index<10;++index) mPatternTimer[index]=0.0f;
    mNewInstanceTimer=0.0f;
    SetTrafficPattern(0xEEC2271Au);
    mVehicles.clear();
    mTask=AddTask(UCrc32("AITrafficManager"),0.5f,0.5f,Sim::TASK_FRAME_VARIABLE);
    Sim::ProfileTask(mTask,"AITrafficManager");
    mActionQ=new ActionQueue(0,0x98C7A2F5u,"AITrafficManager",false);
    const Attrib::Class* patterns=Attrib::Database::Get()->GetClass(0x20D08342u);
    if(patterns) {
        mPatternMap.ReleaseStorage();
        mPatternMap.reserve(patterns->GetNumCollections());
        unsigned int key=patterns->GetFirstCollection();
        while(key) {
            Attrib::Gen::trafficpattern pattern(key,0,0);
            PatternKey entry;
            entry.BHash=static_cast<int>(bStringHash(pattern.CollectionName()));
            entry.CollectionKey=key;
            PatternMap::iterator position=mPatternMap.begin();
            int count=static_cast<int>(mPatternMap.size());
            while(count>0) {
                int half=count/2;
                PatternMap::iterator middle=position+half;
                if(entry.BHash<middle->BHash) count=half;
                else { position=middle+1;count-=half+1; }
            }
            mPatternMap.insert(position,entry);
            key=patterns->GetNextCollection(key);
        }
    }
    // mDensity has no store in the native constructor.
}

Sim::IActivity* AITrafficManager::Construct(Sim::Param params)
{
    if(SkipFE && SkipFEDisableTraffic) return 0;
    return new AITrafficManager(params);
}

#pragma bss_seg(push, ".bss$X14")
Sim::IActivity::Prototype _AITrafficManager(UCrc32("AITrafficManager"),&AITrafficManager::Construct);
#pragma bss_seg(pop)

static bool RandomSortTCDir=false;
static const float Tweak_TrafficDensitySpawnRates[11]={0.0f,0.05f,0.1f,0.125f,0.2f,0.4f,0.6f,1.0f,3.0f,5.0f,8.0f};
static Table TrafficDensitySpawnRates(Tweak_TrafficDensitySpawnRates,11,0.0f,1.0f);


void AITrafficManager::OnRemovedVehicleCache(IVehicle* vehicle )
{
    
}


void AITrafficManager::UpdateDebug()
{
    while (!mActionQ->IsEmpty()) { (void)mActionQ->GetAction(); mActionQ->PopAction(); }
}


void AITrafficManager::OnDebugDraw()
{
    
}


bool AITrafficManager::OnTask(HSIMTASK htask,float dT)
{
    if (htask==mTask) {
        Update(dT);
        return true;
    }
    return false;
}


bool AITrafficManager::NeedsTraffic() const
{
    int inactive=0;
    for (TrafficList::const_iterator it=mVehicles.begin();it!=mVehicles.end();++it)
    {
        IVehicle* vehicle=*it;
        if (!vehicle->IsActive() && !vehicle->IsLoading()) ++inactive;
    }
    return static_cast<unsigned int>(IVehicle::Count(VEHICLE_ALL)-inactive)<20u;
}


void AITrafficManager::SetTrafficPattern(unsigned int pattern_key)
{
    if (pattern_key==mPattern.GetCollection()) return;
    mPattern=Attrib::Gen::trafficpattern(pattern_key,0,0);
    bMemSet(mPatternTimer,0,sizeof(mPatternTimer));
    unsigned int count=mPattern.Num_Vehicles();
    for (unsigned int i=0;i<count && i<10;++i) {
        const TrafficPatternRecord& record=mPattern.Vehicles(i);
        mPatternTimer[i]=bRandom(1.0f)*record.Rate;
    }
}


unsigned int AITrafficManager::NextSpawn()
{
    unsigned int types=mPattern.Num_Vehicles();
    if (!types) return 0;
    unsigned int count=types<10u ? types : 10u;
    unsigned int key=0;
    for (unsigned int i=0;i<count && !key;++mSpawnIdx,++i) {
        mSpawnIdx%=count;
        const TrafficPatternRecord& record=mPattern.Vehicles(mSpawnIdx);
        if (mPatternTimer[mSpawnIdx]>record.Rate && record.Rate>0.0f) {
            TypeCounter counter=std::for_each(mVehicles.begin(),mVehicles.end(),TypeCounter(record.Vehicle.GetCollectionKey(),true));
            if (counter.Count<record.MaxInstances || !record.MaxInstances) {
                unsigned int maximum=static_cast<unsigned int>(mVehicles.size())-IVehicle::Count(VEHICLE_ALL)+20u;
                unsigned int fraction=maximum*record.Percent/100u;
                if (!record.Percent || counter.Count<(fraction>1u ? fraction : 1u)) key=record.Vehicle.GetCollectionKey();
            }
        }
    }
    return key;
}


void AITrafficManager::Update(float dT)
{
    UpdateDebug();
    float density=ComputeDensity();
    if (density>0.0f && ChoosePattern()) {
        float spawnTime=TrafficDensitySpawnRates.GetValue(density)*dT;
        for (unsigned int i=0;i<10;++i) mPatternTimer[i]+=spawnTime;
        mNewInstanceTimer+=dT;
        SpawnTraffic();
    }
    for (TrafficList::const_iterator it=mVehicles.begin();it!=mVehicles.end();++it) {
        IVehicle* vehicle=*it;
        if (vehicle->IsActive() && !ValidateVehicle(vehicle,density)) vehicle->GetAIVehiclePtr()->UnSpawn();
    }
}


bool RandomSortTC(ITrafficCenter* a,ITrafficCenter* b) { return RandomSortTCDir ? a<b : b<a; }


AITrafficManager::TypeCounter::TypeCounter(unsigned int key,bool activeOnly) : Key(key),ActiveOnly(activeOnly),Count(0) {}


void AITrafficManager::TypeCounter::operator()(IVehicle* vehicle)
{
    if (!ActiveOnly || vehicle->IsActive())
        if (vehicle->GetVehicleAttributes().GetCollection()==Key) ++Count;
}


PartChecker::PartChecker() : Valid(false) {}


PartChecker::~PartChecker() {}


bool PartChecker::OnModel(IModel* model) { if (model->InView()) { Valid=true; return false; } return true; }

// PC 00404F20..00404F75, including the second return beyond the locator hint.
bool AITrafficManager::CheckRace(const WRoadNav& nav) const
{
    if(!GRaceStatus::Exists()) return true;
    GRaceStatus& race=GRaceStatus::Get();
    if(static_cast<int>(race.GetPlayMode())!=1) return true;
    GRaceParameters* parameters=race.GetRaceParameters();
    if(!parameters || !parameters->HasFinishLine()) return true;
    const WRoadSegment* segment=nav.GetSegment();
    return !segment || !segment->IsInRace() ? false : true;
}

// Original authored destructor; vendor/member cleanup is implicit and adds zero.
AITrafficManager::~AITrafficManager()
{
    RemoveTask(mTask);
    if(mActionQ)
    {
        delete mActionQ;
        mActionQ=0;
    }
}

#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simactivities/ICopMgr.h"
#include "../../../bware/inc/bMath.hpp"
extern int SkipFE;
extern int SkipFEDisableTraffic;
extern int SkipFETrafficDensity;

eVehicleCacheResult AITrafficManager::OnQueryVehicleCache(const IVehicle* vehicle,const IVehicleCache* cache) const
{
    if(!IsAttached(vehicle)) return VCR_DONTCARE;
    if(cache==static_cast<const IVehicleCache*>(this))
        return vehicle->IsActive()||vehicle->IsLoading()?VCR_WANT:VCR_DONTCARE;
    if(UTL::COM::Comparator(INIS::Get())(cache)) return VCR_DONTCARE;
    if(PcCompareCOMIdentity(cache,ICopMgr::Get()))
        return vehicle->IsActive()?VCR_WANT:VCR_DONTCARE;
    if(GRaceStatus::Exists()
        &&static_cast<const void*>(cache)==static_cast<const void*>(&GRaceStatus::Get()))
        return VCR_DONTCARE;
    return VCR_DONTCARE;
}

void AITrafficManager::OnAttached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle) mVehicles.push_back(vehicle);
}

void AITrafficManager::OnDetached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle)
    {
        TrafficList::iterator found=std::find(mVehicles.begin(),mVehicles.end(),vehicle);
        if(found!=mVehicles.end()) mVehicles.erase(found);
    }
}

float AITrafficManager::ComputeDensity() const
{
    if (INIS::Exists()) return 0.0f;
    if ((ICopMgr::Exists()&&ICopMgr::Get()->IsCopRequestPending())) return 0.0f;
    if(SkipFE&&!SkipFEDisableTraffic)
        return PcClampScalarUpperFirst(static_cast<float>(static_cast<float>(SkipFETrafficDensity)
            *0.009999999776482582f),0.0f,1.0f);
    float density=0.0f;
    if(GRaceStatus::Exists())
    {
        const int mode=static_cast<int>(GRaceStatus::Get().GetPlayMode());
        if(mode==1)
            density=PcClampScalarUpperFirst(static_cast<float>(static_cast<float>(GRaceStatus::Get().GetTrafficDensity())
                *0.009999999776482582f),0.0f,1.0f);
        else if(mode==0) density=1.0f;
    }
    if(IPursuit::Count()) density*=0.75f;
    return static_cast<float>(density);
}


// Native00433020..00433026; installed IVehicleCache table008921CC, entry+4.
const char* AITrafficManager::PcGetVehicleCacheName() const
{
    return "AITrafficManager";
}

// Whole traffic selection/spawn chain, with current typed code and storage owners.
#include "../../Physics/PVehicle.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../World/TrackPath.hpp"
#include "../../World/WCollisionMgr.h"
#include "../../Generated/Messages/MSetTrafficSpeed.h"
#include "../../../libs/support/utility/UVectorMath.h"
#include <new>
#include <cstddef>
float PcScalarMinimum(float,float);
typedef UTL::Collections::ListableSet<IVehicle,20,eVehicleList,VEHICLE_MAX> TrafficVehicleLists;
typedef UTL::Collections::Listable<ITrafficCenter,8> TrafficCenterLists;


static const float trafficOffScreenDistanceValues[11]={130.0f,120.0f,110.0f,100.0f,90.0f,80.0f,70.0f,60.0f,55.0f,45.0f,40.0f};
static const float trafficOffScreenTimeValues[11]={12.0f,10.0f,9.0f,8.0f,7.0f,6.5f,6.0f,5.5f,5.0f,4.5f,4.0f};
static Table TrafficOffScreenDistance(trafficOffScreenDistanceValues,11,0.0f,1.0f);
static Table TrafficOffScreenTime(trafficOffScreenTimeValues,11,0.0f,1.0f);

bool AITrafficManager::ValidateVehicle(IVehicle* ivehicle,float density) const
{
    if (!ivehicle) return false;
    bool remove=ivehicle->IsOffWorld();
    if (!remove) {
        const float maximum_time=TrafficOffScreenTime.GetValue(density);
        const float maximum_distance=TrafficOffScreenDistance.GetValue(density);
        remove=ivehicle->GetOffscreenTime()>maximum_time && Sim::DistanceToCamera(ivehicle->GetPosition())>maximum_distance;
    }
    IArticulatedVehicle* articulated=ivehicle->PcQueryInterface<IArticulatedVehicle>();
    if (articulated) {
        IVehicle* trailer=articulated->GetTrailer();
        if (trailer && ValidateVehicle(trailer,density)) return true;
    }
    if (remove) {
        IModel* model=ivehicle->GetSimable()->GetModel();
        if (model) {
            PartChecker checker;
            PartChecker* result=static_cast<PartChecker*>(model->EnumerateChildren(&checker));
            if (result->Valid) return true;
        }
    }
    return !remove;
}

void AITrafficManager::FlushAllTraffic(bool force)
{
    for (TrafficList::iterator it=mVehicles.begin();it!=mVehicles.end();++it) {
        IVehicle* vehicle=*it;
        if (force) {
            ISimable* simable=vehicle->PcQueryInterface<ISimable>();
            if (simable) simable->Kill();
        } else if (vehicle->IsActive()) vehicle->GetAIVehiclePtr()->UnSpawn();
    }
    if (force) mVehicles.clear();
    if (mPattern.GetCollection()) {
        const unsigned int count=mPattern.Num_Vehicles();
        for (unsigned int index=0;index<count && index<10;++index)
            mPatternTimer[index]=bRandom(1.0f)*mPattern.Vehicles(index).Rate;
    }
}

unsigned int AITrafficManager::PatternMap::Find(int hash) const
{
    const_iterator first=begin();
    unsigned int count=size();
    while (count) {
        const unsigned int half=count/2;
        const_iterator middle=first+half;
        if (middle->BHash<hash) { first=middle+1;count-=half+1; }
        else count=half;
    }
    return first!=end() && first->BHash==hash?first->CollectionKey:0;
}

bool AITrafficManager::ChoosePattern()
{
    mOncommingChance=0.5f;
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing &&
        GRaceStatus::Get().GetTrafficPattern()) {
        SetTrafficPattern(GRaceStatus::Get().GetTrafficPattern());
        return mPattern.GetCollection()!=0;
    }
    UMath::Vector3 position=UMath::Vector3::kZero;
    float count=0.0f;
    const TrafficCenterLists::List& centers=ITrafficCenter::GetList();
    for (ITrafficCenter* const* it=centers.begin();it!=centers.end();++it) {
        UMath::Matrix4 basis;
        UMath::Vector3 velocity;
        if ((*it)->GetTrafficBasis(basis,velocity)) {
            position.x+=basis.v3.x;
            position.y+=basis.v3.y;
            position.z+=basis.v3.z;
            count+=1.0f;
        }
    }
    if (count>0.0f) {
        const bVector2 point(position.z/count, -position.x/count);
        const TrackPathZone* zone=TheTrackPathManager.FindZone(&point,TRACK_PATH_ZONE_TRAFFIC_PATTERN,0);
        if (zone) SetTrafficPattern(mPatternMap.Find(zone->Data[0]));
    }
    return mPattern.GetCollection()!=0;
}

bool AITrafficManager::FindCollisions(const UMath::Vector3& spawnpoint) const
{
    WCollisionMgr collision(0,3);
    float height;
    if (!collision.GetWorldHeightAtPointRigorous(spawnpoint,height,0)) return true;
    const TrafficCenterLists::List& centers=ITrafficCenter::GetList();
    for (ITrafficCenter* const* it=centers.begin();it!=centers.end();++it) {
        UMath::Matrix4 basis;
        UMath::Vector3 velocity;
        if ((*it)->GetTrafficBasis(basis,velocity)) {
            const float dx=(basis.v3.x)-spawnpoint.x;
            const float dz=(basis.v3.z)-spawnpoint.z;
            if (dx*dx+dz*dz<90000.0f) return true;
        }
    }
    const TrafficVehicleLists::List& vehicles=IVehicle::GetList(VEHICLE_ALL);
    for (IVehicle* const* it=vehicles.begin();it!=vehicles.end();++it) {
        IVehicle* vehicle=*it;
        if (vehicle->IsActive()) {
            const UMath::Vector3& other=vehicle->GetPosition();
            const float dx=(other.x)-spawnpoint.x;
            const float dz=(other.z)-spawnpoint.z;
            if (dx*dx+dz*dz<400.0f) return true;
        }
    }
    return false;
}

bool AITrafficManager::FindSpawnPoint(WRoadNav& nav) const
{
    RandomSortTCDir=!RandomSortTCDir;
    TrafficCenterLists::List& centers=ITrafficCenter::GetList();
    std::sort(centers.begin(),centers.end(),RandomSortTC);
    nav.Reset();
    for (ITrafficCenter** it=centers.begin();it!=centers.end();++it) {
        UMath::Matrix4 basis;
        UMath::Vector3 velocity;
        if (!(*it)->GetTrafficBasis(basis,velocity)) continue;
        UMath::Vector3 forward={basis.v2.x,basis.v2.y,basis.v2.z};
        const float turns=(bRandom(2.0f)-1.0f)*0.125f;
        UMath::Matrix4 rotation;
        VU0_MATRIX4setyrot(rotation,turns);
        const UMath::Vector3 direction={
            static_cast<float>(((rotation.v2.x)*forward.z+
                (rotation.v1.x)*forward.y)+(rotation.v0.x)*forward.x),
            static_cast<float>(((rotation.v2.y)*forward.z+
                (rotation.v1.y)*forward.y)+(rotation.v0.y)*forward.x),
            static_cast<float>(((rotation.v2.z)*forward.z+
                (rotation.v1.z)*forward.y)+(rotation.v0.z)*forward.x)};
        forward=direction;
        const long double jitter=((bRandom(2.0f))-1.0f)*50.0f;
        const float projected_speed=static_cast<float>(((velocity.z)*forward.z+
            (velocity.y)*forward.y)+(velocity.x)*forward.x);
        const long double distance=jitter+(projected_speed>0.0f?projected_speed:0.0f)+350.0f;
        const UMath::Vector3 position={static_cast<float>(forward.x*distance+basis.v3.x),
            static_cast<float>(forward.y*distance+basis.v3.y),static_cast<float>(forward.z*distance+basis.v3.z)};
        float chance=projected_speed*0.02f;
        if (chance>1.0f) chance=1.0f;
        if (chance<0.0f) chance=0.0f;
        if (bRandom(1.0f)<=(chance)*-0.5f+1.0f)
            { const UMath::Vector3 value = {-forward.x,-forward.y,-forward.z}; forward = value; }
        nav.InitAtPoint(position,forward,false,1.0f);
        if (nav.IsValid() && nav.CanTrafficSpawn() && CheckRace(nav) && !FindCollisions(nav.GetPosition())) return true;
    }
    return false;
}

IVehicle* AITrafficManager::GetAvailableTrafficVehicle(unsigned int key,bool makenew)
{
    if (!key) return 0;
    for (TrafficList::iterator it=mVehicles.begin();it!=mVehicles.end();++it) {
        IVehicle* vehicle=*it;
        if ((!vehicle->IsActive() || vehicle->IsLoading()) && vehicle->GetVehicleKey()==key) return vehicle;
    }
    if (!makenew) return 0;
    const UMath::Vector3 forward={0.0f,0.0f,1.0f};
    const UMath::Vector3 position=UMath::Vector3::kZero;
    const VehicleParams params(this,DRIVER_TRAFFIC,key,forward,position,0,0,0);
    ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
    if (!simable) return 0;
    Attach(simable);
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    if (!vehicle) return 0;
    vehicle->GetAIVehiclePtr()->UnSpawn();
    mNewInstanceTimer=0.0f;
    return vehicle;
}

bool AITrafficManager::SpawnTraffic()
{
    const volatile float trafficSpeedScale = 0.75f;
    if (!mPattern.GetCollection()) return false;
    if (!NeedsTraffic()) return false;
    if (!FindSpawnPoint(mNav)) return false;
    const unsigned int key=NextSpawn();
    if (!key) return false;
    IVehicle* vehicle=GetAvailableTrafficVehicle(key,mNewInstanceTimer>mPattern.SpawnTime());
    if (!vehicle) return false;
    if (vehicle->IsLoading()) return false;
    IVehicleAI* ai=vehicle->GetAIVehiclePtr();
    if (!ai->ResetVehicleToRoadNav(&mNav)) return false;
    ai->SetSpawned();
    vehicle->Activate();
    ITrafficAI* traffic_ai=vehicle->PcQueryInterface<ITrafficAI>();
    if (traffic_ai) {
        const float highway=mPattern.SpeedHighway();
        const float street=mPattern.SpeedStreet();
        const float minimum=street<highway?street:highway;
        traffic_ai->StartDriving(static_cast<float>((minimum)*0.4470300078392029f*trafficSpeedScale));
    }
    MSetTrafficSpeed message(mPattern.SpeedStreet(),mPattern.SpeedHighway(),0);
    message.SetID(vehicle->GetSimable()->GetWorldID());
    message.Post(UCrc32("AIAction"));
    const unsigned int vehicle_key=vehicle->GetVehicleKey();
    const unsigned int count=mPattern.Num_Vehicles();
    for (unsigned int index=0;index<count && index<10;++index)
        if (mPattern.Vehicles(index).Vehicle.GetCollectionKey()==vehicle_key) mPatternTimer[index]=0.0f;
    return true;
}
