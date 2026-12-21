#include "WorldConn.h"
#include "../Sim/SimServer.h"
#include "../ecstasy/EmitterSystem.h"
#include "../generated/attribsys/classes/effects.h"
#include "../eaxsound/SoundCollision.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UVector.h"

// Existing native rotation callee00738CE0, defined in CarRenderConn.cpp.
void bRotateVector(bVector3*,const bMatrix4*,const bVector3*);

struct _type_WorldConnServerMap;

namespace WorldConn {

// Original local class and complete original map declaration. Legacy native STL
// gives Server16 bytes; modern standard-library container ABI remains explicitly
// partial. No filler, substitute map, invented virtuals or allocator is supplied.
class Server
{
public:
    struct __declspec(align(16)) Body
    {
        bMatrix4 matrix;
        bVector3 velocity;
        bVector3 acceleration;
        float time;
        int refcount;
        static void* operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
        static void operator delete(void* mem,std::size_t size) noexcept {
            if (mem) gFastMem.Free(mem,static_cast<unsigned int>(size),0);
        }
        Body() {
            time=0.0f;refcount=1;
            matrix.v0.x=1.0f;matrix.v0.y=0.0f;matrix.v0.z=0.0f;matrix.v0.w=0.0f;
            matrix.v1.x=0.0f;matrix.v1.y=1.0f;matrix.v1.z=0.0f;matrix.v1.w=0.0f;
            matrix.v2.x=0.0f;matrix.v2.y=0.0f;matrix.v2.z=1.0f;matrix.v2.w=0.0f;
            matrix.v3.x=0.0f;matrix.v3.y=0.0f;matrix.v3.z=0.0f;matrix.v3.w=1.0f;
            velocity.x=0.0f;velocity.y=0.0f;velocity.z=0.0f;
            acceleration.x=0.0f;acceleration.y=0.0f;acceleration.z=0.0f;
        }
    };
    static void* operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* mem,std::size_t size) noexcept {
        if (mem) gFastMem.Free(mem,static_cast<unsigned int>(size),0);
    }
    static void* operator new(std::size_t size,void* memory);
    static void operator delete(void* memory,void* placement);
    static void* operator new(std::size_t size,const char* name);
    static void operator delete(void* memory,const char* name);
    static void operator delete(void* memory,std::size_t size,const char* name);
    Server();
    virtual ~Server();
    virtual unsigned int GetFrame() const { return eFrameCounter; }
    Body* LockID(unsigned int id);
    void UnlockID(unsigned int id);
private:
    UTL::Std::map<unsigned int,Body*,_type_WorldConnServerMap> mBodies;
};

#pragma bss_seg(push, ".bss$W03")
static Server* _Server;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W04")
static int world_refcount;
#pragma bss_seg(pop)

Reference::Reference(unsigned int worldid)
    : mWorldID(worldid), mMatrix(0), mVelocity(0)
{
    Lock();
    ++world_refcount;
}

Reference::Reference(const Reference& other)
    : mWorldID(other.mWorldID), mMatrix(0), mVelocity(0), mAcceleration(0)
{
    Lock();
}

Reference::~Reference()
{
    Unlock();
    --world_refcount;
}

void Reference::Set(unsigned int worldid)
{
    if (worldid != mWorldID)
    {
        Unlock();
        mWorldID = worldid;
    }
    Lock();
}

void Reference::Lock()
{
    if (!mMatrix && mWorldID)
    {
        const Server::Body* body = _Server->LockID(mWorldID);
        mMatrix = &body->matrix;
        mVelocity = &body->velocity;
        mAcceleration = &body->acceleration;
    }
}

void Reference::Unlock()
{
    if (mMatrix && mWorldID)
    {
        _Server->UnlockID(mWorldID);
        mMatrix = 0;
        mVelocity = 0;
        mAcceleration = 0;
    }
}

}

