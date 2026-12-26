#include "../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "LuaAttributes.h"
#include "LuaBindery.h"
#include "../Gameplay/GRuntimeInstance.h"
#include "bware.hpp"

struct lua_State;
class GRuntimeInstance;

extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include "source/lstate.h"
}
#include <LuaStack.h>
#include <cstring>

struct LuaAttribAccessInfo {
    lua_State *mLuaState;
    GRuntimeInstance *mRuntimeInstance;
    Attrib::Attribute *mAttribute;
    int mAttribIndex;
    int mSrcStackIndex;
};

struct LuaAttribArrayInfo {
    GRuntimeInstance* mRuntimeInstance;
    unsigned int mAttributeKey;
};

LuaAttributes* LuaAttributes::fObj;

void PushAttribValueFloat(const LuaAttribAccessInfo &access) {
    const lua_Number value = access.mAttribute->Get<float>(access.mAttribIndex);
    LuaStack::PushNumber(access.mLuaState, value);
}

void PushAttribValueDouble(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<double>(info.mAttribIndex));
    LuaStack::PushNumber(info.mLuaState, value);
}

void PushAttribValueInt64(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<long long>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueInt32(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<int>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueInt16(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<short>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueInt8(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<signed char>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueUInt64(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned long long>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueUInt32(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned int>(info.mAttribIndex));
    LuaStack::PushNumber(info.mLuaState, value);
}

void PushAttribValueUInt16(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned short>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueUInt8(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned char>(info.mAttribIndex));
    lua_State* luaState = info.mLuaState;
    TObject* slot = luaState->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++luaState->top;
}

void PushAttribValueBool(const LuaAttribAccessInfo &info) {
    const int value = info.mAttribute->Get<bool>(info.mAttribIndex) ? 1 : 0;
    LuaStack::PushBoolean(info.mLuaState, value);
}

void PushAttribValueText(const LuaAttribAccessInfo &info) {
    lua_pushstring(info.mLuaState, info.mAttribute->Get<const char *>(info.mAttribIndex));
}

void PushAttribValueChar(const LuaAttribAccessInfo &info) {
    const char value = info.mAttribute->Get<char>(info.mAttribIndex);
    lua_State* luaState = info.mLuaState;
    char text[2] = { value, 0 };
    LuaStack::PushString(luaState, text, std::strlen(text));
}

void PushAttribValueStringKey(const LuaAttribAccessInfo& access)
{
    const Attrib::StringKey& key = access.mAttribute->Get<Attrib::StringKey>(access.mAttribIndex);
    lua_pushstring(access.mLuaState, key.mString ? key.mString : "");
}

void PushAttribValueRefSpec(const LuaAttribAccessInfo& access)
{
    const unsigned int key = access.mAttribute->GetKey();
    GRuntimeInstance* instance = access.mRuntimeInstance->GetConnectedInstance(key, access.mAttribIndex);
    if (instance) {
        GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(LuaStack::NewUserdata(access.mLuaState, sizeof(instance)));
        *storage = instance;
        LuaBindery::AttachMetatable(access.mLuaState, "GRuntimeInstance");
    } else {
        LuaStack::PushNil(access.mLuaState);
    }
}

void PushAttribValueNil(const LuaAttribAccessInfo& access)
{
    LuaStack::PushNil(access.mLuaState);
}

static bool IsSameInstance(const GRuntimeInstance* first, const GRuntimeInstance* second)
{
    if (first == second)
        return true;
    if ((first && !second) || (!first && second))
        return false;
    if (first->Attrib::Instance::mFlags & 1u)
    {
        const unsigned int parent = first->GetParent();
        if (parent == second->GetCollection())
            return true;
    }
    if (second->Attrib::Instance::mFlags & 1u)
    {
        const unsigned int collection = first->GetCollection();
        if (second->GetParent() == collection)
            return true;
    }
    return false;
}

int GRuntimeInstanceMeta__index(lua_State* state)
{
    GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(luaL_checkudata(state, 1, "GRuntimeInstance"));
    if (!storage)
        luaL_argerror(state, 1, "GRuntimeInstance expected");
    GRuntimeInstance* instance = *storage;
    const unsigned int key = Attrib::StringToKey(LuaStack::ToString(state, 2));
    Attrib::Attribute attribute = instance->Get(key);
    if (!attribute.IsValid()) {
        GRuntimeInstance* connected = instance->GetConnectedInstance(key, 0);
        if (connected) {
            GRuntimeInstance** result = static_cast<GRuntimeInstance**>(lua_newuserdata(state, sizeof(connected)));
            *result = connected;
            LuaBindery::AttachMetatable(state, "GRuntimeInstance");
            return 1;
        }
    }
    LuaAttribAccessInfo access;
    access.mLuaState = state;
    access.mRuntimeInstance = instance;
    access.mAttribute = &attribute;
    access.mAttribIndex = 0;
    LuaAttributes::Get().PushAttributeValue(access, false);
    return 1;
}

int GRuntimeInstanceMeta__newindex(lua_State* state)
{
    GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(luaL_checkudata(state, 1, "GRuntimeInstance"));
    if (!storage)
        luaL_argerror(state, 1, "GRuntimeInstance expected");
    GRuntimeInstance* instance = *storage;
    const unsigned int key = Attrib::StringToKey(LuaStack::ToString(state, 2));
    Attrib::Attribute attribute = instance->Get(key);
    LuaAttribAccessInfo access;
    access.mLuaState = state;
    access.mRuntimeInstance = instance;
    access.mAttribute = &attribute;
    access.mAttribIndex = 0;
    access.mSrcStackIndex = 3;
    LuaAttributes::Get().SetAttributeValue(access);
    return 0;
}

int GRuntimeInstanceMeta__eq(lua_State* state)
{
    GRuntimeInstance** first = static_cast<GRuntimeInstance**>(luaL_checkudata(state, 1, "GRuntimeInstance"));
    GRuntimeInstance** second = static_cast<GRuntimeInstance**>(luaL_checkudata(state, 2, "GRuntimeInstance"));
    if (!first)
        luaL_argerror(state, 1, "GRuntimeInstance expected");
    if (!second)
        luaL_argerror(state, 2, "GRuntimeInstance expected");
    GRuntimeInstance* left = *first;
    GRuntimeInstance* right = *second;
    LuaStack::PushBoolean(state, IsSameInstance(left, right));
    return 1;
}

int LuaAttribArrayInfoMeta__index(lua_State* state)
{
    LuaAttribArrayInfo* array = static_cast<LuaAttribArrayInfo*>(luaL_checkudata(state, 1, "LuaAttribArrayInfo"));
    if (!array)
        luaL_argerror(state, 1, "LuaAttribArrayInfo expected");
    Attrib::Attribute attribute = array->mRuntimeInstance->Get(array->mAttributeKey);
    if (lua_isnumber(state, 2)) {
        const int index = static_cast<int>(lua_tonumber(state, 2)) - 1;
        if (index < 0) {
            LuaStack::PushNil(state);
        } else {
            LuaAttribAccessInfo access;
            access.mLuaState = state;
            access.mRuntimeInstance = array->mRuntimeInstance;
            access.mAttribute = &attribute;
            access.mAttribIndex = index;
            LuaAttributes::Get().PushAttributeValue(access, true);
        }
        return 1;
    }
    if (LuaStack::IsString(state, 2) && bStrCmp(LuaStack::ToString(state, 2), "Count") == 0) {
        LuaStack::PushNumber(state, static_cast<float>(attribute.GetLength()));
        return 1;
    }
    return 0;
}

int LuaAttribArrayInfoMeta__newindex(lua_State* luaState)
{
    return 0;
}

int LuaAttribArrayInfoMeta__eq(lua_State* state)
{
    LuaAttribArrayInfo* first = static_cast<LuaAttribArrayInfo*>(luaL_checkudata(state, 1, "LuaAttribArrayInfo"));
    LuaAttribArrayInfo* second = static_cast<LuaAttribArrayInfo*>(luaL_checkudata(state, 2, "LuaAttribArrayInfo"));
    if (!first)
        luaL_argerror(state, 1, "LuaAttribArrayInfo expected");
    if (!second)
        luaL_argerror(state, 2, "LuaAttribArrayInfo expected");
    const bool same = IsSameInstance(first->mRuntimeInstance, second->mRuntimeInstance) &&
        first->mAttributeKey == second->mAttributeKey;
    LuaStack::PushBoolean(state, same);
    return 1;
}

void LuaAttributes::BindAccessors(lua_State* luaState)
{
    LuaBindery::LoadMetatable(luaState, "GRuntimeInstance");
    LuaStack::PushLiteral(luaState, "__index");
    LuaStack::PushFunction(luaState, GRuntimeInstanceMeta__index);
    LuaStack::SetTable(luaState);
    LuaStack::PushLiteral(luaState, "__newindex");
    LuaStack::PushFunction(luaState, GRuntimeInstanceMeta__newindex);
    LuaStack::SetTable(luaState);
    LuaStack::PushLiteral(luaState, "__eq");
    LuaStack::PushFunction(luaState, GRuntimeInstanceMeta__eq);
    LuaStack::SetTable(luaState);
    --luaState->top;

    LuaBindery::LoadMetatable(luaState, "LuaAttribArrayInfo");
    LuaStack::PushLiteral(luaState, "__index");
    LuaStack::PushFunction(luaState, LuaAttribArrayInfoMeta__index);
    LuaStack::SetTable(luaState);
    LuaStack::PushLiteral(luaState, "__newindex");
    LuaStack::PushFunction(luaState, LuaAttribArrayInfoMeta__newindex);
    LuaStack::SetTable(luaState);
    LuaStack::PushLiteral(luaState, "__eq");
    LuaStack::PushFunction(luaState, LuaAttribArrayInfoMeta__eq);
    LuaStack::SetTable(luaState);
    --luaState->top;
}

LuaAttributes::LuaAttributes()
{
    fGameplayClass = Attrib::Database::Get()->GetClass(GAMEPLAY_ATTRIBUTE_KEY_GAMEPLAY);
    BuildAttributeTypeTable();
}

LuaAttributes::~LuaAttributes()
{
}

void LuaAttributes::Init()
{
    fObj = new ("LuaAttributes", 0) LuaAttributes;
}

void LuaAttributes::Shutdown()
{
    delete fObj;
    fObj = 0;
}

void LuaAttributes::BuildAttributeTypeTable()
{
    static struct
    {
        const char* mName;
        LuaAttribAccessors mAccessors;
    } accessorTable[] = {
        { "EA::Reflection::Float", { PushAttribValueFloat, 0 } },
        { "EA::Reflection::Double", { PushAttribValueDouble, 0 } },
        { "EA::Reflection::Int64", { PushAttribValueInt64, 0 } },
        { "EA::Reflection::Int32", { PushAttribValueInt32, 0 } },
        { "EA::Reflection::Int16", { PushAttribValueInt16, 0 } },
        { "EA::Reflection::Int8", { PushAttribValueInt8, 0 } },
        { "EA::Reflection::UInt64", { PushAttribValueUInt64, 0 } },
        { "EA::Reflection::UInt32", { PushAttribValueUInt32, 0 } },
        { "EA::Reflection::UInt16", { PushAttribValueUInt16, 0 } },
        { "EA::Reflection::UInt8", { PushAttribValueUInt8, 0 } },
        { "EA::Reflection::Char", { PushAttribValueChar, 0 } },
        { "EA::Reflection::Bool", { PushAttribValueBool, 0 } },
        { "EA::Reflection::Text", { PushAttribValueText, 0 } },
        { "GCollectionKey", { PushAttribValueRefSpec, 0 } },
        { "Attrib::RefSpec", { PushAttribValueRefSpec, 0 } },
        { "Attrib::StringKey", { PushAttribValueStringKey, 0 } }
    };
    for (unsigned int onType = 0;
         onType < Attrib::Database::Get()->GetNumIndexedTypes(); ++onType)
    {
        const Attrib::TypeDesc* typeDesc =
            Attrib::Database::Get()->GetIndexedTypeDesc(static_cast<unsigned short>(onType));
        LuaAttribAccessors& accessors = fTypeAccessors[typeDesc->mType];
        accessors.mPushAttrib = 0;
        accessors.mSetAttrib = 0;
        for (int onEntry = 0; onEntry < 16; ++onEntry)
        {
            if (bStrCmp(accessorTable[onEntry].mName, typeDesc->mName) == 0)
            {
                accessors = accessorTable[onEntry].mAccessors;
                break;
            }
        }
    }
}

void LuaAttributes::PushAttributeValue(const LuaAttribAccessInfo& access, bool arrayAccess)
{
    if (access.mAttribute->IsValid())
    {
        const Attrib::Definition* definition =
            fGameplayClass->GetDefinition(access.mAttribute->GetKey());
        if (definition->GetFlag(1) && !arrayAccess)
        {
            LuaAttribArrayInfo* info = static_cast<LuaAttribArrayInfo*>(
                lua_newuserdata(access.mLuaState, sizeof(LuaAttribArrayInfo)));
            info->mRuntimeInstance = access.mRuntimeInstance;
            info->mAttributeKey = access.mAttribute->GetKey();
            LuaBindery::AttachMetatable(access.mLuaState, "LuaAttribArrayInfo");
            return;
        }
        TypeToAccessorsMap::iterator accessors = fTypeAccessors.find(access.mAttribute->GetType());
        if (accessors != fTypeAccessors.end())
        {
            if (accessors->second.mPushAttrib)
                accessors->second.mPushAttrib(access);
            return;
        }
    }
    LuaStack::PushNil(access.mLuaState);
}

void LuaAttributes::SetAttributeValue(const LuaAttribAccessInfo& access)
{
    TypeToAccessorsMap::iterator accessors = fTypeAccessors.find(access.mAttribute->GetType());
    if (accessors != fTypeAccessors.end() && accessors->second.mSetAttrib)
        accessors->second.mSetAttrib(access);
}
