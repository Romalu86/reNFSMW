#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MPursuitBreaker : public Hermes::Message
{
public:
    MPursuitBreaker(bool StartBreaker)
        : Hermes::Message(_GetKind(), sizeof(MPursuitBreaker), 0),
          fStartBreaker(StartBreaker)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MPursuitBreaker");
        return k;
    }
    bool GetStartBreaker() const;
    void SetStartBreaker(bool value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MPursuitBreaker& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MPursuitBreaker* message = static_cast<const MPursuitBreaker*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "StartBreaker");
        lua_pushboolean(luaState, message->fStartBreaker);
        lua_settable(luaState, -3);
    }
private:
    bool fStartBreaker;
};

inline bool MPursuitBreaker::GetStartBreaker() const
{
    return fStartBreaker;
}
