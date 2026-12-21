#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MSetCopsEnabled : public Hermes::Message
{
public:
    __declspec(noinline) MSetCopsEnabled(bool CopsEnabled)
        : Hermes::Message(_GetKind(), sizeof(MSetCopsEnabled), 0),
          fCopsEnabled(CopsEnabled)
    {
    }
    ~MSetCopsEnabled() {}
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MSetCopsEnabled");
        return k;
    }
    bool GetCopsEnabled() const
    {
        return fCopsEnabled;
    }
    void SetCopsEnabled(bool value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MSetCopsEnabled& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MSetCopsEnabled* message = static_cast<const MSetCopsEnabled*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "CopsEnabled");
        lua_pushboolean(luaState, message->fCopsEnabled);
        lua_settable(luaState, -3);
    }
private:
    bool fCopsEnabled;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MSetCopsEnabled) == 20, "PC message layout");
#endif
