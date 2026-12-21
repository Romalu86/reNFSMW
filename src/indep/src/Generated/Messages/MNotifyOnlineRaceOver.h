#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

// Retail adds one byte to the PS2 message. The constructor writes size20 and
// this flag at+16; the remaining alignment bytes are not initialized.
class MNotifyOnlineRaceOver : public Hermes::Message
{
public:
    __declspec(noinline) explicit MNotifyOnlineRaceOver(bool raceOverFlag)
        : Hermes::Message(_GetKind(), sizeof(MNotifyOnlineRaceOver), 0),
          mRaceOverFlag(raceOverFlag) {}
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyOnlineRaceOver");
        return k;
    }
    static void BuildMessageTable(lua_State* luaState,const Hermes::Message* messageBase)
    {
        const MNotifyOnlineRaceOver* message=static_cast<const MNotifyOnlineRaceOver*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState,"ShowPostRace");
        lua_pushboolean(luaState,message->mRaceOverFlag);
        lua_settable(luaState,-3);
    }
    static void HandleMessage_LuaBinding(const MNotifyOnlineRaceOver& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
private:
    // Descriptive PC-only payload name; the PS2 variant has no payload.
    bool mRaceOverFlag;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyOnlineRaceOver)==20,"PC online race-over message");
#endif
