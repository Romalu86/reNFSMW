#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../../libs/support/utility/UCollections.h"
struct HSIMABLE__;
class ISimable;
extern "C" {
#include <lua.h>
}

class MNotifyEngineBlown : public Hermes::Message
{
public:
    MNotifyEngineBlown(HSIMABLE__* Racer)
        : Hermes::Message(_GetKind(), sizeof(MNotifyEngineBlown), 0),
          fRacer(Racer)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyEngineBlown");
        return k;
    }
    HSIMABLE__* GetRacer() const;
    void SetRacer(HSIMABLE__* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyEngineBlown& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyEngineBlown* message = static_cast<const MNotifyEngineBlown*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Racer");
        if (UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(message->fRacer))
        {
            *static_cast<HSIMABLE__**>(lua_newuserdata(luaState, sizeof(message->fRacer))) = message->fRacer;
            LuaBindery::AttachMetatable(luaState, "ISimable");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
    }
private:
    HSIMABLE__* fRacer;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyEngineBlown) == 20, "PC message layout");
#endif