int* World_UpdateBody(Sim::Packet* packet)
{
    WorldConn::Pkt_Body_Send* data = static_cast<WorldConn::Pkt_Body_Send*>(packet);
    WorldConn::Server::Body* body = WorldConn::_Server->LockID(data->mID);
    bConvertFromBond(body->matrix, reinterpret_cast<const bMatrix4&>(data->mMatrix));
    body->velocity.x = 0.0f;
    body->velocity.y = 0.0f;
    body->velocity.z = 0.0f;
    body->acceleration.x = 0.0f;
    body->acceleration.y = 0.0f;
    body->acceleration.z = 0.0f;
    body->time = 0.0f;
    WorldConn::_Server->UnlockID(data->mID);
    return 0;
}

class WorldBodyConn : public Sim::Connection, public bTNode<WorldBodyConn>
{
public:
    static Sim::Connection* Construct(const Sim::ConnectionData& data);
    static bool IsEmpty();
    explicit WorldBodyConn(const Sim::ConnectionData& data);
    virtual ~WorldBodyConn();
    virtual void OnClose() { delete this; }
    virtual Sim::ConnStatus OnStatusCheck() { return Sim::CONNSTATUS_READY; }
    void Update(float dT);
    static void FetchData(float dT);
private:
    unsigned int mID;
    WorldConn::Server::Body* mDest;
    static bTList<WorldBodyConn> mList;
};

// Original global019849AC, native initializer0088D630.
Sim::Connection::Prototype _WorldBodyConn(UCrc32("WorldBodyConn"),&WorldBodyConn::Construct);
#pragma bss_seg(push, ".bss$W85")
bTList<WorldBodyConn> WorldBodyConn::mList;
#pragma bss_seg(pop)

Sim::Connection* WorldBodyConn::Construct(const Sim::ConnectionData& data)
{
    return new WorldBodyConn(data);
}

WorldBodyConn::WorldBodyConn(const Sim::ConnectionData& data)
    : Sim::Connection(data), mID(0)
{
    mList.AddTail(this);
    WorldConn::Pkt_Body_Open* packet = static_cast<WorldConn::Pkt_Body_Open*>(data.pkt);
    mID = packet->mID;
    mDest = WorldConn::_Server->LockID(mID);
    bConvertFromBond(mDest->matrix, reinterpret_cast<const bMatrix4&>(packet->mMatrix));
}

WorldBodyConn::~WorldBodyConn()
{
    WorldConn::_Server->UnlockID(mID);
    bNode::Remove();
}

void WorldBodyConn::Update(float dT)
{
    WorldConn::Pkt_Body_Service packet;
    if (!Service(&packet))
    {
        mDest->acceleration.x = 0.0f;
        mDest->acceleration.y = 0.0f;
        mDest->acceleration.z = 0.0f;
        mDest->time = 0.0f;
        return;
    }
    const float previousX = mDest->velocity.x;
    const float previousY = mDest->velocity.y;
    const float previousZ = mDest->velocity.z;
    bConvertFromBond(mDest->matrix, reinterpret_cast<const bMatrix4&>(packet.mMatrix));
    mDest->velocity.x = packet.mVelocity.z;
    mDest->velocity.y = -packet.mVelocity.x;
    mDest->velocity.z = packet.mVelocity.y;
    if (mDest->time > 0.0f)
    {
        const float inverseDT = 1.0f / dT;
        mDest->acceleration.x = (mDest->velocity.x - previousX) * inverseDT;
        mDest->acceleration.y = (mDest->velocity.y - previousY) * inverseDT;
        mDest->acceleration.z = (mDest->velocity.z - previousZ) * inverseDT;
    }
    mDest->time += dT;
}

void WorldBodyConn::FetchData(float dT)
{
    for (WorldBodyConn* connection = mList.GetHead(); connection != mList.EndOfList();
         connection = connection->GetNext())
        connection->Update(dT);
}

