#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MSetCopAutoSpawnMode : public Hermes::Message
{
public:
    MSetCopAutoSpawnMode(bool AutoSpawnMode)
        : Hermes::Message(_GetKind(), sizeof(MSetCopAutoSpawnMode), 0),
          fAutoSpawnMode(AutoSpawnMode)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MSetCopAutoSpawnMode");
        return k;
    }
    bool GetAutoSpawnMode() const;
    void SetAutoSpawnMode(bool value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MSetCopAutoSpawnMode& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MSetCopAutoSpawnMode* message = static_cast<const MSetCopAutoSpawnMode*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "AutoSpawnMode");
        lua_pushboolean(luaState, message->fAutoSpawnMode);
        lua_settable(luaState, -3);
    }
private:
    bool fAutoSpawnMode;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MSetCopAutoSpawnMode) == 20, "PC message layout");
#endif
