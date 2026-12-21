#pragma once
#include "../Sim/SimConn.h"
#include "../interfaces/simables/ISimable.h"
#include "../Sim/SimServer.h"
#include "../World/WorldConn.h"
#include "EAXCarState.hpp"
#include "EAXSoundTypes.h"
#include "../Physics/PhysicsTypes.h"
#include "../interfaces/simmodels/IModel.h"
// Original packet fields plus the R20 explicitly recorded native force array.
// Actual connection factories retain the original bases; target MSVC empty-base
// placement is checked separately from the GNU analysis ABI.
class CarSoundConn : public Sim::Connection, public UTL::Collections::Listable<CarSoundConn,20> {
public:
    static Sim::Connection* Construct(const Sim::ConnectionData&);
    CarSoundConn(const Sim::ConnectionData&);
    ~CarSoundConn() ;
    virtual void OnReceive(Sim::Packet*);
    void OnClose() ;
    Sim::ConnStatus OnStatusCheck() ;
    void UpdateState(float);
    EAX_CarState* GetState();
    WUID GetWorldID() const;
    static void SetAssetsLoaded(CarSoundConn*);
    bool mConnected;
private:
    EAX_CarState* mState;
    WorldConn::Reference mTarget;
};
class HeliSoundConn;
namespace SoundConn {
class Pkt_Car_Service : public Sim::Packet
{
public:
    UCrc32 ConnectionClass() ;
    unsigned int Size() ;
    static unsigned int SType();
    unsigned int Type() ;
    float GetAudibleRPMPercent() const;
    void SetControlSource(Sound::ControlSource);
    void SetThrottlePercent(float);
    void SetRPMPercent(float);
    void SetBrakePercent(float);
    void SetEBrakePercent(float);
    void SetSteering(float);
    void SetGear(int);
    void SetTraction(Sound::WheelConfig,float);
    void SetWheelLoad(Sound::WheelConfig,float);
    void SetSiren(Sound::SirenState);
    void SetTimeSinceSeen(float);
    void SetHotPursuit(bool);
    void SetOversteer(float);
    void SetUndersteer(float);
    void SetSlipAngle(float);
    void SetWheelTerrain(int,SimSurface,bool);
    void SetWheelSlip(int,float,float);
    void SetHealth(float);
    void SetEngineBlown(int);
    void SetNOSFlag(bool);
    void SetNOSCapacity(float);
    void SetTrailer(WUID);
    void SetTireBlown(Sound::WheelConfig,eTireDamage);
    void SetDesiredSpeed(float);
private:
    friend class ::CarSoundConn;
    Pkt_Car_Service(float);
    float mRPMPercent,mThrottlePercent,mBrakePercent,mEBrakePercent,mSteering;
    int mGear;
    float mTractionPct[4];
    Sound::SirenState mSirenState;
    bool mHotPursuit;
    float mOversteer,mUndersteer,mSlipAngle,mHealth;
    SimSurface mWheelTerrain[4];
    float mAudibleRPMPct;
    bVector2 mWheelSlip[4];
    float mWheelLoad[4];
public:
    // R20 provisional field C8-D7. Its earlier private visibility was unproved.
    // R25 native SoundCar service directly fills it from GetCompression().
    float mPcWheelVerticalForce[4];
private:
    bool mWheelOnGround[4];
    // PC stores distinct int states1/2 here; original PS2 bool declaration differs.
    int mEngineBlown;
    bool mNOSFlag;
    float mNOSCapacity;
    WUID mTrailer;
    unsigned char mBlownTires[4];
    float mTimeSinceSeen,mDesiredSpeed;
    Sound::ControlSource mControlSource;
};
class Pkt_Heli_Service : public Sim::Packet
{
    friend class ::HeliSoundConn;
    Pkt_Heli_Service();
    float mVelocity, mAcceleration;
public:
    UCrc32 ConnectionClass() ;
    unsigned int Size() ;
    static unsigned int SType();
    unsigned int Type() ;
};
class Pkt_Car_Open : public Sim::Packet
{
    friend ::CarSoundConn::CarSoundConn(const Sim::ConnectionData&);
    const Attrib::Collection* m_VehicleSpec;
    WUID mWorldID;
    Sound::Context mCarContext;
    bool mSpoolLoad;
    // R25 native extra PC argument/field, absent from the PS2 four-argument type.
    HSIMABLE mPcSimableHandle;
public:
    Pkt_Car_Open(const Attrib::Collection*, WUID, Sound::Context, bool, HSIMABLE);
    UCrc32 ConnectionClass() ;
    unsigned int Size() ;
    static unsigned int SType();
    unsigned int Type() ;
};
class Pkt_Heli_Open : public Sim::Packet
{
    friend class ::HeliSoundConn;
    const Attrib::Collection* m_VehicleSpec;
    WUID mWorldID;
public:
    Pkt_Heli_Open(const Attrib::Collection*, WUID);
    UCrc32 ConnectionClass() ;
    unsigned int Size() ;
    static unsigned int SType();
    unsigned int Type() ;
};
void InitServices();
void RestoreServices();
void UpdateServices(float);
}


