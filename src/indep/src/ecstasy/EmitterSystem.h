#pragma once
#include "../Identifiers/RenderingFlags.hpp"
#include "bMath.hpp"
#include "bList.hpp"
#include "bSlotPool.hpp"
#include "UStandard.h"
#include "../generated/attribsys/classes/emittergroup.h"
#include "../generated/attribsys/classes/emitterdata.h"

struct TextureInfo;
class bChunk;
class bChunkLoader;
class Emitter;
class EmitterGroup;
class EmitterSystem;
class eView;

struct TexturePageRange
{
    float u0, u1, v0, v1;
    unsigned int flags, texture_namehash, pad1, pad2;
};

struct __declspec(align(16)) smVector3 { bVector3 v; float magnitude; };
class EmitterParticle : public bTNode<EmitterParticle>
{
public:
    EmitterParticle();
    unsigned int mColour;
    float mSize;
    smVector3 mVel, mAcc;
    float mPosX, mPosY, mPosZ;
    unsigned int mFlags, mUVStart, mUVEnd;
    unsigned short mLife, mAngle, mAnimFrame;
    unsigned char mInitialAngle, mRotOffset;
    static void* operator new(unsigned int size);
    static void operator delete(void* ptr);
};
class EmitterGroupAttribWrapper
{
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* memory,unsigned int size);
    Attrib::Gen::emittergroup mStaticData;
    EmitterGroupAttribWrapper(const Attrib::Collection* spec);
    const Attrib::Gen::emittergroup& GetAttributes() const;
};
class EmitterDataAttribWrapper
{
public:
    static void* operator new(unsigned int size);
    static void operator delete(void* mem,unsigned int size);
    Attrib::Gen::emitterdata mStaticData;
    __declspec(align(16)) bMatrix4 mColourBasis;
    bMatrix4 mExtraBasis;
    EmitterDataAttribWrapper(const Attrib::Collection* spec);
    const Attrib::Gen::emitterdata& GetAttributes() const;
    const bMatrix4* GetColourBasis() const;
    const bMatrix4* GetExtraBasis() const;
    void CalculateBases();
};
enum EmitterControlState
{
    ECS_ERROR=0, ECS_NOT_STARTED=1, ECS_DELAYING=2,
    ECS_ON_CYCLE=3, ECS_OFF_CYCLE=4, ECS_ON=5, ECS_OFF=6
};
class EmitterControl
{
public:
    EmitterControlState mState;
    float mTime;
    EmitterControl();
    EmitterControlState GetState();
    float GetTime();
    void ForceOff();
    void ForceOn();
    bool Update(float dt, Emitter* em, float& rollover_time);
};

class Emitter : public bTNode<Emitter>
{
public:
    EmitterControl mControl;
    float mParticleAccumulation;
    unsigned int mRandomSeed, mFlags;
    unsigned short mNumParticles, mListIndex;
    bMatrix4 mLocalWorld;
    bVector3 mInheritVelocity;
    float mMinIntensity, mMaxIntensity;
    TexturePageRange* mTexturePageRange;
    EmitterDataAttribWrapper* mDynamicData;
    bTList<EmitterParticle> mParticles;
    bPNode* mTexPageTokenNode;
    EmitterGroup* mGroup;
    Emitter(const Attrib::Collection* spec, EmitterGroup* parent_group);
    ~Emitter();
    static void* operator new(unsigned int size);
    static void operator delete(void* ptr);

