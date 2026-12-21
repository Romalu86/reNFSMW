#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <cstddef>
#include "AnimWorldTypes.hpp"
class CWorldAnimEntityTree;
struct WorldAnimEntityInfo;
class WorldAnimEntityTreeInfo;
struct WorldAnimInstance;
class IControlScenario;
struct WorldAnimInstanceEntryInfo {
    unsigned int mUniqueInstanceID;
    unsigned int mAnimTreeNameHash;
    unsigned int mSectionNumber;
    float mEvalTime;
};
class WorldAnimInstanceEntry : public bTNode<WorldAnimInstanceEntry> {
public:
    static void* operator new(std::size_t,const char*);
    static void operator delete(void*);
    static void operator delete(void* memory, const char*) noexcept { operator delete(memory); }
    WorldAnimInstanceEntry();
    ~WorldAnimInstanceEntry();
    WorldAnimInstanceEntryInfo* mInstanceEntryInfo;
    CWorldAnimEntityTree* mAnimInstance;
};
class WorldAnimInstanceDirectory {
public:
    WorldAnimInstanceDirectory();
    ~WorldAnimInstanceDirectory();
    void Init();
    void DeInit(bool,bool);
    bool IsInitialized() { return mInitialized; }
    SlotPool* GetWorldAnimEntitySlotPool() { return WorldAnimEntitySlotPool; }
    SlotPool* GetWorldAnimEntityTreeSlotPool() { return WorldAnimEntityTreeSlotPool; }
    SlotPool* GetWorldAnimEntityTreeInfoSlotPool() { return WorldAnimEntityTreeInfoSlotPool; }
    SlotPool* GetWorldAnimCtrlSlotPool() { return WorldAnimCtrlSlotPool; }
    SlotPool* GetWorldAnimInstanceEntrySlotPool() { return WorldAnimInstanceEntrySlotPool; }
    void AddInstanceEntryFromInfo(WorldAnimInstanceEntryInfo*);
    void RemoveInstanceEntryAndInfo(WorldAnimInstanceEntryInfo*);
    void RemoveAndDeleteAllInstanceEntries();
    void RemoveEntityInfo(WorldAnimEntityInfo*);
    void RemoveAndDeleteAnimTreeInfo(unsigned int);
    void RemoveAndDeleteAllAnimTreeInfos();
    void RemoveAnimInstance(WorldAnimInstance*);
    void AddLoadedAnimEntityInfo(WorldAnimEntityInfo*);
    WorldAnimEntityInfo* GetAnimEntityInfo(unsigned int);
    void AddLoadedAnimTreeInfo(WorldAnimEntityTreeInfo*);
    WorldAnimEntityTreeInfo* GetAnimTreeInfo(unsigned int);
    void AddLoadedAnimInstance(WorldAnimInstance*);
    int GetNumInstanceEntries();
    int GetNumLoadedInstances();
    bPList<WorldAnimInstance>& GetInstanceList();
    IControlScenario* GetControlScenario(eControlScenarioType);
    CWorldAnimEntityTree* GetAnimationAssociatedWithTriggerZone(unsigned int);
private:
    SlotPool* WorldAnimEntitySlotPool;
    SlotPool* WorldAnimEntityTreeSlotPool;
    SlotPool* WorldAnimEntityTreeInfoSlotPool;
    SlotPool* WorldAnimCtrlSlotPool;
    SlotPool* WorldAnimInstanceEntrySlotPool;
    bool mInitialized;
    bool mDeInitializing;
    IControlScenario* mAnimControlScenarios[3];
    bPList<WorldAnimEntityInfo> mLoadedWorldAnimEntityInfos;
    bTList<WorldAnimEntityTreeInfo> mLoadedWorldAnimTrees;
    bPList<WorldAnimInstance> mLoadedWorldAnimInstance;
    bPList<WorldAnimInstanceEntryInfo> mResidentWorldAnimInstanceEntryInfos;
    bTList<WorldAnimInstanceEntry> mResidentWorldAnimInstanceEntries;
};
extern WorldAnimInstanceDirectory TheWorldAnimInstanceDirectory;
extern bool DisableWorldAnimations;

inline bPList<WorldAnimInstance>& WorldAnimInstanceDirectory::GetInstanceList() { return mLoadedWorldAnimInstance; }
