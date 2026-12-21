#include "../Behavior.h"
#include "../PhysicsObject.h"
#include "../../Sim/SimTypes.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/INISCarControl.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/Itransmission.h"
#include "DrawVehicle.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Render/RenderConn.h"
#include "../../../libs/support/utility/UStandard.h"
class ISuspension; class IDamageable; class IDamageableVehicle; class IRBVehicle;
class INISCarControl; class ISpikeable;
// Original named class/member order; complete native extent0xBC.
class DrawCar : public DrawVehicle
{
public:
    typedef DrawVehicle Base;
    typedef UTL::Std::map<UCrc32,int,_type_map> Parts;
protected:
    DrawCar(const BehaviorParams&,CarRenderUsage);
    virtual ~DrawCar();
    virtual void HidePart(const UCrc32&);
    virtual bool IsPartVisible(const UCrc32&) const;
    virtual void ShowPart(const UCrc32&);
    virtual bool InView() const;
    virtual bool IsRenderable() const;
    virtual float DistanceToView() const;
    virtual void Reset();
    virtual void OnTaskSimulate(float);
    virtual bool OnService(HSIMSERVICE,Sim::Packet*);
    virtual void OnBehaviorChange(const UCrc32&);
    virtual void ReleaseChildModels();
    virtual void ReleaseModel();
    virtual void HideModel();
    virtual bool IsHidden() const;
    virtual void OnService(RenderConn::Pkt_Car_Service&);
    HSIMSERVICE mRenderService;
private:
    ISuspension* mSuspension;
    IDamageable* mDamage;
    IVehicle* mVehicle;
    IDamageableVehicle* mVehicleDamage;
    IRBVehicle* mRBVehicle;
    INISCarControl* mNIS;
    ISpikeable* mSpikeDamage;
    Parts mParts;
    bool mInView;
    float mDistanceToView;
    bool mHidden;
};

// PC006BBBA0; original DrawCar.cpp own definition.
bool DrawCar::InView() const
{
    return mInView;
}

// PC006BBBB0; original DrawCar.cpp own definition.
bool DrawCar::IsRenderable() const
{
    return CheckService(mRenderService)==Sim::CONNSTATUS_READY;
}

// PC006BBBD0; original DrawCar.cpp own definition.
float DrawCar::DistanceToView() const
{
    return mDistanceToView;
}

// PC006BBBE0; original DrawCar.cpp own definition.
void DrawCar::Reset()
{
    
}

// PC006BBBF0; original DrawCar.cpp own definition.
void DrawCar::OnTaskSimulate(float)
{
    
}

// PC00693AF0; original DrawCar.cpp own definition.
bool DrawCar::IsHidden() const
{
    return mHidden || !GetVehicle()->IsActive() || IsPaused();
}

// PC00693B20; original DrawCar.cpp own definition.
void DrawCar::HideModel()
{
    GetVehicle()->Deactivate();
    mHidden=true;
}

// PC00693B40; original DrawCar.cpp own definition.
void DrawCar::ReleaseModel()
{
    ReleaseChildModels();
    if(mRenderService) { CloseService(mRenderService); mRenderService=0; }
}

// PC00693B70; original DrawCar.cpp own definition.
bool DrawCar::OnService(HSIMSERVICE connection,Sim::Packet* packet)
{
    if(connection==mRenderService)
    {
        if(!IsHidden()) { OnService(*static_cast<RenderConn::Pkt_Car_Service*>(packet)); return true; }
        mInView=false;
    }
    return false;
}

