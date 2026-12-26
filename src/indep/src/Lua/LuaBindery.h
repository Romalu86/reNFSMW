#pragma once

struct lua_State;

class LuaBindery
{
public:
    static void Init();
    static void Shutdown();
    static LuaBindery& Get();
    static void LoadMetatable(lua_State* luaState, const char* className);
    static void AttachMetatable(lua_State* luaState, const char* className);
    static void GetGlobalTable(lua_State* luaState, const char* tableName);
    static void SetInGlobalTable(lua_State* luaState, const char* tableName);
    static void GetRegistryTableForPtr(lua_State* luaState, void* lightUserData);
    void BindToGameCode(lua_State* luaState);
private:
    static LuaBindery* fObj;
    LuaBindery();
    ~LuaBindery();
};