// R19 WorldEffectConn. Original named fields and both bases are retained;
// historical Sim::Connection empty-base layout remains explicitly partial.
class WorldEffectConn : public Sim::Connection, public bTNode<WorldEffectConn> {
public:
    static Sim::Connection* Construct(const Sim::ConnectionData& data);
    static bool IsEmpty();
    WorldEffectConn(const Sim::ConnectionData& data,const WorldConn::Pkt_Effect_Open* packet);
    virtual ~WorldEffectConn();
    void ResetEmitterGroup();
    virtual void OnClose();
    virtual Sim::ConnStatus OnStatusCheck();
    static void FetchData(float dT);
private:
    void Update(float dT);
    Attrib::Gen::effects mAttributes;
    WorldConn::Reference mOwnerRef;
    EmitterGroup* mEmitters;
    bool mPaused,mSilent;
    Sound::AudioEvent* mAudioEvent;
    static bTList<WorldEffectConn> mList;
    unsigned int mActee;
};
// Original global0198689C, native initializer0088D690.
Sim::Connection::Prototype _WorldEffectConn(UCrc32("WorldEffectConn"),&WorldEffectConn::Construct);
#pragma bss_seg(push, ".bss$W86")
bTList<WorldEffectConn> WorldEffectConn::mList;
#pragma bss_seg(pop)

// PC007689E0; static linkage is present in the original stStaticProc record.
static Attrib::RefSpec ChooseAudioAttributes(const Attrib::Gen::effects& effect,
    const bMatrix4* matrix,const bVector3* normal)
{
    if (matrix && normal) {
        Attrib::RefSpec selected;
        const float side=(matrix->v0.z*normal->z+matrix->v0.y*normal->y)+matrix->v0.x*normal->x;
        const float vertical=(matrix->v2.z*normal->z+matrix->v2.y*normal->y)+matrix->v2.x*normal->x;
        if (side < -0.7070000171661377f) selected=effect.AudioFX_FRONT();
        else if (side > 0.7070000171661377f) selected=effect.AudioFX_REAR();
        else if (vertical < -0.7070000171661377f) selected=effect.AudioFX_TOP();
        else if (vertical > 0.7070000171661377f) selected=effect.AudioFX_BOTTOM();
        else selected=effect.AudioFX_SIDE();
        if (selected.mCollectionKey && selected.mClassKey) return selected;
    }
    return effect.AudioFX_DEFAULT();
}

// PC00768B74..00768B7B, complete own method inlining in the callback below.
void WorldEffectConn::ResetEmitterGroup() { mEmitters=0; }
// PC00768B70.
void HandleWorldEffectEmitterGroupDelete(void* subscriber,EmitterGroup*)
{
    static_cast<WorldEffectConn*>(subscriber)->ResetEmitterGroup();
}
// PC00789220; original Sim::Connection::operator new uses FastMem.
Sim::Connection* WorldEffectConn::Construct(const Sim::ConnectionData& data)
{
    return new WorldEffectConn(data,static_cast<WorldConn::Pkt_Effect_Open*>(data.pkt));
}
// PC00786A90.
WorldEffectConn::WorldEffectConn(const Sim::ConnectionData& data,const WorldConn::Pkt_Effect_Open* packet)
    : Sim::Connection(data),mAttributes(packet->mEffectGroup,0,0),mOwnerRef(packet->mOwner),
      mPaused(false),mSilent(false),mAudioEvent(0),mActee(packet->mActee)
{
    unsigned int flags=0;
    Attrib::Instance owner(packet->mOwnerAttributes,0,0);
    switch (owner.GetClass()) {
        case 0x4A97EC8Fu: flags=0x10000000u; break;
        case 0xCE70D7DBu: flags=0x20000000u; break;
    }
    Attrib::Instance context(packet->mContext,0,0);
    if (context.GetClass()!=0xFB111FEFu) flags|=0x02000000u;
    else flags|=0x01000000u;
    mList.AddTail(this);
    const Attrib::Collection* group=mAttributes.emittergroup().GetCollection();
    mEmitters=0;
    if (group) {
        mEmitters=gEmitterSystem.CreateEmitterGroup(group,flags|0x00800000u);
        if (mEmitters) {
            mEmitters->SubscribeToDeletion(this,HandleWorldEffectEmitterGroupDelete);
            mEmitters->Disable();
        }
    }
}
// PC00783250. EmitterGroup delete is its original slot-pool overload;
// AudioEvent release is virtual slot4. No unknown global free is substituted.
WorldEffectConn::~WorldEffectConn()
{
    if (mEmitters) {
        mEmitters->UnSubscribe();
        delete mEmitters;
    }
    if (mAudioEvent) {
        mAudioEvent->Release();
        mAudioEvent=0;
    }
    bNode::Remove();
}
// PC00783320, original virtual deleting-dtor call and inherited class delete.
void WorldEffectConn::OnClose() { delete this; }
// PC00783330, independently referenced by the native derived virtual table.
Sim::ConnStatus WorldEffectConn::OnStatusCheck() { return Sim::CONNSTATUS_READY; }
// PC007799F0.
void WorldEffectConn::FetchData(float dT)
{
    for (WorldEffectConn* connection=mList.GetHead();connection!=mList.EndOfList();
         connection=connection->GetNext()) connection->Update(dT);
}
// PC00779A30.
void WorldConn::UpdateServices(float dT)
{
    WorldBodyConn::FetchData(dT);
    WorldEffectConn::FetchData(dT);
}