    void SetLocalWorld(const bMatrix4* localWorld)
    {
        PcCopyMatrix4(&mLocalWorld, localWorld);
    }
    void MakeOneShot();
    bool IsOneShot() const;
    void ClearOrphanedParticlesFlag();
    void SetOrphanedParticlesFlag();
    bool HasOrphanedParticles() const;
    void Enable();
    void Disable();
    bool IsEnabled() const;
    void SetInheritVelocity(const bVector3* velocity);
    void SetIntensityRange(float minimum,float maximum);
    unsigned short GetParticleListIndex();
    unsigned short CalcParticleListIndex();
    const char* GetEmitterCollectionName();
    unsigned int GetTextureHash();
    void GetInitialParticleColorAndSize(const bMatrix4* xtra_basis,const bMatrix4* clr_basis,EmitterParticle* outParticle) const;
    void GetConeVelocity(float& x,float& y,float& z,unsigned int& rand_seed) const;
    void GetDiscVelocity(float& x,float& y,float& z,unsigned int& rand_seed) const;
    void SpawnParticles(float dt,float intensity);
    bool Update(float dt,float& rollover_time);
    void SetTexturePageRange(TexturePageRange* texturePageRange);
    void GetStandardUVs(unsigned int* mUVStart, unsigned int* mUVEnd);
    const Attrib::Gen::emitterdata& GetAttributes() const;
    EmitterDataAttribWrapper* GetEmitterData();
    unsigned int GetNumParticles();
    void DecrementNumParticles();
    unsigned int GetFlags();
    EmitterControlState GetControlState();
    float GetControlTime();
    bTList<EmitterParticle>& GetParticles();
};
class EmitterLibrary;
class WorldFXTrigger : public bTNode<WorldFXTrigger>
{
public:
    EmitterLibrary* mLib;
    float mTriggerRadius;
    bVector3 mWorldPos;
    float mResetTime;
    unsigned short mProbability;
    unsigned char mState, mFlags;
    float mLastEnd;
    unsigned int pad;
    void EndianSwap();
};
class EmitterLibrary
{
public:
    unsigned int GroupKey, Padding;
    unsigned short SectionNumber, mNumTriggers;
    EmitterGroup* mGroup;
    bMatrix4 LocalWorld;
    void EndianSwap();
};
class EmitterLibraryHeader
{
public:
    int EndianSwapped, Version, NumEmitterLibraries, SectionNumber;
    void EndianSwap();
    EmitterLibrary* GetLibrary(int i);
    unsigned short* GetLibraryNumTriggers(int i);
    WorldFXTrigger* GetLibraryTriggers(int i);
};

class __declspec(align(16)) EmitterGroup : public bTNode<EmitterGroup>
{
public:
    bTList<Emitter> mEmitters;
    unsigned int mGroupKey, Padding, mFlags;
    unsigned short mNumEmitters, mSectionNumber;
    bMatrix4 mLocalWorld;
    void* mSubscriber;
    float mFarClip, mIntensity;
    void (*mDeleteCallback)(void*, EmitterGroup*);
    EmitterGroupAttribWrapper* mDynamicData;
    unsigned int mNumZeroParticleFrames,mCreationTimeStamp,pad;
    EmitterGroup(const Attrib::Collection* spec, unsigned int creation_context_flags);
    ~EmitterGroup();
    static void* operator new(unsigned int size);
    static void operator delete(void* ptr);
    void EndianSwap();
    bool LoadEmitters();
    void UnloadEmitters(bool kill_particles);
    void SetIntensity(float intensity);
    unsigned int NumEmitters() const;
    unsigned int CurrentNumEmitters() const;
    const bMatrix4* GetLocalWorld() const;
    unsigned int GetNumParticles();
    void SetLocalWorld(const bMatrix4* m);
    void SetInheritVelocity(const bVector3* vel);
    const Attrib::Gen::emittergroup& GetAttribs() const;
    unsigned int GetGroupKey();
    bVector3* GetPosition();
    float GetFarClip() const;
    void SetAutoUpdate(bool enabled);
    bool IsAutoUpdate();
    bool IsStatic();
    void ClearLoadedFlag();
    void SetLoadedFlag();
    bool IsLoaded() const;
    void ClearEnabledFlag();
    void SetEnabledFlag();
    bool IsEnabled() const;
    bool IsOldSurfaceEffect();
    bool IsFlagSet(unsigned int mask);
    unsigned int GetFlags();
    bTList<Emitter>& GetEmitters();
    bool MakeOneShot(bool force_all);
    void Enable();
    void Disable();
    void DumpEmitterInfo();
    void SubscribeToDeletion(void* subscriber, void (*callback)(void*, EmitterGroup*));
    void UnSubscribe();
    bool SetEmitters(unsigned int creation_context_flags);
    void Update(float dt);
};

