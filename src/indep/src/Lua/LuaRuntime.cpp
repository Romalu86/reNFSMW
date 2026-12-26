#include "../Identifiers/EngineFlags.hpp"
#include "../Identifiers/EngineLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include <C99Format.h>
#include "LuaRuntime.h"
#include "Event.h"
#include "stringhash.h"
#include "bware.hpp"
#include "../Gameplay/GActivity.h"
#include "../Gameplay/GHandler.h"
#include <cstdio>
#include <cstring>
#include <cstdint>
extern "C" {
#include <lua.h>
#include "source/lstate.h"
unsigned int lua_userdatalen(lua_State* state, int index);
void* LuaRealloc(lua_State* state, void* oldblock, unsigned int oldsize, unsigned int size, LuaAllocType type);
void LuaFree(lua_State* state, void* oldblock, unsigned int oldsize, LuaAllocType type);
void luaM_setallocator(
    void* (*allocate)(lua_State*, void*, unsigned int, unsigned int, LuaAllocType),
    void (*release)(lua_State*, void*, unsigned int, LuaAllocType));
}
#include <LuaStack.h>
namespace UMath { bool IsNaN(float value); }
unsigned int LZGetMaxCompressedSize(unsigned int size);
unsigned int LZCompress(unsigned char* source, unsigned int size,
                        unsigned char* destination);
unsigned int LZDecompress(unsigned char* source, unsigned char* destination);

LuaRuntime* LuaRuntime::mObj;

LuaRuntime::LuaRuntime(unsigned int memPoolSize)
    : mState(0), mMemPoolSize(0), mMemPoolUsed(0), mMemPoolBlock(0),
      mHeapSnapshot(0), mHeapSnapshotSize(0), mHeapSnapshotCompressed(false),
      mNeedToResetHeap(false), mMessagesBeingDelivered(0)
{
    mMemPoolSize = memPoolSize;
    mMemPoolBlock = static_cast<unsigned char*>(bMalloc(mMemPoolSize, 0));
    std::memset(mMemPoolBlock, 0, mMemPoolSize);
    std::memset(mSmallFreeBlockChain, 0, sizeof(mSmallFreeBlockChain));
    luaM_setallocator(LuaRealloc, LuaFree);
}

LuaRuntime::~LuaRuntime()
{
    if (mState)
        lua_close(mState);
    if (mMemPoolBlock)
        bFree(mMemPoolBlock);
    mMemPoolBlock = 0;
    mMemPoolSize = 0;
    FreeResetSnapshot();
    FreeEmergencyAllocations();
    mLargeFreeBlocks.clear();
}

void LuaRuntime::Init(unsigned int memPoolSize)
{
    mObj = new ("LuaRuntime", 0) LuaRuntime(memPoolSize);
    mObj->CreateState();
}

void LuaRuntime::Shutdown()
{
    delete mObj;
    mObj = 0;
}

void LuaRuntime::TakeResetSnapshot()
{
    FreeResetSnapshot();
    unsigned int available = mMemPoolSize - mMemPoolUsed;
    unsigned int largest = static_cast<unsigned int>(bLargestMalloc(0));
    unsigned int maximum = LZGetMaxCompressedSize(mMemPoolUsed);
    unsigned char* allocated = 0;
    unsigned char* compressionBuffer = 0;
    if (maximum <= available)
        compressionBuffer = mMemPoolBlock + mMemPoolUsed;
    else if (maximum <= largest)
    {
        allocated = static_cast<unsigned char*>(bMalloc(maximum, B_MEMORY_FROM_TOP));
        compressionBuffer = allocated;
    }
    unsigned char* source = mMemPoolBlock;
    unsigned int size = mMemPoolUsed;
    if (compressionBuffer)
    {
        mHeapSnapshotCompressed = true;
        source = compressionBuffer;
        size = LZCompress(mMemPoolBlock, mMemPoolUsed, compressionBuffer);
    }
    else
        mHeapSnapshotCompressed = false;
    mHeapSnapshotSize = mMemPoolUsed;
    mHeapSnapshot = static_cast<unsigned char*>(bMalloc(size, 0));
    std::memcpy(mHeapSnapshot, source, size);
    if (allocated)
        bFree(allocated);
}

void LuaRuntime::FreeResetSnapshot()
{
    if (mHeapSnapshot)
        bFree(mHeapSnapshot);
    mHeapSnapshot = 0;
    mHeapSnapshotSize = 0;
    mHeapSnapshotCompressed = false;
}

