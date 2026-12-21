#include "../Behavior.h"
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/IResetable.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../misc/CookieTrail.h"
#include "../../Sim/SimSurface.h"
#include "../../Sim/Simulation.h"
#include "../../World/WWorldPos.h"
#include "../../world/TrackPath.hpp"
#include "../../Main/Event.h"
#include "../../world/WRoadNetwork.h"
#include "../../world/WCollisionMgr.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simables/IAI.h"
#include <cmath>

class EVehicleReset : public Event
{
public:
    // Original nested type record 0x012389D8.
    struct StaticData : public Event::StaticData
    {
        unsigned int fhSimable;
        UMath::Vector3 fFrom;
        UMath::Vector3 fTo;
    };
    EVehicleReset(unsigned int phSimable, UMath::Vector3 pFrom, UMath::Vector3 pTo);
    virtual ~EVehicleReset();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    UMath::Vector3 fFrom;
    UMath::Vector3 fTo;
};
struct ResetCookie {
    UMath::Vector3 position;
    unsigned int flags;
    UMath::Vector3 direction;
    float time;
};
class ResetCar : protected VehicleBehavior,protected IResetable {
public:
    static Behavior* Construct(const BehaviorParams&);
    ResetCar(const BehaviorParams&);
    ~ResetCar() ;
    bool HasResetPosition() ;
    bool ResetVehicle(bool) ;
    void SetResetPosition(const UMath::Vector3&,const UMath::Vector3&) ;
    bool OnTask(HSIMTASK,float) ;
    void ClearResetPosition() ;
protected:
    void OnBehaviorChange(const UCrc32&) ;
    void Reset() ;
private:
    bool FindNearestRoad(ResetCookie*) const;
    void Check(float);
    bool ValidTerrain(unsigned int) const;
    bool CanRecord() const;
    bool ShouldReset() const;
    void TrackState(float);
    bool CheckZone(eTrackPathZoneType);
    bool ResetTo(const UMath::Vector3&,const UMath::Vector3&,bool);
    float mFlippedOver;
    CookieTrail<ResetCookie,4> mCookies;
    ICollisionBody* mCollisionBody;
    ISuspension* mSuspension;
    IRBVehicle* mVehicleBody;
    HSIMTASK mCheckTask;
};


ResetCar::~ResetCar()
{
    RemoveTask(mCheckTask);
    if(mVehicleBody) mVehicleBody->SetInvulnerability(INVULNERABLE_NONE,0.0f);
}


bool ResetCar::HasResetPosition()
{
    return mCookies.Count()!=0;
}


void ResetCar::SetResetPosition(const UMath::Vector3& position,const UMath::Vector3& direction)
{
    ResetCookie cookie;
    mCookies.Clear();
    cookie.position=position;
    cookie.direction=direction;
    cookie.time=Sim::GetTime();
    cookie.flags=0;
    mCookies.AddNew(cookie);
}


void ResetCar::ClearResetPosition()
{
    mCookies.Clear();
}


bool ResetCar::ValidTerrain(unsigned int checktires) const
{
    if(mSuspension) {
        SimSurface surface(GetOwner()->GetWPos().GetSurface());
        if(surface==SimSurface::kNull) {
            unsigned int invalid=0;
            for(unsigned int i=0;i<mSuspension->GetNumWheels();++i)
                if(mSuspension->GetWheelRoadSurface(i)==SimSurface::kNull) ++invalid;
            if(invalid>=checktires) return false;
        }
    }
    return true;
}


bool ResetCar::CanRecord() const
{
    if(mCookies.Count()!=0) {
        const ResetCookie& cookie=mCookies.Newest();
        const UMath::Vector3& position=GetOwner()->GetPosition();
        float x=cookie.position.x-position.x,y=cookie.position.y-position.y,z=cookie.position.z-position.z;
        if((x*x+y*y)+z*z<4.0f) return false;
    }
    if(!ValidTerrain(0)) return false;
    if(mSuspension) {
        ISuspension* suspension=mSuspension;
        unsigned int wheels=suspension->GetNumWheels();
        if(static_cast<unsigned int>(suspension->GetNumWheelsOnGround())!=wheels) return false;
    }
    return true;
}


