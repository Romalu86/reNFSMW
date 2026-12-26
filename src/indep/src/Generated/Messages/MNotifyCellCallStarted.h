#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaPostOffice.h"

class MNotifyCellCallStarted : public Hermes::Message
{
public:
    MNotifyCellCallStarted()
        : Hermes::Message(_GetKind(), sizeof(MNotifyCellCallStarted), 0)
    {
    }
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyCellCallStarted");
        return k;
    }
    static void HandleMessage_LuaBinding(const MNotifyCellCallStarted& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState, const Hermes::Message* messageBase)
    {
        lua_newtable(luaState);
    }
};