// Native00779460..007799E6. The service packet controls pause, local tracking,
// independently culled emitter/audio intensities and the persistent audio event.
void WorldEffectConn::Update(float dT)
{
    WorldConn::Pkt_Effect_Service pkt;
    if(!Service(&pkt))
    {
        if(!mPaused)
        {
            if(mAudioEvent)
            {
                mAudioEvent->Release();
                mAudioEvent=0;
            }
            mPaused=true;
            if(mEmitters) mEmitters->Disable();
        }
        return;
    }
    mPaused=false;
    UMath::Vector3 simnormal=pkt.mMagnitude;
    const float magnitude=PcNormalizeUMathVector3InPlace(simnormal);
    const float emitterIntensity=PcEvaluateUnitCubic(magnitude,
        reinterpret_cast<const bVector4*>(&mAttributes.EmitterQuadratic()));
    const float audioIntensity=PcEvaluateUnitCubic(magnitude,
        reinterpret_cast<const bVector4*>(&mAttributes.AudioQuadratic()));
    bVector3 position,normal,velocity;
    position.x=pkt.mPosition.z;position.y=-pkt.mPosition.x;position.z=pkt.mPosition.y;
    normal.x=simnormal.z;normal.y=-simnormal.x;normal.z=simnormal.y;
    velocity.x=0.0f;velocity.y=0.0f;velocity.z=0.0f;
    if(mOwnerRef.GetVelocity() && mAttributes.InheritVelocity()>0.0f)
    {
        const float inherit=mAttributes.InheritVelocity();
        const bVector3* sourceVelocity=mOwnerRef.GetVelocity();
        velocity.x=static_cast<float>(static_cast<float>(sourceVelocity->x)*inherit);
        velocity.y=static_cast<float>(static_cast<float>(sourceVelocity->y)*inherit);
        velocity.z=static_cast<float>(static_cast<float>(sourceVelocity->z)*inherit);
    }
    if(pkt.mTracking && mOwnerRef.GetMatrix())
    {
        bVector3 world_pos,world_mag;
        bMulMatrix(&world_pos,mOwnerRef.GetMatrix(),&position);
        bRotateVector(&world_mag,mOwnerRef.GetMatrix(),&normal);
        position.x=world_pos.x;position.y=world_pos.y;position.z=world_pos.z;
        normal.x=world_mag.x;normal.y=world_mag.y;normal.z=world_mag.z;
    }
    const float distance=Sound::DistanceToView(&position);
    if(mEmitters)
    {
        UQuat quat;
        static const UMath::Vector3 up={0.0f,0.0f,1.0f};
        quat.BuildDeltaAxis(up,reinterpret_cast<const UMath::Vector3&>(normal));
        bMatrix4 matrix;
        VU0_quattom4(quat,reinterpret_cast<UMath::Matrix4&>(matrix));
        matrix.v3.x=position.x;matrix.v3.y=position.y;matrix.v3.z=position.z;matrix.v3.w=1.0f;
        if(mEmitters)
        {
            if(emitterIntensity>0.0f && distance<mAttributes.VisualCullDist())
            {
                mEmitters->Enable();
                mEmitters->SetLocalWorld(&matrix);
                mEmitters->SetInheritVelocity(&velocity);
                mEmitters->SetIntensity(emitterIntensity);
                mEmitters->Update(dT);
            }
            else mEmitters->Disable();
        }
    }
    if(!mAudioEvent)
    {
        if(!mSilent && audioIntensity>0.0f && distance<mAttributes.AudioCullDist())
        {
            Sound::AudioEventParams params;
            params.position.x=position.x;params.position.y=position.y;params.position.z=position.z;
            params.normal.x=normal.x;params.normal.y=normal.y;params.normal.z=normal.z;
            params.velocity.x=velocity.x;params.velocity.y=velocity.y;params.velocity.z=velocity.z;
            params.magnitude=audioIntensity;
            params.object=mOwnerRef.GetWorldID();
            params.attributes=ChooseAudioAttributes(mAttributes,mOwnerRef.GetMatrix(),&normal);
            params.other_object=mActee;
            mAudioEvent=Sound::AudioEvent::CreateInstance(params);
            if(!mAudioEvent) mSilent=true;
        }
    }
    else if(audioIntensity>0.0f && distance<mAttributes.AudioCullDist())
        mAudioEvent->Update(position,normal,velocity,audioIntensity);
    else
    {
        mAudioEvent->Release();
        mAudioEvent=0;
    }
}