bool ResetCar::ShouldReset() const
{
    if(mCookies.Count()==0) return false;
    if(GetVehicle()->GetDriverClass()==DRIVER_HUMAN && !ValidTerrain(2)) return true;
    if (mFlippedOver>4.0f) return true;
    return false;
}


void ResetCar::TrackState(float dT)
{
    if(mSuspension) {
        ISuspension* suspension=mSuspension;
        int onGround=suspension->GetNumWheelsOnGround();
        unsigned int wheels=suspension->GetNumWheels();
        if(static_cast<unsigned int>(onGround)!=wheels && mCollisionBody && mCollisionBody->IsModeling()) {
            const UMath::Vector3& up=mCollisionBody->GetUpVector();
            const UMath::Vector4& normal=mCollisionBody->GetGroundNormal();
            float dot=(normal.z*up.z+normal.y*up.y)+normal.x*up.x;
            if(dot<0.5f && up.y<0.5f) { mFlippedOver+=dT; return; }
        }
    }
    mFlippedOver=0.0f;
}


void ResetCar::Check(float dT)
{
    TrackState(dT);
    if(!CheckZone(static_cast<eTrackPathZoneType>(1))) {
        if(CanRecord()) {
            UMath::Matrix4 matrix;
            GetOwner()->GetTransform(matrix);
            ResetCookie cookie;
            cookie.time=Sim::GetTime();
            cookie.position=reinterpret_cast<const UMath::Vector3&>(matrix.v3);
            cookie.direction=reinterpret_cast<const UMath::Vector3&>(matrix.v2);
            cookie.flags=1;
            mCookies.AddNew(cookie);
        } else if(ShouldReset()) ResetVehicle(false);
    }
}


bool ResetCar::OnTask(HSIMTASK task,float dT)
{
    if(task==mCheckTask) { if(!IsPaused()) Check(dT); return true; }
    return Sim::Object::OnTask(task,dT);
}


void ResetCar::Reset()
{
    if(mVehicleBody) mVehicleBody->SetInvulnerability(INVULNERABLE_NONE,0.0f);
    mCookies.Clear();
    mFlippedOver=0.0f;
}


bool ResetCar::ResetTo(const UMath::Vector3& position,const UMath::Vector3& direction,bool manual)
{
    UMath::Vector3 previous=GetOwner()->GetPosition();
    if (GetVehicle()->SetVehicleOnGround(position,direction)) {
        new EVehicleReset(reinterpret_cast<unsigned int>(GetOwner()->GetInstanceHandle()),previous,position);
        mCookies.Clear();
        mFlippedOver=0.0f;
        if(mVehicleBody) mVehicleBody->SetInvulnerability(manual?INVULNERABLE_FROM_MANUAL_RESET:INVULNERABLE_FROM_RESET,2.0f);
        return true;
    }
    return false;
}


bool ResetCar::ResetVehicle(bool manual)
{
    if(manual && CheckZone(static_cast<eTrackPathZoneType>(2))) return true;
    if(HasResetPosition() && (!manual || !mVehicleBody || mVehicleBody->GetInvulnerability()==INVULNERABLE_NONE)) {
        ResetCookie cookie=mCookies.Oldest();
        if(cookie.flags&1u) FindNearestRoad(&cookie);
        if(ResetTo(cookie.position,cookie.direction,manual)) {
            mCookies.Clear(); mCookies.AddNew(cookie); return true;
        }
    }
    return false;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/ISuspension.h"

void ResetCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mCollisionBody);
        GetOwner()->PcQueryInterface<IRBVehicle>(&mVehicleBody);
    }
}

#include "../PhysicsObject.h"

