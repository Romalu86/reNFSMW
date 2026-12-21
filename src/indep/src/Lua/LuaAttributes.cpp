#include "attribsys.h"
#include "LuaAttributes.h"
#include "LuaBindery.h"
#include "../Gameplay/GRuntimeInstance.h"
#include "bware.hpp"

struct lua_State;
class GRuntimeInstance;

// Original Lua API declarations; the PC configuration uses a 32-bit lua_Number.
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include "source/lstate.h"
}
#include <LuaStack.h>
#include <cstring>
static_assert(sizeof(lua_Number) == 4, "The PC Lua number ABI is float32");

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

// PC 0060A1F0.
void PushAttribValueFloat(const LuaAttribAccessInfo &access) {
    const lua_Number value = access.mAttribute->Get<float>(access.mAttribIndex);
    LuaStack::PushNumber(access.mLuaState, value);
}
// PC 0060A240.
void PushAttribValueDouble(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<double>(info.mAttribIndex));
    LuaStack::PushNumber(info.mLuaState, value);
}
// PC 0060A290.
void PushAttribValueInt64(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<long long>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A2E0.
void PushAttribValueInt32(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<int>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A330.
void PushAttribValueInt16(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<short>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A380.
void PushAttribValueInt8(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<signed char>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A3D0; unsigned 64-bit conversion is performed before the float store.
void PushAttribValueUInt64(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned long long>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A450.
void PushAttribValueUInt32(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned int>(info.mAttribIndex));
    LuaStack::PushNumber(info.mLuaState, value);
}
// PC 0060A4B0.
void PushAttribValueUInt16(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned short>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A500.
void PushAttribValueUInt8(const LuaAttribAccessInfo &info) {
    const lua_Number value = static_cast<float>(info.mAttribute->Get<unsigned char>(info.mAttribIndex));
    lua_State* state = info.mLuaState;
    TObject* slot = state->top;
    slot->tt = LUA_TNUMBER;
    slot->value.n = value;
    ++state->top;
}
// PC 0060A550.
void PushAttribValueBool(const LuaAttribAccessInfo &info) {
    const int value = info.mAttribute->Get<bool>(info.mAttribIndex) ? 1 : 0;
    LuaStack::PushBoolean(info.mLuaState, value);
}
// PC 00618CA0.
void PushAttribValueText(const LuaAttribAccessInfo &info) {
    lua_pushstring(info.mLuaState, info.mAttribute->Get<const char *>(info.mAttribIndex));
}
// PC 00618CE0.
void PushAttribValueChar(const LuaAttribAccessInfo &info) {
    const char value = info.mAttribute->Get<char>(info.mAttribIndex);
    lua_State* state = info.mLuaState;
    char text[2] = { value, 0 };
    LuaStack::PushString(state, text, std::strlen(text));
}

// PC 00618C50; the PC StringKey text member is at offset 12.
void PushAttribValueStringKey(const LuaAttribAccessInfo& access)
{
    const Attrib::StringKey& key = access.mAttribute->Get<Attrib::StringKey>(access.mAttribIndex);
    lua_pushstring(access.mLuaState, key.mString ? key.mString : "");
}

// PC 00618D60.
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

// Original free function, inlined at PC 00618E73 in PushAttributeValue.
void PushAttribValueNil(const LuaAttribAccessInfo& access)
{
    LuaStack::PushNil(access.mLuaState);
}

// PC 006040F0.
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

// PC 0061BB60.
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

// PC 0061BD60.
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

// PC 0061BE80.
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

// PC 0061BF00.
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

// PC 00604150, registered at 0061C34C: original deliberately empty write handler.
int LuaAttribArrayInfoMeta__newindex(lua_State*)
{
    return 0;
}

// PC 0061C0F0.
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

// PC 0061C180.
void LuaAttributes::BindAccessors(lua_State* state)
{
    LuaBindery::LoadMetatable(state, "GRuntimeInstance");
    LuaStack::PushLiteral(state, "__index");
    LuaStack::PushFunction(state, GRuntimeInstanceMeta__index);
    LuaStack::SetTable(state);
    LuaStack::PushLiteral(state, "__newindex");
    LuaStack::PushFunction(state, GRuntimeInstanceMeta__newindex);
    LuaStack::SetTable(state);
    LuaStack::PushLiteral(state, "__eq");
    LuaStack::PushFunction(state, GRuntimeInstanceMeta__eq);
    LuaStack::SetTable(state);
    --state->top;

    LuaBindery::LoadMetatable(state, "LuaAttribArrayInfo");
    LuaStack::PushLiteral(state, "__index");
    LuaStack::PushFunction(state, LuaAttribArrayInfoMeta__index);
    LuaStack::SetTable(state);
    LuaStack::PushLiteral(state, "__newindex");
    LuaStack::PushFunction(state, LuaAttribArrayInfoMeta__newindex);
    LuaStack::SetTable(state);
    LuaStack::PushLiteral(state, "__eq");
    LuaStack::PushFunction(state, LuaAttribArrayInfoMeta__eq);
    LuaStack::SetTable(state);
    --state->top;
}

LuaAttributes::LuaAttributes()
{
    fGameplayClass = Attrib::Database::Get()->GetClass(0x5CEA9D46u);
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

void LuaAttributes::PushAttributeValue(const LuaAttribAccessInfo& access, bool forceScalar)
{
    if (access.mAttribute->IsValid())
    {
        const Attrib::Definition* definition =
            fGameplayClass->GetDefinition(access.mAttribute->GetKey());
        if (definition->GetFlag(1) && !forceScalar)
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
