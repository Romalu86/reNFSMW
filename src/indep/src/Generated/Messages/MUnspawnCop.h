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

class MUnspawnCop : public Hermes::Message
{
public:
    MUnspawnCop(HSIMABLE__* CopHandle, int Param)
        : Hermes::Message(_GetKind(), sizeof(MUnspawnCop), 0),
          fCopHandle(CopHandle),
          fParam(Param)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MUnspawnCop");
        return k;
    }
    HSIMABLE__* GetCopHandle() const
    {
        return fCopHandle;
    }
    void SetCopHandle(HSIMABLE__* value);
    int GetParam() const
    {
        return fParam;
    }
    void SetParam(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MUnspawnCop& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MUnspawnCop* message = static_cast<const MUnspawnCop*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "CopHandle");
        if (UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(message->fCopHandle))
        {
            *static_cast<HSIMABLE__**>(lua_newuserdata(luaState, sizeof(message->fCopHandle))) = message->fCopHandle;
            LuaBindery::AttachMetatable(luaState, "ISimable");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Param");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fParam));
        lua_settable(luaState, -3);
    }
private:
    HSIMABLE__* fCopHandle;
    int fParam;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MUnspawnCop) == 24, "PC message layout");
#endif