ResetCar::ResetCar(const BehaviorParams& params)
    :VehicleBehavior(params,0),IResetable(params.fowner),mFlippedOver(0.0f),mCookies()
{
    mCheckTask=AddTask(UCrc32("Physics"),1.0f,0.0f,static_cast<Sim::TaskMode>(1));
    Sim::ProfileTask(mCheckTask,"ResetCar");
    GetOwner()->PcQueryInterface<ICollisionBody>(&mCollisionBody);
    GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    GetOwner()->PcQueryInterface<IRBVehicle>(&mVehicleBody);
}

bool ResetCar::CheckZone(eTrackPathZoneType type)
{
    const float x=-mCollisionBody->GetPosition().x;
    const float z=mCollisionBody->GetPosition().z;
    const bVector2 position2d(z, x);
    TrackPathZone* zone=TheTrackPathManager.FindZone(&position2d,type,0);
    if(!zone) return false;
    UMath::Vector3 reset_position;
    reset_position.x=-zone->Position.y;
    reset_position.y=0.0f;
    reset_position.z=zone->Position.x;
    UMath::Vector3 reset_dir;
    reset_dir.x=-zone->Direction.y;
    reset_dir.y=0.0f;
    reset_dir.z=zone->Direction.x;
    if (!(!(PcNormalizeUMathVector3InPlace(reset_dir)>0.000001f))) return ResetTo(reset_position,reset_dir,false);
    return false;
}

// Native006B0630..006B0692; original own definition01535504.
Behavior* ResetCar::Construct(const BehaviorParams& params)
{
    return new ResetCar(params);
}

// Native006A46F0..006A49B5; full original reset-to-road search. Navigation,
// barrier and height operations retain their native order and early exits.
bool ResetCar::FindNearestRoad(ResetCookie* cookie) const
{
    if(!GetOwner()->PcQueryInterface<IVehicleAI>())return false;
    WRoadNav nav;
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.SetLaneType(WRoadNav::kLaneReset);
    nav.SetRaceFilter(GRaceStatus::Exists()&&GRaceStatus::Get().GetActivelyRacing());
    UMath::Vector3 drive_dir=cookie->direction;
    nav.SetDecisionFilter(true);
    nav.InitAtPoint(cookie->position,drive_dir,false,1.0f);
    nav.SnapToSelectableLane();
    if(!nav.IsValid())return false;
    const float elevation_difference=(nav.GetPosition().y)-cookie->position.y;
    if(!(elevation_difference>= -6.0f && elevation_difference<=6.0f))return false;

    const bVector2 a(cookie->position.z, -cookie->position.x);
    const bVector2 b(nav.GetPosition().z, -nav.GetPosition().x);
    const int num_barriers=TheTrackPathManager.GetNumBarriers();
    for(int barrier_number=0;barrier_number<num_barriers;++barrier_number)
    {
        TrackPathBarrier* barrier=TheTrackPathManager.GetBarrier(barrier_number);
        if(barrier->Enabled && DoLinesIntersect(barrier->Points[0],barrier->Points[1],a,b))
            return false;
    }
    float worldHeight;
    if(!WCollisionMgr(0,3).GetWorldHeightAtPointRigorous(nav.GetPosition(),worldHeight,0))return false;
    if(!(std::fabs((cookie->position.y)-worldHeight)<3.5f))return false;
    cookie->position=nav.GetPosition();
    PcNormalizeUMathVector3Threshold(nav.GetForwardVector(),cookie->direction);
    const WRoadSegment* segment=nav.GetSegment();
    if(segment && segment->IsInRace() && static_cast<int>(nav.GetNodeInd())!=static_cast<int>(segment->RaceRouteForward()))
        PcNegateUMathVector3(cookie->direction);
    return true;
}

// Original015354D4; native CRT00888A30 and storage00938230.
Behavior::Prototype __ResetCar(UCrc32("ResetCar"),&ResetCar::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(ResetCar)==0xF8,"PC ResetCar allocation geometry");
#endif
