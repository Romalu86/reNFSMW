#pragma once

struct lua_State;

class LuaBindery
{
public:
    static void Init();
    static void Shutdown();
    static LuaBindery& Get();
    static void LoadMetatable(lua_State* state, const char* name);
    static void AttachMetatable(lua_State* state, const char* name);
    static void GetGlobalTable(lua_State* state, const char* name);
    static void SetInGlobalTable(lua_State* state, const char* name);
    static void GetRegistryTableForPtr(lua_State* state, void* pointer);
    void BindToGameCode(lua_State* state);
private:
    static LuaBindery* fObj;
    LuaBindery();
    ~LuaBindery();
};
