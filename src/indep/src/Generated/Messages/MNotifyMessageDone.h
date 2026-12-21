#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyMessageDone : public Hermes::Message
{
public:
    MNotifyMessageDone()
        : Hermes::Message(_GetKind(), sizeof(MNotifyMessageDone), 0)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyMessageDone");
        return k;
    }
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyMessageDone& message)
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
static_assert(sizeof(MNotifyMessageDone) == 16, "PC message layout");
#endif