void LuaRuntime::FreeEmergencyAllocations()
{
    for (UTL::Std::list<void*, _type_LuaEmergencyAlloc>::iterator block =
             mEmergencyBlocks.begin(); block != mEmergencyBlocks.end(); ++block)
        bFree(*block);
    mEmergencyBlocks.clear();
}

void LuaRuntime::ResetHeap()
{
    if (mMessagesBeingDelivered > 0)
        return;
    for (GObjectIterator<GActivity> activity(~0u); activity.IsValid(); activity.Advance())
        activity.GetInstance()->SerializeVars(true);
    {
        GObjectIterator<GHandler> handler(~0u);
        while (handler.IsValid())
        {
            handler.GetInstance()->NotifyBytecodeFlushed();
            handler.Advance();
        }
    }
    FreeEmergencyAllocations();
    std::memset(mSmallFreeBlockChain, 0, sizeof(mSmallFreeBlockChain));
    mLargeFreeBlocks.clear();
    if (mHeapSnapshotCompressed)
        LZDecompress(mHeapSnapshot, mMemPoolBlock);
    else
        std::memcpy(mMemPoolBlock, mHeapSnapshot, mHeapSnapshotSize);
    mMemPoolUsed = mHeapSnapshotSize;
    mNeedToResetHeap = false;
}

void LuaRuntime::BeginDelivery()
{
    ++mMessagesBeingDelivered;
}

void LuaRuntime::EndDelivery()
{
    --mMessagesBeingDelivered;
    if (mNeedToResetHeap && mMessagesBeingDelivered < 1)
        ResetHeap();
}

void* LuaRuntime::Alloc(unsigned int size)
{
    unsigned int units = (size + 7) >> 3;
    if (units > 0)
    {
        if (units < 16)
        {
            void* memory = mSmallFreeBlockChain[units];
            if (memory)
            {
                mSmallFreeBlockChain[units] = *static_cast<void**>(memory);
                return memory;
            }
        }
        else
        {
            UTL::Std::map<unsigned int, void*, _type_LuaLargeFreeBlock>::iterator block =
                mLargeFreeBlocks.find(units);
            if (block != mLargeFreeBlocks.end())
            {
                void* memory = block->second;
                void* next = *static_cast<void**>(memory);
                if (next)
                    mLargeFreeBlocks[units] = next;
                else
                    mLargeFreeBlocks.erase(block);
                return memory;
            }
        }
    }
    if (mMemPoolUsed + size < mMemPoolSize)
    {
        void* memory = mMemPoolBlock + mMemPoolUsed;
        mMemPoolUsed = (mMemPoolUsed + size + 7) & ~7u;
        if (mMemPoolUsed + LUA_POOL_RESERVE_BYTES > mMemPoolSize)
            mNeedToResetHeap = true;
        return memory;
    }
    mNeedToResetHeap = true;
    void* memory = bMalloc(size, B_MEMORY_FROM_TOP);
    mEmergencyBlocks.push_back(memory);
    return memory;
}

void LuaRuntime::Free(void* memory, unsigned int size)
{
    if (mEmergencyBlocks.size())
    {
        for (UTL::Std::list<void*, _type_LuaEmergencyAlloc>::iterator block =
                 mEmergencyBlocks.begin(); block != mEmergencyBlocks.end(); ++block)
        {
            if (*block == memory)
            {
                bFree(memory);
                mEmergencyBlocks.erase(block);
                return;
            }
        }
    }
    unsigned int units = (size + 7) >> 3;
    if (units > 0)
    {
        if (units < 16)
        {
            *static_cast<void**>(memory) = mSmallFreeBlockChain[units];
            mSmallFreeBlockChain[units] = memory;
        }
        else
        {
            *static_cast<void**>(memory) = mLargeFreeBlocks[units];
            mLargeFreeBlocks[units] = memory;
        }
    }
}

extern "C" void* LuaRealloc(lua_State* state, void* oldblock,
                            unsigned int oldsize, unsigned int size,
                            LuaAllocType type)
{
    return LuaRuntime::Get().Realloc(state, oldblock, oldsize, size, type);
}

extern "C" void LuaFree(lua_State* state, void* oldblock,
                        unsigned int oldsize, LuaAllocType type)
{
    LuaRuntime::Get().Realloc(state, oldblock, oldsize, 0, type);
}

