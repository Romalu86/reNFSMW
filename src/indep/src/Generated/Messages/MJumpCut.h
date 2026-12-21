#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MJumpCut : public Hermes::Message
{
public:
    MJumpCut(unsigned int AnchorWorldID)
        : Hermes::Message(_GetKind(), sizeof(MJumpCut), 0),
          fAnchorWorldID(AnchorWorldID)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MJumpCut");
        return k;
    }
    unsigned int GetAnchorWorldID() const;
    void SetAnchorWorldID(unsigned int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MJumpCut& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MJumpCut* message = static_cast<const MJumpCut*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "AnchorWorldID");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fAnchorWorldID));
        lua_settable(luaState, -3);
    }
private:
    unsigned int fAnchorWorldID;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MJumpCut) == 20, "PC message layout");
#endif

inline unsigned int MJumpCut::GetAnchorWorldID() const
{
    return fAnchorWorldID;
}
