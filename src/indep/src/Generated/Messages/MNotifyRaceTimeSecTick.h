#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyRaceTimeSecTick : public Hermes::Message
{
public:
    MNotifyRaceTimeSecTick(float TimeElapsed)
        : Hermes::Message(_GetKind(), sizeof(MNotifyRaceTimeSecTick), 0),
          fTimeElapsed(TimeElapsed)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyRaceTimeSecTick");
        return k;
    }
    float GetTimeElapsed() const;
    void SetTimeElapsed(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyRaceTimeSecTick& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyRaceTimeSecTick* message = static_cast<const MNotifyRaceTimeSecTick*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "TimeElapsed");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fTimeElapsed));
        lua_settable(luaState, -3);
    }
private:
    float fTimeElapsed;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyRaceTimeSecTick) == 20, "PC message layout");
#endif
