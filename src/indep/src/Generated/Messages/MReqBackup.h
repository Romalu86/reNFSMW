#pragma once
#include "../../misc/Hermes.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaPostOffice.h"
extern "C" {
#include <lua.h>
}

class MReqBackup : public Hermes::Message
{
public:
    MReqBackup(int BackupType)
        : Hermes::Message(_GetKind(), sizeof(MReqBackup), 0),
          fBackupType(BackupType)
    {
    }
    static unsigned int _GetSize();
    static UCrc32 _GetKind()
    {
        static UCrc32 k("MReqBackup");
        return k;
    }
    int GetBackupType() const;
    void SetBackupType(int value);
    static int PostMessage_LuaBinding(lua_State* luaState);
    static void BindToLua(lua_State* luaState);
    static void HandleMessage_LuaBinding(const MReqBackup& message)
    {
        LuaMessageDeliveryInfo info(_GetKind(), &message, BuildMessageTable);
        LuaPostOffice::Get().RouteMessage(&info);
    }
    static void BuildMessageTable(lua_State* luaState,
                                  const Hermes::Message* messageBase)
    {
        const MReqBackup* message = static_cast<const MReqBackup*>(messageBase);
        lua_newtable(luaState);
        lua_pushstring(luaState, "BackupType");
        lua_pushnumber(luaState, static_cast<lua_Number>(message->fBackupType));
        lua_settable(luaState, -3);
    }
private:
    int fBackupType;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(MReqBackup) == 20, "PC message layout");
#endif


inline int MReqBackup::GetBackupType() const
{
    return fBackupType;
}