class EmitterSystem
{
public:
    struct LibEntry { unsigned int Key; EmitterLibrary* Lib; bool operator<(const LibEntry& other) const; };
    static TexturePageRange* mTextureRanges;
    static int mNumTextureRanges;
    int mTotalNumParticles;
    int mParticleListCounts[66];
    bPList<Emitter> mParticleLists[66];
    __declspec(align(16)) bVector3 mInterestPoints[2], mInterestVectors[2];
    UTL::Std::map<unsigned int, EmitterDataAttribWrapper*> mEmitterDataMap;
    UTL::Std::map<unsigned int, EmitterGroupAttribWrapper*> mEmitterGroupMap;
    bTList<EmitterGroup> mEmitterGroups;
    bTList<WorldFXTrigger> mWorldTriggers;
    int mNumTriggers;
    TextureInfo* mCurrentTexture;
    unsigned int mNumEmitterGroups, mNumEmitters;
    UTL::Std::vector<LibEntry> mLibs;
    static bChunkLoader mLoader;
    static bChunkLoader mLibLoader;
    static bChunkLoader mTexPageLoader;
    EmitterSystem();
    static int Loader(bChunk* bchunk);
    static int Unloader(bChunk* bchunk);
    bool IsCloseEnough(const bVector3* position,float farClip,int checkDirection,float minimumDot) const;
    static int TexturePageLoader(bChunk* bchunk);
    static int TexturePageUnloader(bChunk* bchunk);
    EmitterDataAttribWrapper* GetEmitterData(const Attrib::Collection* spec);
    EmitterGroupAttribWrapper* GetEmitterGroup(const Attrib::Collection* spec);
    static void Init();
    void UpdateInterestPoints();
    void Update(float dT);
    void UpdateParticles(float dT);
    void Render(eView* view);
    void Shutdown();
    void AddEmitterGroup(EmitterGroup* group);
    void RemoveEmitterGroup(EmitterGroup* group);
    void OrphanParticlesFromThisEmitter(Emitter* em);
    void KillParticlesFromThisEmitter(Emitter* em);
    void KillParticle(Emitter* em, EmitterParticle* particle);
    EmitterParticle* GetNewParticle(Emitter* spawning_emitter);
    void KillEverything();
    EmitterGroup* CreateEmitterGroup(const Attrib::StringKey& group_name, unsigned int creation_context_flags);
    EmitterGroup* CreateEmitterGroup(const unsigned int& group_key, unsigned int creation_context_flags);
    EmitterGroup* CreateEmitterGroup(const Attrib::Collection* group_spec, unsigned int creation_context_flags);
    static TexturePageRange* GetTexturePageRange(unsigned int namehash);
    static void SetTexturePageRanges(int num_ranges, TexturePageRange* ranges);
    int GetNumParticlesInList(int listix);
    bPList<Emitter>* GetParticleList(int listix);
    int GetNumParticles();
    void AddTrigger(WorldFXTrigger* trigger);
    void KillTrigger(WorldFXTrigger* trigger);
    int GetNumTriggers();
    bTList<WorldFXTrigger>* GetTriggers();
    int GetNumEmitters();
    int GetNumEmitterGroups();
    void OnDeleteEmitter();
    void KillEffectsMatchingFlag(unsigned int flags_to_match);
    void AddLibrary(EmitterLibrary* lib);
    void RemoveLibrary(EmitterLibrary* lib);
    void RefreshWorldEffects();
    EmitterLibrary* FindLibrary(unsigned int key);
};
extern EmitterSystem gEmitterSystem;
extern SlotPool* ParticleSlotPool;
extern SlotPool* EmitterSlotPool;
extern SlotPool* EmitterGroupSlotPool;
void InitParticleSlotPool();
void KillParticleSlotPool();
void InitEmitterSlotPool();
void KillEmitterSlotPool();
void InitEmitterGroupSlotPool();
void KillEmitterGroupSlotPool();
void ExpandFXSlotPools();
void CollapseFXSlotPools();
void NotifyLibOfDeletion(void* lib, EmitterGroup* grp);

