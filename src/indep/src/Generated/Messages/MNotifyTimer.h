#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyTimer : public Hermes::Message
{
public:
    MNotifyTimer(const char* Name)
        : Hermes::Message(_GetKind(), sizeof(MNotifyTimer), 0),
          fName(Name)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyTimer");
        return k;
    }
    const char* GetName() const;
    void SetName(const char* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyTimer& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyTimer* message = static_cast<const MNotifyTimer*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Name");
        lua_pushstring(luaState, message->fName);
        lua_settable(luaState, -3);
    }
private:
    const char* fName;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyTimer) == 20, "PC message layout");
#endif
