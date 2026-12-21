#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyRaceTime : public Hermes::Message
{
public:
    MNotifyRaceTime(float TimeElapsed, bool TimeIsLimited, float TimeRemaining)
        : Hermes::Message(_GetKind(), sizeof(MNotifyRaceTime), 0),
          fTimeElapsed(TimeElapsed),
          fTimeIsLimited(TimeIsLimited),
          fTimeRemaining(TimeRemaining)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyRaceTime");
        return k;
    }
    float GetTimeElapsed() const;
    void SetTimeElapsed(float value);
    bool GetTimeIsLimited() const;
    void SetTimeIsLimited(bool value);
    float GetTimeRemaining() const;
    void SetTimeRemaining(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyRaceTime& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyRaceTime* message = static_cast<const MNotifyRaceTime*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "TimeElapsed");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fTimeElapsed));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "TimeIsLimited");
        lua_pushboolean(luaState, message->fTimeIsLimited);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "TimeRemaining");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fTimeRemaining));
        lua_settable(luaState, -3);
    }
private:
    float fTimeElapsed;
    bool fTimeIsLimited;
    float fTimeRemaining;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyRaceTime) == 28, "PC message layout");
#endif
