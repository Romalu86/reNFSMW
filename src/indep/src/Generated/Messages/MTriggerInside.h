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

class MTriggerInside : public Hermes::Message
{
public:
    MTriggerInside(GCollectionKey Sender, HSIMABLE__* Element)
        : Hermes::Message(_GetKind(), sizeof(MTriggerInside), 0),
          fSender(Sender),
          fElement(Element)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MTriggerInside");
        return k;
    }
    GCollectionKey GetSender() const;
    void SetSender(GCollectionKey value);
    HSIMABLE__* GetElement() const;
    void SetElement(HSIMABLE__* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MTriggerInside& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MTriggerInside* message = static_cast<const MTriggerInside*>(messageBase);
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
        lua_pushstring(luaState, "Element");
        if (UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(message->fElement))
        {
            *static_cast<HSIMABLE__**>(lua_newuserdata(luaState, sizeof(message->fElement))) = message->fElement;
            LuaBindery::AttachMetatable(luaState, "ISimable");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
    }
private:
    GCollectionKey fSender;
    HSIMABLE__* fElement;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MTriggerInside) == 24, "PC message layout");
#endif
