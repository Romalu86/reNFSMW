#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IVehicle.h"
#include <new>
#include "../../interfaces/simables/IAudible.h"
#include "../../eaxsound/SoundConn.h"
class IHelicopter;
class SoundHeli : public VehicleBehavior,public IAudible {
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    SoundHeli(const BehaviorParams&);
    ~SoundHeli() ;
    bool IsAudible() const ;
    void Reset() ;
    void OnTaskSimulate(float) ;
    bool OnService(HSIMSERVICE,Sim::Packet*) ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnService(SoundConn::Pkt_Car_Service&);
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

// R25 complete PC reconstruction; see lane/evidence audit.
SoundHeli::SoundHeli(const BehaviorParams& params)
    : VehicleBehavior(params, 0), IAudible(params.fowner), mSoundService(0)
{
    mVehicle = GetOwner()->PcQueryInterface<IVehicle>();
    ISimable* nativeOwner = GetOwner();
    const Attrib::Collection* nativeSpec = nativeOwner->GetAttributes().mCollection;
    const WUID nativeWorldID = nativeOwner->GetWorldID();
    SoundConn::Pkt_Heli_Open pkt(nativeSpec, nativeWorldID);
    mSoundService = OpenService(UCrc32(0xA3F44E2Eu), &pkt);
}

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(VehicleBehavior) == 0x4C, "PC VehicleBehavior storage extent");
static_assert(sizeof(SoundHeli) == 0x60, "PC SoundHeli storage extent");
static_assert(sizeof(SoundHeli) - sizeof(VehicleBehavior) == 0x14, "Recovered SoundHeli payload extent");
#endif

// R25 complete PC reconstruction; see lane/evidence audit.
Behavior* SoundHeli::Construct(const BehaviorParams& params)
{
    return new SoundHeli(params);
}

Behavior::Prototype __SoundHeli(UCrc32("SoundHeli"),&SoundHeli::Construct);
