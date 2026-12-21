#include <float.h>
#include "EmitterSystem.h"
#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bware.hpp"
#include "Ecstasy.hpp"
#include "../camera/Camera.hpp"
#include <cstddef>
#include "eMath.hpp"
#include "../../libs/support/utility/UMath.h"
#include "Texture.hpp"

// Whole native004FDAE0..004FDAFB, original header allocator pair.
void EmitterGroupAttribWrapper::operator delete(void* memory,unsigned int size)
{
    if(memory) gFastMem.Free(memory,size,0);
}
// Inlined emitter/group reads in0050B037 and0050AFD6.
EmitterControlState Emitter::GetControlState() { return mControl.GetState(); }
bVector3* EmitterGroup::GetPosition()
{
    // Native0050AFD6 supplies group+50; XYZ share the first12 bytes of row3.
    return reinterpret_cast<bVector3*>(&mLocalWorld.v3);
}
static_assert(offsetof(Emitter,mControl)==8,"Native emitter state prefix");
static_assert(offsetof(EmitterGroup,mLocalWorld)==0x20,"Native group matrix prefix");
static_assert(sizeof(bVector3)==16 && sizeof(bVector4)==16 && offsetof(bMatrix4,v3)==0x30 &&
              offsetof(bVector3,x)==offsetof(bVector4,x) && offsetof(bVector3,y)==offsetof(bVector4,y) &&
              offsetof(bVector3,z)==offsetof(bVector4,z),"Native group position view at50/54/58 within16-byte row");

static_assert(sizeof(EmitterSystem)==0x3B0 && __alignof(EmitterSystem)==16,
              "PC EmitterSystem object extent and alignment");
static_assert(offsetof(EmitterSystem,mParticleLists)==0x10C &&
              offsetof(EmitterSystem,mInterestPoints)==0x320 &&
              offsetof(EmitterSystem,mInterestVectors)==0x340,
              "PC particle and interest arrays");
static_assert(offsetof(EmitterSystem,mEmitterDataMap)==0x360 &&
              offsetof(EmitterSystem,mEmitterGroupMap)==0x36C &&
              offsetof(EmitterSystem,mEmitterGroups)==0x378 &&
              offsetof(EmitterSystem,mWorldTriggers)==0x380 &&
              offsetof(EmitterSystem,mNumTriggers)==0x388 &&
              offsetof(EmitterSystem,mCurrentTexture)==0x38C &&
              offsetof(EmitterSystem,mNumEmitterGroups)==0x390 &&
              offsetof(EmitterSystem,mNumEmitters)==0x394 &&
              offsetof(EmitterSystem,mLibs)==0x398,
              "PC EmitterSystem container and scalar offsets");
static_assert(sizeof(EmitterSystem::LibEntry)==8,"PC particle library pair");

#pragma bss_seg(".bss$170")
TexturePageRange* EmitterSystem::mTextureRanges;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$171")
int EmitterSystem::mNumTextureRanges;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$570")
bool IsInNIS;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(push, ".bss$720")
EmitterSystem gEmitterSystem;
#pragma bss_seg(pop)

// Original PS2 globals; PC zero-initialized pointers at 00916060..0091606B.
#pragma bss_seg(push, ".bss$718")
SlotPool* ParticleSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$719")
SlotPool* EmitterSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X56")
SlotPool* EmitterGroupSlotPool;
#pragma bss_seg(pop)

// PC 004FDF90..004FDFC9 | PS2 GetTexturePageRange__13EmitterSystemUi
TexturePageRange* EmitterSystem::GetTexturePageRange(unsigned int namehash)
{
    for (int i=0; i<mNumTextureRanges; ++i)
        if (mTextureRanges[i].texture_namehash==namehash)
            return mTextureRanges+i;
    return mTextureRanges;
}

// PC 004FDFD0..004FDFDC | PS2 NotifyLibOfDeletion__FPvP12EmitterGroup
void NotifyLibOfDeletion(void* object, EmitterGroup*)
{
    static_cast<EmitterLibrary*>(object)->mGroup=0;
}

// PC 004FE340..004FE36E | PS2 InitParticleSlotPool__Fv
void InitParticleSlotPool()
{
    ParticleSlotPool=bNewSlotPool(112, 1024, "ParticleSlotPool", 0);
    ParticleSlotPool->Flags&=~1u;
    ParticleSlotPool->Flags&=~2u;
}

// PC 004FE370..004FE389 | PS2 KillParticleSlotPool__Fv
void KillParticleSlotPool()
{
    bDeleteSlotPool(ParticleSlotPool);
    ParticleSlotPool=0;
}

// PC 004FE390..004FE3C1 | PS2 InitEmitterSlotPool__Fv
void InitEmitterSlotPool()
{
    EmitterSlotPool=bNewSlotPool(144, 500, "EmitterSlotPool", 0);
    EmitterSlotPool->Flags&=~1u;
    EmitterSlotPool->Flags&=~2u;
}

// PC 004FE3D0..004FE3E9 | PS2 KillEmitterSlotPool__Fv
void KillEmitterSlotPool()
{
    bDeleteSlotPool(EmitterSlotPool);
    EmitterSlotPool=0;
}

// PC 004FE3F0..004FE421 | PS2 InitEmitterGroupSlotPool__Fv
void InitEmitterGroupSlotPool()
{
    EmitterGroupSlotPool=bNewSlotPool(128, 200, "EmitterGroupSlotPool", 0);
    EmitterGroupSlotPool->Flags&=~1u;
    EmitterGroupSlotPool->Flags&=~2u;
}

// PC 004FE430..004FE449 | PS2 KillEmitterGroupSlotPool__Fv
void KillEmitterGroupSlotPool()
{
    bDeleteSlotPool(EmitterGroupSlotPool);
    EmitterGroupSlotPool=0;
}

// PC 004FE450..004FE495 | PS2 ExpandFXSlotPools__Fv
void ExpandFXSlotPools()
{
    ParticleSlotPool->Flags|=1u;
    EmitterSlotPool->Flags|=1u;
    EmitterGroupSlotPool->Flags|=1u;
    ParticleSlotPool->Flags&=~4u;
    EmitterSlotPool->Flags&=~4u;
    EmitterGroupSlotPool->Flags&=~4u;
}

// PC 004FE4A0..004FE51E | PS2 CollapseFXSlotPools__Fv
void CollapseFXSlotPools()
{
    ParticleSlotPool->Flags&=~1u;
    EmitterSlotPool->Flags&=~1u;
    EmitterGroupSlotPool->Flags&=~1u;
    ParticleSlotPool->Flags|=4u;
    EmitterSlotPool->Flags|=4u;
    EmitterGroupSlotPool->Flags|=4u;
    if (EmitterGroupSlotPool->TotalNumSlots!=EmitterGroupSlotPool->NumSlots)
        EmitterGroupSlotPool->CleanupExpandedSlotPools();
    if (EmitterSlotPool->TotalNumSlots!=EmitterSlotPool->NumSlots)
        EmitterSlotPool->CleanupExpandedSlotPools();
    if (ParticleSlotPool->TotalNumSlots!=ParticleSlotPool->NumSlots)
        ParticleSlotPool->CleanupExpandedSlotPools();
}

// PC 004FECD0..004FECE7 | PS2 GetStandardUVs__7EmitterPUiT1
void Emitter::GetStandardUVs(unsigned int* mUVStart, unsigned int* mUVEnd)
{
    *mUVStart=0;
    *mUVEnd=0xFFFFFFFFu;
}

// PC 004FED10..004FED11 | PS2 DumpEmitterInfo__12EmitterGroup
void EmitterGroup::DumpEmitterInfo()
{

}

// PC 004FED20..004FED21 | PS2 EndianSwap__12EmitterGroup
void EmitterGroup::EndianSwap()
{

}

// PC 004FED40..004FED44 | PS2 GetAttributes__C7Emitter
const Attrib::Gen::emitterdata& Emitter::GetAttributes() const
{
    return mDynamicData->GetAttributes();
}

// PC 004FED50..004FED51 | PS2 EndianSwap__14EmitterLibrary
void EmitterLibrary::EndianSwap()
{

}

// PC 004FED60..004FED98 | PS2 GetLibraryNumTriggers__20EmitterLibraryHeaderi
unsigned short* EmitterLibraryHeader::GetLibraryNumTriggers(int i)
{
    EmitterLibrary* plib=reinterpret_cast<EmitterLibrary*>(this+1);
    if (!i) return &plib->mNumTriggers;
    for (int ix=0; ix<i; ) {
        if (ix==i) return &plib->mNumTriggers;
        plib=reinterpret_cast<EmitterLibrary*>(
            reinterpret_cast<WorldFXTrigger*>(plib+1)+plib->mNumTriggers);
        if (++ix==i) return &plib->mNumTriggers;
    }
    return 0;
}

// PC 004FEDA0..004FEDDD | PS2 GetLibraryTriggers__20EmitterLibraryHeaderi
WorldFXTrigger* EmitterLibraryHeader::GetLibraryTriggers(int index)
{
    EmitterLibrary* library=reinterpret_cast<EmitterLibrary*>(this+1);
    for (int i=0; i<=index; ) {
        WorldFXTrigger* triggers=reinterpret_cast<WorldFXTrigger*>(library+1);
        if (i==index) return library->mNumTriggers ? triggers : 0;
        ++i;
        library=reinterpret_cast<EmitterLibrary*>(triggers+library->mNumTriggers);
    }
    return 0;
}

// PC 004FEDE0..004FEE0D | PS2 GetLibrary__20EmitterLibraryHeaderi
EmitterLibrary* EmitterLibraryHeader::GetLibrary(int index)
{
    EmitterLibrary* library=reinterpret_cast<EmitterLibrary*>(this+1);
    if (!index) return library;
    for (int i=0; i<index; ) {
        ++i;
        library=reinterpret_cast<EmitterLibrary*>(
            reinterpret_cast<WorldFXTrigger*>(library+1)+library->mNumTriggers);
        if (i==index) return library;
    }
    return 0;
}

// PC 004FEE10..004FEE46 | PS2 EndianSwap__20EmitterLibraryHeader
void EmitterLibraryHeader::EndianSwap()
{
    if (EndianSwapped) return;
    EmitterLibrary* lib=reinterpret_cast<EmitterLibrary*>(this+1);
    for (int i=NumEmitterLibraries; i>0; --i) {
        WorldFXTrigger* ptrig=reinterpret_cast<WorldFXTrigger*>(lib+1);
        const unsigned short count=lib->mNumTriggers;
        if (count) ptrig+=count;
        lib=reinterpret_cast<EmitterLibrary*>(ptrig);
    }
    EndianSwapped=1;
}

// PC 004FEE50..004FEE5B | PS2 GetNumParticlesInList__13EmitterSystemi
int EmitterSystem::GetNumParticlesInList(int listix)
{
    return mParticleListCounts[listix];
}

// PC 004FEE60..004FEE6E | PS2 GetParticleList__13EmitterSystemi
bPList<Emitter>* EmitterSystem::GetParticleList(int listix)
{
    return mParticleLists+listix;
}