inline void* EmitterParticle::operator new(unsigned int size)
{
    return bOMalloc(ParticleSlotPool);
}

inline void EmitterParticle::operator delete(void* ptr)
{
    bFree(ParticleSlotPool, ptr);
}

inline const Attrib::Gen::emittergroup& EmitterGroupAttribWrapper::GetAttributes() const
{
    return mStaticData;
}

inline const bMatrix4* EmitterDataAttribWrapper::GetColourBasis() const
{
    return &mColourBasis;
}

inline const bMatrix4* EmitterDataAttribWrapper::GetExtraBasis() const
{
    return &mExtraBasis;
}

inline const Attrib::Gen::emitterdata& EmitterDataAttribWrapper::GetAttributes() const
{
    return mStaticData;
}

inline EmitterControl::EmitterControl()
{
    mState=ECS_NOT_STARTED;
    mTime=0.0f;
}

inline EmitterControlState EmitterControl::GetState()
{
    return mState;
}

inline void* Emitter::operator new(unsigned int size)
{
    return bOMalloc(EmitterSlotPool);
}

inline void Emitter::operator delete(void* ptr)
{
    bFree(EmitterSlotPool,ptr);
}

inline void Emitter::MakeOneShot()
{
    mFlags|=1u;
}

inline bool Emitter::IsOneShot() const
{
    return (mFlags&1u)!=0;
}

inline void Emitter::SetOrphanedParticlesFlag()
{
    mFlags|=8u;
}

inline bool Emitter::HasOrphanedParticles() const
{
    return static_cast<bool>(mFlags&8u);
}

inline void Emitter::Disable()
{
    mFlags&=~EMITTER_FLAGS_ENABLED;
}

inline void Emitter::Enable()
{
    mFlags|=EMITTER_FLAGS_ENABLED;
}

inline bool Emitter::IsEnabled() const
{
    return static_cast<bool>(mFlags&EMITTER_FLAGS_ENABLED);
}

inline void Emitter::SetInheritVelocity(const bVector3* velocity)
{
    const float y=velocity->y;
    const float z=velocity->z;
    mInheritVelocity.x=velocity->x;
    mInheritVelocity.y=y;
    mInheritVelocity.z=z;
}

inline void Emitter::SetIntensityRange(float minimum, float maximum)
{
    mMinIntensity=minimum;
    mMaxIntensity=maximum;
}

inline EmitterDataAttribWrapper* Emitter::GetEmitterData()
{
    return mDynamicData;
}

inline unsigned int Emitter::GetNumParticles()
{
    return mNumParticles;
}

inline void Emitter::DecrementNumParticles()
{
    --mNumParticles;
}

inline unsigned int Emitter::GetFlags()
{
    return mFlags;
}

inline bTList<EmitterParticle>& Emitter::GetParticles()
{
    return mParticles;
}

inline void* EmitterGroup::operator new(unsigned int size)
{
    return bOMalloc(EmitterGroupSlotPool);
}

inline void EmitterGroup::operator delete(void* ptr)
{
    bFree(EmitterGroupSlotPool, ptr);
}

inline const Attrib::Gen::emittergroup& EmitterGroup::GetAttribs() const
{
    return mDynamicData->GetAttributes();
}

inline float EmitterGroup::GetFarClip() const
{
    return mFarClip;
}

inline void EmitterGroup::SetIntensity(float intensity)
{
    mIntensity=intensity;
}

inline void EmitterGroup::SetAutoUpdate(bool enabled)
{
    if (enabled==true) {
        mFlags|=1u;
        return;
    }
    mFlags&=~1u;
}

inline bool EmitterGroup::IsAutoUpdate()
{
    const volatile unsigned int& flags=mFlags;
    return static_cast<unsigned char>(flags&1u)==1;
}

inline bool EmitterGroup::IsStatic()
{
    const volatile unsigned int& flags=mFlags;
    return static_cast<unsigned char>(flags&2u)==2;
}

inline void EmitterGroup::ClearLoadedFlag()
{
    mFlags&=~8u;
}

inline void EmitterGroup::SetLoadedFlag()
{
    mFlags|=8u;
}

