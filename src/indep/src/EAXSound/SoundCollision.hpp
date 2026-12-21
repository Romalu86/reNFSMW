#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../bware/inc/bMath.hpp"
#include "../../tools/attribsys/runtime/attribsys.h"
#include "../misc/Timer.hpp"
#include "../World/WorldConn.h"
class CSTATE_Base;
struct SND_Stich;
namespace Attrib { namespace Gen { class audioimpact; class audioscrape; } }

namespace Sound {

// Original declarations, FDR31 019817E4/019817F0/019817FC. PC bVector3
// storage is 16 bytes here; native parameters occupy80 bytes with16-byte alignment.
struct __declspec(align(16)) AudioEventParams {
    bVector3 position,normal,velocity;
    float magnitude;
    Attrib::RefSpec attributes;
    unsigned int object,other_object;
    AudioEventParams() {}
    AudioEventParams(const AudioEventParams& params);
};
class AudioEvent : public UTL::COM::Factory<const AudioEventParams&,AudioEvent,unsigned int> {
public:
    static AudioEvent* CreateInstance(const AudioEventParams& params);
    explicit AudioEvent(const AudioEventParams& params);
    virtual ~AudioEvent();
    virtual void Release()=0;
    virtual void Pause(bool pause)=0;
    virtual void Update(const bVector3& position,const bVector3& normal,
                        const bVector3& velocity,float magnitude);
    const AudioEventParams& GetParameters() const;
    const Attrib::Instance& GetAttributes() const;
private:
    AudioEventParams mParams;
    Attrib::Instance mAttributes;
};
// Native constructor, accessors and both allocating entry points agree on
// 272 bytes and16-byte member boundaries; target MSVC execution remains untested.
class CollisionEvent : public AudioEvent {
public:
    static AudioEvent* Play(const AudioEventParams& params);
    static AudioEvent* PlayScrape(const AudioEventParams& params);
    CollisionEvent(const AudioEventParams& params,bool impact);
    void Update(const bVector3& p,const bVector3& n,const bVector3& v,float mag) ;
    void Release() ;
    void Pause(bool pause) ;
    int IsStillActive();
    float GetAge();
    bVector3* GetInitialContactPoint();
    bVector3* GetCurrentContactPoint();
    bVector3* GetImpulseNormal();
    bVector3* GetCurrentVelocity();
    SND_Stich* GetImpactStich() const;
    const char* GetCSISEffect() const;
    int GetIntensity();
    int GetVolume();
    unsigned int GetDescription();
    bool IsDescribed(unsigned int desc);
    void SetOwner(CSTATE_Base* owner);
    unsigned int GetAudioFX();
    unsigned int GetActor();
    unsigned int GetActee();
private:
    ~CollisionEvent() ;
    void InitAsImpact(const Attrib::Gen::audioimpact& audioFx);
    void InitAsScrape(const Attrib::Gen::audioscrape& audioFx);
    // Native first derived field starts at128 after the full128-byte base.
    // Explicit member alignment prevents GNU tail-padding reuse; no storage
    // field is added, and all retail272-byte layout assertions remain active.
    __declspec(align(16)) Timer CollisionTime;
    __declspec(align(16)) bVector3 InitialContactPoint;
    bVector3 CurrentContactPoint,CurrentVelocity,ImpulseNormal;
    int mVolume,Intensity;
    SND_Stich* ImpactStich;
    WorldConn::Reference mTarget;
    unsigned int Description;
    CSTATE_Base* Owner;
    int mRefCount;
    const char* mCSISEffect;
    bool mActive;
    unsigned int mAudioFX,mActor,mActee;
};
float DistanceToView(const bVector3* position);
bool IsPrimaryTarget(unsigned int object_id);
unsigned int GetCollisionDescription(const Attrib::StringKey& hash);
}


inline int Sound::CollisionEvent::IsStillActive()
{
    return static_cast<int>(mActive);
}


