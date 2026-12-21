#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifySimTick : public Hermes::Message
{
public:
    MNotifySimTick(float SimTime, float TimeStep)
        : Hermes::Message(_GetKind(), sizeof(MNotifySimTick), 0),
          fSimTime(SimTime),
          fTimeStep(TimeStep)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifySimTick");
        return k;
    }
    float GetSimTime() const;
    void SetSimTime(float value);
    float GetTimeStep() const;
    void SetTimeStep(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifySimTick& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifySimTick* message = static_cast<const MNotifySimTick*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "SimTime");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fSimTime));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "TimeStep");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fTimeStep));
        lua_settable(luaState, -3);
    }
private:
    float fSimTime;
    float fTimeStep;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifySimTick) == 24, "PC message layout");
#endif