inline bool EmitterGroup::IsLoaded() const
{ unsigned char result=(mFlags >> 3) & 1u; return result; }

inline void EmitterGroup::ClearEnabledFlag()
{
    mFlags&=~EMITTER_FLAGS_ENABLED;
}

inline void EmitterGroup::SetEnabledFlag()
{
    mFlags|=EMITTER_FLAGS_ENABLED;
}

inline bool EmitterGroup::IsEnabled() const
{
    return static_cast<bool>(mFlags&EMITTER_FLAGS_ENABLED);
}

inline bool EmitterGroup::IsOldSurfaceEffect()
{
    return static_cast<bool>(mFlags&EMITTER_FLAGS_OLD_SURFACE_EFFECT);
}

inline bool EmitterGroup::IsFlagSet(unsigned int mask)
{ return (mFlags & mask) > 0u; }

inline unsigned int EmitterGroup::GetFlags()
{
    return mFlags;
}

inline bTList<Emitter>& EmitterGroup::GetEmitters()
{
    return mEmitters;
}

inline int EmitterSystem::GetNumParticles()
{
    return mTotalNumParticles;
}

inline bTList<WorldFXTrigger>* EmitterSystem::GetTriggers()
{
    return &mWorldTriggers;
}

inline int EmitterSystem::GetNumEmitters()
{
    return mNumEmitters;
}

inline void EmitterSystem::OnDeleteEmitter()
{
    --mNumEmitters;
}

extern bool EnableParticleSystem;
extern bool IsInNIS;
void EmitterSystem_OnStartNIS();
void EmitterSystem_OnEndNis();
void SetParticleSystemStats(int num_particles, int max_num_particles, int num_particle_textures, int max_num_particle_textures, int num_emitters, int max_num_emitters, int num_groups, int max_num_groups);
int GetNumParticleTextures();

inline EmitterParticle::EmitterParticle()
{
    mVel.v.x=0.0f; mVel.v.y=0.0f; mVel.v.z=0.0f; mVel.magnitude=0.0f;
    mAcc.v.x=0.0f; mAcc.v.y=0.0f; mAcc.v.z=0.0f; mAcc.magnitude=0.0f;
    Next=0; Prev=0; mColour=0; mSize=0.0f;
    mPosZ=0.0f; mPosY=0.0f; mPosX=0.0f;
    mFlags=0; mUVStart=0; mUVEnd=0;
    mLife=0; mAngle=0; mAnimFrame=0; mInitialAngle=0; mRotOffset=0;
}

inline unsigned int EmitterGroup::CurrentNumEmitters() const
{
    return mNumEmitters;
}

inline void EmitterSystem::AddTrigger(WorldFXTrigger* trigger)
{
    mWorldTriggers.AddTail(trigger);
    ++mNumTriggers;
}

inline void EmitterSystem::KillTrigger(WorldFXTrigger* trigger)
{
    trigger->Remove();
    --mNumTriggers;
}

inline int EmitterSystem::GetNumEmitterGroups()
{
    return mNumEmitterGroups;
}

inline bool EmitterSystem::LibEntry::operator<(const LibEntry& other) const
{
    return Key<other.Key;
}

#include "FastMem.h"

inline void* EmitterGroupAttribWrapper::operator new(unsigned int size)
{
    return gFastMem.Alloc(size,0);
}

inline void* EmitterDataAttribWrapper::operator new(unsigned int size)
{
    return gFastMem.Alloc(size,0);
}

inline void EmitterDataAttribWrapper::operator delete(void* mem,unsigned int size)
{
    if (mem) gFastMem.Free(mem,size,0);
}

void GetAnimatedUVs(EffectParticleAnimation texture_layout_type,int frame,unsigned int* uvS,unsigned int* uvE);
void AdjustConstrainedParticle(bVector4& position,bVector4& local_basis_x,bVector4& local_basis_y,bVector4& wp0,bVector4& wp1,bVector4& wp2,bVector4& wp3);

struct EmitterPackHeader
{
    int SectionNumber,EndianSwapped,Version,NumEmitterGroups;
};
