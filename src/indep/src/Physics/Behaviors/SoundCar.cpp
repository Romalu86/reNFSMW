#include "../Behavior.h"
namespace VehicleClass { extern const UCrc32 TRACTOR,TRAILER; }
#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include <new>
#include "../../interfaces/simables/IAudible.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/INISCarControl.h"
#include "../../interfaces/simables/ICarAudio.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../generated/attribsys/classes/engine.h"
#include "../../eaxsound/SoundConn.h"
class IEngine; class IInput; class ITransmission; class ISuspension; class INISCarControl;
class SoundCar : public VehicleBehavior,public ICarAudio,public IAudible {
public:
    SoundCar(const BehaviorParams&,Sound::Context);
protected:
    ~SoundCar() ;
    void Reset() ;
    void OnTaskSimulate(float) ;
    bool OnService(HSIMSERVICE,Sim::Packet*) ;
    void OnBehaviorChange(const UCrc32&) ;
    bool IsAudible() const ;
    float GetRPM() const ;
    virtual void OnService(SoundConn::Pkt_Car_Service&);
    virtual void OnServiceTire(SoundConn::Pkt_Car_Service&,unsigned int,Sound::WheelConfig);
private:
    HSIMSERVICE mSoundService;
    IEngine* mEngine;
    IInput* mInput;
    ITransmission* mTransmission;
    ISuspension* mSuspension;
    IVehicleAI* mAI;
    IHumanAI* mHumanAI;
    IDamageable* mDamage;
    float mSoundRPM;
    INISCarControl* mNIS;
    BehaviorSpecsPtr<Attrib::Gen::engine> mEngineInfo;
};
class SoundTraffic : public SoundCar {
public:
    ~SoundTraffic() ;
    SoundTraffic(const BehaviorParams&,Sound::Context);
    static Behavior* Construct(const BehaviorParams&);
    void OnService(SoundConn::Pkt_Car_Service&) ;
    void OnBehaviorChange(const UCrc32&) ;
private:
    void LocateTrailer();
    WUID mTrailer;
};
class SoundCop : public SoundCar {
public:
    ~SoundCop() ;
    static Behavior* Construct(const BehaviorParams&);
    void OnService(SoundConn::Pkt_Car_Service&) ;
    void OnBehaviorChange(const UCrc32&) ;
private:
    SoundCop(const BehaviorParams&);
    IPursuitAI* mPursuitAI;
    IDamageableVehicle* mVehicleDamage;
};
class SoundRacer : public SoundCar {
public:
    ~SoundRacer() ;
    SoundRacer(const BehaviorParams&,Sound::Context);
    static Behavior* Construct(const BehaviorParams&);
    void OnService(SoundConn::Pkt_Car_Service&) ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnServiceTire(SoundConn::Pkt_Car_Service&,unsigned int,Sound::WheelConfig) ;
private:
    IEngineDamage* mEngineDamage;
    ISpikeable* mSpikeDamage;
};


SoundTraffic::~SoundTraffic() {}
SoundCop::~SoundCop() {}
SoundRacer::~SoundRacer() {}

SoundCar::~SoundCar()
{
    if(mSoundService) CloseService(mSoundService);
}


void SoundCar::Reset()
{

}


void SoundCar::OnTaskSimulate(float dT )
{

}


bool SoundCar::IsAudible() const
{
    return CheckService(mSoundService)==Sim::CONNSTATUS_READY;
}


float SoundCar::GetRPM() const
{
    return mSoundRPM;
}


void SoundCar::OnServiceTire(SoundConn::Pkt_Car_Service& packet ,unsigned int wheel ,Sound::WheelConfig id )
{

}


bool SoundCar::OnService(HSIMSERVICE hCon,Sim::Packet* pkt)
{
    if(!INIS::Exists() && hCon==mSoundService && !IsPaused()) {
        OnService(*static_cast<SoundConn::Pkt_Car_Service*>(pkt));
        return true;
    }
    return false;
}


void SoundTraffic::OnService(SoundConn::Pkt_Car_Service& svc)
{
    SoundCar::OnService(svc);
    svc.SetTrailer(mTrailer);
}


void SoundCop::OnService(SoundConn::Pkt_Car_Service& svc)
{
    SoundCar::OnService(svc);
    if(mPursuitAI) {
        svc.SetSiren(mPursuitAI->GetSirenState());
        if(mPursuitAI->GetInFormation()) svc.SetHotPursuit(true);
        svc.SetTimeSinceSeen(mPursuitAI->GetTimeSinceTargetSeen());
    }
    if(mVehicleDamage && mVehicleDamage->IsLightDamaged(static_cast<VehicleFX::ID>(0x7000))) svc.SetSiren(Sound::SIREN_DIE);
}


