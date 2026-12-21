#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MForcePursuitStart : public Hermes::Message
{
public:
#if defined(LUA_GAME_MESSAGE_CTOR)
    LUA_GAME_MESSAGE_CTOR
#endif
    MForcePursuitStart(int MinHeatLevel)
        : Hermes::Message(_GetKind(), sizeof(MForcePursuitStart), 0),
          fMinHeatLevel(MinHeatLevel)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MForcePursuitStart");
        return k;
    }
    int GetMinHeatLevel() const
    {
        return fMinHeatLevel;
    }
    void SetMinHeatLevel(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MForcePursuitStart& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MForcePursuitStart* message = static_cast<const MForcePursuitStart*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "MinHeatLevel");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fMinHeatLevel));
        lua_settable(luaState, -3);
    }
private:
    int fMinHeatLevel;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MForcePursuitStart) == 20, "PC message layout");
#endif
