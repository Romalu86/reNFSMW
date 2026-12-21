#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNISComplete : public Hermes::Message
{
public:
    MNISComplete(const char* NISName)
        : Hermes::Message(_GetKind(), sizeof(MNISComplete), 0),
          fNISName(NISName)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNISComplete");
        return k;
    }
    const char* GetNISName() const;
    void SetNISName(const char* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNISComplete& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNISComplete* message = static_cast<const MNISComplete*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "NISName");
        lua_pushstring(luaState, message->fNISName);
        lua_settable(luaState, -3);
    }
private:
    const char* fNISName;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNISComplete) == 20, "PC message layout");
#endif