void SoundRacer::OnServiceTire(SoundConn::Pkt_Car_Service& packet,unsigned int wheel,Sound::WheelConfig id)
{
    SoundCar::OnServiceTire(packet,wheel,id);
    if(mSpikeDamage) packet.SetTireBlown(id,mSpikeDamage->GetTireDamage(wheel));
}


void SoundRacer::OnService(SoundConn::Pkt_Car_Service& svc)
{
    SoundCar::OnService(svc);
    if(mEngineDamage) {
        if(mEngineDamage->IsBlown()) svc.SetEngineBlown(1);
        if(mEngineDamage->IsSabotaged()) svc.SetEngineBlown(2);
    }
}


SoundTraffic::SoundTraffic(const BehaviorParams& params,Sound::Context context)
    : SoundCar(params,context),mTrailer(0)
{
    LocateTrailer();
}


// R25 complete PC reconstruction; see lane/evidence audit.
void SoundCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if (mechanic.GetValue() == BEHAVIOR_MECHANIC_ENGINE.GetHash32()) {
        GetOwner()->PcQueryInterface(&mEngine);
        GetOwner()->PcQueryInterface(&mTransmission);
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_INPUT.GetHash32()) {
        GetOwner()->PcQueryInterface(&mInput);
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()) {
        GetOwner()->PcQueryInterface(&mSuspension);
        GetOwner()->PcQueryInterface(&mNIS);
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_DAMAGE.GetHash32()) {
        IDamageable* damage;
        GetOwner()->PcQueryInterface(&damage);
        mDamage=damage;
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_AI.GetHash32()) {
        GetOwner()->PcQueryInterface<IVehicleAI>(&mAI);
        GetOwner()->PcQueryInterface<IHumanAI>(&mHumanAI);
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundCop::OnBehaviorChange(const UCrc32& mechanic)
{
    SoundCar::OnBehaviorChange(mechanic);
    if (mechanic.GetValue() == BEHAVIOR_MECHANIC_AI.GetHash32()) {
        GetOwner()->PcQueryInterface<IPursuitAI>(&mPursuitAI);
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_DAMAGE.GetHash32()) {
        GetOwner()->PcQueryInterface<IDamageableVehicle>(&mVehicleDamage);
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundRacer::OnBehaviorChange(const UCrc32& mechanic)
{
    SoundCar::OnBehaviorChange(mechanic);
    if (mechanic.GetValue() == BEHAVIOR_MECHANIC_ENGINE.GetHash32()) {
        GetOwner()->PcQueryInterface<IEngineDamage>(&mEngineDamage);
    } else if (mechanic.GetValue() == BEHAVIOR_MECHANIC_DAMAGE.GetHash32()) {
        GetOwner()->PcQueryInterface<ISpikeable>(&mSpikeDamage);
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
SoundCop::SoundCop(const BehaviorParams& params)
    : SoundCar(params, Sound::CONTEXT_COP)
{
    GetOwner()->PcQueryInterface<IPursuitAI>(&mPursuitAI);
    GetOwner()->PcQueryInterface<IDamageableVehicle>(&mVehicleDamage);
}

// R25 complete PC reconstruction; see lane/evidence audit.
SoundRacer::SoundRacer(const BehaviorParams& params, Sound::Context ctx)
    : SoundCar(params, ctx)
{
    GetOwner()->PcQueryInterface<IEngineDamage>(&mEngineDamage);
    GetOwner()->PcQueryInterface<ISpikeable>(&mSpikeDamage);
}

// R25 complete PC reconstruction; see lane/evidence audit.
SoundCar::SoundCar(const BehaviorParams& params, Sound::Context ctx)
    : VehicleBehavior(params, 0), ICarAudio(params.fowner), IAudible(params.fowner),
      mSoundService(0), mSoundRPM(0.0f), mEngineInfo(GetOwner(), 0)
{
    GetOwner()->PcQueryInterface<IEngine>(&mEngine);
    GetOwner()->PcQueryInterface<IInput>(&mInput);
    GetOwner()->PcQueryInterface<ITransmission>(&mTransmission);
    GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    GetOwner()->PcQueryInterface<IDamageable>(&mDamage);
    GetOwner()->PcQueryInterface<IVehicleAI>(&mAI);
    GetOwner()->PcQueryInterface<IHumanAI>(&mHumanAI);
    GetOwner()->PcQueryInterface<INISCarControl>(&mNIS);
    mSoundRPM = mEngineInfo.IDLE();
    ISimable* nativeOwner = GetOwner();
    IVehicle* nativeVehicle = GetVehicle();
    HSIMABLE nativeHandle = nativeOwner->GetInstanceHandle();
    const Attrib::Collection* nativeSpec = nativeOwner->GetAttributes().mCollection;
    const bool nativeSpool = nativeVehicle->IsSpooled();
    const WUID nativeWorldID = nativeOwner->GetWorldID();
    SoundConn::Pkt_Car_Open pkt(nativeSpec, nativeWorldID, ctx, nativeSpool, nativeHandle);
    mSoundService = OpenService(UCrc32(0xA3F44E2Eu), &pkt);
}

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(VehicleBehavior) == 0x4C, "PC VehicleBehavior storage extent");
static_assert(sizeof(SoundCar) == 0x98, "PC SoundCar storage extent");
static_assert(sizeof(SoundTraffic) == 0x9C, "PC SoundTraffic storage extent");
static_assert(sizeof(SoundCop) == 0xA0, "PC SoundCop storage extent");
static_assert(sizeof(SoundRacer) == 0xA0, "PC SoundRacer storage extent");
static_assert(sizeof(SoundCar) - sizeof(VehicleBehavior) == 0x4C, "Recovered SoundCar payload extent");
static_assert(sizeof(SoundTraffic) - sizeof(VehicleBehavior) == 0x50, "Recovered SoundTraffic payload extent");
static_assert(sizeof(SoundCop) - sizeof(VehicleBehavior) == 0x54, "Recovered SoundCop payload extent");
static_assert(sizeof(SoundRacer) - sizeof(VehicleBehavior) == 0x54, "Recovered SoundRacer payload extent");
#endif

// R25 complete PC reconstruction; see lane/evidence audit.
Behavior* SoundCop::Construct(const BehaviorParams& params)
{
    return new SoundCop(params);
}

// R25 complete PC reconstruction; see lane/evidence audit.
Behavior* SoundTraffic::Construct(const BehaviorParams& params)
{
    ISimable* isimable = static_cast<ISimable*>(params.fowner);
    IVehicle* nativeVehicle = isimable->PcQueryInterface<IVehicle>();
    if (!nativeVehicle) return 0;
    Sound::Context ctx = Sound::CONTEXT_TRAFFIC;
    const unsigned int nativeClass = nativeVehicle->GetVehicleClass().GetValue();
    if (nativeClass == VehicleClass::TRACTOR.GetValue()) ctx = Sound::CONTEXT_TRACTOR;
    else if (nativeClass == VehicleClass::TRAILER.GetValue()) ctx = Sound::CONTEXT_TRAILER;
    return new SoundTraffic(params, ctx);
}

// R25 complete PC reconstruction; see lane/evidence audit.
Behavior* SoundRacer::Construct(const BehaviorParams& params)
{
    ISimable* isimable = static_cast<ISimable*>(params.fowner);
    IVehicle* nativeVehicle = isimable->PcQueryInterface<IVehicle>();
    if (!nativeVehicle) return 0;
    const Sound::Context nativeContext = static_cast<Sound::Context>(nativeVehicle->GetDriverClass() != 0);
    return new SoundRacer(params, nativeContext);
}
// R25 complete PC reconstruction; see lane/evidence audit.
void SoundTraffic::LocateTrailer()
{
    ISimable* nativeOwner = GetOwner();
    mTrailer = 0;
    IArticulatedVehicle* nativeArticulated;
    nativeOwner->PcQueryInterface(&nativeArticulated);
    if (nativeArticulated) {
        IVehicle* nativeTrailer = nativeArticulated->GetTrailer();
        if (nativeTrailer) mTrailer = nativeTrailer->GetSimable()->GetWorldID();
    }
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundTraffic::OnBehaviorChange(const UCrc32& mechanic)
{
    SoundCar::OnBehaviorChange(mechanic);
    if (mechanic.GetValue() == BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()) LocateTrailer();
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SoundCar::OnService(SoundConn::Pkt_Car_Service& svc)
{
    if (mEngine && mTransmission) {
        const float rpm = mEngine->GetRPM();
        const float minrpm = mEngineInfo.IDLE();
        const float range = static_cast<float>((mEngineInfo.RED_LINE()) - minrpm);
        float pctrpm = 0.0f;
        if (range > 0.0f) {
            const long double nativeRatio = ((rpm) - minrpm) / range;
            const float nativeRatioStored = static_cast<float>(nativeRatio);
            pctrpm = !(nativeRatio < 1.0f) ? 1.0f :
                (0.0f > nativeRatioStored ? 0.0f : nativeRatioStored);
        }
        mSoundRPM = static_cast<float>((svc.GetAudibleRPMPercent()) * range + minrpm);
        svc.SetRPMPercent(pctrpm);
        svc.SetNOSFlag(mEngine->IsNOSEngaged());
        svc.SetNOSCapacity(mEngine->GetNOSCapacity());
        svc.SetGear(static_cast<int>(mTransmission->GetGear()));
    }
    if (mInput) {
        float nativeThrottle = mInput->GetControls().fGas;
        if (!(nativeThrottle < 1.0f)) nativeThrottle = 1.0f;
        else if (0.0f > nativeThrottle) nativeThrottle = 0.0f;
        float nativeBrake = mInput->GetControls().fBrake;
        if (!(nativeBrake < 1.0f)) nativeBrake = 1.0f;
        else if (0.0f > nativeBrake) nativeBrake = 0.0f;
        float nativeHandBrake = mInput->GetControls().fHandBrake;
        if (!(nativeHandBrake < 1.0f)) nativeHandBrake = 1.0f;
        else if (0.0f > nativeHandBrake) nativeHandBrake = 0.0f;
        float nativeSteering = mInput->GetControls().fSteering;
        if (!(nativeSteering < 1.0f)) nativeSteering = 1.0f;
        else if (-1.0f > nativeSteering) nativeSteering = -1.0f;
        svc.SetSteering(nativeSteering);
        svc.SetThrottlePercent(nativeThrottle);
        svc.SetBrakePercent(nativeBrake);
        svc.SetEBrakePercent(nativeHandBrake);
        if (mNIS) {
            svc.SetControlSource(Sound::CONTROL_NIS);
        } else if (GetVehicle()->GetDriverClass() == DRIVER_REMOTE) {
            svc.SetControlSource(Sound::CONTROL_ONLINE);
        } else if (mHumanAI && !mHumanAI->GetAiControl()) {
            svc.SetControlSource(Sound::CONTROL_HUMAN);
        } else if (mAI) {
            svc.SetControlSource(Sound::CONTROL_AI);
            svc.SetDesiredSpeed(mAI->GetDriveSpeed());
        }
    }
    if (mDamage) {
        if (mDamage->IsDestroyed()) svc.SetHealth(0.0f);
        else svc.SetHealth(mDamage->GetHealth());
    }
    svc.SetSlipAngle(static_cast<float>(static_cast<long double>(GetVehicle()->GetSlipAngle()) * 6.283185482025146484375f));
    if (mSuspension) {
        for (unsigned int i = 0; i < mSuspension->GetNumWheels(); ++i) {
            (void)mSuspension->GetWheelVelocity(i);
            (void)mSuspension->GetWheelLocalPos(i);
            const float pct = mSuspension->GetWheelTraction(i);
            const Sound::WheelConfig idx = static_cast<Sound::WheelConfig>(i < 2 ?
                (static_cast<unsigned char>(i) & 1u) :
                ((static_cast<unsigned char>(~static_cast<unsigned char>(i)) & 1u) | 2u));
            float slip = mSuspension->GetWheelSlip(i);
            const long double tolerance = (mSuspension->GetToleratedSlip(i)) * 0.2f;
            if (slip > tolerance) slip = static_cast<float>((slip) - tolerance);
            else if (-tolerance > slip) slip = static_cast<float>(tolerance + slip);
            else slip = 0.0f;
            SimSurface roadsurf(mSuspension->GetWheelRoadSurface(i));
            svc.SetWheelTerrain(static_cast<int>(idx), roadsurf, mSuspension->IsWheelOnGround(i));
            svc.SetTraction(idx, pct);
            svc.SetOversteer(mSuspension->CalculateOversteerFactor());
            svc.SetUndersteer(mSuspension->CalculateUndersteerFactor());
            const long double nativeSkid = mSuspension->GetWheelSkid(i);
            svc.SetWheelSlip(static_cast<int>(idx), slip, static_cast<float>(-nativeSkid));
            svc.SetWheelLoad(idx, mSuspension->GetWheelLoad(i));
            svc.mPcWheelVerticalForce[idx] = mSuspension->GetCompression(i);
            OnServiceTire(svc, i, idx);
        }
    }
}

Behavior::Prototype __SoundTraffic(UCrc32("SoundTraffic"),&SoundTraffic::Construct);
Behavior::Prototype __SoundCop(UCrc32("SoundCop"),&SoundCop::Construct);
Behavior::Prototype __SoundRacer(UCrc32("SoundRacer"),&SoundRacer::Construct);
