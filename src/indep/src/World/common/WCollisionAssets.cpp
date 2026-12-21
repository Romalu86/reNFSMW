#include "../WCollider.h"
#include "../../world/WCollisionAssets.h"
#include "WGrid.h"
#include "../../../bware/inc/bMath.hpp"
#include <new>
#include <cstring>
#include <cmath>
#include <cstddef>
WCollisionAssets* WCollisionAssets::sWCollisionAssets=0;
unsigned int WCollisionAssets::sTriggerDataSize=0;
const CARP::Trigger* WCollisionAssets::sOriginalTriggerData=0;
const CARP::Trigger* WCollisionAssets::sSavedTriggerData=0;
WCollisionPack** WCollisionAssets::mCollisionPackList=0;
void WCollisionAssets::AddPackLoadCallback(void(*callback)(int,bool))
{
    if(fNumPackLoadCallbacks<4)fPackLoadCallback[fNumPackLoadCallbacks++]=callback;
}
void WCollisionAssets::RemovePackLoadCallback(void(*callback)(int,bool))
{
    unsigned int index=0;
    while(index<fNumPackLoadCallbacks)
    {
        if(fPackLoadCallback[index]==callback)
        {
            if(index<fNumPackLoadCallbacks-1)fPackLoadCallback[index]=fPackLoadCallback[fNumPackLoadCallbacks-1];
            else fPackLoadCallback[index]=0;
            --fNumPackLoadCallbacks;
        }
        else ++index;
    }
}
const WCollisionInstance* WCollisionAssets::GetStaticInstance(unsigned int index)
{
    return &fStaticCollisionInstances[index];
}
#pragma optimize("y", off)
void WCollisionAssets::LoadCollisionPack(bChunk* chunk)
{
    bChunkCarpHeader* header=reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16));
    unsigned int section=header->GetSectionNumber();
    if(!mCollisionPackList[section])
    {
        mCollisionPackList[section]=new WCollisionPack(chunk);
        for(unsigned int i=0;i<fNumPackLoadCallbacks;++i)
            if(fPackLoadCallback[i])fPackLoadCallback[i](section,true);
    }
    SetExclusionFlags(mCollisionPackList[section]);
}
#pragma optimize("", on)
void WCollisionAssets::UnLoadCollisionPack(bChunk* chunk)
{
    bChunkCarpHeader* header=reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16));
    unsigned int section=header->GetSectionNumber();
    if(mCollisionPackList[section])
    {
        for(unsigned int i=0;i<fNumPackLoadCallbacks;++i)
            if(fPackLoadCallback[i])fPackLoadCallback[i](section,false);
        delete mCollisionPackList[section];
        mCollisionPackList[section]=0;
    }
}

bool WCollisionAssets::FindElemIndex(WGridNode_ElemType type,const void* element,unsigned int& index)
{
    switch (type)
    {
    case WGrid_kInstance:
        for(unsigned int i=0;i<fStaticCollisionInstancesCount;++i)
            if(element==fStaticCollisionInstances+i){index=i;return true;}
        break;
    case WGrid_kTrigger:
        for(unsigned int i=0;i<fStaticTriggersCount;++i)
            if(element==fStaticTriggers+i){index=i;return true;}
        break;
    }
    return false;
}
void WCollisionAssets::SetExclusionFlags(WCollisionPack* collisionPack)
{
    if(!collisionPack)return;
    WCollisionInstance* cInst=const_cast<WCollisionInstance*>(collisionPack->Instance(0));
    unsigned int ind=0;
    while(cInst && ind<collisionPack->InstanceCount())
    {
        unsigned int flags = 0;
        if (cInst->fGroupNumber) flags = 0xC0;
        WCollisionArticle* article=cInst->fCollisionArticle;
        if(article && !article->fNumStrips)cInst->fFlags|=static_cast<unsigned short>(flags);
        if(flags && article)
        {
            const WCollisionBarrier* barrier=article->GetBarrier(0);
            for(int i=0;i<static_cast<int>(cInst->fCollisionArticle->fNumEdges);++barrier,++i)
                const_cast<WSurface&>(barrier->GetWSurface()).FlagsRef()|=static_cast<unsigned char>(flags);
        }
        ++ind;
        cInst=const_cast<WCollisionInstance*>(collisionPack->Instance(static_cast<unsigned short>(ind)));
    }
}

// PC00782C60, complete connected pack flag update and cache invalidation.
void WCollisionAssets::SetExclusionFlags()
{
    for(unsigned int i=0;i<1024;++i)SetExclusionFlags(mCollisionPackList[i]);
    WCollider::InvalidateAllCachedData();
}

#include "../WGridManagedDynamicElem.h"
void WCollisionAssets::AddTrigger(WTrigger* trig)
{
    trig->UpdatePos(reinterpret_cast<const UMath::Vector3&>(trig->fPosRadius),
        reinterpret_cast<unsigned int>(trig));
}