inline UCrc32 SoundConn::Pkt_Car_Service::ConnectionClass()
{
    static UCrc32 hash("CarSoundConn");
    return hash;
}


inline unsigned int SoundConn::Pkt_Car_Service::Size()
{
    return 0xfcu;
}


inline unsigned int SoundConn::Pkt_Car_Service::SType()
{
    static UCrc32 hash("Pkt_Car_Service");
    return hash.GetValue();
}


inline unsigned int SoundConn::Pkt_Car_Service::Type()
{
    return SType();
}


inline UCrc32 SoundConn::Pkt_Heli_Service::ConnectionClass()
{
    static UCrc32 hash("HeliSoundConn");
    return hash;
}


inline unsigned int SoundConn::Pkt_Heli_Service::Size()
{
    return 0xcu;
}


inline unsigned int SoundConn::Pkt_Heli_Service::SType()
{
    static UCrc32 hash("Pkt_Heli_Service");
    return hash.GetValue();
}


inline unsigned int SoundConn::Pkt_Heli_Service::Type()
{
    return SType();
}


inline UCrc32 SoundConn::Pkt_Car_Open::ConnectionClass()
{
    static UCrc32 hash("CarSoundConn");
    return hash;
}


inline unsigned int SoundConn::Pkt_Car_Open::Size()
{
    return 0x18u;
}


inline unsigned int SoundConn::Pkt_Car_Open::SType()
{
    static UCrc32 hash("Pkt_Car_Open");
    return hash.GetValue();
}


inline unsigned int SoundConn::Pkt_Car_Open::Type()
{
    return SType();
}


inline UCrc32 SoundConn::Pkt_Heli_Open::ConnectionClass()
{
    static UCrc32 hash("HeliSoundConn");
    return hash;
}


inline unsigned int SoundConn::Pkt_Heli_Open::Size()
{
    return 0xcu;
}


inline unsigned int SoundConn::Pkt_Heli_Open::SType()
{
    static UCrc32 hash("Pkt_Heli_Open");
    return hash.GetValue();
}


inline unsigned int SoundConn::Pkt_Heli_Open::Type()
{
    return SType();
}


inline float SoundConn::Pkt_Car_Service::GetAudibleRPMPercent() const
{
    return mAudibleRPMPct;
}


inline void SoundConn::Pkt_Car_Service::SetControlSource(Sound::ControlSource source)
{
    mControlSource=source;
}


inline void SoundConn::Pkt_Car_Service::SetThrottlePercent(float pct)
{
    mThrottlePercent=pct;
}


inline void SoundConn::Pkt_Car_Service::SetRPMPercent(float pct)
{
    mRPMPercent=pct;
}


inline void SoundConn::Pkt_Car_Service::SetBrakePercent(float pct)
{
    mBrakePercent=pct;
}


inline void SoundConn::Pkt_Car_Service::SetEBrakePercent(float pct)
{
    mEBrakePercent=pct;
}


inline void SoundConn::Pkt_Car_Service::SetSteering(float pct)
{
    mSteering=pct;
}


inline void SoundConn::Pkt_Car_Service::SetGear(int gear)
{
    mGear=gear;
}


inline void SoundConn::Pkt_Car_Service::SetTraction(Sound::WheelConfig id,float pct)
{
    mTractionPct[id]=pct;
}


inline void SoundConn::Pkt_Car_Service::SetWheelLoad(Sound::WheelConfig id,float load)
{
    mWheelLoad[id]=load;
}


inline void SoundConn::Pkt_Car_Service::SetSiren(Sound::SirenState state)
{
    mSirenState=state;
}


inline void SoundConn::Pkt_Car_Service::SetTimeSinceSeen(float seconds)
{
    mTimeSinceSeen=seconds;
}


inline void SoundConn::Pkt_Car_Service::SetHotPursuit(bool hot)
{
    mHotPursuit=hot;
}


