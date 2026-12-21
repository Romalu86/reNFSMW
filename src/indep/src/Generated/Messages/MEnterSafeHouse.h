#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MEnterSafeHouse : public Hermes::Message
{
public:
    MEnterSafeHouse(const char* ZoneType)
        : Hermes::Message(_GetKind(), sizeof(MEnterSafeHouse), 0),
          fZoneType(ZoneType)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MEnterSafeHouse");
        return k;
    }
    const char* GetZoneType() const;
    void SetZoneType(const char* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MEnterSafeHouse& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MEnterSafeHouse* message = static_cast<const MEnterSafeHouse*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "ZoneType");
        lua_pushstring(luaState, message->fZoneType);
        lua_settable(luaState, -3);
    }
private:
    const char* fZoneType;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MEnterSafeHouse) == 20, "PC message layout");
#endif