inline float Sound::CollisionEvent::GetAge()
{
    return (WorldTimer-CollisionTime).GetSeconds();
}


inline bVector3* Sound::CollisionEvent::GetInitialContactPoint()
{
    return &InitialContactPoint;
}


inline bVector3* Sound::CollisionEvent::GetCurrentContactPoint()
{
    return &CurrentContactPoint;
}


inline bVector3* Sound::CollisionEvent::GetCurrentVelocity()
{
    return &CurrentVelocity;
}


inline int Sound::CollisionEvent::GetIntensity()
{
    return Intensity;
}


inline int Sound::CollisionEvent::GetVolume()
{
    return mVolume;
}


inline unsigned int Sound::CollisionEvent::GetAudioFX()
{
    return mAudioFX;
}


inline unsigned int Sound::CollisionEvent::GetActor()
{
    return mActor;
}


inline unsigned int Sound::CollisionEvent::GetActee()
{
    return mActee;
}


inline SND_Stich* Sound::CollisionEvent::GetImpactStich() const
{
    return ImpactStich;
}


inline const char* Sound::CollisionEvent::GetCSISEffect() const
{
    return mCSISEffect;
}


inline bool Sound::CollisionEvent::IsDescribed(unsigned int desc)
{
    return static_cast<bool>((Description&desc)==desc);
}


inline unsigned int Sound::CollisionEvent::GetDescription()
{
    return Description;
}


inline void Sound::CollisionEvent::Pause(bool pause )
{

}


inline void Sound::AudioEvent::Update(const bVector3& p,const bVector3& n,const bVector3& v,float mag)
{
    mParams.position.x=p.x;mParams.position.y=p.y;mParams.position.z=p.z;
    mParams.normal.x=n.x;mParams.normal.y=n.y;mParams.normal.z=n.z;
    mParams.velocity.x=v.x;mParams.velocity.y=v.y;mParams.velocity.z=v.z;
    mParams.magnitude=mag;
}


inline Sound::AudioEvent::~AudioEvent()
{

}


inline const Sound::AudioEventParams& Sound::AudioEvent::GetParameters() const
{
    return mParams;
}


inline const Attrib::Instance& Sound::AudioEvent::GetAttributes() const
{
    return mAttributes;
}

// PC 004AAEE0..004AAF47, compiler copy boundary. Copies only observed XYZ
// members, leaving the fourth vector words untouched; no authored-body credit.
inline Sound::AudioEventParams::AudioEventParams(const AudioEventParams& params)
    : attributes((position.x=params.position.x, position.y=params.position.y,
                  position.z=params.position.z, normal.x=params.normal.x,
                  normal.y=params.normal.y, normal.z=params.normal.z,
                  velocity.x=params.velocity.x, velocity.y=params.velocity.y,
                  velocity.z=params.velocity.z, magnitude=params.magnitude,
                  params.attributes)),
      object(params.object), other_object(params.other_object)
{
}

// PC 004B87A0..004B87FE; real direct base constructor of CollisionEvent.
inline Sound::AudioEvent::AudioEvent(const AudioEventParams& params)
    : mParams(params), mAttributes(params.attributes, 0, 0)
{
}

static_assert(sizeof(Sound::AudioEventParams)==80, "PC audio event parameters");
static_assert(__alignof(Sound::AudioEventParams)==16, "PC audio event parameter alignment");
static_assert(sizeof(Sound::AudioEvent)==128, "PC audio event base");
static_assert(sizeof(Sound::CollisionEvent)==272, "PC collision event allocation");

// PC 00779430..00779455; the actual per-parameter audio factory dispatch.
inline Sound::AudioEvent* Sound::AudioEvent::CreateInstance(const AudioEventParams& params)
{
    return UTL::COM::Factory<const AudioEventParams&,AudioEvent,unsigned int>::CreateInstance(
        params.attributes.GetClassKey(), params);
}