inline void SoundConn::Pkt_Car_Service::SetOversteer(float factor)
{
    mOversteer=factor;
}


inline void SoundConn::Pkt_Car_Service::SetUndersteer(float factor)
{
    mUndersteer=factor;
}


inline void SoundConn::Pkt_Car_Service::SetSlipAngle(float angle)
{
    mSlipAngle=angle;
}


inline void SoundConn::Pkt_Car_Service::SetWheelTerrain(int index,SimSurface surface,bool onGround)
{
    mWheelTerrain[index]=surface;
    mWheelOnGround[index]=onGround;
}


inline void SoundConn::Pkt_Car_Service::SetWheelSlip(int index,float forward,float lateral)
{
    mWheelSlip[index].x=forward;
    mWheelSlip[index].y=lateral;
}


inline void SoundConn::Pkt_Car_Service::SetHealth(float health)
{
    mHealth=health;
}


inline void SoundConn::Pkt_Car_Service::SetEngineBlown(int state)
{
    mEngineBlown=state;
}


inline void SoundConn::Pkt_Car_Service::SetNOSFlag(bool engaged)
{
    mNOSFlag=engaged;
}


inline void SoundConn::Pkt_Car_Service::SetNOSCapacity(float capacity)
{
    mNOSCapacity=capacity;
}


inline void SoundConn::Pkt_Car_Service::SetTrailer(WUID trailer)
{
    mTrailer=trailer;
}


inline void SoundConn::Pkt_Car_Service::SetTireBlown(Sound::WheelConfig id,eTireDamage state)
{
    mBlownTires[id]=static_cast<unsigned char>(state);
}


inline void SoundConn::Pkt_Car_Service::SetDesiredSpeed(float speed)
{
    mDesiredSpeed=speed;
}


inline SoundConn::Pkt_Car_Service::Pkt_Car_Service(float audible_rpm) : mRPMPercent(0.0f), mThrottlePercent(0.0f), mBrakePercent(0.0f), mEBrakePercent(0.0f), mSteering(0.0f), mGear(1), mSirenState(Sound::SIREN_OFF), mHotPursuit(false), mOversteer(0.0f), mUndersteer(0.0f), mSlipAngle(0.0f), mHealth(1.0f), mAudibleRPMPct(audible_rpm), mEngineBlown(0), mNOSFlag(false), mNOSCapacity(0.0f), mTrailer(0), mTimeSinceSeen(0.0f), mDesiredSpeed(0.0f), mControlSource(Sound::CONTROL_NONE)
{
    for (int index=3; index>=0; --index) mBlownTires[index] = 0;
    for (int index=3; index>=0; --index) mTractionPct[index] = 1.0f;
    for (int index=3; index>=0; --index) {
        mWheelSlip[index].x = 0.0f;
        mWheelSlip[index].y = 0.0f;
    }
    reinterpret_cast<unsigned char*>(&mEngineBlown)[0] = 0;
    mWheelOnGround[2] = false;
    mWheelOnGround[1] = false;
    mWheelOnGround[0] = false;
    for (int index=3; index>=0; --index) mWheelLoad[index] = 0.0f;
    for (int index=3; index>=0; --index) mPcWheelVerticalForce[index] = 0.0f;
}


inline SoundConn::Pkt_Heli_Service::Pkt_Heli_Service() : mVelocity(0.0f), mAcceleration(0.0f)
{

}


inline SoundConn::Pkt_Heli_Open::Pkt_Heli_Open(const Attrib::Collection* specification, WUID worldid) : m_VehicleSpec(specification), mWorldID(worldid)
{

}


inline void CarSoundConn::SetAssetsLoaded(CarSoundConn* connection)
{
    if (connection->mConnected && connection->mState) connection->mState->mAssetsLoaded = true;
}


inline void CarSoundConn::OnReceive(Sim::Packet* packet )
{

}


inline void CarSoundConn::OnClose()
{
    delete this;
}

// PC 004E6360; R24 independent native audit in evidence.
inline EAX_CarState* CarSoundConn::GetState()
{
    return mState;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline SoundConn::Pkt_Car_Open::Pkt_Car_Open(const Attrib::Collection* specification, WUID worldid, Sound::Context context, bool spool, HSIMABLE nativeHandle)
    : m_VehicleSpec(specification), mWorldID(worldid), mCarContext(context), mSpoolLoad(spool), mPcSimableHandle(nativeHandle)
{

}

static_assert(sizeof(SoundConn::Pkt_Car_Open) == 0x18, "PC SoundConn car-open packet extent");