// PC 004FF0A0..004FF128 | PS2 Init__13EmitterSystem
void EmitterSystem::Init()
{
    InitParticleSlotPool();
    InitEmitterSlotPool();
    InitEmitterGroupSlotPool();
}

// PC 004FF140..004FF154 | PS2 SetTexturePageRanges__13EmitterSystemiP16TexturePageRange
void EmitterSystem::SetTexturePageRanges(int num_ranges, TexturePageRange* ranges)
{
    mNumTextureRanges=num_ranges;
    mTextureRanges=ranges;
}

// PC 004FF160..004FF171 | PS2 SubscribeToDeletion__12EmitterGroupPvPFPvP12EmitterGroup_v
void EmitterGroup::SubscribeToDeletion(void* subscriber, void (*callback)(void*, EmitterGroup*))
{
    mSubscriber=subscriber;
    mDeleteCallback=callback;
}

// PC 004FF180..004FF189 | PS2 UnSubscribe__12EmitterGroup
void EmitterGroup::UnSubscribe()
{
    mSubscriber=0;
    mDeleteCallback=0;
}

// PC 00503C00..00503C2D | PS2 SetInheritVelocity__12EmitterGroupPC8bVector3
void EmitterGroup::SetInheritVelocity(const bVector3* vel)
{
    for (bNode* node=mEmitters.HeadNode.Next; node!=&mEmitters.HeadNode; node=node->Next)
    {
        Emitter* emitter=static_cast<Emitter*>(node);
        emitter->SetInheritVelocity(vel);
    }
}

// PC 00503C30..00503C4F | PS2 Enable__12EmitterGroup
void EmitterGroup::Enable()
{
    for (bNode* node=mEmitters.HeadNode.Next; node!=&mEmitters.HeadNode; node=node->Next)
        static_cast<Emitter*>(node)->Enable();
    SetEnabledFlag();
}

// PC 00503C50..00503C6F | PS2 Disable__12EmitterGroup
void EmitterGroup::Disable()
{
    for (bNode* node=mEmitters.HeadNode.Next; node!=&mEmitters.HeadNode; node=node->Next)
        static_cast<Emitter*>(node)->Disable();
    ClearEnabledFlag();
}

// PC 00503C80..00503CC5 | PS2 AddEmitterGroup__13EmitterSystemP12EmitterGroup
void EmitterSystem::AddEmitterGroup(EmitterGroup* group)
{
    if (!mEmitterGroups.TraversebList(group))
    {
        mEmitterGroups.AddTail(group);
        ++mNumEmitterGroups;
        mNumEmitters+=group->NumEmitters();
    }
}

// PC 00503CD0..00503CFD | PS2 RemoveEmitterGroup__13EmitterSystemP12EmitterGroup
void EmitterSystem::RemoveEmitterGroup(EmitterGroup* group)
{
    if (mEmitterGroups.TraversebList(group))
    {
        --mNumEmitterGroups;
        group->Remove();
    }
}

// R08 emitter lifecycle continuation.
// PC 00503A90..00503AB0 | PS2 GetNumParticles__12EmitterGroup
unsigned int EmitterGroup::GetNumParticles()
{
    unsigned int count=0;
    if (mNumEmitters)
        for (bNode* node=mEmitters.HeadNode.Next; node!=&mEmitters.HeadNode; node=node->Next)
            count+=static_cast<Emitter*>(node)->GetNumParticles();
    return count;
}

// PC 00503AB0..00503AE1 | PS2 OrphanParticlesFromThisEmitter__13EmitterSystemP7Emitter
void EmitterSystem::OrphanParticlesFromThisEmitter(Emitter* em)
{
    if (em->HasOrphanedParticles()) return;
    bTList<EmitterParticle>& particles=em->GetParticles();
    for (bNode* node=particles.HeadNode.Next; node!=&particles.HeadNode; node=node->Next)
        static_cast<EmitterParticle*>(node)->mFlags|=1u;
    em->SetOrphanedParticlesFlag();
}

// PC 00507F50..00507F82 | PS2 KillParticle__13EmitterSystemP7EmitterP15EmitterParticle
void EmitterSystem::KillParticle(Emitter* em, EmitterParticle* particle)
{
    const int listix = em->mListIndex;
    mParticleListCounts[listix] = mParticleListCounts[listix] - 1;
    --mTotalNumParticles;
    em->DecrementNumParticles();
    particle->Remove();
    delete particle;
}

// PC 00508B40..00508B9B | PS2 KillParticlesFromThisEmitter__13EmitterSystemP7Emitter
void EmitterSystem::KillParticlesFromThisEmitter(Emitter* em)
{
    bNode* head = &em->mParticles.HeadNode;
    bNode* particle = head->Next;
    while (particle!=head) {
        bNode* next = particle->Next;
        KillParticle(em,static_cast<EmitterParticle*>(particle));
        particle = next;
    }
}

// PC 00507E90..00507F14 | PS2 _$_7Emitter
Emitter::~Emitter()
{
    mParticles.DeleteAllElements();
    if (mTexPageTokenNode)
    {
        mTexPageTokenNode->Remove();
        if (mTexPageTokenNode) delete mTexPageTokenNode;
        mTexPageTokenNode=0;
    }
}

// PC 00508BA0..00508C2A | PS2 UnloadEmitters__12EmitterGroupb
void EmitterGroup::UnloadEmitters(bool killParticles)
{
    while (mEmitters.HeadNode.Next!=&mEmitters.HeadNode)
    {
        Emitter* emitter=static_cast<Emitter*>(mEmitters.RemoveHead());
        if (killParticles)
            gEmitterSystem.KillParticlesFromThisEmitter(emitter);
        else
            gEmitterSystem.OrphanParticlesFromThisEmitter(emitter);
        delete emitter;
        --mNumEmitters;
        gEmitterSystem.OnDeleteEmitter();
    }
}

// PC 005094C0..00509540 | PS2 _$_12EmitterGroup
EmitterGroup::~EmitterGroup()
{
    UnloadEmitters(true);
    gEmitterSystem.RemoveEmitterGroup(this);
    if (mSubscriber && mDeleteCallback)
        mDeleteCallback(mSubscriber,this);
}

// PC 0050AF20..0050AF83 | PS2 KillEverything__13EmitterSystem
void EmitterSystem::KillEverything()
{
    bNode* node=mEmitterGroups.HeadNode.Next;
    while (node!=&mEmitterGroups.HeadNode)
    {
        bNode* next=node->Next;
        EmitterGroup* group=static_cast<EmitterGroup*>(node);
        if (!group->IsStatic())
        {
            delete group;
            node=next;
        }
    }
    SetParticleSystemStats(0,1024,0,46,
        gEmitterSystem.mNumEmitters,500,gEmitterSystem.mNumEmitterGroups,200);
}

// PC 0050D280..0050D2EF | PS2 EmitterSystem_OnStartNIS__Fv
void EmitterSystem_OnStartNIS()
{
    if (!IsInNIS)
    {
        gEmitterSystem.KillEverything();
        ExpandFXSlotPools();
        gEmitterSystem.RefreshWorldEffects();
        IsInNIS=true;
    }
}

// PC 0050D2F0..0050D31A | PS2 EmitterSystem_OnEndNis__Fv
void EmitterSystem_OnEndNis()
{
    if (IsInNIS)
    {
        gEmitterSystem.KillEverything();
        CollapseFXSlotPools();
        gEmitterSystem.RefreshWorldEffects();
        IsInNIS=false;
    }
}

// PC 0050CC20..0050CC5B | PS2 CreateEmitterGroup__13EmitterSystemRCUiUi
EmitterGroup* EmitterSystem::CreateEmitterGroup(const unsigned int& group_key, unsigned int creation_context_flags)
{
    if (!EnableParticleSystem) return 0;
    const Attrib::Collection* collection=Attrib::FindCollection(0xABA86E60u,group_key);
    if (collection) return CreateEmitterGroup(collection,creation_context_flags);
    return 0;
}

// PC 0050CBE0..0050CC1C | PS2 CreateEmitterGroup__13EmitterSystemRCQ26Attrib9StringKeyUi
EmitterGroup* EmitterSystem::CreateEmitterGroup(const Attrib::StringKey& group_name, unsigned int creation_context_flags)
{
    if (!EnableParticleSystem) return 0;
    const unsigned int hash = group_name.mHash32;
    const Attrib::Collection* spec=Attrib::FindCollection(0xABA86E60u,hash);
    if (spec) return CreateEmitterGroup(spec,creation_context_flags);
    return 0;
}

// R08 attribute and page resource closure.
#include <algorithm>
#include <cstring>
#include <cstdint>

// PC 004FE520..004FE537; PS2 __25EmitterGroupAttribWrapperPCQ26Attrib10Collection.
EmitterGroupAttribWrapper::EmitterGroupAttribWrapper(const Attrib::Collection* spec)
    : mStaticData(spec,0,0)
{

}

// PC 00503AF0..00503B56; PS2 __24EmitterDataAttribWrapperPCQ26Attrib10Collection.
EmitterDataAttribWrapper::EmitterDataAttribWrapper(const Attrib::Collection* spec)
    : mStaticData(spec,0,0)
{
    std::memset(&mColourBasis,0,64);
    std::memset(&mExtraBasis,0,64);
    CalculateBases();
}

// PC 004FE540..004FE5D4; PS2 GetFloatColor__FUiR8bVector4.
void GetFloatColor(unsigned int clr,bVector4& clr_out)
{
    unsigned int rr=clr>>24,gg=(clr>>16)&255u,bb=(clr>>8)&255u,aa=clr&255u;
    clr_out.x=static_cast<float>(rr)*(1.0f/255.0f);
    clr_out.y=static_cast<float>(gg)*(1.0f/255.0f);
    clr_out.z=static_cast<float>(bb)*(1.0f/255.0f);
    clr_out.w=static_cast<float>(aa)*(1.0f/255.0f);
}

// PC 005042F0..00504329; PS2 TexturePageLoader__13EmitterSystemP6bChunk.
int EmitterSystem::TexturePageLoader(bChunk* bchunk)
{
    if (bchunk->ID!=0x3BD00u) return 0;
    std::uintptr_t start=(reinterpret_cast<std::uintptr_t>(bchunk)+23u)&~std::uintptr_t(15);
    unsigned int bytes=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(bchunk)+8u+static_cast<unsigned int>(bchunk->Size)-start);
    mTextureRanges=reinterpret_cast<TexturePageRange*>(start);
    mNumTextureRanges=static_cast<int>(bytes>>5);
    return 1;
}

// PC 00504330..00504350; PS2 TexturePageUnloader__13EmitterSystemP6bChunk.
int EmitterSystem::TexturePageUnloader(bChunk* bchunk)
{
    if (bchunk->ID!=0x3BD00u) return 0;
    mNumTextureRanges=0;
    mTextureRanges=0;
    return 1;
}