void* LuaRuntime::Realloc(lua_State* state, void* oldblock, unsigned int oldSize,
                          unsigned int newSize, LuaAllocType type)
{
    void* newblock = 0;
    if (newSize > 0)
    {
        newblock = Alloc(newSize);
        if (oldblock)
            std::memcpy(newblock, oldblock, oldSize < newSize ? oldSize : newSize);
    }
    if (oldblock)
        Free(oldblock, oldSize);
    return newblock;
}

const char* LuaRuntime::GetLuaTypeName(int typeNum)
{
    switch (typeNum) {
    case LUA_TNIL: return "NIL";
    case LUA_TBOOLEAN: return "BOOL";
    case LUA_TLIGHTUSERDATA: return "LUD";
    case LUA_TNUMBER: return "NUMBER";
    case LUA_TSTRING: return "STRING";
    case LUA_TTABLE: return "TABLE";
    case LUA_TFUNCTION: return "FUNC";
    case LUA_TUSERDATA: return "UD";
    case LUA_TTHREAD: return "THREAD";
    default: return "(?)";
    }
}

int LuaRuntime::PackIdentifier(const char* source, unsigned char* destination)
{
    int byteCount = 0;
    int bits = 0;
    int bitCount = 0;
    char character;
    do {
        character = *source++;
        int code = 0;
        if (character) {
            if (character >= 'a' && character <= 'z') {
                code = character - 'a' + 1;
            } else if (character >= 'A' && character <= 'Z') {
                bits |= 28 << bitCount;
                bitCount += 5;
                code = character - 'A' + 1;
            } else if (character == '_') {
                code = 27;
            } else {
                return 0;
            }
        }
        bits |= code << bitCount;
        bitCount += 5;
        const int residualBits = character ? 7 : 0;
        if (bitCount > residualBits) {
            unsigned int bytes =
                (static_cast<unsigned int>(bitCount - residualBits - 1) >> 3) + 1;
            byteCount += bytes;
            bitCount -= bytes * 8;
            do {
                if (destination)
                    *destination++ = static_cast<unsigned char>(bits);
                bits >>= 8;
            } while (--bytes);
        }
    } while (character);
    return byteCount;
}

int LuaRuntime::UnpackIdentifier(const unsigned char* source, char* destination)
{
    int bits = 0;
    int bitCount = 0;
    const unsigned char* begin = source;
    bool uppercase = false;
    for (;;) {
        if (bitCount < 5) {
            bits |= static_cast<int>(*source++) << bitCount;
            bitCount += 8;
        }
        const int code = bits & 31;
        bits >>= 5;
        bitCount -= 5;
        if (!code) {
            *destination = 0;
            return static_cast<int>(source - begin);
        }
        if (code <= 26) {
            if (uppercase) {
                *destination++ = static_cast<char>(code + 'A' - 1);
                uppercase = false;
            } else {
                *destination++ = static_cast<char>(code + 'a' - 1);
            }
        } else if (code == 27) {
            *destination++ = '_';
        } else if (code == 28) {
            uppercase = true;
        }
    }
}

extern "C" int LuaPanic(lua_State* state)
{
    LuaRuntime::DumpStack(state);
    return 0;
}

int LuaRuntime::HandleGlobalIndex(lua_State* luaState)
{
    if (LuaStack::IsString(luaState, -1)) {
        const char* name = LuaStack::ToString(luaState, -1);
        if (name && name[0] == 'E') {
            lua_CFunction binding = RegisterEvent::GetLuaBinding(stringhash32(name));
            if (binding) {
                lua_pushcfunction(luaState, binding);
                LuaStack::PushValue(luaState, -2);
                LuaStack::PushValue(luaState, -2);
                LuaStack::SetGlobal(luaState);
                return 1;
            }
        }
    }
    LuaStack::PushNil(luaState);
    return 1;
}

void LuaRuntime::DebugPrintTable(lua_State* state, const char* suffix)
{
    LuaStack::PushNil(state);
    while (lua_next(state, -2)) {
        for (int index = -2; index <= -1; ++index) {
            switch (LuaStack::Type(state, index)) {
            case LUA_TNUMBER:
                lua_tonumber(state, index);
                break;
            case LUA_TTABLE:
                DebugPrintTable(state, "");
                break;
            case LUA_TUSERDATA:
                lua_getmetatable(state, index);
                if (lua_istable(state, -1)) {
                    LuaStack::GetRegistryValue(state);
                    if (LuaStack::IsString(state, -1))
                        LuaStack::ToString(state, -1);
                }
                --state->top;
                break;
            }
        }
        --state->top;
    }
}