#include "../../interfaces/simables/IEngineDamage.h"
#include "../../generated/attribsys/classes/pvehicle.h"
class ITransmission;
class IEngine;
// Original CPP-local types FDR24; complete native derived extents are verified
// independently at their actual allocating factories.
class DrawTraffic : public DrawCar {
public:
    typedef DrawCar Base;
    ~DrawTraffic() ;
    static Behavior* Construct(const BehaviorParams&);
protected:
    DrawTraffic(const BehaviorParams&);
};
class DrawPerformanceCar : public DrawCar {
public:
    typedef DrawCar Base;
    ~DrawPerformanceCar() ;
protected:
    DrawPerformanceCar(const BehaviorParams&,CarRenderUsage);
    void OnService(RenderConn::Pkt_Car_Service&) ;
    void OnBehaviorChange(const UCrc32&) ;
private:
    ITransmission* mTransmission;
    IEngine* mEngine;
};
class DrawNISCar : public DrawPerformanceCar {
public:
    typedef DrawPerformanceCar Base;
    ~DrawNISCar() ;
    static Behavior* Construct(const BehaviorParams&);
protected:
    DrawNISCar(const BehaviorParams&);
};
class DrawCopCar : public DrawPerformanceCar {
public:
    typedef DrawPerformanceCar Base;
    ~DrawCopCar() ;
    static Behavior* Construct(const BehaviorParams&);
protected:
    DrawCopCar(const BehaviorParams&);
};
class DrawRaceCar : public DrawPerformanceCar {
public:
    typedef DrawPerformanceCar Base;
    ~DrawRaceCar() ;
    static Behavior* Construct(const BehaviorParams&);
protected:
    DrawRaceCar(const BehaviorParams&,CarRenderUsage);
    void OnService(RenderConn::Pkt_Car_Service&) ;
    void OnBehaviorChange(const UCrc32&) ;
private:
    IEngineDamage* mEngineDamage;
};

DrawCar::DrawCar(const BehaviorParams& params,CarRenderUsage usage)
    : DrawVehicle(params),mRenderService(0),mParts(),mInView(false),
      mDistanceToView(0.0f),mHidden(false)
{
    mVehicle=GetOwner()->PcQueryInterface<IVehicle>();
    mSuspension=GetOwner()->PcQueryInterface<ISuspension>();
    mDamage=GetOwner()->PcQueryInterface<IDamageable>();
    mSpikeDamage=GetOwner()->PcQueryInterface<ISpikeable>();
    mVehicleDamage=GetOwner()->PcQueryInterface<IDamageableVehicle>();
    mRBVehicle=GetOwner()->PcQueryInterface<IRBVehicle>();
    mNIS=GetOwner()->PcQueryInterface<INISCarControl>();
    if(mSuspension) {
        const char* model=GetVehicle()->GetVehicleAttributes().MODEL().GetString();
        if(!model) model="";
        RenderConn::Pkt_Car_Open packet(model,GetOwner()->GetWorldID(),usage,
            GetVehicle()->GetCustomizations(),GetOwner()->GetAttributes().GetCollection(),
            GetVehicle()->IsSpooled());
        mRenderService=OpenService(UCrc32(0x804C146Eu),&packet);
    }
}

DrawPerformanceCar::DrawPerformanceCar(const BehaviorParams& params,CarRenderUsage usage)
    : DrawCar(params,usage)
{
    mTransmission=GetOwner()->PcQueryInterface<ITransmission>();
    mEngine=GetOwner()->PcQueryInterface<IEngine>();
}

DrawPerformanceCar::~DrawPerformanceCar() {}
DrawTraffic::~DrawTraffic() {}
DrawNISCar::~DrawNISCar() {}
DrawCopCar::~DrawCopCar() {}
static_assert(sizeof(DrawCar)==0xBC,"PC complete draw-car extent");
static_assert(sizeof(DrawPerformanceCar)==0xC4,"PC complete performance-draw extent");


DrawTraffic::DrawTraffic(const BehaviorParams& params) : DrawCar(params,static_cast<CarRenderUsage>(4)) {}


DrawNISCar::DrawNISCar(const BehaviorParams& params) : DrawPerformanceCar(params,static_cast<CarRenderUsage>(6)) {}


DrawCopCar::DrawCopCar(const BehaviorParams& params) : DrawPerformanceCar(params,static_cast<CarRenderUsage>(3)) {}


void DrawRaceCar::OnService(RenderConn::Pkt_Car_Service& pkt)
{
    DrawPerformanceCar::OnService(pkt);
    if (mEngineDamage) pkt.SetEngineBlown(mEngineDamage->IsBlown());
}

bool DrawCar::IsPartVisible(const UCrc32& name) const
{
    Parts::const_iterator iter=mParts.find(name);
    if (iter==mParts.end()) return true;
    return false;
}

void DrawCar::HidePart(const UCrc32& name)
{
    Parts::iterator iter=mParts.find(name);
    if(iter==mParts.end())
        mParts[name]=1;
    else
        ++iter->second;
}

void DrawCar::ShowPart(const UCrc32& name)
{
    Parts::iterator iter=mParts.find(name);
    if(iter!=mParts.end())
    {
        --iter->second;
        if(iter->second<=0)
            mParts.erase(iter);
    }
}