// PC 00509540..00509598; PS2 FindLibrary__13EmitterSystemUi.
EmitterLibrary* EmitterSystem::FindLibrary(unsigned int key)
{
    LibEntry e={key,0};
    UTL::Std::vector<LibEntry>::iterator found=std::lower_bound(mLibs.begin(),mLibs.end(),e);
    if (found==mLibs.end() || found->Key!=key) return 0;
    return found->Lib;
}

// PC 0050BEF0..0050BFAC; PS2 GetEmitterData__13EmitterSystemPCQ26Attrib10Collection.
EmitterDataAttribWrapper* EmitterSystem::GetEmitterData(const Attrib::Collection* spec)
{
    unsigned int key=Attrib::GetCollectionKey(spec);
    UTL::Std::map<unsigned int, EmitterDataAttribWrapper*>::iterator found=mEmitterDataMap.find(key);
    if (found!=mEmitterDataMap.end()) return found->second;
    EmitterDataAttribWrapper* data=new EmitterDataAttribWrapper(spec);
    mEmitterDataMap[key]=data;
    return data;
}

// PC 0050BFB0..0050C074; PS2 GetEmitterGroup__13EmitterSystemPCQ26Attrib10Collection.
EmitterGroupAttribWrapper* EmitterSystem::GetEmitterGroup(const Attrib::Collection* spec)
{
    unsigned int key=Attrib::GetCollectionKey(spec);
    UTL::Std::map<unsigned int, EmitterGroupAttribWrapper*>::iterator found=mEmitterGroupMap.find(key);
    if (found!=mEmitterGroupMap.end()) return found->second;
    EmitterGroupAttribWrapper* group=new EmitterGroupAttribWrapper(spec);
    mEmitterGroupMap[key]=group;
    return group;
}
// R08 original emitter basis calculation.
// PC004FE5E0..004FE788; PS2 CalculateBases__24EmitterDataAttribWrapper.
void EmitterDataAttribWrapper::CalculateBases()
{
    if (!mStaticData.mCollection) return;
    bMatrix4 ColourMatrix;
    unsigned int clr4=mStaticData.Color4();
    unsigned int clr2=mStaticData.Color2();
    unsigned int clr3=mStaticData.Color3();
    GetFloatColor(mStaticData.Color1(),ColourMatrix.v0);
    GetFloatColor(clr2,ColourMatrix.v1);
    GetFloatColor(clr3,ColourMatrix.v2);
    GetFloatColor(clr4,ColourMatrix.v3);
    bMatrix4 extra_control_matrix;
    std::memset(&extra_control_matrix,0,64);
    bVector4 partSize;
    partSize.y=mStaticData.Size().y;
    partSize.z=mStaticData.Size().z;
    partSize.w=mStaticData.Size().w;
    float key0=mStaticData.KeyPositions().x*(1.0f/3.0f);
    float key1=mStaticData.KeyPositions().y*(1.0f/3.0f);
    float key2=mStaticData.KeyPositions().z*(1.0f/3.0f);
    float key3=mStaticData.KeyPositions().w*(1.0f/3.0f);
    extra_control_matrix.v0.x=mStaticData.Size().x*0.5f;
    extra_control_matrix.v1.x=partSize.y*0.5f;
    extra_control_matrix.v2.x=partSize.z*0.5f;
    extra_control_matrix.v3.x=partSize.w*0.5f;
    extra_control_matrix.v0.y=mStaticData.RelativeAngle().x*(65536.0f/360.0f);
    extra_control_matrix.v1.y=mStaticData.RelativeAngle().y*(65536.0f/360.0f);
    extra_control_matrix.v2.y=mStaticData.RelativeAngle().z*(65536.0f/360.0f);
    extra_control_matrix.v3.y=mStaticData.RelativeAngle().w*(65536.0f/360.0f);
    hermite_basis(&mColourBasis,&ColourMatrix,key0,key1,key2,key3);
    hermite_basis(&mExtraBasis,&extra_control_matrix,key0,key1,key2,key3);
}

// PC 00503B60..00503BB6; PS2 MakeOneShot__12EmitterGroupb.
bool EmitterGroup::MakeOneShot(bool force)
{
    bool one_shot=false;
    for (bNode* node=mEmitters.HeadNode.Next;node!=&mEmitters.HeadNode;node=node->Next)
    {
        Emitter* emitter=static_cast<Emitter*>(node);
        if (!force)
        {
            const Attrib::Gen::emitterdata& attributes=emitter->GetAttributes();
            if (!attributes.mCollection || !attributes.IsOneShot()) continue;
            one_shot=true;
        }
        emitter->MakeOneShot();
    }
    return force || one_shot;
}

// PC 00509AD0..00509B17; PS2 KillEffectsMatchingFlag__13EmitterSystemUi.
void EmitterSystem::KillEffectsMatchingFlag(unsigned int flags_to_match)
{
    bNode* node = mEmitterGroups.HeadNode.Next;
    while (node != &mEmitterGroups.HeadNode)
    {
        EmitterGroup* grp = static_cast<EmitterGroup*>(node);
        const unsigned int flag = grp->mFlags & flags_to_match;
        bNode* next = node->Next;
        if (flag > 0)
        {
            grp->UnloadEmitters(true);
            delete grp;
        }
        node = next;
    }
}

// PC 00509B20..00509B30; PS2 CleanParticlesOnRaceRestart__Fv.
void CleanParticlesOnRaceRestart()
{
    gEmitterSystem.KillEffectsMatchingFlag(0xF7000000u);
}

// PC 0050BE80..0050BED4; PS2 AddLibrary__13EmitterSystemP14EmitterLibrary.
void EmitterSystem::AddLibrary(EmitterLibrary* lib)
{
    LibEntry entry={lib->GroupKey,lib};
    UTL::Std::vector<LibEntry>::iterator position=std::upper_bound(mLibs.begin(),mLibs.end(),entry);
    mLibs.insert(position,entry);
}

// PC 005095A0..00509616; PS2 RemoveLibrary__13EmitterSystemP14EmitterLibrary.
void EmitterSystem::RemoveLibrary(EmitterLibrary* lib)
{
    LibEntry entry={lib->GroupKey,lib};
    UTL::Std::vector<LibEntry>::iterator position=std::lower_bound(mLibs.begin(),mLibs.end(),entry);
    while (position!=mLibs.end() && position->Key==entry.Key)
    {
        if (position->Lib==lib)
        {
            mLibs.erase(position);
            return;
        }
        ++position;
    }
}

#include "eMath.hpp"
extern bool EnableParticleSystem; // PC008F86EC; original named PS2 reference00122ECC.

// PC 004FE7A0..004FE929; PS2 GetInitialParticleColorAndSize__C7EmitterPC8bMatrix4T1P15EmitterParticle.
void Emitter::GetInitialParticleColorAndSize(const bMatrix4* xtra_basis,const bMatrix4* clr_basis,EmitterParticle* outParticle) const
{
    __declspec(align(16)) bVector4 extra_params;
    hermite_parameter(&extra_params,xtra_basis,0.0f);
    outParticle->mSize=extra_params.x;
    unsigned short pangle=outParticle->mAngle;
    unsigned short adelta=static_cast<unsigned short>(static_cast<long long>(extra_params.y));
    if ((pangle&1u)==0) pangle=static_cast<unsigned short>(pangle+adelta);
    else pangle=static_cast<unsigned short>(pangle-adelta);
    outParticle->mAngle=pangle;
    __declspec(align(16)) bVector4 col;
    hermite_parameter(&col,clr_basis,0.0f);
    col.x*=255.0f;
    col.y*=255.0f;
    col.z*=255.0f;
    col.w*=255.0f;
    if (col.x<0.0f) col.x=0.0f;
    if (col.y<0.0f) col.y=0.0f;
    if (col.z<0.0f) col.z=0.0f;
    if (col.w<0.0f) col.w=0.0f;
    if (col.x>255.0f) col.x=255.0f;
    if (col.y>255.0f) col.y=255.0f;
    if (col.z>255.0f) col.z=255.0f;
    if (col.w>255.0f) col.w=255.0f;
    unsigned int a=static_cast<unsigned int>(static_cast<int>(col.w));
    unsigned int r=static_cast<unsigned int>(static_cast<int>(col.x));
    unsigned int g=static_cast<unsigned int>(static_cast<int>(col.y));
    unsigned int b=static_cast<unsigned int>(static_cast<int>(col.z));
    outParticle->mColour=(((a<<8)|r)<<8|g)<<8|b;
}

// PC 004FEA70..004FEBA0; PS2 GetConeVelocity__C7EmitterRfT1T1RUi.
void Emitter::GetConeVelocity(float& x,float& y,float& z,unsigned int& rand_seed) const
{
    float full_spread_angle=GetAttributes().SpreadAngle();
    float half_spread_angle=full_spread_angle*0.5f;
    float rx=bRandom(full_spread_angle,&rand_seed)-half_spread_angle;
    float ry=bRandom(full_spread_angle,&rand_seed)-half_spread_angle;
    float rz=bRandom(full_spread_angle,&rand_seed)-half_spread_angle;
    unsigned short angle_x=static_cast<unsigned short>(static_cast<int>(rx*65536.0f)/360);
    __declspec(align(16)) bMatrix4 rot;
    __declspec(align(16)) bVector4 pdir;
    eRotateX(&rot,&eMathIdentityMatrix,angle_x);
    unsigned short angle_y=static_cast<unsigned short>(static_cast<int>(ry*65536.0f)/360);
    eRotateY(&rot,&rot,angle_y);
    unsigned short angle_z=static_cast<unsigned short>(static_cast<int>(rz*65536.0f)/360);
    eRotateZ(&rot,&rot,angle_z);
    eMulVector(&pdir,&rot,&mLocalWorld.v2);
    x=pdir.x;
    y=pdir.y;
    z=pdir.z;
}

// PC 004FEBC0..004FECC2; PS2 GetAnimatedUVs__F23EffectParticleAnimationiPUiT2.
void GetAnimatedUVs(EffectParticleAnimation texture_layout_type,int frame,unsigned int* uvS,unsigned int* uvE)
{
    if (texture_layout_type!=ANIMATE_PARTICLE_NONE)
    {
        double startu=static_cast<double>(*uvS>>16)*(1.0f/65535.0f);
        float startv=static_cast<float>(*uvS&0xffffu)*(1.0f/65535.0f);
        double endu=static_cast<double>(*uvE>>16)*(1.0f/65535.0f);
        int row=frame/static_cast<int>(texture_layout_type);
        int column=frame%static_cast<int>(texture_layout_type);
        float square_width=(endu-startu)/static_cast<int>(texture_layout_type);
        unsigned int u=static_cast<unsigned int>(static_cast<int>((static_cast<double>(column)*square_width+startu)*65535.0f));
        unsigned int v=static_cast<unsigned int>(static_cast<int>((static_cast<double>(row)*square_width+startv)*65535.0f));
        *uvS=(u<<16)|v;
        u=static_cast<unsigned int>(static_cast<int>((static_cast<double>(column+1)*square_width+startu)*65535.0f));
        v=static_cast<unsigned int>(static_cast<int>((static_cast<double>(row+1)*square_width+startv)*65535.0f));
        *uvE=(u<<16)|v;
    }
}

