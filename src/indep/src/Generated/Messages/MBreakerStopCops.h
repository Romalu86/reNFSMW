#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../../libs/support/utility/UMath.h"
extern "C" {
#include <lua.h>
}

class MBreakerStopCops : public Hermes::Message
{
public:
    MBreakerStopCops(UMath::Vector3 InitialPos, float Duration, float Radius)
        : Hermes::Message(_GetKind(), sizeof(MBreakerStopCops), 0),
          fInitialPos(InitialPos),
          fDuration(Duration),
          fRadius(Radius)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MBreakerStopCops");
        return k;
    }
    UMath::Vector3 GetInitialPos() const
    {
        return fInitialPos;
    }
    void SetInitialPos(UMath::Vector3 value);
    float GetDuration() const
    {
        return fDuration;
    }
    void SetDuration(float value);
    float GetRadius() const
    {
        return fRadius;
    }
    void SetRadius(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MBreakerStopCops& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MBreakerStopCops* message = static_cast<const MBreakerStopCops*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "InitialPos");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Duration");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fDuration));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Radius");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fRadius));
        lua_settable(luaState, -3);
    }
private:
    UMath::Vector3 fInitialPos;
    float fDuration;
    float fRadius;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MBreakerStopCops) == 36, "PC message layout");
#endif