// Native00786C40..00787350. All local attributes/references release in their
// original order, including early exits and the immediate audio-event release.
int* World_OneShotEffect(Sim::Packet* pkt)
{
    WorldConn::Pkt_Effect_Send* pe=static_cast<WorldConn::Pkt_Effect_Send*>(pkt);
    Attrib::Gen::effects effects(pe->mEffectGroup,0,0);
    if(!effects.IsValid()) return 0;
    unsigned int effect_creation_flags=0;
    Attrib::Instance owner_attribs(pe->mOwnerAttributes,0,0);
    switch(owner_attribs.GetClass())
    {
        case 0x4A97EC8Fu:effect_creation_flags=0x10000000u;break;
        case 0xCE70D7DBu:effect_creation_flags=0x20000000u;break;
    }
    Attrib::Instance context_attribs(pe->mContext,0,0);
    if(context_attribs.GetClass()==0xFB111FEFu) effect_creation_flags|=0x01000000u;
    else effect_creation_flags|=0x02000000u;
    bVector3 position;
    position.x=pe->mPosition.z;position.y=-pe->mPosition.x;position.z=pe->mPosition.y;
    const float distance=Sound::DistanceToView(&position);
    const bool noaudio=distance>effects.AudioCullDist();
    const bool novideo=distance>effects.VisualCullDist();
    if(noaudio && novideo) return 0;
    UMath::Vector4 mEmitterQuadratic={0.0f,1.0f,0.0f,0.0f};
    UMath::Vector4 mAudioQuadratic={0.0f,1.0f,0.0f,0.0f};
    Attrib::TAttrib<UMath::Vector4> attrib;
    if(effects.EmitterQuadratic(attrib)) mEmitterQuadratic=attrib.Get(0);
    if(effects.AudioQuadratic(attrib)) mAudioQuadratic=attrib.Get(0);
    UMath::Vector3 simnormal=pe->mMagnitude;
    const float magnitude=PcNormalizeUMathVector3InPlace(simnormal);
    const float emitterIntensity=PcEvaluateUnitCubic(magnitude,
        reinterpret_cast<const bVector4*>(&mEmitterQuadratic));
    const float audioIntensity=PcEvaluateUnitCubic(magnitude,
        reinterpret_cast<const bVector4*>(&mAudioQuadratic));
    if(emitterIntensity<=0.0f && audioIntensity<=0.0f) return 0;
    WorldConn::Reference effect_object(pe->mOwner);
    bVector3 velocity;
    velocity.x=0.0f;velocity.y=0.0f;velocity.z=0.0f;
    const float inherit=effects.InheritVelocity();
    if(effect_object.GetMatrix() && inherit>0.0f)
    {
        const bVector3* sourceVelocity=effect_object.GetVelocity();
        velocity.x=static_cast<float>(static_cast<float>(sourceVelocity->x)*inherit);
        velocity.y=static_cast<float>(static_cast<float>(sourceVelocity->y)*inherit);
        velocity.z=static_cast<float>(static_cast<float>(sourceVelocity->z)*inherit);
    }
    bVector3 normal;
    normal.x=simnormal.z;normal.y=-simnormal.x;normal.z=simnormal.y;
    if(emitterIntensity>0.0f && !novideo)
    {
        EmitterGroup* emitter_group=gEmitterSystem.CreateEmitterGroup(
            effects.emittergroup().GetCollection(),effect_creation_flags|0x00400000u);
        if(emitter_group)
        {
            UQuat quat;
            static const UMath::Vector3 up={0.0f,1.0f,0.0f};
            quat.BuildDeltaAxis(up,simnormal);
            UMath::Matrix4 mat;
            VU0_quattom4(quat,mat);
            bMatrix4 matrix;
            bConvertFromBond(matrix,reinterpret_cast<const bMatrix4&>(mat));
            { const bVector4 row = {position.x,position.y,position.z,1.0f}; matrix.v3 = row; }
            emitter_group->SetIntensity(emitterIntensity);
            emitter_group->MakeOneShot(true);
            emitter_group->SetAutoUpdate(true);
            emitter_group->SetLocalWorld(&matrix);
            emitter_group->SetInheritVelocity(&velocity);
        }
    }
    if(audioIntensity>0.0f && !noaudio)
    {
        Sound::AudioEventParams params;
        params.position.x=position.x;params.position.y=position.y;params.position.z=position.z;
        params.normal.x=normal.x;params.normal.y=normal.y;params.normal.z=normal.z;
        params.magnitude=audioIntensity;
        params.object=pe->mOwner;
        params.attributes=ChooseAudioAttributes(effects,effect_object.GetMatrix(),&normal);
        params.other_object=pe->mActee;
        Sound::AudioEvent* event=Sound::AudioEvent::CreateInstance(params);
        if(event) event->Release();
    }
    return 0;
}

