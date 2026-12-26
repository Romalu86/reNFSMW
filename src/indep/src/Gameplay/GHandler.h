#pragma once
#include "GRuntimeInstance.h"

struct lua_State;
class LuaMessageDeliveryInfo;

class GHandler : public GRuntimeInstance
{
public:
    GHandler(const unsigned int& collection);
    virtual ~GHandler();
    virtual GameplayObjType GetType() const { return kGameplayObjType_Handler; }
    void Attach(lua_State* luaState);
    void Detach(lua_State* luaState);
    void NotifyBytecodeFlushed();
    bool MessagePassesFilters(LuaMessageDeliveryInfo* deliveryInfo);
    void HandleMessage(LuaMessageDeliveryInfo* deliveryInfo);
private:
    void ExecuteScriptedHandler(LuaMessageDeliveryInfo* deliveryInfo);
    bool mAttached;
};

inline void GHandler::HandleMessage(LuaMessageDeliveryInfo* deliveryInfo)
{
    ExecuteScriptedHandler(deliveryInfo);
}
