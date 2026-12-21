#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MSetTrafficSpeed : public Hermes::Message
{
public:
#if defined(LUA_GAME_MESSAGE_CTOR)
    LUA_GAME_MESSAGE_CTOR
#endif
    MSetTrafficSpeed(float SpeedDefault, float SpeedHighway, unsigned int FixSpeed)
        : Hermes::Message(_GetKind(), sizeof(MSetTrafficSpeed), 0),
          fSpeedDefault(SpeedDefault),
          fSpeedHighway(SpeedHighway),
          fFixSpeed(FixSpeed)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MSetTrafficSpeed");
        return k;
    }
    float GetSpeedDefault() const;
    void SetSpeedDefault(float value);
    float GetSpeedHighway() const;
    void SetSpeedHighway(float value);
    unsigned int GetFixSpeed() const;
    void SetFixSpeed(unsigned int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MSetTrafficSpeed& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MSetTrafficSpeed* message = static_cast<const MSetTrafficSpeed*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "SpeedDefault");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fSpeedDefault));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "SpeedHighway");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fSpeedHighway));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "FixSpeed");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fFixSpeed));
        lua_settable(luaState, -3);
    }
private:
    float fSpeedDefault;
    float fSpeedHighway;
    unsigned int fFixSpeed;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MSetTrafficSpeed) == 28, "PC message layout");
#endif

inline float MSetTrafficSpeed::GetSpeedDefault() const { return fSpeedDefault; }
inline float MSetTrafficSpeed::GetSpeedHighway() const { return fSpeedHighway; }
inline unsigned int MSetTrafficSpeed::GetFixSpeed() const { return fFixSpeed; }
