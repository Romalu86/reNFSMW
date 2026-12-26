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
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* ptr);
    static void operator delete(void* memory, const char* allocationName) noexcept { operator delete(memory); }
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
    void DeInit(bool full_unload,bool quickrace_drag_restart);
    bool IsInitialized() { return mInitialized; }
    SlotPool* GetWorldAnimEntitySlotPool() { return WorldAnimEntitySlotPool; }
    SlotPool* GetWorldAnimEntityTreeSlotPool() { return WorldAnimEntityTreeSlotPool; }
    SlotPool* GetWorldAnimEntityTreeInfoSlotPool() { return WorldAnimEntityTreeInfoSlotPool; }
    SlotPool* GetWorldAnimCtrlSlotPool() { return WorldAnimCtrlSlotPool; }
    SlotPool* GetWorldAnimInstanceEntrySlotPool() { return WorldAnimInstanceEntrySlotPool; }
    void AddInstanceEntryFromInfo(WorldAnimInstanceEntryInfo* entry_info);
    void RemoveInstanceEntryAndInfo(WorldAnimInstanceEntryInfo* entry_info);
    void RemoveAndDeleteAllInstanceEntries();
    void RemoveEntityInfo(WorldAnimEntityInfo* entity_info);
    void RemoveAndDeleteAnimTreeInfo(unsigned int tree_name_hash);
    void RemoveAndDeleteAllAnimTreeInfos();
    void RemoveAnimInstance(WorldAnimInstance* instance);
    void AddLoadedAnimEntityInfo(WorldAnimEntityInfo* anim_entity_info);
    WorldAnimEntityInfo* GetAnimEntityInfo(unsigned int anim_entity_name_hash);
    void AddLoadedAnimTreeInfo(WorldAnimEntityTreeInfo* anim_tree_info);
    WorldAnimEntityTreeInfo* GetAnimTreeInfo(unsigned int anim_tree_name_hash);
    void AddLoadedAnimInstance(WorldAnimInstance* instance);
    int GetNumInstanceEntries();
    int GetNumLoadedInstances();
    bPList<WorldAnimInstance>& GetInstanceList();
    IControlScenario* GetControlScenario(eControlScenarioType cst);
    CWorldAnimEntityTree* GetAnimationAssociatedWithTriggerZone(unsigned int trigger_zone_hash);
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
