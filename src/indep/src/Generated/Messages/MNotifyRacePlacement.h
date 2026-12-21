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

class MNotifyRacePlacement : public Hermes::Message
{
public:
    __declspec(noinline) MNotifyRacePlacement(GCollectionKey Activity, HSIMABLE__* Racer, int Placing)
        : Hermes::Message(_GetKind(), sizeof(MNotifyRacePlacement), 0),
          fActivity(Activity),
          fRacer(Racer),
          fPlacing(Placing)
    {
    }
    ~MNotifyRacePlacement() {}
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyRacePlacement");
        return k;
    }
    GCollectionKey GetActivity() const;
    void SetActivity(GCollectionKey value);
    HSIMABLE__* GetRacer() const;
    void SetRacer(HSIMABLE__* value);
    int GetPlacing() const;
    void SetPlacing(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyRacePlacement& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyRacePlacement* message = static_cast<const MNotifyRacePlacement*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Activity");
        {
            GRuntimeInstance* instance = message->fActivity;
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
        lua_pushstring(luaState, "Placing");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPlacing));
        lua_settable(luaState, -3);
    }
private:
    GCollectionKey fActivity;
    HSIMABLE__* fRacer;
    int fPlacing;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyRacePlacement) == 28, "PC message layout");
#endif
