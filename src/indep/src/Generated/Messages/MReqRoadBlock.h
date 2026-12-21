#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MReqRoadBlock : public Hermes::Message
{
public:
    MReqRoadBlock(int Data)
        : Hermes::Message(_GetKind(), sizeof(MReqRoadBlock), 0),
          fData(Data)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MReqRoadBlock");
        return k;
    }
    int GetData() const;
    void SetData(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MReqRoadBlock& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MReqRoadBlock* message = static_cast<const MReqRoadBlock*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Data");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fData));
        lua_settable(luaState, -3);
    }
private:
    int fData;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MReqRoadBlock) == 20, "PC message layout");
#endif


inline int MReqRoadBlock::GetData() const
{
    return fData;
}
