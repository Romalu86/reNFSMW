#include "SoundCollision.hpp"
#include "EAXSound.hpp"
#include "STICH_Playback.h"
#include "States/STATE_Base.hpp"
#include "States/Managers/STATEMGR_Base.hpp"
#include "../generated/attribsys/genericaccessor.h"
#include "../../bware/inc/bware.hpp"
#include "../generated/attribsys/classes/audioimpact.h"
#include "../generated/attribsys/classes/audioscrape.h"
#include "../misc/mwattribusertypes.h"
#include "../camera/CameraMover.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include <cmath>


void Sound::CollisionEvent::Update(const bVector3& p,const bVector3& n,const bVector3& v,float mag)
{
    AudioEvent::Update(p,n,v,mag);
    float magnitude;
    if (mag<1.0f) magnitude=mag<0.0f?0.0f:mag;
    else magnitude=1.0f;
    Intensity=static_cast<int>((magnitude)*127.0f);
    CurrentContactPoint.x=p.x;CurrentContactPoint.y=p.y;CurrentContactPoint.z=p.z;
    CollisionTime=WorldTimer;
}


void Sound::CollisionEvent::Release()
{
    mActive=false;
    if (Owner) Owner->Detach();
    --mRefCount;
    if (mRefCount==0) delete this;
}


void Sound::CollisionEvent::SetOwner(CSTATE_Base* owner)
{
    Owner=owner;
}


Sound::CollisionEvent::~CollisionEvent()
{
    mTarget.Set(0);
}


void Sound::CollisionEvent::InitAsScrape(const Attrib::Gen::audioscrape& audioFx)
{
    const char* effect=audioFx.CSIS_EFFECT().GetString();
    if (effect && effect[0]) {
        mCSISEffect=effect;
        Description|=0x200u;
        mActive=true;
    }
}


unsigned int Sound::GetCollisionDescription(const Attrib::StringKey& hash)
{
    switch (hash.GetHash32()) {
    case 0x57F6E227u:return 2;
    case 0x3E275E32u:return 4;
    case 0xFDC476A6u:return 8;
    case 0x336FCACFu:return 16;
    case 0xD5ADD1AAu:return 128;
    case 0x8FE44DFEu:return 64;
    case 0x32CCE9F5u:return 32;
    case 0x047645FBu:return 1024;
    case 0x15562639u:return 256;
    default:return 0;
    }
}


bool Sound::IsPrimaryTarget(unsigned int object_id)
{
    eView* view=eGetView(EVIEW_PLAYER1,false);
    if (view && view->GetCameraMover()) {
        if (view->GetCameraMover()->GetAnchor() && view->GetCameraMover()->GetAnchor()->GetWorldID()==object_id) return true;
    }
    view=eGetView(EVIEW_PLAYER2,false);
    if (view && view->GetCameraMover()) {
        if (view->GetCameraMover()->GetAnchor() && view->GetCameraMover()->GetAnchor()->GetWorldID()==object_id) return true;
    }
    return false;
}


float Sound::DistanceToView(const bVector3* position)
{
    float dist=100000.0f;
    eView* view=eGetView(EVIEW_PLAYER1,false);
    if (view && view->GetCameraMover()) {
        const bVector3* eye=view->GetCameraMover()->GetCamera()->GetPosition();
        __declspec(align(16)) bVector3 delta;
        delta.x=eye->x-position->x;
        delta.y=eye->y-position->y;
        delta.z=eye->z-position->z;
        float candidate=std::sqrt((delta.z*delta.z+delta.y*delta.y)+delta.x*delta.x);
        dist=candidate<100000.0f?candidate:100000.0f;
    }
    view=eGetView(EVIEW_PLAYER2,false);
    if (view && view->GetCameraMover()) {
        const bVector3* eye=view->GetCameraMover()->GetCamera()->GetPosition();
        __declspec(align(16)) bVector3 delta;
        delta.x=eye->x-position->x;
        delta.y=eye->y-position->y;
        delta.z=eye->z-position->z;
        float candidate=std::sqrt((delta.z*delta.z+delta.y*delta.y)+delta.x*delta.x);
        float rounded=static_cast<float>(candidate);
        if (candidate<dist) dist=rounded;
    }
    return static_cast<float>(dist);
}


