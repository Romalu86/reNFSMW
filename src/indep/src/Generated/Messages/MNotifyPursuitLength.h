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

class MNotifyPursuitLength : public Hermes::Message
{
public:
    MNotifyPursuitLength(HSIMABLE__* Perpetrator, float PursuitLength)
        : Hermes::Message(_GetKind(), sizeof(MNotifyPursuitLength), 0),
          fPerpetrator(Perpetrator),
          fPursuitLength(PursuitLength)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyPursuitLength");
        return k;
    }
    HSIMABLE__* GetPerpetrator() const;
    void SetPerpetrator(HSIMABLE__* value);
    float GetPursuitLength() const;
    void SetPursuitLength(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyPursuitLength& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyPursuitLength* message = static_cast<const MNotifyPursuitLength*>(messageBase);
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
        lua_pushstring(luaState, "PursuitLength");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPursuitLength));
        lua_settable(luaState, -3);
    }
private:
    HSIMABLE__* fPerpetrator;
    float fPursuitLength;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyPursuitLength) == 24, "PC message layout");
#endif
