#pragma once

extern "C" {
#include <lua.h>
#include "../../indep/src/Lua/source/lstate.h"
#include "../../indep/src/Lua/source/ltable.h"
#include "../../indep/src/Lua/source/lfunc.h"
#include "../../indep/src/Lua/source/lstring.h"
#include "../../indep/src/Lua/source/lvm.h"
}

namespace LuaStack
{
    __forceinline void PushBoolean(lua_State* state, int value)
    {
        setbvalue(state->top, value != 0);
        ++state->top;
    }

    __forceinline void PushNumber(lua_State* state, lua_Number value)
    {
        setnvalue(state->top, value);
        ++state->top;
    }

    __forceinline void PushNil(lua_State* state)
    {
        setnilvalue(state->top);
        ++state->top;
    }

    __forceinline void PushPointer(lua_State* state, void* pointer)
    {
        setpvalue(state->top, pointer);
        ++state->top;
    }

    __forceinline void PushString(lua_State* state, const char* text, size_t length)
    {
        setsvalue(state->top, luaS_newlstr(state, text, length));
        ++state->top;
    }

    template<unsigned int N>
    __forceinline void PushLiteral(lua_State* state, const char (&text)[N])
    {
        PushString(state, text, N - 1);
    }

    __forceinline void PushFunction(lua_State* state, lua_CFunction function)
    {
        Closure* closure = luaF_newCclosure(state, 0);
        closure->c.f = function;
        setclvalue(state->top, closure);
        ++state->top;
    }

    __forceinline void PushValue(lua_State* state, int index)
    {
        setobj2s(state->top, state->top + index);
        ++state->top;
    }

    __forceinline void PushRegistry(lua_State* state)
    {
        setobj2s(state->top, registry(state));
        ++state->top;
    }

    __forceinline void GetRegistryValue(lua_State* state)
    {
        TObject* key = state->top - 1;
        TObject* table = registry(state);
        setobj2s(key, luaH_get(hvalue(table), key));
    }

    __forceinline void SetField(lua_State* state, TObject* table)
    {
        TObject* top = state->top;
        TObject* value = top - 1;
        TObject* key = top - 2;
        luaV_settable(state, table, key, value);
        state->top -= 2;
    }

    // Lua 5.0.1 lapi.c, negindex. Nonpositive stack indices include the
    // registry, globals and upvalues of the current C closure.
    static __forceinline TObject* NegativeIndex(lua_State* state, int index)
    {
        if (index > LUA_REGISTRYINDEX)
            return state->top + index;
        switch (index)
        {
        case LUA_REGISTRYINDEX:
            return registry(state);
        case LUA_GLOBALSINDEX:
            return gt(state);
        default:
            TObject* function = state->base - 1;
            index = LUA_GLOBALSINDEX - index;
            return index <= clvalue(function)->c.nupvalues ?
                &clvalue(function)->c.upvalue[index - 1] : 0;
        }
    }

    static __forceinline void SetByIndex(lua_State* state, int index)
    {
        SetField(state, NegativeIndex(state, index));
    }

    __forceinline void SetGlobal(lua_State* state)
    {
        SetByIndex(state, LUA_GLOBALSINDEX);
    }

    __forceinline void SetTable(lua_State* state)
    {
        SetByIndex(state, -3);
    }

    __forceinline void SetMetatable(lua_State* state, TObject* object)
    {
        TObject* meta = state->top - 1;
        if (ttisnil(meta))
            meta = defaultmeta(state);
        switch (ttype(object))
        {
        case LUA_TTABLE:
            hvalue(object)->metatable = hvalue(meta);
            break;
        case LUA_TUSERDATA:
            uvalue(object)->uv.metatable = hvalue(meta);
            break;
        }
        --state->top;
    }

    template<unsigned int N>
    __forceinline void AttachMetatable(lua_State* state, const char (&name)[N])
    {
        PushLiteral(state, name);
        GetRegistryValue(state);
        SetMetatable(state, state->top - 2);
    }

    __forceinline void* NewUserdata(lua_State* state, size_t size)
    {
        Udata* data = luaS_newudata(state, size);
        setuvalue(state->top, data);
        ++state->top;
        return data + 1;
    }

    __forceinline void GetArrayValue(lua_State* state, int key)
    {
        setobj2s(state->top, luaH_getnum(hvalue(state->base), key));
        ++state->top;
    }

    __forceinline void SetArrayValue(lua_State* state, int key)
    {
        setobj2t(luaH_setnum(state, hvalue(state->base), key), state->top - 1);
        --state->top;
    }

    __forceinline TObject* At(lua_State* state, int index)
    {
        if (index > 0) {
            TObject* object = state->base + index - 1;
            return object < state->top ? object : 0;
        }
        if (index > LUA_REGISTRYINDEX)
            return state->top + index;
        if (index == LUA_REGISTRYINDEX)
            return registry(state);
        if (index == LUA_GLOBALSINDEX)
            return gt(state);
        Closure* closure = clvalue(state->base - 1);
        int slot = LUA_GLOBALSINDEX - index;
        return slot <= closure->c.nupvalues ? &closure->c.upvalue[slot - 1] : 0;
    }

    __forceinline int Type(lua_State* state, int index)
    {
        const TObject* object = At(state, index);
        return object ? ttype(object) : LUA_TNONE;
    }

    __forceinline int ToBoolean(lua_State* state, int index)
    {
        const TObject* object = At(state, index);
        return object && !l_isfalse(object);
    }

    __forceinline bool IsString(lua_State* state, int index)
    {
        int type = Type(state, index);
        return type == LUA_TSTRING || type == LUA_TNUMBER;
    }

    __forceinline const char* ToString(lua_State* state, int index)
    {
        TObject* object = At(state, index);
        if (!object || (!ttisstring(object) && !luaV_tostring(state, object)))
            return 0;
        return svalue(object);
    }
}