// PC 004FF190..004FF4BD; PS2 Update__14EmitterControlfP7EmitterRf.
bool EmitterControl::Update(float dt,Emitter* em,float& rollover_time)
{
    if (!EnableParticleSystem || !em->IsEnabled()) return false;
    rollover_time=0.0f;
    const Attrib::Gen::emitterdata& attributes=em->GetAttributes();
    float start_delay=attributes.StartDelay();
    if (attributes.StartDelayRandomVariance()) start_delay=bRandom(start_delay);
    float on_cycle=attributes.OnCycle();
    float on_cycle_variance=attributes.OnCycleVariance();
    float off_cycle=attributes.OffCycle();
    float off_cycle_variance=attributes.OffCycleVariance();
    bool is_one_shot=attributes.IsOneShot() || (em->GetFlags()&0x00400000u)!=0;
    bool has_start_delay=start_delay>0.0f || start_delay<0.0f;
    bool has_on_cycle=on_cycle>0.0f || on_cycle<0.0f || on_cycle_variance>0.0f || on_cycle_variance<0.0f;
    bool has_off_cycle=off_cycle>0.0f || off_cycle<0.0f || off_cycle_variance>0.0f || off_cycle_variance<0.0f;
    if (has_on_cycle && !is_one_shot && !has_off_cycle) has_on_cycle=false;
    static unsigned int aseed=0xFEED0123u;
    switch (mState)
    {
    case ECS_NOT_STARTED:
        if (has_start_delay)
        {
            mState=ECS_DELAYING;
            mTime=start_delay-dt;
            if (!(false)) return false;
            return true;
        }
        if (has_on_cycle)
        {
            mState=ECS_ON_CYCLE;
            mTime=(bRandom(on_cycle_variance,&aseed)+on_cycle)-dt;
            if (mTime<0.0f) mTime=0.0f;
            if (!(true)) return false;
            return true;
        }
        mState=ECS_ON;
        mTime=0.0f;
        if (!(true)) return false;
        return true;
    case ECS_DELAYING:
        mTime-=dt;
        if (mTime<=0.0f)
        {
            rollover_time=mTime;
            if (has_on_cycle)
            {
                mState=ECS_ON_CYCLE;
                mTime=(bRandom(on_cycle_variance,&aseed)+on_cycle)+mTime;
            }
            else
            {
                mState=ECS_ON;
                mTime=0.0f;
            }
            if (!(true)) return false;
            return true;
        }
        if (!(false)) return false;
        return true;
    case ECS_ON_CYCLE:
        mTime-=dt;
        if (mTime<=0.0f)
        {
            rollover_time=mTime+dt;
            if (is_one_shot)
            {
                mState=ECS_OFF;
                mTime=0.0f;
            }
            else
            {
                mState=ECS_OFF_CYCLE;
                mTime=(bRandom(off_cycle_variance,&aseed)+off_cycle)+mTime;
            }
        }
        if (!(true)) return false;
        return true;
    case ECS_OFF_CYCLE:
        mTime-=dt;
        if (mTime<=0.0f)
        {
            rollover_time=mTime;
            mState=ECS_ON_CYCLE;
            mTime=(bRandom(on_cycle_variance,&aseed)+on_cycle)+mTime;
            if (!(true)) return false;
            return true;
        }
        if (!(false)) return false;
        return true;
    case ECS_ON:
        if (!(true)) return false;
        return true;
    default:
        if (!(false)) return false;
        return true;
    }
}

// PC 004FF4E0..004FF50E; PS2 Update__7EmitterfRf.
bool Emitter::Update(float dt,float& rollover_time)
{
    if (!EnableParticleSystem || !IsEnabled()) return false;
    return mControl.Update(dt,this,rollover_time);
}

// PC 00509710..0050989B; PS2 GetNewParticle__13EmitterSystemP7Emitter.
#pragma optimize("y", off)
EmitterParticle* EmitterSystem::GetNewParticle(Emitter* spawning_emitter)
{
    if (mTotalNumParticles==1024 && (spawning_emitter->mGroup->mFlags&0x40000u))
    {
        bool done=false;
        for (bNode* node=mEmitterGroups.HeadNode.Next;!done && node!=&mEmitterGroups.HeadNode;)
        {
            EmitterGroup* group=static_cast<EmitterGroup*>(node);
            node=node->Next;
            if (group->GetNumParticles()!=0 && (group->mFlags&0x8000000u) && !(group->mFlags&0x4040000u))
            {
                done=true;
                delete group;
            }
        }
        if (!done)
            for (bNode* node=mEmitterGroups.HeadNode.Next;!done && node!=&mEmitterGroups.HeadNode;)
            {
                EmitterGroup* group=static_cast<EmitterGroup*>(node);
                node=node->Next;
                if (!(group->mFlags&0x40000u))
                {
                    done=true;
                    delete group;
                }
            }
    }
    EmitterParticle* particle=new EmitterParticle();
    if (particle)
    {
        particle->mFlags=spawning_emitter->mFlags&0xFFFF0000u;
        spawning_emitter->mParticles.AddTail(particle);
        ++mTotalNumParticles;
        ++mParticleListCounts[spawning_emitter->mListIndex];
    }
    return particle;
}
#pragma optimize("", on)

// PC 0050CAE0..0050CBDC; PS2 __13EmitterSystem.
#pragma auto_inline(off)
EmitterSystem::EmitterSystem()
{
    mNumEmitterGroups=0;
    mNumEmitters=0;
    mCurrentTexture=0;
    mLibs.reserve(400);
    mTotalNumParticles=0;
    std::memset(mParticleListCounts,0,sizeof(mParticleListCounts));
}
#pragma auto_inline(on)

// PC 0050CC60..0050CE13; PS2 Loader__13EmitterSystemP6bChunk.
int EmitterSystem::Loader(bChunk* chunk)
{
    if (chunk->ID==0x3BB00u) return 1;
    if (chunk->ID!=0x3BC00u) return 0;
    EmitterLibraryHeader* header=reinterpret_cast<EmitterLibraryHeader*>(chunk->GetAlignedData(16));
    header->EndianSwap();
    for (int i=0;i<header->NumEmitterLibraries;++i)
    {
        EmitterLibrary* library=header->GetLibrary(i);
        int count=*header->GetLibraryNumTriggers(i);
        WorldFXTrigger* triggers=header->GetLibraryTriggers(i);
        gEmitterSystem.AddLibrary(library);
        if (library->SectionNumber!=0)
        {
            if (count==0)
            {
                if (library->SectionNumber==0xA28)
                {
                    EmitterGroup* group=gEmitterSystem.CreateEmitterGroup(library->GroupKey,0x8020000u);
                    if (group)
                    {
                        group->SubscribeToDeletion(library,&NotifyLibOfDeletion);
                        library->mGroup=group;
                        group->SetLocalWorld(&library->LocalWorld);
                        group->SetAutoUpdate(true);
                    }
                }
            }
            else if (count>0)
                for (int j=0;j<count;++j)
                {
                    triggers[j].mState=1;
                    triggers[j].mLib=library;
                    gEmitterSystem.AddTrigger(triggers+j);
                }
        }
    }
    return 1;
}

// PC 005099C0..00509ACB; PS2 Unloader__13EmitterSystemP6bChunk.
int EmitterSystem::Unloader(bChunk* bchunk)
{
    if (bchunk->ID==0x3BB00u)
    {
        EmitterPackHeader* header=reinterpret_cast<EmitterPackHeader*>(bchunk->GetAlignedData(16));
        EmitterGroup* group=reinterpret_cast<EmitterGroup*>(header+1);
        for (int count=header->NumEmitterGroups;count!=0;--count,++group)
            gEmitterSystem.RemoveEmitterGroup(group);
        return 1;
    }
    if (bchunk->ID!=0x3BC00u) return 0;
    EmitterLibraryHeader* header=reinterpret_cast<EmitterLibraryHeader*>(bchunk->GetAlignedData(16));
    for (int i=0;i<header->NumEmitterLibraries;++i)
    {
        EmitterLibrary* library=header->GetLibrary(i);
        if (library->mGroup) delete library->mGroup;
        bNode* node=gEmitterSystem.mWorldTriggers.HeadNode.Next;
        while (node!=&gEmitterSystem.mWorldTriggers.HeadNode)
        {
            WorldFXTrigger* trigger=static_cast<WorldFXTrigger*>(node);
            node=node->Next;
            if (trigger->mLib==library) gEmitterSystem.KillTrigger(trigger);
        }
        gEmitterSystem.RemoveLibrary(library);
    }
    return 1;
}

// PC 0050AF90..0050B12D; PS2 Update__12EmitterGroupf.
void EmitterGroup::Update(float dt)
{
    if (!EnableParticleSystem || !IsEnabled()) return;
    bool close_enough;
    if (mFlags&0x20000u) close_enough=true;
    else close_enough=gEmitterSystem.IsCloseEnough(GetPosition(),mFarClip,(mFlags&0x40000u)==0,0.7f);
    bNode* node=mEmitters.HeadNode.Next;
    while (node!=&mEmitters.HeadNode)
    {
        Emitter* emitter=static_cast<Emitter*>(node);
        node=node->Next;
        float rollover_time=0.0f;
        bool respawn=emitter->Update(dt,rollover_time);
        EmitterControlState state=emitter->GetControlState();
        if (respawn && close_enough)
        {
            float elapsed=dt+rollover_time;
            if (elapsed>0.0f) emitter->SpawnParticles(elapsed,mIntensity);
        }
        if (state==ECS_OFF)
        {
            gEmitterSystem.OrphanParticlesFromThisEmitter(emitter);
            if (emitter->GetNumParticles()==0)
            {
                emitter->Remove();
                --mNumEmitters;
                delete emitter;
                gEmitterSystem.OnDeleteEmitter();
                continue;
            }
        }
        if (IsOldSurfaceEffect() && emitter->GetNumParticles()==0)
        {
            emitter->Remove();
            --mNumEmitters;
            delete emitter;
            gEmitterSystem.OnDeleteEmitter();
        }
    }
}


// Original type FDR11 00C3329C and enum00C331E8. Exact declaration owner
// remains pending; this existing consumer contains the required declaration.
// ParticleTextureRecord is declared by the included original emitterdata consumer.

