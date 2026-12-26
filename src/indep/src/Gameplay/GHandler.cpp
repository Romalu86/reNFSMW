#include "../Identifiers/Attributes.hpp"
#include "GHandler.h"
#include "../Lua/LuaPostOffice.h"
#include <cstring>
extern "C" {
#include <lauxlib.h>
}

struct LZHeader
{
    unsigned int ID;
    unsigned char Version;
    unsigned char HeaderSize;
    unsigned short Flags;
    unsigned int UncompressedSize;
    unsigned int CompressedSize;
};
void LZByteSwapHeader(LZHeader* header);
int LZValidHeader(LZHeader* header);
unsigned int LZDecompress(unsigned char* source, unsigned char* destination);

namespace Query {
struct StaticData { unsigned int fQueryID; };
typedef bool (*QueryFunc)(const UTL::COM::IUnknown*, const UTL::COM::IUnknown*,
                          const void*, unsigned int, void*);
QueryFunc LookupQueryFunc(unsigned int queryID);
}

struct MessageFilterHeader
{
    unsigned char mFieldMessageOffset;
    unsigned char mFieldQueryOffset;
    unsigned char mFieldSize;
    unsigned char mInitialized;
    Query::QueryFunc mQueryFunc;
    Query::StaticData mQueryData;
};

void GHandler::Attach(lua_State* luaState)
{
    unsigned char stackBuffer[4096];
    if (!mAttached)
    {
        const Attrib::Blob* blob = static_cast<const Attrib::Blob*>(
            GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_BYTECODE, 0));
        if (!blob) return;
        unsigned char* data = const_cast<unsigned char*>(
            static_cast<const unsigned char*>(blob->GetData()));
        const unsigned int size = blob->GetSize();
        if (size > 0)
        {
            LZHeader* header = reinterpret_cast<LZHeader*>(data);
            LZByteSwapHeader(header);
            int result;
            if (LZValidHeader(header))
            {
                unsigned char* allocated = 0;
                unsigned char* buffer = stackBuffer;
                if (header->UncompressedSize > sizeof(stackBuffer))
                {
                    allocated = new unsigned char[header->UncompressedSize];
                    buffer = allocated;
                }
                LZDecompress(data, buffer);
                result = lua_dobuffer(luaState, reinterpret_cast<const char*>(buffer),
                                     header->UncompressedSize, "Handler");
                if (allocated)
                    delete[] allocated;
            }
            else
                result = lua_dobuffer(luaState, reinterpret_cast<const char*>(data),
                                     size, "Handler");
            LZByteSwapHeader(header);
            if (result == 0)
                mAttached = true;
        }
    }
}

void GHandler::Detach(lua_State* luaState)
{
    if (mAttached)
    {
        lua_pushstring(luaState, CollectionName());
        lua_pushnil(luaState);
        lua_settable(luaState, LUA_GLOBALSINDEX);
        mAttached = false;
    }
}

void GHandler::NotifyBytecodeFlushed()
{
    mAttached = false;
}

bool GHandler::MessagePassesFilters(LuaMessageDeliveryInfo* deliveryInfo)
{
    for (unsigned int onFilter = 0; onFilter < Num_FilterBlocks(); ++onFilter)
    {
        const Attrib::Blob* blob = static_cast<const Attrib::Blob*>(
            GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_FILTER_BLOCKS, onFilter));
        if (blob)
        {
            MessageFilterHeader* header = static_cast<MessageFilterHeader*>(
                const_cast<void*>(blob->GetData()));
            if (!header->mInitialized)
            {
                header->mQueryFunc = Query::LookupQueryFunc(header->mQueryData.fQueryID);
                header->mInitialized = 1;
            }
            const unsigned char* source = reinterpret_cast<const unsigned char*>(
                deliveryInfo->GetMessage() + 1) + header->mFieldMessageOffset;
            unsigned char* destination = reinterpret_cast<unsigned char*>(header + 1) +
                                         header->mFieldQueryOffset;
            std::memcpy(destination, source, header->mFieldSize);
            bool filterPassed = true;
            if (header->mQueryFunc)
                header->mQueryFunc(deliveryInfo, 0, &header->mQueryData, 1, &filterPassed);
            if (FilterModePassAll())
            {
                if (!filterPassed)
                    return false;
            }
            else if (filterPassed)
                return true;
        }
    }
    return true;
}

void GHandler::ExecuteScriptedHandler(LuaMessageDeliveryInfo* deliveryInfo)
{
    lua_State* luaState = deliveryInfo->GetLuaState();
    Attach(luaState);
    lua_pushstring(luaState, CollectionName());
    lua_gettable(luaState, LUA_GLOBALSINDEX);
    lua_pushvalue(luaState, -3);
    lua_pushvalue(luaState, -5);
    lua_pushvalue(luaState, -4);
    lua_call(luaState, 3, 0);
}

GHandler::GHandler(const unsigned int& handlerKey)
    : GRuntimeInstance(handlerKey, kGameplayObjType_Handler), mAttached(false)
{
}

GHandler::~GHandler()
{
    Detach(LuaRuntime::Get().GetState());
}
