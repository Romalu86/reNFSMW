#include "../../Identifiers/WorldFlags.hpp"
#include "../../Identifiers/Resources.hpp"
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
const WCollisionInstance* WCollisionAssets::GetStaticInstance(unsigned int ind)
{
    return &fStaticCollisionInstances[ind];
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

bool WCollisionAssets::FindElemIndex(WGridNode_ElemType type,const void* element,unsigned int& ind)
{
    switch (type)
    {
    case WGrid_kInstance:
        for(unsigned int i=0;i<fStaticCollisionInstancesCount;++i)
            if(element==fStaticCollisionInstances+i){ind=i;return true;}
        break;
    case WGrid_kTrigger:
        for(unsigned int i=0;i<fStaticTriggersCount;++i)
            if(element==fStaticTriggers+i){ind=i;return true;}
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
        if (cInst->fGroupNumber) flags = COLLISION_INSTANCE_EXCLUSION_BITS;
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
    if (!(trigger->fFlags & WORLD_TRIGGER_UNMANAGED))
        delete trigger;
}

class CollisionObjectMap : public UTL::Std::map<unsigned int,WCollisionObject*> {};
class CollisionInstanceMap : public UTL::Std::map<unsigned int,WCollisionInstance*> {};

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

const WCollisionObject* WCollisionAssets::Object(unsigned int ind) const
{
    const unsigned short sectionId=static_cast<unsigned short>(ind>>16);
    if(sectionId>=2700) return 0;
    if(ind>=WORLD_COLLIDER_MANAGED_INDEX_BASE) return (*fManagedCollisionObjects)[ind];
    WCollisionPack* collisionPack=mCollisionPackList[sectionId];
    return collisionPack ? collisionPack->Object(static_cast<unsigned short>(ind)) : 0;
}

unsigned int WCollisionAssets::AddObject(WCollisionObject* obj)
{
    unsigned int objectInd=fManagedCollisionObjectsInd++;
    (*fManagedCollisionObjects)[objectInd]=obj;
    return objectInd;
}

namespace {

unsigned int CollisionVolumeCount;
unsigned char* CollisionVolumeData;
int LoadCollisionVolumes(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_COLLISION_VOLUMES)return 0;
    CollisionVolumeCount=static_cast<unsigned int>(chunk->GetAlignedSize(16))/96u;
    CollisionVolumeData=reinterpret_cast<unsigned char*>(chunk->GetAlignedData(16));
    return 1;
}
int UnloadCollisionVolumes(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_COLLISION_VOLUMES)return 0;
    CollisionVolumeCount=0;CollisionVolumeData=0;
    return 1;
}

bChunkLoader CollisionVolumesLoader(WORLD_CHUNK_COLLISION_VOLUMES,LoadCollisionVolumes,UnloadCollisionVolumes);
}

