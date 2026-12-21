#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaPostOffice.h"

// PC-only message identified by the native kind string at 008A77D0.
// C++ spelling and this purpose-based header owner remain provisional.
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
    static void BuildMessageTable(lua_State* luaState, const Hermes::Message*)
    {
        lua_newtable(luaState);
    }
};

static_assert(sizeof(MNotifyCellCallStarted) == 16, "PC cell-call-started message extent");
