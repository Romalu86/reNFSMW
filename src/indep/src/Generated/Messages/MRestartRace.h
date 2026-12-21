#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MRestartRace : public Hermes::Message
{
public:
    MRestartRace()
        : Hermes::Message(_GetKind(), sizeof(MRestartRace), 0)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MRestartRace");
        return k;
    }
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MRestartRace& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase )
    {
        lua_newtable(luaState);
    }
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MRestartRace) == 16, "PC message layout");
#endif