#pragma optimize("y", off)
unsigned int LuaRuntime::SerializeTable(lua_State* state, unsigned char* destination, bool allowUserData)
{
    unsigned int size = 0;
    if (lua_istable(state, -1)) {
        LuaStack::PushNil(state);
        while (lua_next(state, -2)) {
            const int keyType = LuaStack::Type(state, -2);
            const int valueType = LuaStack::Type(state, -1);
            const bool validKey = keyType == LUA_TBOOLEAN || keyType == LUA_TNUMBER || keyType == LUA_TSTRING;
            const bool validValue = valueType == LUA_TBOOLEAN || valueType == LUA_TNUMBER ||
                valueType == LUA_TSTRING || valueType == LUA_TTABLE ||
                (allowUserData && (valueType == LUA_TLIGHTUSERDATA || valueType == LUA_TUSERDATA));
            if (validKey && validValue) {
                for (int index = -2; index <= -1; ++index) {
                    const int type = LuaStack::Type(state, index);
                    unsigned char localTag = static_cast<unsigned char>(LUA_SAVE_ENTRY | (index == -2 ? LUA_SAVE_KEY : 0) | type);
                    unsigned char* tag = destination ? destination + size : &localTag;
                    *tag = localTag;
                    ++size;
                    switch (type) {
                    case LUA_TBOOLEAN:
                        if (LuaStack::ToBoolean(state, index))
                            *tag |= LUA_SAVE_TRUE;
                        break;
                    case LUA_TNUMBER: {
                        const float number = lua_tonumber(state, index);
                        const signed char byte = static_cast<signed char>(static_cast<int>(number));
                        if (static_cast<float>(byte) == number) {
                            *tag |= LUA_SAVE_PACKED;
                            if (destination)
                                destination[size] = static_cast<unsigned char>(byte);
                            ++size;
                        } else {
                            if (destination)
                                std::memcpy(destination + size, &number, 4);
                            size += 4;
                        }
                        break;
                    }
                    case LUA_TSTRING: {
                        const char* text = LuaStack::ToString(state, index);
                        const int length = bStrLen(text);
                        int packed = 0;
                        if ((*tag & LUA_SAVE_KEY) && !allowUserData)
                            packed = PackIdentifier(text, 0);
                        if (packed > 0 && packed < length + 1 && packed <= 128) {
                            if (destination)
                                PackIdentifier(text, destination + size);
                            *tag |= LUA_SAVE_PACKED;
                            size += static_cast<unsigned int>(packed);
                        } else {
                            if (destination)
                                bStrCpy(reinterpret_cast<char*>(destination + size), text);
                            size += static_cast<unsigned int>(length + 1);
                        }
                        break;
                    }
                    case LUA_TLIGHTUSERDATA: {
                        const void* memory = lua_touserdata(state, index);
                        if (destination)
                            std::memcpy(destination + size, memory, 4);
                        size += 4;
                        break;
                    }
                    case LUA_TUSERDATA: {
                        const unsigned int length = lua_userdatalen(state, index);
                        if (destination)
                            destination[size] = static_cast<unsigned char>(length);
                        ++size;
                        if (destination)
                            std::memcpy(destination + size, lua_touserdata(state, index), length);
                        size += length;
                        unsigned int metatable = 0;
                        lua_getmetatable(state, index);
                        if (lua_istable(state, -1)) {
                            LuaStack::GetRegistryValue(state);
                            if (LuaStack::IsString(state, -1))
                                metatable = stringhash32(LuaStack::ToString(state, -1));
                        }
                        --state->top;
                        if (destination)
                            std::memcpy(destination + size, &metatable, 4);
                        size += 4;
                        break;
                    }
                    case LUA_TTABLE:
                        size += SerializeTable(state, destination ? destination + size : 0, allowUserData);
                        break;
                    }
                }
            }
            --state->top;
        }
    }
    if (destination)
        destination[size] = 0;
    return size + 1;
}
#pragma optimize("", on)