void WCollisionAssets::RemoveTrigger(WTrigger* trigger)
{
    const UMath::Vector4 oldPosition = trigger->fPosRadius;
    WGridManagedDynamicElem::AddElem(&oldPosition, 0, WGrid_kTrigger,
        reinterpret_cast<unsigned int>(trigger));
    if (!(trigger->fFlags & 0x100u))
        delete trigger;
}

// Original derived map and allocator type018E8178/018E8184. Its implicit
// members and vendor red-black tree implementation receive no source credit.
class CollisionObjectMap : public UTL::Std::map<unsigned int,WCollisionObject*> {};
class CollisionInstanceMap : public UTL::Std::map<unsigned int,WCollisionInstance*> {};
static_assert(sizeof(CollisionObjectMap)==12 && sizeof(CollisionInstanceMap)==12,
              "Native managed collision map allocations");
static_assert(sizeof(WCollisionAssets)==0x3C,"Native collision assets allocation");

// PC0076C720..0076C752. Section bound is2700, not the unrelated1024flag loop.
const WCollisionInstance* WCollisionAssets::Instance(unsigned int ind) const
{
    const unsigned short sectionId=static_cast<unsigned short>(ind>>16);
    if(sectionId<2700)
    {
        WCollisionPack* collisionPack=mCollisionPackList[sectionId];
        if(collisionPack) return collisionPack->Instance(static_cast<unsigned short>(ind));
    }
    return 0;
}

// PC00783930..0078397B. operator[] intentionally inserts an absent managed key.
const WCollisionObject* WCollisionAssets::Object(unsigned int ind) const
{
    const unsigned short sectionId=static_cast<unsigned short>(ind>>16);
    if(sectionId>=2700) return 0;
    if(ind>=0x8000u) return (*fManagedCollisionObjects)[ind];
    WCollisionPack* collisionPack=mCollisionPackList[sectionId];
    return collisionPack ? collisionPack->Object(static_cast<unsigned short>(ind)) : 0;
}

// PC00783980..007839A9. The original index advances before map insertion.
unsigned int WCollisionAssets::AddObject(WCollisionObject* obj)
{
    unsigned int objectInd=fManagedCollisionObjectsInd++;
    (*fManagedCollisionObjects)[objectInd]=obj;
    return objectInd;
}

namespace {
// Nonowning byte view of the actual96-byte resource records. Only the native
// matrix+10 and dimensions+50 accesses are known; no fabricated full source
// record, padding fields or opaque heap allocation is introduced.
unsigned int CollisionVolumeCount; // native9A3A04
unsigned char* CollisionVolumeData; // native9A3A08
int LoadCollisionVolumes(bChunk* chunk)
{
    if(chunk->ID!=0x34191u)return 0;
    CollisionVolumeCount=static_cast<unsigned int>(chunk->GetAlignedSize(16))/96u;
    CollisionVolumeData=reinterpret_cast<unsigned char*>(chunk->GetAlignedData(16));
    return 1;
}
int UnloadCollisionVolumes(bChunk* chunk)
{
    if(chunk->ID!=0x34191u)return 0;
    CollisionVolumeCount=0;CollisionVolumeData=0;
    return 1;
}
// Native C-init889CE0 registers these same two complete callbacks and ID.
bChunkLoader CollisionVolumesLoader(0x34191u,LoadCollisionVolumes,UnloadCollisionVolumes);
}

