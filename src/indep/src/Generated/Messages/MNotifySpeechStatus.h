#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
namespace Speech { struct ScheduledSpeechEvent; }
extern "C" {
#include <lua.h>
}

class MNotifySpeechStatus : public Hermes::Message
{
public:
    MNotifySpeechStatus(Speech::ScheduledSpeechEvent* Event)
        : Hermes::Message(_GetKind(), sizeof(MNotifySpeechStatus), 0),
          fEvent(Event)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MNotifySpeechStatus");
        return k;
    }
    Speech::ScheduledSpeechEvent* GetEvent() const;
    void SetEvent(Speech::ScheduledSpeechEvent* value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MNotifySpeechStatus& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MNotifySpeechStatus* message = static_cast<const MNotifySpeechStatus*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "Event");
        if (message->fEvent)
        {
            *static_cast<Speech::ScheduledSpeechEvent**>(lua_newuserdata(luaState, sizeof(Speech::ScheduledSpeechEvent*))) = message->fEvent;
            LuaBindery::AttachMetatable(luaState, "Speech::ScheduledSpeechEvent");
        }
        else
            lua_pushnil(luaState);
        lua_settable(luaState, -3);
    }
private:
    Speech::ScheduledSpeechEvent* fEvent;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MNotifySpeechStatus) == 20, "PC message layout");
#endif


inline Speech::ScheduledSpeechEvent* MNotifySpeechStatus::GetEvent() const
{
    return fEvent;
}