void Sound::CollisionEvent::InitAsImpact(const Attrib::Gen::audioimpact& audioFx)
{
    mAudioFX=audioFx.GetCollection();
    int levels[5];
    levels[0]=static_cast<int>(audioFx.Num_STITCH_LEVEL_0());
    levels[1]=static_cast<int>(audioFx.Num_STITCH_LEVEL_1());
    levels[2]=static_cast<int>(audioFx.Num_STITCH_LEVEL_2());
    levels[3]=static_cast<int>(audioFx.Num_STITCH_LEVEL_3());
    levels[4]=0;
    int num_levels=0;
    for (int i=0;i<5 && levels[i]!=0;++i) ++num_levels;
    float mag=GetParameters().magnitude;
    float magnitude=mag<1.0f?(mag<0.0f?0.0f:mag):1.0f;
    if (num_levels==0) return;
    int selected_level=static_cast<int>((magnitude)*(num_levels-1)+0.5f);
    if (selected_level<0) selected_level=0;
    else if (selected_level>num_levels-1) selected_level=num_levels-1;
    if (levels[selected_level]==0) return;
    static int counter=0;
    ++counter;
    int index=counter%levels[selected_level];
    STICH_COLLISION_TYPE stich_id;
    switch (selected_level) {
    case 1:stich_id=audioFx.STITCH_LEVEL_1(index);mVolume=audioFx.Volumes().Vol2;break;
    case 2:stich_id=audioFx.STITCH_LEVEL_2(index);mVolume=audioFx.Volumes().Vol3;break;
    case 3:stich_id=audioFx.STITCH_LEVEL_3(index);mVolume=audioFx.Volumes().Vol4;break;
    default:stich_id=audioFx.STITCH_LEVEL_0(index);mVolume=audioFx.Volumes().Vol1;break;
    }
    ImpactStich=&g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_COLLISION,stich_id);
}

extern int IsSoundEnabled;

// PC 004C7650..004C78B5. Untouched native CurrentVelocity and mAudioFX are
// deliberately not initialized here; the later owners write their values.
Sound::CollisionEvent::CollisionEvent(const AudioEventParams& aep, bool impact)
    : AudioEvent(aep), CollisionTime(WorldTimer),
      mVolume((InitialContactPoint.x=aep.position.x,
               InitialContactPoint.y=aep.position.y,
               InitialContactPoint.z=aep.position.z,
               CurrentContactPoint.x=aep.position.x,
               CurrentContactPoint.y=aep.position.y,
               CurrentContactPoint.z=aep.position.z,
               ImpulseNormal.x=aep.normal.x,
               ImpulseNormal.y=aep.normal.y,
               ImpulseNormal.z=aep.normal.z, 32767)),
      Intensity(0), ImpactStich(0), mTarget(0), Description(0),
      Owner(0), mRefCount(1), mCSISEffect(0), mActive(false),
      mActor(GetParameters().object), mActee(GetParameters().other_object)
{
    if (mActor) mTarget.Set(mActor);
    if (!mTarget.GetMatrix() || !GetAttributes().IsValid()) return;

    const unsigned int descriptions=GetAttributes()->Num_DESCRIPTION();
    for (unsigned int d=0; d<descriptions; ++d)
        Description |= GetCollisionDescription(GetAttributes()->DESCRIPTION(d));
    if (IsPrimaryTarget(mActor) || IsPrimaryTarget(GetParameters().other_object))
        Description |= 1u;

    const float a=GetParameters().magnitude;
    const float result=a<1.0f ? (a<0.0f ? 0.0f : a) : 1.0f;
    Intensity=static_cast<int>(static_cast<float>(result)*127.0f);
    if ((Description&2u) && (Description&4u) && Intensity<10) return;
    if (impact==true) {
        Attrib::Gen::audioimpact audioFx(GetAttributes());
        InitAsImpact(audioFx);
    } else {
        Attrib::Gen::audioscrape audioFx(GetAttributes());
        InitAsScrape(audioFx);
    }
}

// PC 004CA830..004CA913. Distance is evaluated before the sound-enabled gate.
Sound::AudioEvent* Sound::CollisionEvent::PlayScrape(const AudioEventParams& aep)
{
    if (DistanceToView(&aep.position)>100.0f || !IsSoundEnabled ||
        !aep.attributes.mCollectionKey) return 0;
    CollisionEvent* bang=::new ("Sound::CollisionEvent", 0) CollisionEvent(aep,false);
    if (bang->mCSISEffect && g_pEAXSound) {
        CSTATEMGR_Base* manager=EAXSound::GetStateMgr(eMM_COLLISION);
        if (manager) {
            CSTATE_Base* StateObj=manager->GetFreeState(bang);
            if (StateObj) {
                StateObj->Attach(bang);
                ++bang->mRefCount;
                return bang;
            }
        }
    }
    delete bang;
    return 0;
}

// PC 004CA920..004CAA0A. The one-shot impact returns null even after Attach.
Sound::AudioEvent* Sound::CollisionEvent::Play(const AudioEventParams& aep)
{
    if (!IsSoundEnabled || DistanceToView(&aep.position)>100.0f ||
        !aep.attributes.mCollectionKey) return 0;
    CollisionEvent* bang=::new ("Sound::CollisionEvent", 0) CollisionEvent(aep,true);
    if (bang->ImpactStich && g_pEAXSound) {
        CSTATEMGR_Base* manager=EAXSound::GetStateMgr(eMM_COLLISION);
        if (manager) {
            CSTATE_Base* StateObj=manager->GetFreeState(bang);
            if (StateObj) {
                StateObj->Attach(bang);
                return 0;
            }
        }
    }
    delete bang;
    return 0;
}

// Original raw globals FDR9 AC613C/AC64A8; native initializers8856A0/8856C0
// prepend in this order. Existing generic Prototype supplies the sole list head.
Sound::AudioEvent::Prototype __audioscrape(0x11B47832u, &Sound::CollisionEvent::PlayScrape);
Sound::AudioEvent::Prototype __audioimpact(0xFBFFB107u, &Sound::CollisionEvent::Play);