// PC004FECF0..004FECFD. Generated accessor declaration is original;
// its emitted own definition scope remains separately pending.
const char* Emitter::GetEmitterCollectionName()
{
    return mDynamicData->GetAttributes().CollectionName();
}
// PC004FED00..004FED0D.
unsigned int Emitter::GetTextureHash()
{
    return mDynamicData->GetAttributes().Texture().mEnum;
}
// PC004FED30..004FED3B.
#pragma optimize("s", on)
unsigned int EmitterGroup::NumEmitters() const
{
    return mDynamicData->GetAttributes().Num_Emitters();
}
#pragma optimize("", on)
// PC004FEE70..004FEEF7. Only XYZ components are written; pads untouched.
void EmitterSystem::UpdateInterestPoints()
{
    Camera* camera=eGetView(EVIEW_PLAYER1,false)->GetCamera();
    if (camera)
    {
        {
            const bVector3& value = *camera->GetPosition();
            const float y = value.y;
            const float z = value.z;
            mInterestPoints[0].x = value.x;
            mInterestPoints[0].y = y;
            mInterestPoints[0].z = z;
        }
        {
            const bVector3& value = *camera->GetDirection();
            const float y = value.y;
            const float z = value.z;
            mInterestVectors[0].x = value.x;
            mInterestVectors[0].y = y;
            mInterestVectors[0].z = z;
        }
    }
    camera=eGetView(EVIEW_PLAYER2,false)->GetCamera();
    if (camera)
    {
        {
            const bVector3& value = *camera->GetPosition();
            const float y = value.y;
            const float z = value.z;
            mInterestPoints[1].x = value.x;
            mInterestPoints[1].y = y;
            mInterestPoints[1].z = z;
        }
        {
            const bVector3& value = *camera->GetDirection();
            const float y = value.y;
            const float z = value.z;
            mInterestVectors[1].x = value.x;
            mInterestVectors[1].y = y;
            mInterestVectors[1].z = z;
        }
    }
}

// PC0050C160; explicit original construction on the complete named Emitter record.
Emitter::Emitter(const Attrib::Collection* spec,EmitterGroup* parent_group)
{
    mDynamicData=gEmitterSystem.GetEmitterData(spec);
    mParticleAccumulation=0.0f;
    mRandomSeed=0;
    // Native has inline stores, not an unidentified standalone matrix call.
    mLocalWorld.v0.x=1.0f; mLocalWorld.v0.y=0.0f; mLocalWorld.v0.z=0.0f; mLocalWorld.v0.w=0.0f;
    mLocalWorld.v1.x=0.0f; mLocalWorld.v1.y=1.0f; mLocalWorld.v1.z=0.0f; mLocalWorld.v1.w=0.0f;
    mLocalWorld.v2.x=0.0f; mLocalWorld.v2.y=0.0f; mLocalWorld.v2.z=1.0f; mLocalWorld.v2.w=0.0f;
    mLocalWorld.v3.x=0.0f; mLocalWorld.v3.y=0.0f; mLocalWorld.v3.z=0.0f; mLocalWorld.v3.w=1.0f;
    mRandomSeed=static_cast<unsigned int>(static_cast<long long>(bRandom(2147483648.0f,&bDefaultSeed)));
    mFlags=parent_group->mFlags&0xFFFF0000u;
    mMinIntensity=0.0f;
    mMaxIntensity=1.0f;
    mGroup=parent_group;
    mTexPageTokenNode=0;
    mNumParticles=0;
    mTexturePageRange=0;
    mListIndex=static_cast<unsigned short>(mDynamicData->GetAttributes().Texture().mIndex+2);
}

// PC0050C650; explicit original construction, including all three native tail stores.
EmitterGroup::EmitterGroup(const Attrib::Collection* spec,unsigned int creation_context_flags)
{
    mDynamicData=gEmitterSystem.GetEmitterGroup(spec);
    mNumEmitters=0;
    mIntensity=1.0f;
    mFlags=creation_context_flags|0x10u;
    mLocalWorld.v0.x=1.0f; mLocalWorld.v0.y=0.0f; mLocalWorld.v0.z=0.0f; mLocalWorld.v0.w=0.0f;
    mLocalWorld.v1.x=0.0f; mLocalWorld.v1.y=1.0f; mLocalWorld.v1.z=0.0f; mLocalWorld.v1.w=0.0f;
    mLocalWorld.v2.x=0.0f; mLocalWorld.v2.y=0.0f; mLocalWorld.v2.z=1.0f; mLocalWorld.v2.w=0.0f;
    mLocalWorld.v3.x=0.0f; mLocalWorld.v3.y=0.0f; mLocalWorld.v3.z=0.0f; mLocalWorld.v3.w=1.0f;
    mSubscriber=0;
    mDeleteCallback=0;
    mNumZeroParticleFrames=0;
    mCreationTimeStamp=bGetTicker();
    pad=0;
    if (spec) {
        if (SetEmitters(creation_context_flags)) mFlags|=8u;
        else mFlags&=~8u;
    }
}

// PC0050C260. SetLocalWorld is the original proven inline declaration boundary;
// its nested unidentified matrix worker00444FE0 is not restored or expanded here.
bool EmitterGroup::SetEmitters(unsigned int creation_context_flags )
{
    const Attrib::Gen::emittergroup& grpatr=GetAttribs();
    if (!grpatr.IsValid()) return false;
    int num_emitters=static_cast<int>(grpatr.Num_Emitters());
    bool setRanges=grpatr.Num_IntensityRanges()==static_cast<unsigned int>(num_emitters);
    if (num_emitters==0) return false;
    for (int i=0;i<num_emitters;++i) {
        const Attrib::Collection* emspec=grpatr.Emitters(i).GetCollection();
        if (emspec) {
            Attrib::Gen::emitterdata atr(emspec,0,0);
            Emitter* emitter=new Emitter(emspec,this);
            if (!emitter) {
                static bool warn_once=false;
                if (!warn_once) warn_once=true;
                return false;
            }
            emitter->SetLocalWorld(&mLocalWorld);
            if (setRanges) {
                UMath::Vector2 range=grpatr.IntensityRanges(i);
                if (range.x>=range.y) { range.x=0.0f; range.y=1.0f; }
                emitter->SetIntensityRange(range.x,range.y);
            } else emitter->SetIntensityRange(0.0f,999999.0f);
            bNode* insert_point=&mEmitters.HeadNode;
            bNode* new_prev=insert_point->Prev;
            new_prev->Next=emitter;
            insert_point->Prev=emitter;
            emitter->Prev=new_prev;
            emitter->Next=insert_point;
            ++mNumEmitters;
        }
    }
    mFarClip=grpatr.FarClip();
    return true;
}


#include "../Gameplay/GManager.h"

EmitterGroup* EmitterSystem::CreateEmitterGroup(const Attrib::Collection* group_spec,
    unsigned int creation_context_flags)
{
    if (!EnableParticleSystem) return 0;
    const bool ThisIsNISCondition = IsInNIS;
    EmitterGroup* grp = 0;
    if (!group_spec) return grp;
    Attrib::Gen::emittergroup atr(group_spec, 0, 0);
    if (atr.GetCollection() != 0xEEC2271Au && atr.GetCollection() != 0)
    {
        bool all_good = true;
        const int numEmitters = static_cast<int>(atr.Num_Emitters());
        for (int i = 0; i < numEmitters && all_good; ++i)
            if (!atr.Emitters(i).GetCollection()) all_good = false;
        if (!all_good) return 0;
        static bool warn_once = false;
        const bool is_full = mNumEmitters + numEmitters > 500u || mNumEmitterGroups >= 200u;
        const bool high_priority = (creation_context_flags & 0x40000u) != 0;
        if (is_full && high_priority)
        {
            int need_emitters = static_cast<int>(mNumEmitters + numEmitters - 500u);
            int need_groups = 1;
            bool done = false;
            for (EmitterGroup* emitterGroup = mEmitterGroups.GetHead();
                 emitterGroup != mEmitterGroups.EndOfList() && !done;)
            {
                EmitterGroup* grpnext = emitterGroup->GetNext();
                if ((emitterGroup->GetFlags() & 0x8000000u) && !(emitterGroup->GetFlags() & 0x40000u)
                    && !(emitterGroup->GetFlags() & 0x4000000u))
                {
                    need_emitters -= emitterGroup->CurrentNumEmitters();
                    --need_groups;
                    delete emitterGroup;
                    if (need_emitters <= 0 && need_groups <= 0) done = true;
                }
                emitterGroup = grpnext;
            }
            if (!done)
            {
                for (EmitterGroup* emitterGroup = mEmitterGroups.GetHead();
                     emitterGroup != mEmitterGroups.EndOfList() && !done;)
                {
                    EmitterGroup* grpnext = emitterGroup->GetNext();
                    if (!(emitterGroup->GetFlags() & 0x40000u))
                    {
                        done = true;
                        delete emitterGroup;
                    }
                    emitterGroup = grpnext;
                }
            }
        }
        if (ThisIsNISCondition || (mNumEmitters + numEmitters <= 500u && mNumEmitterGroups < 200u))
        {
            grp = new EmitterGroup(group_spec, creation_context_flags);
            if (grp)
            {
                grp->Enable();
                bVector3 bla;
                bla.x = 0.0f; bla.y = 0.0f; bla.z = 0.0f;
                grp->SetInheritVelocity(&bla);
                EmitterLibrary* lib = FindLibrary(atr.GetCollection());
                if (lib) grp->SetLocalWorld(&lib->LocalWorld);
                ++mNumEmitterGroups;
                mNumEmitters += numEmitters;
                mEmitterGroups.AddTail(grp);
            }
            else
            {
                if (!warn_once) warn_once = true;
                return 0;
            }
        }
        else
        {
            if (!warn_once) warn_once = true;
            return 0;
        }
    }
    return grp;
}
void EmitterSystem::RefreshWorldEffects()
{
    for (WorldFXTrigger* trig = mWorldTriggers.GetHead();
         trig != mWorldTriggers.EndOfList(); trig = trig->GetNext())
    {
        trig->mState = 1;
        trig->mLastEnd = 0.0f;
    }
    for (UTL::Std::vector<LibEntry>::iterator it = mLibs.begin(); it != mLibs.end(); ++it)
    {
        EmitterLibrary* lib = it->Lib;
        if (!lib->mGroup && lib->SectionNumber != 0)
        {
            EmitterGroup* emgroup = gEmitterSystem.CreateEmitterGroup(lib->GroupKey, 0x8000000u);
            if (emgroup)
            {
                emgroup->SubscribeToDeletion(lib, NotifyLibOfDeletion);
                lib->mGroup = emgroup;
                emgroup->SetLocalWorld(&lib->LocalWorld);
                emgroup->SetAutoUpdate(true);
            }
        }
    }
    GManager::Get().RefreshWorldParticleEffects();
}

#include "eMath.hpp"