// Whole native789420..789547. Retain the actual ordering of raw allocation,
// placement construction, member stores and the2700-entry pack allocation.
WCollisionAssets::WCollisionAssets()
{
    fStaticCollisionInstances=0;fStaticCollisionInstancesCount=0;
    void* memory=::operator new[](sizeof(CollisionInstanceMap));
    try { fManagedCollisionInstances=memory ? ::new(memory) CollisionInstanceMap : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    fManagedCollisionInstancesInd=0x8000u;
    fStaticCollisionObjects=0;fStaticCollisionObjectsCount=0;
    memory=::operator new[](sizeof(CollisionObjectMap));
    try { fManagedCollisionObjects=memory ? ::new(memory) CollisionObjectMap : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    fManagedCollisionObjectsInd=0x8000u;
    fNumPackLoadCallbacks=0;
    for(unsigned int i=0;i<4;++i)fPackLoadCallback[i]=0;
    fStaticTriggers=0;fStaticTriggersCount=0;
    fStaticCollisionObjects=0;
    mCollisionPackList=static_cast<WCollisionPack**>(::operator new[](2700u*sizeof(WCollisionPack*)));
    for(unsigned int i=0;i<2700;++i)mCollisionPackList[i]=0;
}

// Whole native789550..78964A. Object values are raw scalar allocations;
// maps own their nodes, while packs use their original FastMem allocation.
#pragma auto_inline(off)
WCollisionAssets::~WCollisionAssets()
{
    for(unsigned int i=0;i<2700;++i) {
        if(mCollisionPackList[i]) { delete mCollisionPackList[i];mCollisionPackList[i]=0; }
    }
    if(mCollisionPackList) { ::operator delete[](mCollisionPackList);mCollisionPackList=0; }
    if(fManagedCollisionInstances) { delete fManagedCollisionInstances;fManagedCollisionInstances=0; }
    for(CollisionObjectMap::iterator it=fManagedCollisionObjects->begin();it!=fManagedCollisionObjects->end();++it)
        ::operator delete(it->second);
    if(fManagedCollisionObjects) { delete fManagedCollisionObjects;fManagedCollisionObjects=0; }
}
#pragma auto_inline(on)

// Complete native trigger-ID use784D80..784D94: the grid element DWORD is
// the actual trigger address, not an array index or section-relative index.
WTrigger& WCollisionAssets::Trigger(unsigned int index) const
{
    return *reinterpret_cast<WTrigger*>(index);
}
unsigned int WCollisionAssets::NumTriggers() const { return fStaticTriggersCount; }

// Whole native7839B0..783B5B. Full112-byte named object geometry is proven;
// dynamic tracking retains the ORIGINAL matrix translation as its source.
extern "C" float rsqrt(float);
WCollisionObject* WCollisionAssets::CreateObject(const UMath::Vector3& dimensions,const UMath::Matrix4& matrix,bool dynamic)
{
    void* memory=::operator new[](sizeof(WCollisionObject));
    WCollisionObject* object=memory ? ::new(memory) WCollisionObject : 0;
    object->fMat=matrix;
    object->fFlags=static_cast<unsigned short>((dynamic ? 1u : 0u)|0x40u);
    object->fRenderInstanceInd=0;object->fType=0;
    object->fPosRadius.x=matrix.v3.x;
    float positionY;
    positionY=static_cast<float>(static_cast<float>(matrix.v3.y)-dimensions.y);
    object->fPosRadius.y=positionY;
    object->fPosRadius.z=matrix.v3.z;
    object->fDimensions.x=dimensions.x;object->fDimensions.y=dimensions.y;object->fDimensions.z=dimensions.z;object->fDimensions.w=1.0f;
    float radiusSquared;
    radiusSquared=static_cast<float>(static_cast<float>(dimensions.x)*dimensions.x+static_cast<float>(dimensions.z)*dimensions.z);
    object->fPosRadius.w=rsqrt(radiusSquared);
    object->fSurface.fSurface=0;object->fSurface.fFlags=0;
    const unsigned int index=AddObject(object);
    WGridManagedDynamicElem::AddElem(0,&object->fPosRadius,WGrid_kObject,index);
    if(dynamic) {
        WGridNodeElem element(index,WGrid_kObject);
        WGridManagedDynamicElem update(&object->fPosRadius,&matrix.v3,element);
        WGridManagedDynamicElem::DynamicElemList().push_back(update);
    }
    return object;
}

// Whole native789650..78979C. The data argument is only tested by the actual
// PC body; no unobserved CARP deserialization or trigger allocation is added.
void WCollisionAssets::Init(const UGroup* group,const UData* data)
{
    void* memory=::operator new[](sizeof(WCollisionAssets));
    WCollisionAssets* assets;
    try { assets=memory ? ::new(memory) WCollisionAssets : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    sWCollisionAssets=assets;
    if(!group) {
        WTriggerManager::Init();WGrid::Init(0);WGridManagedDynamicElem::Init();
        return;
    }
    if(!data) {
        assets->fStaticTriggers=0;sOriginalTriggerData=0;sSavedTriggerData=0;
    }
    WTriggerManager::Init();WGrid::Init(group);
    unsigned int count=CollisionVolumeCount;
    while(count) {
        const unsigned char* record=CollisionVolumeData+(--count)*96u;
        bMatrix4 source,converted;
        std::memcpy(&source,record+0x10,sizeof(source));
        std::memcpy(&converted,&source,sizeof(converted));
        bConvertToBond(converted,source);
        UMath::Vector3 dimensions;
        float coordinates[3];std::memcpy(coordinates,record+0x50,sizeof(coordinates));
        dimensions.x=std::fabs(-coordinates[1]);
        dimensions.y=std::fabs(coordinates[2]);
        dimensions.z=std::fabs(coordinates[0]);
        sWCollisionAssets->CreateObject(dimensions,reinterpret_cast<const UMath::Matrix4&>(converted),false);
    }
}

// Whole native78A060..78A0D8. The order and single owners are significant.
#pragma inline_depth(0)
void WCollisionAssets::Shutdown()
{
    if(sWCollisionAssets) { sWCollisionAssets->~WCollisionAssets();::operator delete(sWCollisionAssets); }
    sWCollisionAssets=0;
    WTriggerManager::Shutdown();WGridManagedDynamicElem::Shutdown();WGrid::Shutdown();
}
#pragma inline_depth()
