#pragma once
#include "../World/common/WGridNode.h"
#include "../World/WCollision.h"
#include "../World/WCollisionPack.h"
#include "WTrigger.h"
class CollisionInstanceMap;class CollisionObjectMap;class UGroup;class UData;
class WCollisionAssets
{
public:
    static void Init(const UGroup* mapGroup,const UData* triggerUData);static void Shutdown();static void Restart();
    WCollisionAssets();~WCollisionAssets();
    static WCollisionAssets& Get();
    void SetExclusionFlags(WCollisionPack* collisionPack);void SetExclusionFlags();
    bool FindElemIndex(WGridNode_ElemType type,const void* ptr,unsigned int& ind);
    void AddPackLoadCallback(void(*callback)(int,bool));void RemovePackLoadCallback(void(*callback)(int,bool));
    void LoadCollisionPack(bChunk* chunk);void UnLoadCollisionPack(bChunk* chunk);
    const WCollisionInstance* GetStaticInstance(unsigned int ind);
    const WCollisionInstance* Instance(unsigned int ind) const;
    const WCollisionObject* Object(unsigned int ind) const;
    unsigned int AddObject(WCollisionObject* obj);
    WCollisionObject* CreateObject(const UMath::Vector3& dimensions,const UMath::Matrix4& mat,bool dynamicFlag);
    WTrigger& Trigger(unsigned int tag) const;
    void AddTrigger(WTrigger* trig);void RemoveTrigger(WTrigger* trigger);
    unsigned int NumTriggers() const;
private:
    static WCollisionAssets* sWCollisionAssets;
    static unsigned int sTriggerDataSize;
    static const CARP::Trigger* sOriginalTriggerData;
    static const CARP::Trigger* sSavedTriggerData;
    static WCollisionPack** mCollisionPackList;
    const WCollisionInstance* fStaticCollisionInstances;
    unsigned int fStaticCollisionInstancesCount;
    CollisionInstanceMap* fManagedCollisionInstances;
    unsigned int fManagedCollisionInstancesInd;
    const WCollisionObject* fStaticCollisionObjects;
    unsigned int fStaticCollisionObjectsCount;
    CollisionObjectMap* fManagedCollisionObjects;
    unsigned int fManagedCollisionObjectsInd;
    unsigned int fNumPackLoadCallbacks;
    void(*fPackLoadCallback[4])(int,bool);
    const WTrigger* fStaticTriggers;
    unsigned int fStaticTriggersCount;
};
inline WCollisionAssets& WCollisionAssets::Get() { return *sWCollisionAssets; }
