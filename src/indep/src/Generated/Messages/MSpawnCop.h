#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../../libs/support/utility/UMath.h"
extern "C" {
#include <lua.h>
}

class MSpawnCop : public Hermes::Message
{
public:
    MSpawnCop(UMath::Vector3 InitialPos, UMath::Vector3 InitialVec, const char* VehicleName, bool InPursuit, bool RoadBlock);
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MSpawnCop");
        return k;
    }
    UMath::Vector3 GetInitialPos() const;
    void SetInitialPos(UMath::Vector3 value);
    UMath::Vector3 GetInitialVec() const;
    void SetInitialVec(UMath::Vector3 value);
    const char* GetVehicleName() const;
    void SetVehicleName(const char* value);
    bool GetInPursuit() const;
    void SetInPursuit(bool value);
    bool GetRoadBlock() const;
    void SetRoadBlock(bool value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MSpawnCop& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MSpawnCop* message = static_cast<const MSpawnCop*>(messageBase);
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
        lua_pushstring(luaState, "InPursuit");
        lua_pushboolean(luaState, message->fInPursuit);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "RoadBlock");
        lua_pushboolean(luaState, message->fRoadBlock);
        lua_settable(luaState, -3);
    }
private:
    UMath::Vector3 fInitialPos;
    UMath::Vector3 fInitialVec;
    const char* fVehicleName;
    bool fInPursuit;
    bool fRoadBlock;
};