// Original globals0198D2E0/0198D2EC; native initializers0088D6F0/0088D730.
Sim::ConnDirect::Prototype _World_OneShotEffect(UCrc32("World_OneShotEffect"),&World_OneShotEffect);
Sim::ConnDirect::Prototype _World_UpdateBody(UCrc32("World_UpdateBody"),&World_UpdateBody);
// PC00768B90. This is native virtual destruction of Server, whose explicit
// original class allocation overloads are declared above; map ABI is pending.
void WorldConn::RestoreServices()
{
    delete _Server;
    _Server=0;
}

namespace WorldConn {
// PC inline007892C6..007892F1. All work is original automatic map construction.
Server::Server() {}
// PC007868F0. Only original automatic map destruction; no per-Body deletion.
Server::~Server() {}
// PC00784EC0. A failed Body allocation is still inserted as a nullmap value.
Server::Body* Server::LockID(unsigned int id)
{
    UTL::Std::map<unsigned int,Body*,_type_WorldConnServerMap>::iterator iter=mBodies.find(id);
    if (iter==mBodies.end()) {
        Body* body=new Body;
        mBodies[id]=body;
        return body;
    }
    ++iter->second->refcount;
    return iter->second;
}
// PC00781E10. Native doesnot check find(end) or null before refcountdecrement.
void Server::UnlockID(unsigned int id)
{
    UTL::Std::map<unsigned int,Body*,_type_WorldConnServerMap>::iterator iter=mBodies.find(id);
    --iter->second->refcount;
    if (iter->second->refcount==0) {
        delete iter->second;
        mBodies.erase(iter);
    }
}
// PC00789290; original class FastMem allocation and automatic mapctor.
void InitServices() { _Server=new Server; }
}