bool GetConstraintBasis(EffectParticleConstraint constraint,bVector4& x_basis,bVector4& y_basis,unsigned short& particle_angle,bMatrix4* world_view)
{
    switch (constraint) {
    case CONSTRAIN_PARTICLE_XY_AXIS: {
        x_basis.x=1.0f; x_basis.y=0.0f; x_basis.z=0.0f; x_basis.w=0.0f;
        y_basis.y=1.0f; y_basis.x=0.0f; y_basis.z=0.0f; y_basis.w=0.0f;
        if (particle_angle) {
            float cos=bCos(particle_angle);
            float sin=bSin(particle_angle);
            x_basis.y=static_cast<float>(sin); x_basis.x=cos; x_basis.z=0.0f; x_basis.w=0.0f;
            y_basis.x=static_cast<float>(-sin); y_basis.y=cos; y_basis.z=0.0f; y_basis.w=0.0f;
        }
        if (!(true)) return false;
        return true;
    }
    case CONSTRAIN_PARTICLE_XZ_AXIS: {
        x_basis.x=1.0f; x_basis.y=0.0f; x_basis.z=0.0f; x_basis.w=0.0f;
        y_basis.z=1.0f; y_basis.x=0.0f; y_basis.y=0.0f; y_basis.w=0.0f;
        if (particle_angle) {
            float cos=bCos(particle_angle);
            float sin=bSin(particle_angle);
            x_basis.z=static_cast<float>(-sin); x_basis.x=cos; x_basis.y=0.0f; x_basis.w=0.0f;
            y_basis.x=static_cast<float>(sin); y_basis.y=0.0f; y_basis.z=cos; y_basis.w=0.0f;
        }
        if (!(true)) return false;
        return true;
    }
    case CONSTRAIN_PARTICLE_YZ_AXIS: {
        x_basis.x=0.0f; x_basis.y=1.0f; x_basis.z=0.0f; x_basis.w=0.0f;
        y_basis.z=1.0f; y_basis.x=0.0f; y_basis.y=0.0f; y_basis.w=0.0f;
        if (particle_angle) {
            float cos=bCos(particle_angle);
            float sin=bSin(particle_angle);
            x_basis.z=static_cast<float>(sin); x_basis.x=0.0f; x_basis.y=cos; x_basis.w=0.0f;
            y_basis.y=static_cast<float>(-sin); y_basis.x=0.0f; y_basis.z=cos; y_basis.w=0.0f;
        }
        if (!(true)) return false;
        return true;
    }
    case CONSTRAIN_PARTICLE_CAMERA: {
        if (!world_view) return false;
        float x=world_view->v0.x,y=world_view->v1.x,z=world_view->v2.x;
        x_basis.w=0.0f; x_basis.x=x; x_basis.y=y; x_basis.z=z;
        x=world_view->v0.y; y=world_view->v1.y; z=world_view->v2.y;
        y_basis.w=0.0f; y_basis.x=x; y_basis.y=y; y_basis.z=z;
        if (particle_angle) {
            bMatrix4 rz;
            eCreateRotationZ(&rz,particle_angle);
            eMulVector(&x_basis,&rz,&x_basis);
            eMulVector(&y_basis,&rz,&y_basis);
        }
        if (!(true)) return false;
        return true;
    }
    default: return false;
    }
}


void AdjustConstrainedParticle(bVector4& position,bVector4& local_basis_x,bVector4& local_basis_y,bVector4& wp0,bVector4& wp1,bVector4& wp2,bVector4& wp3)
{
    float difference_x=static_cast<float>(local_basis_x.x)-local_basis_y.x;
    float difference_y=static_cast<float>(static_cast<float>(local_basis_x.y)-local_basis_y.y);
    float difference_z=static_cast<float>(static_cast<float>(local_basis_x.z)-local_basis_y.z);
    float difference_w=static_cast<float>(static_cast<float>(local_basis_x.w)-local_basis_y.w);
    float sum_x=static_cast<float>(local_basis_x.x)+local_basis_y.x;
    float sum_y=static_cast<float>(static_cast<float>(local_basis_x.y)+local_basis_y.y);
    float sum_z=static_cast<float>(static_cast<float>(local_basis_y.z)+local_basis_x.z);
    float sum_w=static_cast<float>(static_cast<float>(local_basis_x.w)+local_basis_y.w);
    {
        float x=static_cast<float>(position.x)-difference_x;
        float y=static_cast<float>(position.y)-difference_y;
        float z=static_cast<float>(position.z)-difference_z;
        float w=static_cast<float>(static_cast<float>(position.w)-difference_w);
        wp0.w=w; wp0.x=static_cast<float>(x); wp0.y=static_cast<float>(y); wp0.z=static_cast<float>(z);
    }
    {
        float x=static_cast<float>(position.x)-sum_x;
        float y=static_cast<float>(position.y)-sum_y;
        float z=static_cast<float>(position.z)-sum_z;
        float w=static_cast<float>(static_cast<float>(position.w)-sum_w);
        wp1.w=w; wp1.x=static_cast<float>(x); wp1.y=static_cast<float>(y); wp1.z=static_cast<float>(z);
    }
    {
        float x=sum_x+position.x;
        float y=static_cast<float>(sum_y)+position.y;
        float z=static_cast<float>(sum_z)+position.z;
        float w=static_cast<float>(static_cast<float>(sum_w)+position.w);
        wp2.w=w; wp2.x=static_cast<float>(x); wp2.y=static_cast<float>(y); wp2.z=static_cast<float>(z);
    }
    {
        float x=difference_x+position.x;
        float y=static_cast<float>(difference_y)+position.y;
        float z=static_cast<float>(difference_z)+position.z;
        float w=static_cast<float>(static_cast<float>(difference_w)+position.w);
        wp3.x=static_cast<float>(x); wp3.w=w; wp3.y=static_cast<float>(y); wp3.z=static_cast<float>(z);
    }
}


unsigned short Emitter::CalcParticleListIndex()
{
    unsigned short list_index=static_cast<unsigned short>(mDynamicData->GetAttributes().Texture().mIndex);
    return static_cast<unsigned short>(list_index+2);
}

// PC00503BC0..00503BF9; complete matrix propagation chain.
void EmitterGroup::SetLocalWorld(const bMatrix4* localWorld)
{
    PcCopyMatrix4(&mLocalWorld, localWorld);
    for (bNode* node = mEmitters.HeadNode.Next; node != &mEmitters.HeadNode; node = node->Next)
        static_cast<Emitter*>(node)->SetLocalWorld(localWorld);
}

#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../Misc/Timer.hpp"
#include <cmath>

float PcDistanceVector3(const bVector3*,const bVector3*);

bool EmitterSystem::IsCloseEnough(const bVector3* position,float farClip,int checkDirection,float minimumDot) const
{
    const int views=eGetCurrentViewMode()==EVIEWMODE_TWOH?2:1;
    for (int view=0;view<views;++view) {
        const float distance=PcDistanceVector3(position,&mInterestPoints[view]);
        if (!(distance<farClip)) continue;
        if (!checkDirection) return true;
        const float inverse=1.0f/distance;
        const float x=(position->x-mInterestPoints[view].x)*inverse;
        const float y=(position->y-mInterestPoints[view].y)*inverse;
        const float z=(position->z-mInterestPoints[view].z)*inverse;
        const long double dot=(static_cast<long double>(x)*mInterestVectors[view].x+
            static_cast<long double>(y)*mInterestVectors[view].y)+
            static_cast<long double>(z)*mInterestVectors[view].z;
        if (dot>minimumDot) return true;
    }
    return false;
}

void UpdateTriggers()
{
    const float now=WorldTimer.GetPackedTime()*0.00025f;
    for (WorldFXTrigger* trigger=gEmitterSystem.mWorldTriggers.GetHead();
         trigger!=gEmitterSystem.mWorldTriggers.EndOfList();trigger=trigger->GetNext()) {
        if (trigger->mState==2) {
            if (!trigger->mLib->mGroup) { trigger->mState=3;trigger->mLastEnd=now; }
        }
        else if (trigger->mState==3 && now-trigger->mLastEnd>trigger->mResetTime) trigger->mState=1;
    }
}

int GetEmitterGroupsToTrigger(bVector3& position,EmitterLibrary** libraries)
{
    static unsigned int seed=0x69247365u;
    int count=0;
    for (WorldFXTrigger* trigger=gEmitterSystem.mWorldTriggers.GetHead();
         trigger!=gEmitterSystem.mWorldTriggers.EndOfList();trigger=trigger->GetNext()) {
        if (trigger->mState!=1) continue;
        const long double x=std::fabs(static_cast<long double>(position.x)-trigger->mWorldPos.x);
        const long double y=std::fabs(static_cast<long double>(position.y)-trigger->mWorldPos.y);
        const long double z=std::fabs(static_cast<long double>(position.z)-trigger->mWorldPos.z);
        if (!(trigger->mTriggerRadius*static_cast<long double>(trigger->mTriggerRadius)>(z*z+y*y)+x*x)) {
            trigger->mFlags=static_cast<unsigned char>(trigger->mFlags&~3u);
            continue;
        }
        if (trigger->mFlags&1) continue;
        bool activated=false;
        const unsigned int probability=trigger->mProbability;
        if (probability) {
            if (probability==65535 || bRandom(65535,&seed)>probability) {
                activated=true;
                trigger->mState=2;
                if (probability!=65535) trigger->mFlags|=2;
            }
            else trigger->mFlags=static_cast<unsigned char>(trigger->mFlags&~2u);
        }
        trigger->mFlags|=1;
        if (activated) libraries[count++]=trigger->mLib;
    }
    return count;
}

#pragma optimize("y", off)
void HandleFXTriggers()
{
    const IPlayer::List& players=IPlayer::GetList(PLAYER_ALL);
    for (IPlayer* const* current=players.begin();current!=players.end();++current) {
        ISimable* simable=(*current)->GetSimable();
        if (!simable) continue;
        IRigidBody* body=simable->GetRigidBody();
        if (!body) continue;
        const UMath::Vector3& position=body->GetPosition();
        const UMath::Vector3& velocity=body->GetLinearVelocity();
        bVector3 predicted(position.x+velocity.x*0.15f, -(position.y+velocity.y*0.15f), position.z+velocity.z*0.15f, 0.0f);
        EmitterLibrary* libraries[64];
        const int count=GetEmitterGroupsToTrigger(predicted,libraries);
        for (int index=0;index<count;++index) {
            EmitterLibrary* library=libraries[index];
            if (library->mGroup || !EnableParticleSystem) continue;
            const Attrib::Collection* specification=Attrib::FindCollection(Attrib::Gen::emittergroup::ClassKey(),library->GroupKey);
            if (!specification) continue;
            EmitterGroup* group=gEmitterSystem.CreateEmitterGroup(specification,0x0C000000u);
            if (!group) continue;
            group->SubscribeToDeletion(library,NotifyLibOfDeletion);
            library->mGroup=group;
            PcCopyMatrix4(&group->mLocalWorld,&library->LocalWorld);
            for (Emitter* emitter=group->mEmitters.GetHead();emitter!=group->mEmitters.EndOfList();emitter=emitter->GetNext())
                PcCopyMatrix4(&emitter->mLocalWorld,&library->LocalWorld);
            group->SetAutoUpdate(true);
            for (Emitter* emitter=group->mEmitters.GetHead();emitter!=group->mEmitters.EndOfList();emitter=emitter->GetNext())
                if (emitter->GetAttributes().IsValid() && emitter->GetAttributes().IsOneShot()) emitter->mFlags|=1;
        }
    }
    UpdateTriggers();
}
#pragma optimize("", on)

