#pragma once
#include "../World/common/WGridNode.h"
#include "../World/WCollision.h"
#include "../World/WCollisionPack.h"
#include "WTrigger.h"
class CollisionInstanceMap;class CollisionObjectMap;class UGroup;class UData;
class WCollisionAssets
{
public:
    static void Init(const UGroup*,const UData*);static void Shutdown();static void Restart();
    WCollisionAssets();~WCollisionAssets();
    static WCollisionAssets& Get();
    void SetExclusionFlags(WCollisionPack*);void SetExclusionFlags();
    bool FindElemIndex(WGridNode_ElemType,const void*,unsigned int&);
    void AddPackLoadCallback(void(*)(int,bool));void RemovePackLoadCallback(void(*)(int,bool));
    void LoadCollisionPack(bChunk*);void UnLoadCollisionPack(bChunk*);
    const WCollisionInstance* GetStaticInstance(unsigned int);
    const WCollisionInstance* Instance(unsigned int) const;
    const WCollisionObject* Object(unsigned int) const;
    unsigned int AddObject(WCollisionObject*);
    WCollisionObject* CreateObject(const UMath::Vector3&,const UMath::Matrix4&,bool);
    WTrigger& Trigger(unsigned int) const;
    void AddTrigger(WTrigger*);void RemoveTrigger(WTrigger*);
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
