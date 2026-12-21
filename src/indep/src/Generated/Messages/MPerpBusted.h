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

class MPerpBusted : public Hermes::Message
{
public:
    MPerpBusted(HSIMABLE__* Perpetrator)
        : Hermes::Message(_GetKind(), sizeof(MPerpBusted), 0),
          fPerpetrator(Perpetrator)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MPerpBusted");
        return k;
    }
    HSIMABLE__* GetPerpetrator() const;
    void SetPerpetrator(HSIMABLE__* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MPerpBusted& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MPerpBusted* message = static_cast<const MPerpBusted*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Perpetrator");
        if (UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(message->fPerpetrator))
        {
            *static_cast<HSIMABLE__**>(lua_newuserdata(luaState, sizeof(message->fPerpetrator))) = message->fPerpetrator;
            LuaBindery::AttachMetatable(luaState, "ISimable");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
    }
private:
    HSIMABLE__* fPerpetrator;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MPerpBusted) == 20, "PC message layout");
#endif
