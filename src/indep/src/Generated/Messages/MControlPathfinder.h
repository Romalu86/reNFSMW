#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MControlPathfinder : public Hermes::Message
{
public:
    MControlPathfinder(bool Licenced, unsigned int PathEvent, unsigned int PathControl, unsigned int PartID)
        : Hermes::Message(_GetKind(), sizeof(MControlPathfinder), 0),
          fLicenced(Licenced),
          fPathEvent(PathEvent),
          fPathControl(PathControl),
          fPartID(PartID)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MControlPathfinder");
        return k;
    }
    bool GetLicenced() const;
    void SetLicenced(bool value);
    unsigned int GetPathEvent() const
    {
        return fPathEvent;
    }
    void SetPathEvent(unsigned int value);
    unsigned int GetPathControl() const
    {
        return fPathControl;
    }
    void SetPathControl(unsigned int value);
    unsigned int GetPartID() const
    {
        return fPartID;
    }
    void SetPartID(unsigned int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MControlPathfinder& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MControlPathfinder* message = static_cast<const MControlPathfinder*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Licenced");
        lua_pushboolean(luaState, message->fLicenced);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "PathEvent");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPathEvent));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "PathControl");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPathControl));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "PartID");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPartID));
        lua_settable(luaState, -3);
    }
private:
    bool fLicenced;
    unsigned int fPathEvent;
    unsigned int fPathControl;
    unsigned int fPartID;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MControlPathfinder) == 32, "PC message layout");
#endif
