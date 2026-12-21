#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyMusicFlow : public Hermes::Message
{
public:
    MNotifyMusicFlow(int Part)
        : Hermes::Message(_GetKind(), sizeof(MNotifyMusicFlow), 0),
          fPart(Part)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyMusicFlow");
        return k;
    }
    int GetPart() const
    {
        return fPart;
    }
    void SetPart(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyMusicFlow& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyMusicFlow* message = static_cast<const MNotifyMusicFlow*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Part");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPart));
        lua_settable(luaState, -3);
    }
private:
    int fPart;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyMusicFlow) == 20, "PC message layout");
#endif