namespace {
void UpdateLibraryEmitterGroups(EmitterSystem& system)
{
    for (UTL::Std::vector<EmitterSystem::LibEntry>::iterator item=system.mLibs.begin();item!=system.mLibs.end();++item) {
        EmitterSystem::LibEntry& entry=*item;
        EmitterLibrary* library=entry.Lib;
        if (!library->SectionNumber || library->SectionNumber==2600) continue;
        Attrib::Gen::emittergroup attributes(library->GroupKey,0,0);
        const bVector3 position(library->LocalWorld.v3.x, library->LocalWorld.v3.y, library->LocalWorld.v3.z, 0.0f);
        if (system.IsCloseEnough(&position,attributes.FarClip()+20.0f,1,0.55f)) {
            if (!library->mGroup && EnableParticleSystem) {
                const Attrib::Collection* specification=Attrib::FindCollection(Attrib::Gen::emittergroup::ClassKey(),library->GroupKey);
                if (specification) {
                    EmitterGroup* group=gEmitterSystem.CreateEmitterGroup(specification,0x08000000u);
                    if (group) {
                        group->SubscribeToDeletion(library,NotifyLibOfDeletion);
                        library->mGroup=group;
                        group->SetLocalWorld(&library->LocalWorld);
                        group->SetAutoUpdate(true);
                    }
                }
            }
        }
        else delete library->mGroup;
    }
}
}

void EmitterSystem::Update(float dt)
{
    if (!EnableParticleSystem) return;
    UpdateLibraryEmitterGroups(*this);
    HandleFXTriggers();
    UpdateInterestPoints();
    for (EmitterGroup* group=mEmitterGroups.GetHead();group!=mEmitterGroups.EndOfList();) {
        EmitterGroup* next=group->GetNext();
        if (group->IsAutoUpdate()) group->Update(dt);
        else if ((group->mFlags&0x40000000u) && !(group->mFlags&0x80000u) && !group->GetNumParticles()) {
            if (++group->mNumZeroParticleFrames>10) {
                while (!group->mEmitters.IsEmpty()) {
                    Emitter* emitter=static_cast<Emitter*>(group->mEmitters.RemoveTail());
                    --group->mNumEmitters;
                    delete emitter;
                    gEmitterSystem.OnDeleteEmitter();
                }
            }
        }
        if ((!group->mNumEmitters && !group->IsStatic()) ||
            ((group->mFlags&0x80000u) && !group->GetNumParticles())) delete group;
        group=next;
    }
    UpdateParticles(dt);
}

#pragma optimize("y", off)
void EmitterSystem::UpdateParticles(float dt)
{
    if (!EnableParticleSystem || !mTotalNumParticles) return;
    const int lifeStep=static_cast<int>(dt*1024.0f);
    struct ParticleColor { static int channel(float value) {
        if (!(value>0.0f) || !_finite(value) || value>=2147483648.0f) return 0;
        const int integer=static_cast<int>(value);
        return integer<=0?0:(integer>255?255:integer);
    } };
    for (EmitterGroup* group=mEmitterGroups.GetHead();group!=mEmitterGroups.EndOfList();group=group->GetNext()) {
        const bVector3 position(group->mLocalWorld.v3.x, group->mLocalWorld.v3.y, group->mLocalWorld.v3.z, 0.0f);
        if (!(group->mFlags&0x20000u) && !IsCloseEnough(&position,group->mFarClip,0,0.7f)) {
            for (Emitter* emitter=group->mEmitters.GetHead();emitter!=group->mEmitters.EndOfList();emitter=emitter->GetNext())
                gEmitterSystem.KillParticlesFromThisEmitter(emitter);
            continue;
        }
        for (Emitter* emitter=group->mEmitters.GetHead();emitter!=group->mEmitters.EndOfList();emitter=emitter->GetNext()) {
            const Attrib::Gen::emitterdata& attributes=emitter->GetAttributes();
            const ParticleAnimationInfo& animation=attributes.TextureAnimation();
            for (EmitterParticle* particle=emitter->mParticles.GetHead();particle!=emitter->mParticles.EndOfList();) {
                EmitterParticle* next=particle->GetNext();
                if (particle->mLife<=lifeStep) { KillParticle(emitter,particle);particle=next;continue; }
                if (animation.AnimType!=ANIMATE_PARTICLE_NONE) {
                    const unsigned int columns=static_cast<unsigned int>(animation.AnimType);
                    const unsigned int frames=columns*columns;
                    const float lastFrame=static_cast<float>(frames)-1.0f;
                    const int increment=static_cast<int>((animation.FPS*dt/frames)*65535.0f);
                    unsigned int phase=static_cast<unsigned int>(particle->mAnimFrame)+increment;
                    if (phase+increment>65535u) phase-=65535u;
                    phase&=65535u;
                    particle->mUVStart=0;particle->mUVEnd=0xFFFFFFFFu;
                    GetAnimatedUVs(animation.AnimType,static_cast<int>(phase*(1.0f/65535.0f)*lastFrame),&particle->mUVStart,&particle->mUVEnd);
                    particle->mAnimFrame=static_cast<unsigned short>(phase);
                }
                bVector3 velocity(particle->mVel.v.x, particle->mVel.v.y, particle->mVel.v.z, 0.0f);
                const float drag=attributes.Drag();
                if (drag>0.0f) {
                    const long double squared=(static_cast<long double>(velocity.x)*velocity.x+
                        static_cast<long double>(velocity.y)*velocity.y)+static_cast<long double>(velocity.z)*velocity.z;
                    long double fraction=-(std::sqrt(squared)*drag)*dt;
                    if (fraction<-1.0f) fraction=-1.0f;
                    PcScaleAddVector3(&velocity,&velocity,&velocity,static_cast<float>(fraction));
                }
                const float gravity=attributes.Gravity();
                if (gravity<0.0f || gravity>0.0f) velocity.z-=gravity*dt;
                else PcScaleAddVector3(&velocity,&velocity,&particle->mAcc.v,dt);
                bVector3 updated(particle->mPosX, particle->mPosY, particle->mPosZ, 0.0f);
                PcScaleAddVector3(&updated,&updated,&velocity,dt);
                particle->mPosX=updated.x;particle->mPosY=updated.y;particle->mPosZ=updated.z;
                particle->mVel.v.x=velocity.x;particle->mVel.v.y=velocity.y;particle->mVel.v.z=velocity.z;
                particle->mLife=static_cast<unsigned short>(particle->mLife-static_cast<unsigned short>(lifeStep));
                const long double age=1.0L-particle->mLife/(static_cast<long double>(attributes.Life())*1024.0f);
                const bVector4 parameter={static_cast<float>((age*age)*age),static_cast<float>(age*age),static_cast<float>(age),1.0f};
                bVector4 extra,colour;
                PcTransformVector4ByMatrix4(reinterpret_cast<const UMath::Vector4&>(parameter),
                    *reinterpret_cast<const UMath::Matrix4*>(emitter->mDynamicData->GetExtraBasis()),
                    reinterpret_cast<UMath::Vector4&>(extra));
                particle->mSize=extra.x;
                unsigned int angle=static_cast<unsigned int>(particle->mInitialAngle*(1.0f/255.0f)*65535.0f);
                const int delta=static_cast<int>(particle->mRotOffset*(1.0f/255.0f)*extra.y+extra.y);
                angle=(angle&1u)?angle-delta:angle+delta;
                particle->mAngle=static_cast<unsigned short>(angle);
                PcTransformVector4ByMatrix4(reinterpret_cast<const UMath::Vector4&>(parameter),
                    *reinterpret_cast<const UMath::Matrix4*>(emitter->mDynamicData->GetColourBasis()),
                    reinterpret_cast<UMath::Vector4&>(colour));
                const unsigned int r=ParticleColor::channel(colour.x*255.0f),g=ParticleColor::channel(colour.y*255.0f);
                const unsigned int b=ParticleColor::channel(colour.z*255.0f),alpha=ParticleColor::channel(colour.w*255.0f);
                particle->mColour=(((alpha<<8)|r)<<8|g)<<8|b;
                if (!attributes.NoKillAtAlpha() && alpha<=static_cast<unsigned int>(static_cast<int>(attributes.AlphaToKillAt())))
                    KillParticle(emitter,particle);
                particle=next;
            }
        }
    }
}
#pragma optimize("", on)



void Emitter::GetDiscVelocity(float& x,float& y,float& z,unsigned int& seed) const
{
    const float spread=GetAttributes().SpreadAngle();
    bMatrix4 localWorld;
    PcCopyMatrix4(&localWorld,&mLocalWorld);
    localWorld.v3.x=0.0f;localWorld.v3.y=0.0f;localWorld.v3.z=0.0f;localWorld.v3.w=1.0f;
    const float tilt=bRandom(spread,&seed)-spread*0.5f;
    const unsigned short directionAngle=static_cast<unsigned short>(static_cast<int>((bRandom(360.0f,&seed)-180.0f)*65536.0f)/360);
    const float cosine=bCos(directionAngle);
    const float sine=bSin(directionAngle);
    bVector4 direction={cosine,sine,0.0f,0.0f};
    bMatrix4 rotation;
    eRotateY(&rotation,&eMathIdentityMatrix,static_cast<unsigned short>(static_cast<int>(tilt*65536.0f)/360));
    eMulVector(&direction,&rotation,&direction);
    eMulVector(&direction,&localWorld,&direction);
    x=direction.x;y=direction.y;z=direction.z;
}

namespace {
int ParticleInteger(float value)
{
    if (!_finite(value) || value<-2147483648.0f || value>=2147483648.0f) return 0;
    return static_cast<int>(value);
}
float ParticleUnitInterval(float value)
{
    if (!(value>0.0f)) return 0.0f;
    return value>1.0f?1.0f:value;
}
}

