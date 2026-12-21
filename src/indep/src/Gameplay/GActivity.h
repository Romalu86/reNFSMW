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
    void PushActivityVars(lua_State* state);
    void ClearActivityVars(lua_State* state);
    GState* GetStateByName(const char* name);
    void EnterState(GState* state);
    void SerializeVars(bool clear);
    static int ChangeStateFromScript(lua_State* state);
private:
    struct SerializedHeader
    {
        unsigned int mStateNameHash;
        unsigned short mFlags;
        unsigned short mTableBytes;
    };
    void HandleLocalMessage(UCrc32 kind);
    int BuildActivityTables(lua_State* state);
    void DeserializeVars();
    void GatherStatesAndHandlers();
    unsigned int StoreHandlers(GState* state, GHandlerVector* handlers);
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

// Original public inline declaration, native005F7847..005F784A.
inline bool GActivity::GetIsRunning() const
{
    return mRunning;
}
