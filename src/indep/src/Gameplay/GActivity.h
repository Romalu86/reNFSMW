#pragma once
#include "GRuntimeInstance.h"
#include "../../libs/support/utility/UStandard.h"
class LuaMessageDeliveryInfo;
class UCrc32;
struct lua_State;
class GState;
class GHandler;
struct _type_ID_GHandlerVector;
struct _type_ID_StateToVectors;
typedef UTL::Std::vector<GHandler*, _type_ID_GHandlerVector> GHandlerVector;
typedef UTL::Std::map<GState*, GHandlerVector, _type_ID_StateToVectors> StateToHandlers;

class GActivity : public GRuntimeInstance
{
public:
    GActivity(const unsigned int& collection);
    GActivity(const Attrib::Instance* instance);
    virtual ~GActivity();
    virtual GameplayObjType GetType() const { return kGameplayObjType_Activity; }
    bool GetIsRunning() const;
    void Run();
    void Suspend();
    void Reset();
    void HandleMessage(LuaMessageDeliveryInfo* deliveryInfo);
    void PushActivityVars(lua_State* luaState);
    void ClearActivityVars(lua_State* luaState);
    GState* GetStateByName(const char* name);
    void EnterState(GState* newState);
    void SerializeVars(bool abandonLuaTable);
    static int ChangeStateFromScript(lua_State* luaState);
private:
    struct SerializedHeader
    {
        unsigned int mStateNameHash;
        unsigned short mFlags;
        unsigned short mTableBytes;
    };
    void HandleLocalMessage(UCrc32 kind);
    int BuildActivityTables(lua_State* luaState);
    void DeserializeVars();
    void GatherStatesAndHandlers();
    unsigned int StoreHandlers(GState* state, GHandlerVector* handlerVec);
    bool CollectionIsStateForActivity(GState* state);
    bool CollectionIsHandlerForState(GState* state, GHandler* handler);
    void EnterStateByName(const char* name);
    void RegisterMessageHandlers(GState* state);
    void UnregisterMessageHandlers();
    void ActivateReferencedTriggers(bool activate, GRuntimeInstance* instance);
    GState* mCurrentState;
    GState* mRegisteredHandlersState;
    StateToHandlers mStateHandlers;
    bool mRunning;
    bool mVarsInLuaVM;
};

inline bool GActivity::GetIsRunning() const
{
    return mRunning;
}
