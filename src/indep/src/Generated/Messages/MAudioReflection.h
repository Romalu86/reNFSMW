#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MAudioReflection : public Hermes::Message
{
public:
    MAudioReflection(int PlayerNum, float Dist, bool Covered)
        : Hermes::Message(_GetKind(), sizeof(MAudioReflection), 0),
          fPlayerNum(PlayerNum),
          fDist(Dist),
          fCovered(Covered)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MAudioReflection");
        return k;
    }
    int GetPlayerNum() const
    {
        return fPlayerNum;
    }
    void SetPlayerNum(int value);
    float GetDist() const;
    void SetDist(float value);
    bool GetCovered() const;
    void SetCovered(bool value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MAudioReflection& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MAudioReflection* message = static_cast<const MAudioReflection*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "PlayerNum");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPlayerNum));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Dist");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fDist));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Covered");
        lua_pushboolean(luaState, message->fCovered);
        lua_settable(luaState, -3);
    }
private:
    int fPlayerNum;
    float fDist;
    bool fCovered;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MAudioReflection) == 28, "PC message layout");
#endif
