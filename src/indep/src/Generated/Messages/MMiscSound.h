#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MMiscSound : public Hermes::Message
{
public:
    MMiscSound(int SoundID)
        : Hermes::Message(_GetKind(), sizeof(MMiscSound), 0),
          fSoundID(SoundID)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MMiscSound");
        return k;
    }
    int GetSoundID() const
    {
        return fSoundID;
    }
    void SetSoundID(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MMiscSound& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MMiscSound* message = static_cast<const MMiscSound*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "SoundID");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fSoundID));
        lua_settable(luaState, -3);
    }
private:
    int fSoundID;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MMiscSound) == 20, "PC message layout");
#endif
