#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../Gameplay/GRuntimeInstance.h"
extern "C" {
#include <lua.h>
}

class MNotifyFinished : public Hermes::Message
{
public:
    __declspec(noinline) MNotifyFinished(GCollectionKey Sender)
        : Hermes::Message(_GetKind(), sizeof(MNotifyFinished), 0),
          fSender(Sender)
    {
    }
    ~MNotifyFinished() {}
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyFinished");
        return k;
    }
    GCollectionKey GetSender() const;
    void SetSender(GCollectionKey value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyFinished& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyFinished* message = static_cast<const MNotifyFinished*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Sender");
        {
            GRuntimeInstance* instance = message->fSender;
            if (instance)
            {
                *static_cast<GRuntimeInstance**>(lua_newuserdata(luaState, sizeof(instance))) = instance;
                LuaBindery::AttachMetatable(luaState, "GRuntimeInstance");
            }
            else
                lua_pushnil(luaState);
        }
        lua_settable(luaState, -3);
    }
private:
    GCollectionKey fSender;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyFinished) == 20, "PC message layout");
#endif
