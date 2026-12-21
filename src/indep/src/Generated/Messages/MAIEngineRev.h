#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
class EAX_CarState;
extern "C" {
#include <lua.h>
}

class MAIEngineRev : public Hermes::Message
{
public:
#if defined(LUA_GAME_MESSAGE_CTOR)
    LUA_GAME_MESSAGE_CTOR
#endif
    MAIEngineRev(unsigned int hSimable, unsigned int CarID, EAX_CarState* CarState, unsigned int PatterToPlay)
        : Hermes::Message(_GetKind(), sizeof(MAIEngineRev), 0),
          fhSimable(hSimable),
          fCarID(CarID),
          fCarState(CarState),
          fPatterToPlay(PatterToPlay)
    {
    }
    ~MAIEngineRev() {}
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MAIEngineRev");
        return k;
    }
    unsigned int GethSimable() const;
    void SethSimable(unsigned int value);
    unsigned int GetCarID() const;
    void SetCarID(unsigned int value);
    EAX_CarState* GetCarState() const;
    void SetCarState(EAX_CarState* value);
    unsigned int GetPatterToPlay() const;
    void SetPatterToPlay(unsigned int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MAIEngineRev& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MAIEngineRev* message = static_cast<const MAIEngineRev*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "hSimable");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fhSimable));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "CarID");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fCarID));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "CarState");
        if (message->fCarState)
        {
            *static_cast<EAX_CarState**>(lua_newuserdata(luaState, sizeof(EAX_CarState*))) = message->fCarState;
            LuaBindery::AttachMetatable(luaState, "EAX_CarState");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "PatterToPlay");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fPatterToPlay));
        lua_settable(luaState, -3);
    }
private:
    unsigned int fhSimable;
    unsigned int fCarID;
    EAX_CarState* fCarState;
    unsigned int fPatterToPlay;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MAIEngineRev) == 32, "PC message layout");
#endif