WCollisionAssets::WCollisionAssets()
{
    fStaticCollisionInstances=0;fStaticCollisionInstancesCount=0;
    void* memory=::operator new[](sizeof(CollisionInstanceMap));
    try { fManagedCollisionInstances=memory ? ::new(memory) CollisionInstanceMap : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    fManagedCollisionInstancesInd=WORLD_COLLIDER_MANAGED_INDEX_BASE;
    fStaticCollisionObjects=0;fStaticCollisionObjectsCount=0;
    memory=::operator new[](sizeof(CollisionObjectMap));
    try { fManagedCollisionObjects=memory ? ::new(memory) CollisionObjectMap : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    fManagedCollisionObjectsInd=WORLD_COLLIDER_MANAGED_INDEX_BASE;
    fNumPackLoadCallbacks=0;
    for(unsigned int i=0;i<4;++i)fPackLoadCallback[i]=0;
    fStaticTriggers=0;fStaticTriggersCount=0;
    fStaticCollisionObjects=0;
    mCollisionPackList=static_cast<WCollisionPack**>(::operator new[](2700u*sizeof(WCollisionPack*)));
    for(unsigned int i=0;i<2700;++i)mCollisionPackList[i]=0;
}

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

WTrigger& WCollisionAssets::Trigger(unsigned int tag) const
{
    return *reinterpret_cast<WTrigger*>(tag);
}
unsigned int WCollisionAssets::NumTriggers() const { return fStaticTriggersCount; }

extern "C" float rsqrt(float x);
WCollisionObject* WCollisionAssets::CreateObject(const UMath::Vector3& dimensions,const UMath::Matrix4& mat,bool dynamicFlag)
{
    void* memory=::operator new[](sizeof(WCollisionObject));
    WCollisionObject* object=memory ? ::new(memory) WCollisionObject : 0;
    object->fMat=mat;
    object->fFlags=static_cast<unsigned short>((dynamicFlag ? 1u : 0u)|COLLISION_OBJECT_UNRENDERABLE);
    object->fRenderInstanceInd=0;object->fType=0;
    object->fPosRadius.x=mat.v3.x;
    float positionY;
    positionY=static_cast<float>(static_cast<float>(mat.v3.y)-dimensions.y);
    object->fPosRadius.y=positionY;
    object->fPosRadius.z=mat.v3.z;
    object->fDimensions.x=dimensions.x;object->fDimensions.y=dimensions.y;object->fDimensions.z=dimensions.z;object->fDimensions.w=1.0f;
    float radiusSquared;
    radiusSquared=static_cast<float>(static_cast<float>(dimensions.x)*dimensions.x+static_cast<float>(dimensions.z)*dimensions.z);
    object->fPosRadius.w=rsqrt(radiusSquared);
    object->fSurface.fSurface=0;object->fSurface.fFlags=0;
    const unsigned int index=AddObject(object);
    WGridManagedDynamicElem::AddElem(0,&object->fPosRadius,WGrid_kObject,index);
    if(dynamicFlag) {
        WGridNodeElem element(index,WGrid_kObject);
        WGridManagedDynamicElem update(&object->fPosRadius,&mat.v3,element);
        WGridManagedDynamicElem::DynamicElemList().push_back(update);
    }
    return object;
}

void WCollisionAssets::Init(const UGroup* mapGroup,const UData* triggerUData)
{
    void* memory=::operator new[](sizeof(WCollisionAssets));
    WCollisionAssets* assets;
    try { assets=memory ? ::new(memory) WCollisionAssets : 0; }
    catch(...) { ::operator delete[](memory);throw; }
    sWCollisionAssets=assets;
    if(!mapGroup) {
        WTriggerManager::Init();WGrid::Init(0);WGridManagedDynamicElem::Init();
        return;
    }
    if(!triggerUData) {
        assets->fStaticTriggers=0;sOriginalTriggerData=0;sSavedTriggerData=0;
    }
    WTriggerManager::Init();WGrid::Init(mapGroup);
    unsigned int count=CollisionVolumeCount;
    while(count) {
        const unsigned char* record=CollisionVolumeData+(--count)*96u;
        bMatrix4 source,converted;
        std::memcpy(&source,record+COLLISION_RECORD_MATRIX_OFFSET,sizeof(source));
        std::memcpy(&converted,&source,sizeof(converted));
        bConvertToBond(converted,source);
        UMath::Vector3 dimensions;
        float coordinates[3];std::memcpy(coordinates,record+COLLISION_RECORD_DIMENSIONS_OFFSET,sizeof(coordinates));
        dimensions.x=std::fabs(-coordinates[1]);
        dimensions.y=std::fabs(coordinates[2]);
        dimensions.z=std::fabs(coordinates[0]);
        sWCollisionAssets->CreateObject(dimensions,reinterpret_cast<const UMath::Matrix4&>(converted),false);
    }
}

#pragma inline_depth(0)
void WCollisionAssets::Shutdown()
{
    if(sWCollisionAssets) { sWCollisionAssets->~WCollisionAssets();::operator delete(sWCollisionAssets); }
    sWCollisionAssets=0;
    WTriggerManager::Shutdown();WGridManagedDynamicElem::Shutdown();WGrid::Shutdown();
}
#pragma inline_depth()
