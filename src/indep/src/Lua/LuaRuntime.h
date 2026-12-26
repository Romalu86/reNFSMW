#pragma once
#include "../../libs/support/utility/UStandard.h"

struct lua_State;
enum LuaAllocType;
struct _type_LuaLargeFreeBlock;
struct _type_LuaEmergencyAlloc;

class LuaRuntime
{
public:
    static void Init(unsigned int memPoolSize);
    static void Shutdown();
    static bool Exists();
    static LuaRuntime& Get() { return *mObj; }
    lua_State* GetState() { return mState; }
    void TakeResetSnapshot();
    void FreeResetSnapshot();
    void BeginDelivery();
    void EndDelivery();
    void* Realloc(lua_State* state, void* oldblock, unsigned int oldSize, unsigned int newSize, LuaAllocType type);
    void ResetHeap();
    void FreeEmergencyAllocations();
    static void DumpStack(lua_State* luaState);
    static void DebugPrintTable(lua_State* state, const char* suffix);
    static unsigned int SerializeTable(lua_State* state, unsigned char* destination, bool allowUserData);
    static unsigned int DeserializeTable(lua_State* state, unsigned char* buffer, bool allowUserData);
private:
    static LuaRuntime* mObj;
    lua_State* mState;
    unsigned int mMemPoolSize;
    unsigned int mMemPoolUsed;
    unsigned char* mMemPoolBlock;
    void* mSmallFreeBlockChain[16];
    UTL::Std::map<unsigned int, void*, _type_LuaLargeFreeBlock> mLargeFreeBlocks;
    UTL::Std::list<void*, _type_LuaEmergencyAlloc> mEmergencyBlocks;
    unsigned char* mHeapSnapshot;
    unsigned int mHeapSnapshotSize;
    bool mHeapSnapshotCompressed;
    bool mNeedToResetHeap;
    int mMessagesBeingDelivered;
    static bool mPrintAlloc;
    explicit LuaRuntime(unsigned int memPoolSize);
    ~LuaRuntime();
    void CreateState();
    void* Alloc(unsigned int size);
    void Free(void* memory, unsigned int size);
    static const char* GetLuaTypeName(int typeNum);
    static int PackIdentifier(const char* source, unsigned char* destination);
    static int UnpackIdentifier(const unsigned char* source, char* destination);
    static int HandleGlobalIndex(lua_State* luaState);
};
