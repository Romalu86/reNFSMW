#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyChallengePassed : public Hermes::Message
{
public:
    __declspec(noinline) MNotifyChallengePassed(const char* ChallengeName)
        : Hermes::Message(_GetKind(), sizeof(MNotifyChallengePassed), 0),
          fChallengeName(ChallengeName)
    {
    }
    ~MNotifyChallengePassed() {}
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyChallengePassed");
        return k;
    }
    const char* GetChallengeName() const;
    void SetChallengeName(const char* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyChallengePassed& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyChallengePassed* message = static_cast<const MNotifyChallengePassed*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "ChallengeName");
        lua_pushstring(luaState, message->fChallengeName);
        lua_settable(luaState, -3);
    }
private:
    const char* fChallengeName;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyChallengePassed) == 20, "PC message layout");
#endif