DrawCar::~DrawCar()
{
    if(mRenderService)
    {
        CloseService(mRenderService);
        mRenderService=0;
    }
}

void DrawCar::ReleaseChildModels()
{
    DrawVehicle::ReleaseChildModels();
    mParts.clear();
}


void DrawCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
        GetOwner()->PcQueryInterface<INISCarControl>(&mNIS);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
        GetOwner()->PcQueryInterface<IRBVehicle>(&mRBVehicle);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_DAMAGE.GetHash32())
    {
        GetOwner()->PcQueryInterface<IDamageable>(&mDamage);
        GetOwner()->PcQueryInterface<IDamageableVehicle>(&mVehicleDamage);
        GetOwner()->PcQueryInterface<ISpikeable>(&mSpikeDamage);
    }
}


void DrawPerformanceCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<ITransmission>(&mTransmission);
        GetOwner()->PcQueryInterface<IEngine>(&mEngine);
    }
    DrawCar::OnBehaviorChange(mechanic);
}


void DrawRaceCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
        GetOwner()->PcQueryInterface<IEngineDamage>(&mEngineDamage);
    DrawPerformanceCar::OnBehaviorChange(mechanic);
}


void DrawPerformanceCar::OnService(RenderConn::Pkt_Car_Service& pkt)
{
    DrawCar::OnService(pkt);
    if(!mEngine || !mTransmission)return;
    pkt.SetGear(mTransmission->GetGear());
    pkt.SetShiftStatus(mTransmission->GetShiftStatus());
    pkt.SetNOS(mEngine->IsNOSEngaged());
    if(mTransmission->GetGear()>1 && !GetVehicle()->IsStaging())return;
    IEngine* rpmEngine=mEngine;
    const float maxRPM=rpmEngine->GetMaxRPM();
    const float minRPM=rpmEngine->GetMinRPM();
    const float rpm=rpmEngine->GetRPM();
    const float engineSpeed=PcClampedRangeFraction(rpm,minRPM,maxRPM);
    const float maxPower=mEngine->GetMaxHorsePower();
    const float minPower=mEngine->GetMinHorsePower();
    const float power=mEngine->GetHorsePower();
    pkt.SetEnginePower(PcClampedRangeFraction(power,minPower,maxPower));
    pkt.SetEngineSpeed(engineSpeed);
}

#include "RigidBody.h"
namespace Dynamics { namespace Articulation { bool IsJoined(const IEntity*); } }
namespace VehicleFX {
struct Maps { ID id; Attrib::StringKey name; unsigned int marker; };
Maps* GetMaps();
}

