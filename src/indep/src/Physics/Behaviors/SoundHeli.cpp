#include "../../Identifiers/Gameplay.hpp"
#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IVehicle.h"
#include <new>
#include "../../interfaces/simables/IAudible.h"
#include "../../eaxsound/SoundConn.h"
class IHelicopter;
class SoundHeli : public VehicleBehavior,public IAudible {
public:
    static Behavior* Construct(const BehaviorParams& params);
protected:
    SoundHeli(const BehaviorParams& params);
    ~SoundHeli() ;
    bool IsAudible() const ;
    void Reset() ;
    void OnTaskSimulate(float dT) ;
    bool OnService(HSIMSERVICE hCon,Sim::Packet* pkt) ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
    void OnService(SoundConn::Pkt_Car_Service& svc);
private:
    HSIMSERVICE mSoundService;
    IHelicopter* mHelicopter;
    IVehicle* mVehicle;
};

SoundHeli::~SoundHeli()
{
    if(mSoundService) CloseService(mSoundService);
}

bool SoundHeli::IsAudible() const
{
    return CheckService(mSoundService)==Sim::CONNSTATUS_READY;
}

void SoundHeli::Reset()
{

}

void SoundHeli::OnTaskSimulate(float dT )
{

}

void SoundHeli::OnBehaviorChange(const UCrc32& mechanic)
{
    Behavior::OnBehaviorChange(mechanic);
}

bool SoundHeli::OnService(HSIMSERVICE connection,Sim::Packet* packet )
{
    if (connection==mSoundService && !IsPaused()) return true;
    return false;
}

SoundHeli::SoundHeli(const BehaviorParams& params)
    : VehicleBehavior(params, 0), IAudible(params.fowner), mSoundService(0)
{
    mVehicle = GetOwner()->PcQueryInterface<IVehicle>();
    ISimable* nativeOwner = GetOwner();
    const Attrib::Collection* nativeSpec = nativeOwner->GetAttributes().mCollection;
    const WUID nativeWorldID = nativeOwner->GetWorldID();
    SoundConn::Pkt_Heli_Open pkt(nativeSpec, nativeWorldID);
    mSoundService = OpenService(UCrc32(WORLD_SERVICE_KEY_EAX_SOUND), &pkt);
}

Behavior* SoundHeli::Construct(const BehaviorParams& params)
{
    return new SoundHeli(params);
}

Behavior::Prototype __SoundHeli(UCrc32("SoundHeli"),&SoundHeli::Construct);
