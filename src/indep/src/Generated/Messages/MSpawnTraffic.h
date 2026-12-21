#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../../libs/support/utility/UMath.h"
extern "C" {
#include <lua.h>
}

class MSpawnTraffic : public Hermes::Message
{
public:
    MSpawnTraffic(UMath::Vector3 InitialPos, UMath::Vector3 InitialVec, const char* VehicleName);
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MSpawnTraffic");
        return k;
    }
    UMath::Vector3 GetInitialPos() const;
    void SetInitialPos(UMath::Vector3 value);
    UMath::Vector3 GetInitialVec() const;
    void SetInitialVec(UMath::Vector3 value);
    const char* GetVehicleName() const;
    void SetVehicleName(const char* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MSpawnTraffic& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MSpawnTraffic* message = static_cast<const MSpawnTraffic*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "InitialPos");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "InitialVec");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "VehicleName");
        lua_pushstring(luaState, message->fVehicleName);
        lua_settable(luaState, -3);
    }
private:
    UMath::Vector3 fInitialPos;
    UMath::Vector3 fInitialVec;
    const char* fVehicleName;
};
