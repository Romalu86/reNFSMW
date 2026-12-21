#pragma once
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
// Original named vector type; PC particles have 0x20-byte velocity/acceleration
// slots, beginning at +10/+30. No platform byte array is substituted.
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
    static void* operator new(unsigned int);
    static void operator delete(void*);
};
class EmitterGroupAttribWrapper
{
public:
    static void* operator new(unsigned int);
    static void operator delete(void*,unsigned int);
    Attrib::Gen::emittergroup mStaticData;
    EmitterGroupAttribWrapper(const Attrib::Collection*);
    const Attrib::Gen::emittergroup& GetAttributes() const;
};
class EmitterDataAttribWrapper
{
public:
    static void* operator new(unsigned int);
    static void operator delete(void*,unsigned int);
    Attrib::Gen::emitterdata mStaticData;
    __declspec(align(16)) bMatrix4 mColourBasis;
    bMatrix4 mExtraBasis;
    EmitterDataAttribWrapper(const Attrib::Collection*);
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
    bool Update(float, Emitter*, float&);
};
// PC size 0x90; every member name comes from the original Emitter declaration.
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
    Emitter(const Attrib::Collection*, EmitterGroup*);
    ~Emitter();
    static void* operator new(unsigned int);
    static void operator delete(void*);
    // PC inline00503BE0..00503BEA; definition ownership provisional.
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
    void SetInheritVelocity(const bVector3*);
    void SetIntensityRange(float,float);
    unsigned short GetParticleListIndex();
    unsigned short CalcParticleListIndex();
    const char* GetEmitterCollectionName();
    unsigned int GetTextureHash();
    void GetInitialParticleColorAndSize(const bMatrix4*,const bMatrix4*,EmitterParticle*) const;
    void GetConeVelocity(float&,float&,float&,unsigned int&) const;
    void GetDiscVelocity(float&,float&,float&,unsigned int&) const;
    void SpawnParticles(float,float);
    bool Update(float,float&);
    void SetTexturePageRange(TexturePageRange*);
    void GetStandardUVs(unsigned int*, unsigned int*);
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
    EmitterLibrary* GetLibrary(int);
    unsigned short* GetLibraryNumTriggers(int);
    WorldFXTrigger* GetLibraryTriggers(int);
};
// PC fields through mDynamicData: +08 list,+10 key,+18 flags,+20 matrix,
// +60 subscriber,+64 farclip,+68 intensity,+6C callback,+70 dynamic data.
// PC-only members+74/+78 and retained scalar pad+7C are tracked as provisional names.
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
    EmitterGroup(const Attrib::Collection*, unsigned int);
    ~EmitterGroup();
    static void* operator new(unsigned int);
    static void operator delete(void*);
    void EndianSwap();
    bool LoadEmitters();
    void UnloadEmitters(bool);
    void SetIntensity(float);
    unsigned int NumEmitters() const;
    unsigned int CurrentNumEmitters() const;
    const bMatrix4* GetLocalWorld() const;
    unsigned int GetNumParticles();
    void SetLocalWorld(const bMatrix4*);
    void SetInheritVelocity(const bVector3*);
    const Attrib::Gen::emittergroup& GetAttribs() const;
    unsigned int GetGroupKey();
    bVector3* GetPosition();
    float GetFarClip() const;
    void SetAutoUpdate(bool);
    bool IsAutoUpdate();
    bool IsStatic();
    void ClearLoadedFlag();
    void SetLoadedFlag();
    bool IsLoaded() const;
    void ClearEnabledFlag();
    void SetEnabledFlag();
    bool IsEnabled() const;
    bool IsOldSurfaceEffect();
    bool IsFlagSet(unsigned int);
    unsigned int GetFlags();
    bTList<Emitter>& GetEmitters();
    bool MakeOneShot(bool);
    void Enable();
    void Disable();
    void DumpEmitterInfo();
    void SubscribeToDeletion(void*, void (*)(void*, EmitterGroup*));
    void UnSubscribe();
    bool SetEmitters(unsigned int);
    void Update(float);
};
// Original container declarations retained. Modern standard-library map/vector
// layout is an explicit ABI gate; no replacement fields or padded fake layout.
class EmitterSystem
{
public:
    struct LibEntry { unsigned int Key; EmitterLibrary* Lib; bool operator<(const LibEntry&) const; };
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
    static int Loader(bChunk*);
    static int Unloader(bChunk*);
    bool IsCloseEnough(const bVector3*,float,int,float) const;
    static int TexturePageLoader(bChunk*);
    static int TexturePageUnloader(bChunk*);
    EmitterDataAttribWrapper* GetEmitterData(const Attrib::Collection*);
    EmitterGroupAttribWrapper* GetEmitterGroup(const Attrib::Collection*);
    static void Init();
    void UpdateInterestPoints();
    void Update(float dT);
    void UpdateParticles(float dT);
    void Render(eView* view); //original own EmitterSystem.cpp scope00D0A948
    void Shutdown();
    void AddEmitterGroup(EmitterGroup*);
    void RemoveEmitterGroup(EmitterGroup*);
    void OrphanParticlesFromThisEmitter(Emitter*);
    void KillParticlesFromThisEmitter(Emitter*);
    void KillParticle(Emitter*, EmitterParticle*);
    EmitterParticle* GetNewParticle(Emitter*);
    void KillEverything();
    EmitterGroup* CreateEmitterGroup(const Attrib::StringKey&, unsigned int);
    EmitterGroup* CreateEmitterGroup(const unsigned int&, unsigned int);
    EmitterGroup* CreateEmitterGroup(const Attrib::Collection*, unsigned int);
    static TexturePageRange* GetTexturePageRange(unsigned int);
    static void SetTexturePageRanges(int, TexturePageRange*);
    int GetNumParticlesInList(int);
    bPList<Emitter>* GetParticleList(int);
    int GetNumParticles();
    void AddTrigger(WorldFXTrigger*);
    void KillTrigger(WorldFXTrigger*);
    int GetNumTriggers();
    bTList<WorldFXTrigger>* GetTriggers();
    int GetNumEmitters();
    int GetNumEmitterGroups();
    void OnDeleteEmitter();
    void KillEffectsMatchingFlag(unsigned int);
    void AddLibrary(EmitterLibrary*);
    void RemoveLibrary(EmitterLibrary*);
    void RefreshWorldEffects();
    EmitterLibrary* FindLibrary(unsigned int);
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
void NotifyLibOfDeletion(void*, EmitterGroup*);
// R08 original inline member definitions.
// PC 004FDA90..004FDA9E; original header line 228.
inline void* EmitterParticle::operator new(unsigned int)
{
    return bOMalloc(ParticleSlotPool);
}

// PC 004FDAA0..004FDAB5; original header line 262.
inline void EmitterParticle::operator delete(void* ptr)
{
    bFree(ParticleSlotPool, ptr);
}

// PC 004FDB00..004FDB03; original header line 295.
inline const Attrib::Gen::emittergroup& EmitterGroupAttribWrapper::GetAttributes() const
{
    return mStaticData;
}

// PC 004FDB50..004FDB54; original header line 312.
inline const bMatrix4* EmitterDataAttribWrapper::GetColourBasis() const
{
    return &mColourBasis;
}

// PC 004FDB60..004FDB64; original header line 313.
inline const bMatrix4* EmitterDataAttribWrapper::GetExtraBasis() const
{
    return &mExtraBasis;
}

// PC 004FDB70..004FDB73; original header line 314.
inline const Attrib::Gen::emitterdata& EmitterDataAttribWrapper::GetAttributes() const
{
    return mStaticData;
}

// PC 004FDB80..004FDB90; original header line 349.
inline EmitterControl::EmitterControl()
{
    mState=ECS_NOT_STARTED;
    mTime=0.0f;
}

// PC 004FDB90..004FDB93; original header line 350.
inline EmitterControlState EmitterControl::GetState()
{
    return mState;
}

// PC 004FDBA0..004FDBAE; original header line 373.
inline void* Emitter::operator new(unsigned int)
{
    return bOMalloc(EmitterSlotPool);
}

// PC 004FDBB0..004FDBC5; original header line 374.
inline void Emitter::operator delete(void* ptr)
{
    bFree(EmitterSlotPool,ptr);
}

// PC 004FDBF0..004FDBF5; original header line 383.
inline void Emitter::MakeOneShot()
{
    mFlags|=1u;
}

// PC 004FDC00..004FDC07; original header line 384.
inline bool Emitter::IsOneShot() const
{
    return (mFlags&1u)!=0;
}

// PC 004FDC10..004FDC15; original header line 395.
inline void Emitter::SetOrphanedParticlesFlag()
{
    mFlags|=8u;
}

// PC 004FDC20..004FDC29; original header line 396.
inline bool Emitter::HasOrphanedParticles() const
{
    return static_cast<bool>(mFlags&8u);
}

// PC 004FDC30..004FDC35; original header line 402.
inline void Emitter::Disable()
{
    mFlags&=~0x10u;
}

// PC 004FDC40..004FDC45; original header line 403.
inline void Emitter::Enable()
{
    mFlags|=0x10u;
}

// PC 004FDC50..004FDC59; original header line 404.
inline bool Emitter::IsEnabled() const
{
    return static_cast<bool>(mFlags&0x10u);
}

// PC 004FDC60..004FDC7A; original header line 407.
inline void Emitter::SetInheritVelocity(const bVector3* velocity)
{
    const float y=velocity->y;
    const float z=velocity->z;
    mInheritVelocity.x=velocity->x;
    mInheritVelocity.y=y;
    mInheritVelocity.z=z;
}

// PC 004FDC80..004FDC91; original header line 408.
inline void Emitter::SetIntensityRange(float minimum, float maximum)
{
    mMinIntensity=minimum;
    mMaxIntensity=maximum;
}

// PC 004FDCB0..004FDCB4; original header line 420.
inline EmitterDataAttribWrapper* Emitter::GetEmitterData()
{
    return mDynamicData;
}

// PC 004FDCC0..004FDCC5; original header line 421.
inline unsigned int Emitter::GetNumParticles()
{
    return mNumParticles;
}

// PC 004FDCD0..004FDCD5; original header line 422.
inline void Emitter::DecrementNumParticles()
{
    --mNumParticles;
}

// PC 004FDCE0..004FDCE4; original header line 424.
inline unsigned int Emitter::GetFlags()
{
    return mFlags;
}

// PC 004FDD10..004FDD17; original header line 430.
inline bTList<EmitterParticle>& Emitter::GetParticles()
{
    return mParticles;
}

// PC 004FDD30..004FDD3E; original header line 593.
inline void* EmitterGroup::operator new(unsigned int)
{
    return bOMalloc(EmitterGroupSlotPool);
}

// PC 004FDD40..004FDD55; emitted PS2 header procedure.
inline void EmitterGroup::operator delete(void* ptr)
{
    bFree(EmitterGroupSlotPool, ptr);
}

// PC 004FDD70..004FDD74; original header line 613.
inline const Attrib::Gen::emittergroup& EmitterGroup::GetAttribs() const
{
    return mDynamicData->GetAttributes();
}

// PC 004FDDC0..004FDDC4; original header line 626.
inline float EmitterGroup::GetFarClip() const
{
    return mFarClip;
}

// Native inline007797C1..007797CE; original EmitterSystem.h601.
inline void EmitterGroup::SetIntensity(float intensity)
{
    mIntensity=intensity;
}

// PC 004FDDD0..004FDDEA; original header line 628.
inline void EmitterGroup::SetAutoUpdate(bool enabled)
{
    if (enabled==true) {
        mFlags|=1u;
        return;
    }
    mFlags&=~1u;
}

// PC 004FDDF0..004FDDFD; original header line 629.
inline bool EmitterGroup::IsAutoUpdate()
{
    const volatile unsigned int& flags=mFlags;
    return static_cast<unsigned char>(flags&1u)==1;
}

// PC 004FDE00..004FDE0D; original header line 630.
inline bool EmitterGroup::IsStatic()
{
    const volatile unsigned int& flags=mFlags;
    return static_cast<unsigned char>(flags&2u)==2;
}

// PC 004FDE10..004FDE15; original header line 636.
inline void EmitterGroup::ClearLoadedFlag()
{
    mFlags&=~8u;
}

// PC 004FDE20..004FDE25; original header line 637.
inline void EmitterGroup::SetLoadedFlag()
{
    mFlags|=8u;
}

// PC 004FDE30..004FDE39; original header line 638.
inline bool EmitterGroup::IsLoaded() const
{ unsigned char result=(mFlags >> 3) & 1u; return result; }

// PC 004FDE40..004FDE45; original header line 640.
inline void EmitterGroup::ClearEnabledFlag()
{
    mFlags&=~0x10u;
}

// PC 004FDE50..004FDE55; original header line 641.
inline void EmitterGroup::SetEnabledFlag()
{
    mFlags|=0x10u;
}

// PC 004FDE60..004FDE69; original header line 642.
inline bool EmitterGroup::IsEnabled() const
{
    return static_cast<bool>(mFlags&0x10u);
}

// PC 004FDE70..004FDE79; original header line 645.
inline bool EmitterGroup::IsOldSurfaceEffect()
{
    return static_cast<bool>(mFlags&0x80000u);
}

// PC 004FDE80..004FDE92; original header line 647.
inline bool EmitterGroup::IsFlagSet(unsigned int mask)
{ return (mFlags & mask) > 0u; }

// PC 004FDEA0..004FDEA4; original header line 648.
inline unsigned int EmitterGroup::GetFlags()
{
    return mFlags;
}

// PC 004FDEB0..004FDEB4; original header line 650.
inline bTList<Emitter>& EmitterGroup::GetEmitters()
{
    return mEmitters;
}

// PC 004FDED0..004FDED3; original header line 743.
inline int EmitterSystem::GetNumParticles()
{
    return mTotalNumParticles;
}

// PC 004FDEF0..004FDEF7; original header line 764.
inline bTList<WorldFXTrigger>* EmitterSystem::GetTriggers()
{
    return &mWorldTriggers;
}

// PC 004FDF00..004FDF07; original header line 767.
inline int EmitterSystem::GetNumEmitters()
{
    return mNumEmitters;
}

// PC 004FDF20..004FDF27; original header line 769.
inline void EmitterSystem::OnDeleteEmitter()
{
    --mNumEmitters;
}

// R08 emitter lifecycle declarations.
extern bool EnableParticleSystem;
extern bool IsInNIS;
void EmitterSystem_OnStartNIS();
void EmitterSystem_OnEndNis();
void SetParticleSystemStats(int, int, int, int, int, int, int, int);
int GetNumParticleTextures();
// R08 additional particle and trigger members.

// PC 005039F0..00503A3C; original EmitterSystem.h line 244.
inline EmitterParticle::EmitterParticle()
{
    mVel.v.x=0.0f; mVel.v.y=0.0f; mVel.v.z=0.0f; mVel.magnitude=0.0f;
    mAcc.v.x=0.0f; mAcc.v.y=0.0f; mAcc.v.z=0.0f; mAcc.magnitude=0.0f;
    Next=0; Prev=0; mColour=0; mSize=0.0f;
    mPosZ=0.0f; mPosY=0.0f; mPosX=0.0f;
    mFlags=0; mUVStart=0; mUVEnd=0;
    mLife=0; mAngle=0; mAnimFrame=0; mInitialAngle=0; mRotOffset=0;
}

// PC 004FDD60..004FDD65; original EmitterSystem.h line 605.
inline unsigned int EmitterGroup::CurrentNumEmitters() const
{
    return mNumEmitters;
}

// PC 00503A40..00503A62; original EmitterSystem.h line 760.
inline void EmitterSystem::AddTrigger(WorldFXTrigger* trigger)
{
    mWorldTriggers.AddTail(trigger);
    ++mNumTriggers;
}

// PC 00503A70..00503A87; original EmitterSystem.h line 761.
inline void EmitterSystem::KillTrigger(WorldFXTrigger* trigger)
{
    trigger->Remove();
    --mNumTriggers;
}

// PC 004FDF10..004FDF17; original EmitterSystem.h line 767.
inline int EmitterSystem::GetNumEmitterGroups()
{
    return mNumEmitterGroups;
}

// PC 004FDF30..004FDF3F; original EmitterSystem.h line 822.
inline bool EmitterSystem::LibEntry::operator<(const LibEntry& other) const
{
    return Key<other.Key;
}
// R08 original attribute wrapper allocation.
#include "FastMem.h"
// PC004FDAC0..004FDAD2; original header line293.
inline void* EmitterGroupAttribWrapper::operator new(unsigned int size)
{
    return gFastMem.Alloc(size,0);
}
// PC004FDB10..004FDB22; original header line310.
inline void* EmitterDataAttribWrapper::operator new(unsigned int size)
{
    return gFastMem.Alloc(size,0);
}
// R08 original data-wrapper deallocator.
// PC004FDB30..004FDB4B; emitted PS2 __dl__24EmitterDataAttribWrapperPvUi.
inline void EmitterDataAttribWrapper::operator delete(void* mem,unsigned int size)
{
    if (mem) gFastMem.Free(mem,size,0);
}

// Original global enum declaration: FDR11 record00C331D0. Values used by PC
// GetAnimatedUVs are the subdivision divisors; no platform packing substitute.
// EffectParticleAnimation is declared once in the original emitterdata.h
// consumer included above; its original values remain 0,2,4,8,16.
void GetAnimatedUVs(EffectParticleAnimation,int,unsigned int*,unsigned int*);
void AdjustConstrainedParticle(bVector4&,bVector4&,bVector4&,bVector4&,bVector4&,bVector4&,bVector4&);

// Original FDR11 C6F7DC; PC emitter-group pack header is16 bytes.
struct EmitterPackHeader
{
    int SectionNumber,EndianSwapped,Version,NumEmitterGroups;
};
