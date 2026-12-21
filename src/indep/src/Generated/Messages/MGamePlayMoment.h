#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../../libs/support/utility/UMath.h"
extern "C" {
#include <lua.h>
}

class MGamePlayMoment : public Hermes::Message
{
public:
    MGamePlayMoment(UMath::Vector4 Position, UMath::Vector4 Vector, UMath::Vector4 Velocity, unsigned int hSimable, unsigned int AttribKey)
        : Hermes::Message(_GetKind(), sizeof(MGamePlayMoment), 0),
          fPosition(Position),
          fVector(Vector),
          fVelocity(Velocity),
          fhSimable(hSimable),
          fAttribKey(AttribKey)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MGamePlayMoment");
        return k;
    }
    UMath::Vector4 GetPosition() const;
    void SetPosition(UMath::Vector4 value);
    UMath::Vector4 GetVector() const;
    void SetVector(UMath::Vector4 value);
    UMath::Vector4 GetVelocity() const;
    void SetVelocity(UMath::Vector4 value);
    unsigned int GethSimable() const;
    void SethSimable(unsigned int value);
    unsigned int GetAttribKey() const;
    void SetAttribKey(unsigned int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MGamePlayMoment& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MGamePlayMoment* message = static_cast<const MGamePlayMoment*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Position");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Vector");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "Velocity");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "hSimable");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fhSimable));
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "AttribKey");
        lua_pushnil(luaState);
        lua_settable(luaState, -3);
    }
private:
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
    unsigned int fAttribKey;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MGamePlayMoment) == 72, "PC message layout");
#endif

// R24 native inline fragment and raw own header definition scope.
inline UMath::Vector4 MGamePlayMoment::GetPosition() const
{
    return fPosition;
}

// R24 native inline fragment and raw own header definition scope.
inline unsigned int MGamePlayMoment::GetAttribKey() const
{
    return fAttribKey;
}

// R24 native inline fragment and raw own header definition scope.
inline unsigned int MGamePlayMoment::GethSimable() const
{
    return fhSimable;
}