void Emitter::SpawnParticles(float dt,float intensity)
{
    const bool inNis=IsInNIS;
    if (intensity<=0.0f || intensity>mMaxIntensity || intensity<mMinIntensity) return;
    const Attrib::Gen::emitterdata& attributes=GetAttributes();
    const float speedVariance=attributes.SpeedVariance()*attributes.Speed();
    const float minimumSpeed=attributes.Speed()-speedVariance;
    const float lifeVariance=attributes.LifeVariance()*attributes.Life();
    const float minimumLife=attributes.Life()-lifeVariance;
    const float inherit=attributes.MotionInherit();
    const float inheritVariance=attributes.MotionInheritVariance()*inherit;
    const float minimumInherit=inherit-inheritVariance;
    const float angleRange=attributes.InitialAngleRange()*182.04444885253906f;
    const float minimumAngle=angleRange*-0.5f;
    const float rate=intensity*attributes.NumParticles();
    const bool oneShot=(mFlags&(1u|0x400000u))!=0;
    const float onCycle=attributes.OnCycle(),onCycleVariance=attributes.OnCycleVariance();
    const bool hasOnCycle=onCycle<0.0f || onCycle>0.0f || onCycleVariance<0.0f || onCycleVariance>0.0f;
    const float quantity=(rate-attributes.NumParticlesVariance()*rate)*
        ((oneShot && !hasOnCycle)?minimumLife:dt);
    int count=ParticleInteger(quantity);
    if (!count)
    {
        mParticleAccumulation+=quantity;
        if (mParticleAccumulation>1.0f) { count=1;mParticleAccumulation-=1.0f; }
    }
    if (count<=0) return;
    const UMath::Vector4 velocityStart=attributes.VelocityStart();
    const UMath::Vector4 velocityDelta=attributes.VelocityDelta();
    const UMath::Vector4 accelerationStart=attributes.AccelStart();
    const UMath::Vector4 accelerationDelta=attributes.AccelDelta();
    const UMath::Vector4 centre=attributes.VolumeCenter();
    const UMath::Vector4 extent=attributes.VolumeExtent();
    const ParticleAnimationInfo animation=attributes.TextureAnimation();
    unsigned int seed=mRandomSeed;
    while (count--)
    {
        const float speed=bRandom(speedVariance,&seed)+minimumSpeed;
        bVector3 velocity(0.0f, 0.0f, 0.0f, 0.0f),acceleration(0.0f, 0.0f, 0.0f, 0.0f);
        if (minimumSpeed<0.0f || minimumSpeed>0.0f)
        {
            if (attributes.SpreadAsDisc()) GetDiscVelocity(velocity.x,velocity.y,velocity.z,seed);
            else GetConeVelocity(velocity.x,velocity.y,velocity.z,seed);
            velocity.x*=speed;velocity.y*=speed;velocity.z*=speed;
        }
        else if (attributes.EliminateUnnecessaryRandomness())
        {
            const float vz=bRandom(velocityDelta.z,&seed);
            const float vy=bRandom(velocityDelta.y,&seed);
            const float vx=bRandom(velocityDelta.x,&seed);
            const float az=bRandom(accelerationDelta.z,&seed);
            const float ay=bRandom(accelerationDelta.y,&seed);
            const float ax=bRandom(accelerationDelta.x,&seed);
            { const bVector3 vec(velocityStart.x+vx, velocityStart.y+vy, velocityStart.z+vz, 0.0f); velocity=vec; }
            { const bVector3 vec(accelerationStart.x+ax, accelerationStart.y+ay, accelerationStart.z+az, 0.0f); acceleration=vec; }
        }
        else
        {
            const float vz=(velocityStart.z-velocityDelta.z)+bRandom(velocityDelta.z,&seed)*2.0f;
            { const bVector3 vec(vz*mLocalWorld.v2.x, vz*mLocalWorld.v2.y, vz*mLocalWorld.v2.z, 0.0f); velocity=vec; }
            const float vy=(velocityStart.y-velocityDelta.y)+bRandom(velocityDelta.y,&seed)*2.0f;
            velocity.x+=vy*mLocalWorld.v1.x;velocity.y+=vy*mLocalWorld.v1.y;velocity.z+=vy*mLocalWorld.v1.z;
            const float vx=(velocityStart.x-velocityDelta.x)+bRandom(velocityDelta.x,&seed)*2.0f;
            velocity.x+=vx*mLocalWorld.v0.x;velocity.y+=vx*mLocalWorld.v0.y;velocity.z+=vx*mLocalWorld.v0.z;
            acceleration.x=(accelerationStart.x-accelerationDelta.x)+bRandom(accelerationDelta.x,&seed)*2.0f;
            acceleration.y=(accelerationStart.y-accelerationDelta.y)+bRandom(accelerationDelta.y,&seed)*2.0f;
            acceleration.z=(accelerationStart.z-accelerationDelta.z)+bRandom(accelerationDelta.z,&seed)*2.0f;
        }
        bVector4 position;
        position.x=bRandom(extent.x,&seed)-extent.x*0.5f+centre.x;
        position.y=bRandom(extent.y,&seed)-extent.y*0.5f+centre.y;
        position.z=bRandom(extent.z,&seed)-extent.z*0.5f+centre.z;
        position.w=1.0f;
        eMulVector(&position,&mLocalWorld,&position);
        float life=bRandom(lifeVariance,&seed)+minimumLife;
        const float angleValue=bRandom(angleRange,&seed)+minimumAngle;
        if (minimumInherit!=0.0f)
        {
            const float amount=ParticleUnitInterval(bRandom(inheritVariance,&seed)+minimumInherit);
            if (!attributes.MotionLive()) PcScaleAddVector3(&velocity,&velocity,&mInheritVelocity,amount);
        }
        unsigned short angle=static_cast<unsigned short>(ParticleInteger(angleValue))&0xFFFEu;
        const unsigned char initialAngle=static_cast<unsigned char>(ParticleInteger(angle*(1.0f/65535.0f)*255.0f));
        if (attributes.RandomRotationDirection()) angle=static_cast<unsigned short>(angle|(seed&1u));
        if (life>60.0f) life=60.0f;
        if (!inNis && gEmitterSystem.mTotalNumParticles>=1024) continue;
        EmitterParticle* particle=gEmitterSystem.GetNewParticle(this);
        if (!particle) continue;
        ++mNumParticles;
        particle->mPosX=position.x;particle->mPosY=position.y;particle->mPosZ=position.z;
        particle->mVel.v.x=velocity.x;particle->mVel.v.y=velocity.y;particle->mVel.v.z=velocity.z;
        particle->mAcc.v.x=acceleration.x;particle->mAcc.v.y=acceleration.y;particle->mAcc.v.z=acceleration.z;
        particle->mLife=static_cast<unsigned short>(ParticleInteger(life*1024.0f));
        particle->mInitialAngle=initialAngle;particle->mAngle=angle;
        const float rotation=ParticleUnitInterval(bRandom(attributes.RotationVariance(),&seed));
        particle->mRotOffset=static_cast<unsigned char>(ParticleInteger(rotation*255.0f));
        particle->mUVStart=0;particle->mUVEnd=0xFFFFFFFFu;
        if (animation.AnimType!=ANIMATE_PARTICLE_NONE)
        {
            const int columns=static_cast<int>(animation.AnimType);
            const float lastFrame=static_cast<float>(columns*columns)-1.0f;
            const float start=animation.RandomStartFrame?bRandom(lastFrame):0.0f;
            particle->mAnimFrame=static_cast<unsigned short>(ParticleInteger(start/lastFrame*65535.0f));
            GetAnimatedUVs(animation.AnimType,ParticleInteger(start),&particle->mUVStart,&particle->mUVEnd);
        }
        GetInitialParticleColorAndSize(mDynamicData->GetExtraBasis(),mDynamicData->GetColourBasis(),particle);
    }
    mRandomSeed=seed;
}

#include "../../../pc/src/ecstasy/GraphicsSubmission.hpp"
#include "../../libs/support/utility/UVectorMath.h"

namespace {
void ExtractEmitterViewBasis(const eView& view,bVector3& x,bVector3& y,bVector3& z)
{
    const bMatrix4& matrix=view.PlatInfo->WorldViewMatrix;
    { const bVector3 vec(matrix.v0.x, matrix.v1.x, matrix.v2.x, 0.0f); x=vec; }
    { const bVector3 vec(matrix.v0.y, matrix.v1.y, matrix.v2.y, 0.0f); y=vec; }
    { const bVector3 vec(matrix.v0.z, matrix.v1.z, matrix.v2.z, 0.0f); z=vec; }
}
void OrientEmitterParticle(const EmitterParticle& particle,const bVector3& x,const bVector3& y,
    const bVector3& axis,bVector3& first,bVector3& second)
{
    UMath::Matrix4 rotation;
    BuildRotate(rotation,particle.mAngle*0.0054931640625f,axis.x,axis.y,axis.z);
    const UMath::Vector3 sourceX={x.x,x.y,x.z},sourceY={y.x,y.y,y.z};
    UMath::Vector3 transformedX,transformedY;
    PcTransformPoint3ByMatrix4(sourceX,rotation,transformedX);
    PcTransformPoint3ByMatrix4(sourceY,rotation,transformedY);
    { const bVector3 vec(transformedX.x*particle.mSize, transformedX.y*particle.mSize, transformedX.z*particle.mSize, 0.0f); first=vec; }
    { const bVector3 vec(transformedY.x*particle.mSize, transformedY.y*particle.mSize, transformedY.z*particle.mSize, 0.0f); second=vec; }
}
}

void EmitterSystem::Render(eView* view)
{
    if (!EnableParticleSystem || mTotalNumParticles<=0) return;
    bMatrix4 worldView;
    PcCopyMatrix4(&worldView,&view->PlatInfo->WorldViewMatrix);
    int activeTextures=0;
    for (EmitterGroup* group=mEmitterGroups.GetHead();group!=mEmitterGroups.EndOfList();group=group->GetNext())
        for (Emitter* emitter=group->mEmitters.GetHead();emitter!=group->mEmitters.EndOfList();emitter=emitter->GetNext())
        {
            if (emitter->mParticles.IsEmpty()) continue;
            ++activeTextures;
            mCurrentTexture=GetTextureInfo(static_cast<unsigned int>(emitter->GetAttributes().Texture().mEnum),1,0);
            if (!mCurrentTexture) continue;
            bVector3 x,y,axis;
            ExtractEmitterViewBasis(*view,x,y,axis);
            unsigned int flags=0;
            if (BeginEmitterParticleBatch(view,mCurrentTexture,emitter->mNumParticles))
                for (EmitterParticle* particle=emitter->mParticles.GetHead();particle!=emitter->mParticles.EndOfList();particle=particle->GetNext())
                {
                    const EffectParticleConstraint constraint=emitter->GetAttributes().AxisConstraint();
                    const bool constrained=constraint!=CONSTRAIN_PARTICLE_NONE;
                    bVector4 constraintX={0,0,0,0},constraintY={0,0,0,0};
                    if (constrained)
                    {
                        GetConstraintBasis(constraint,constraintX,constraintY,particle->mAngle,&worldView);
                        constraintX.x*=particle->mSize;constraintX.y*=particle->mSize;
                        constraintX.z*=particle->mSize;constraintX.w*=particle->mSize;
                        constraintY.x*=particle->mSize;constraintY.y*=particle->mSize;
                        constraintY.z*=particle->mSize;constraintY.w*=particle->mSize;
                        flags|=2u;
                    }
                    bVector3 first,second;
                    OrientEmitterParticle(*particle,x,y,axis,first,second);
                    AppendEmitterParticleQuad(*particle,first,second,flags,
                        constrained?&constraintX:0,constrained?&constraintY:0);
                }
            EndEmitterParticleBatch();
        }
    SetParticleSystemStats(mTotalNumParticles,1024,activeTextures,46,mNumEmitters,500,mNumEmitterGroups,200);
}

bChunkLoader EmitterSystem::mLoader(0x0003BB00u, EmitterSystem::Loader, EmitterSystem::Unloader);
bChunkLoader EmitterSystem::mLibLoader(0x0003BC00u, EmitterSystem::Loader, EmitterSystem::Unloader);
bChunkLoader EmitterSystem::mTexPageLoader(0x0003BD00u, EmitterSystem::TexturePageLoader, EmitterSystem::TexturePageUnloader);
