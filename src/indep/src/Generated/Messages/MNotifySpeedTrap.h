#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../Gameplay/GRuntimeInstance.h"
#include "../../../libs/support/utility/UCollections.h"
struct HSIMABLE__;
class ISimable;
extern "C" {
#include <lua.h>
}

class MNotifySpeedTrap : public Hermes::Message
{
public:
    __declspec(noinline) MNotifySpeedTrap(GCollectionKey TrapActivity, HSIMABLE__* Racer, float SpeedKmh)
        : Hermes::Message(_GetKind(), sizeof(MNotifySpeedTrap), 0),
          fTrapActivity(TrapActivity),
          fRacer(Racer),
          fSpeedKmh(SpeedKmh)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifySpeedTrap");
        return k;
    }
    GCollectionKey GetTrapActivity() const;
    void SetTrapActivity(GCollectionKey value);
    HSIMABLE__* GetRacer() const;
    void SetRacer(HSIMABLE__* value);
    float GetSpeedKmh() const;
    void SetSpeedKmh(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifySpeedTrap& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifySpeedTrap* message = static_cast<const MNotifySpeedTrap*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "TrapActivity");
        {
            GRuntimeInstance* instance = message->fTrapActivity;
            if (instance)
            {
                *static_cast<GRuntimeInstance**>(lua_newuserdata(luaState, sizeof(instance))) = instance;
                LuaBindery::AttachMetatable(luaState, "GRuntimeInstance");
            }
            else
                lua_pushnil(luaState);
        }
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Racer");
        if (UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(message->fRacer))
        {
            *static_cast<HSIMABLE__**>(lua_newuserdata(luaState, sizeof(message->fRacer))) = message->fRacer;
            LuaBindery::AttachMetatable(luaState, "ISimable");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "SpeedKmh");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fSpeedKmh));
        lua_settable(luaState, -3);
    }
private:
    GCollectionKey fTrapActivity;
    HSIMABLE__* fRacer;
    float fSpeedKmh;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifySpeedTrap) == 28, "PC message layout");
#endif