void DrawCar::OnService(RenderConn::Pkt_Car_Service& packet)
{
    mInView=packet.InView();
    mDistanceToView=packet.DistanceToView();
    if (mRBVehicle) {
        const eInvulnerablitiy invulnerable=mRBVehicle->GetInvulnerability();
        if (invulnerable>0 && invulnerable<=2) packet.SetFlashing(true);
    }
    for (VehicleFX::Maps* map=VehicleFX::GetMaps();map->id!=0;++map) {
        if (!map->marker) continue;
        if (mVehicleDamage && mVehicleDamage->IsLightDamaged(map->id))
            packet.SetBrokenLightState(map->id,true);
        else packet.SetLightState(map->id,mVehicle->IsGlareOn(map->id));
    }
    IDynamicsEntity* dynamics=GetOwner()->PcQueryInterface<IDynamicsEntity>();
    if (dynamics && Dynamics::Articulation::IsJoined(dynamics)) {
        packet.SetExtraBodyRoll(0.0f);
        packet.SetExtraBodyPitch(0.0f);
    }
    else if (mSuspension) {
        const float motion=mSuspension->GetRenderMotion();
        packet.SetExtraBodyPitch(motion);
        packet.SetExtraBodyRoll(motion);
    }
    if (mDamage) {
        packet.SetDamage(mDamage->GetZoneDamage());
        packet.SetHealth(mDamage->GetHealth());
    }
    for (Parts::iterator part=mParts.begin();part!=mParts.end();++part)
        packet.HidePart(part->first);
    if (mSuspension) {
        (void)GetOwner()->GetRigidBody();
        for (unsigned int wheel=0;wheel<mSuspension->GetNumWheels();++wheel) {
            (void)mSuspension->GetWheelVelocity(wheel);
            (void)mSuspension->GetWheelLocalPos(wheel);
            float steering=mSuspension->GetWheelSteer(wheel)*6.2831854820251465f;
            if (!(steering<3.1415927410125732f)) steering=3.1415927410125732f;
            else if (steering<-3.1415927410125732f) steering=-3.1415927410125732f;
            const float compression=mSuspension->GetCompression(wheel);
            const float height=mSuspension->GetRideHeight(wheel);
            const float radius=mSuspension->GetWheelRadius(wheel);
            const float displaced=radius+(compression-height);
            const float angularVelocity=mSuspension->GetWheelAngularVelocity(wheel);
            const float rollingRadius=mSuspension->GetWheelRadius(wheel);
            bool grounded=false;
            float skid=0.0f,slip=0.0f;
            if (mSuspension->IsWheelOnGround(wheel)) {
                const float wheelSkid=mSuspension->GetWheelSkid(wheel);
                skid=wheelSkid<0.0f?-wheelSkid:wheelSkid;
                const float wheelSlip=mSuspension->GetWheelSlip(wheel);
                const float signedSlip=wheelSlip<0.0f?-wheelSlip:wheelSlip;
                const float tolerated=mSuspension->GetToleratedSlip(wheel);
                slip=signedSlip>tolerated?signedSlip-tolerated:0.0f;
                grounded=true;
            }
            const unsigned int index=wheel<2 ? (wheel&1u) : (((~wheel)&1u)|2u);
            const RenderConn::eTireIdx tire=static_cast<RenderConn::eTireIdx>(index);
            if (wheel<2) packet.SetSteering(tire,steering);
            if (mSpikeDamage && mSpikeDamage->GetTireDamage(wheel)==2)
                packet.SetTireBlowOut(tire);
            packet.SetWheelSlip(tire,slip);
            packet.SetWheelSpeed(tire,rollingRadius*angularVelocity);
            packet.SetWheelCompression(tire,displaced);
            packet.SetWheelSkid(tire,skid);
            packet.SetWheelOnGround(tire,grounded);
        }
    }
    if (mNIS) {
        packet.SetAnimatedPitch(mNIS->GetAnimPitch());
        packet.SetAnimatedRoll(mNIS->GetAnimRoll());
        packet.SetAnimatedShake(mNIS->GetAnimShake());
    }
}

DrawRaceCar::DrawRaceCar(const BehaviorParams& params,CarRenderUsage usage)
    : DrawPerformanceCar(params,usage),
      mEngineDamage(GetOwner()->PcQueryInterface<IEngineDamage>())
{
}

DrawRaceCar::~DrawRaceCar() {}
static_assert(sizeof(DrawTraffic)==0xBC,"Traffic draw allocation");
static_assert(sizeof(DrawNISCar)==0xC4,"NIS draw allocation");
static_assert(sizeof(DrawCopCar)==0xC4,"Cop draw allocation");
static_assert(sizeof(DrawRaceCar)==0xC8,"Race car draw allocation");

Behavior* DrawTraffic::Construct(const BehaviorParams& params)
{
    return new DrawTraffic(params);
}

Behavior* DrawNISCar::Construct(const BehaviorParams& params)
{
    return new DrawNISCar(params);
}

Behavior* DrawCopCar::Construct(const BehaviorParams& params)
{
    return new DrawCopCar(params);
}

Behavior* DrawRaceCar::Construct(const BehaviorParams& params)
{
    ISimable* owner=static_cast<ISimable*>(params.fowner);
    IVehicle* vehicle=owner->PcQueryInterface<IVehicle>();
    if (!vehicle)
        return 0;
    const DriverClass driver=vehicle->GetDriverClass();
    const CarRenderUsage usage=static_cast<CarRenderUsage>(
        driver==DRIVER_HUMAN ? 0 : (driver==DRIVER_REMOTE ? 1 : 2));
    return new DrawRaceCar(params,usage);
}

Behavior::Prototype __DrawTraffic(UCrc32("DrawTraffic"),&DrawTraffic::Construct);
Behavior::Prototype __DrawNISCar(UCrc32("DrawNISCar"),&DrawNISCar::Construct);
Behavior::Prototype __DrawCopCar(UCrc32("DrawCopCar"),&DrawCopCar::Construct);
Behavior::Prototype __DrawRaceCar(UCrc32("DrawRaceCar"),&DrawRaceCar::Construct);
