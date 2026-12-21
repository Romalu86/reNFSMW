#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MNotifyMilestoneProgress : public Hermes::Message
{
public:
    MNotifyMilestoneProgress(const char* MilestoneName, float ValueReached)
        : Hermes::Message(_GetKind(), sizeof(MNotifyMilestoneProgress), 0),
          fMilestoneName(MilestoneName),
          fValueReached(ValueReached)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifyMilestoneProgress");
        return k;
    }
    const char* GetMilestoneName() const;
    void SetMilestoneName(const char* value);
    float GetValueReached() const;
    void SetValueReached(float value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifyMilestoneProgress& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifyMilestoneProgress* message = static_cast<const MNotifyMilestoneProgress*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "MilestoneName");
        lua_pushstring(luaState, message->fMilestoneName);
        lua_settable(luaState, -3);
        lua_pushstring(luaState, "ValueReached");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fValueReached));
        lua_settable(luaState, -3);
    }
private:
    const char* fMilestoneName;
    float fValueReached;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifyMilestoneProgress) == 24, "PC message layout");
#endif