unsigned int LuaRuntime::DeserializeTable(lua_State* state, unsigned char* buffer, bool allowUserData)
{
    if (!buffer)
        return 0;
    unsigned char* begin = buffer;
    const int oldTop = static_cast<int>(state->top - state->base);
    lua_newtable(state);
    bool key = true;
    unsigned char tag = *buffer++;
    while (tag & LUA_SAVE_ENTRY) {
        if (key != ((tag & LUA_SAVE_KEY) != 0))
            goto error;
        switch (tag & 15) {
        case LUA_TBOOLEAN:
            LuaStack::PushBoolean(state, (tag >> 4) & 1);
            break;
        case LUA_TNUMBER: {
            float number;
            if (tag & LUA_SAVE_PACKED) {
                number = static_cast<float>(static_cast<signed char>(*buffer++));
            } else {
                std::memcpy(&number, buffer, 4);
                buffer += 4;
            }
            if (UMath::IsNaN(number))
                goto error;
            LuaStack::PushNumber(state, number);
            break;
        }
        case LUA_TSTRING:
            if (tag & LUA_SAVE_PACKED) {
                char text[128];
                buffer += UnpackIdentifier(buffer, text);
                lua_pushstring(state, text);
            } else {
                lua_pushstring(state, reinterpret_cast<const char*>(buffer));
                buffer += bStrLen(reinterpret_cast<const char*>(buffer)) + 1;
            }
            break;
        case LUA_TLIGHTUSERDATA: {
            if (key || !allowUserData)
                goto error;
            void* pointer;
            std::memcpy(&pointer, buffer, 4);
            buffer += 4;
            LuaStack::PushPointer(state, pointer);
            break;
        }
        case LUA_TUSERDATA: {
            if (key || !allowUserData)
                goto error;
            const unsigned int length = *buffer++;
            void* storage = lua_newuserdata(state, length);
            std::memcpy(storage, buffer, length);
            buffer += length;
            unsigned int metatable;
            std::memcpy(&metatable, buffer, 4);
            buffer += 4;
            if (metatable) {
                bool found = false;
                LuaStack::PushRegistry(state);
                LuaStack::PushNil(state);
                while (lua_next(state, -2)) {
                    if (LuaStack::Type(state, -2) == LUA_TSTRING &&
                        stringhash32(LuaStack::ToString(state, -2)) == metatable) {
                        LuaStack::SetMetatable(state, state->top - 4);
                        found = true;
                        break;
                    }
                    --state->top;
                }
                state->top -= 2;
                if (!found)
                    goto error;
            }
            break;
        }
        case LUA_TTABLE: {
            if (key)
                goto error;
            const unsigned int consumed = DeserializeTable(state, buffer, allowUserData);
            if (!consumed)
                goto error;
            buffer += consumed;
            break;
        }
        default:
            goto error;
        }
        if (!key)
            LuaStack::SetTable(state);
        key = !key;
        tag = *buffer++;
    }
    if (!key)
        goto error;
    return static_cast<unsigned int>(buffer - begin);
error:
    lua_settop(state, oldTop);
    return 0;
}

void LuaRuntime::DumpStack(lua_State* luaState)
{
    const int count = static_cast<int>(luaState->top - luaState->base);
    char heading[80];
    char text[1024];
    for (int index = 1; index <= count; ++index)
        C99Format::Print(heading, sizeof(heading), "%d/-%d", index, count - index + 1);
    for (int index = 1; index <= count; ++index) {
        text[0] = 0;
        switch (LuaStack::Type(luaState, index)) {
        case LUA_TNIL:
            std::memcpy(text, "nil", sizeof("nil"));
            break;
        case LUA_TBOOLEAN:
            C99Format::Print(text, sizeof(text), "%s", LuaStack::ToBoolean(luaState, index) ? "true" : "false");
            break;
        case LUA_TNUMBER:
            C99Format::Print(text, sizeof(text), "%.2f", static_cast<double>(lua_tonumber(luaState, index)));
            break;
        case LUA_TSTRING:
            C99Format::Print(text, sizeof(text), "%s", LuaStack::ToString(luaState, index));
            break;
        case LUA_TLIGHTUSERDATA:
        case LUA_TTABLE:
        case LUA_TFUNCTION:
        case LUA_TUSERDATA:
        case LUA_TTHREAD:
            C99Format::Print(text, sizeof(text), "%08X", static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(lua_topointer(luaState, index))));
            break;
        }
        if (std::strlen(text) > 8)
            text[8] = 0;
    }
}

void LuaRuntime::CreateState()
{
    mState = lua_open();
    G(mState)->panic = LuaPanic;
    lua_newtable(mState);
    LuaStack::PushLiteral(mState, "__index");
    LuaStack::PushFunction(mState, HandleGlobalIndex);
    LuaStack::SetTable(mState);
    LuaStack::SetMetatable(mState, gt(mState));
    G(mState)->GCthreshold = LUA_INITIAL_GC_THRESHOLD;
}
