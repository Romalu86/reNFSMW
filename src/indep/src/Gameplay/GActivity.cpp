#include "../Identifiers/Attributes.hpp"
#define UTL_COM_OUT_OF_LINE_DESTRUCTOR
#include "GActivity.h"
#include "../Lua/LuaPostOffice.h"
#include "../Lua/LuaBindery.h"
#include "GHandler.h"
#include "GState.h"
#include "GManager.h"
#include "GTrigger.h"
#include "../Main/Event.h"
#include "../Generated/Messages/MStateEnter.h"
#include "../Generated/Messages/MStateExit.h"
#include "../../bware/inc/bware.hpp"
#include "../../libs/support/miscellaneous/stringhash.h"

class EChangeState : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        unsigned int fActivityKey;
        unsigned int fStateKey;
    };
    EChangeState(unsigned int pActivityKey, unsigned int pStateKey);
    virtual ~EChangeState();
    virtual const char* GetEventName() const;
private:
    unsigned int fActivityKey;
    unsigned int fStateKey;
};

void GActivity::ActivateReferencedTriggers(bool activate, GRuntimeInstance* instance)
{
    for (unsigned int index = 0; index < instance->GetConnectionCount(); ++index)
    {
        GRuntimeInstance* connected = instance->GetConnectionAt(index);
        GTrigger* trigger = GRuntimeInstance::FindObject<GTrigger>(connected->GetCollection());
        if (trigger)
        {
            if (activate)
                trigger->AddActivationReference();
            else
                trigger->RemoveActivationReference();
        }
    }
    for (unsigned int index = 0; index < instance->Num_Children(); ++index)
    {
        GRuntimeInstance* child = instance->Children(index);
        if (child)
            ActivateReferencedTriggers(activate, child);
    }
}

void GActivity::Run()
{
    if (!mRunning)
    {
        if (mStateHandlers.empty())
            GatherStatesAndHandlers();
        mRunning = true;
        ActivateReferencedTriggers(true, this);
        if (!mCurrentState)
        {
            GState* state = GetStateByName("initial");
            new EChangeState(GetCollection(), state->GetCollection());
        }
        else
            RegisterMessageHandlers(mCurrentState);
    }
}

void GActivity::Suspend()
{
    if (mRunning)
    {
        mRunning = false;
        ActivateReferencedTriggers(false, this);
        UnregisterMessageHandlers();
        mStateHandlers.clear();
    }
}

void GActivity::Reset()
{
    Suspend();
    ClearActivityVars(LuaRuntime::Get().GetState());
    GManager::Get().ClearObjectStateBlock(GetCollection());
    mCurrentState = 0;
}

GState* GActivity::GetStateByName(const char* name)
{
    for (StateToHandlers::iterator state = mStateHandlers.begin();
         state != mStateHandlers.end(); ++state)
    {
        GState* current = state->first;
        const char* const* stateName = static_cast<const char* const*>(
            current->GetAttributePointer(ATTR_KEY_NAME, 0));
        if (!stateName)
            stateName = static_cast<const char* const*>(Attrib::DefaultDataArea(4));
        if (bStrCmp(*stateName, name) == 0)
            return current;
    }
    return 0;
}

void GActivity::RegisterMessageHandlers(GState* state)
{
    if (mRegisteredHandlersState != state)
    {
        if (mRegisteredHandlersState)
            UnregisterMessageHandlers();
        GHandlerVector& handlers = mStateHandlers.find(state)->second;
        for (GHandlerVector::iterator handler = handlers.begin();
             handler != handlers.end(); ++handler)
            LuaPostOffice::Get().RegisterHandler((*handler)->message_id(), this);
        mRegisteredHandlersState = state;
    }
}

void GActivity::UnregisterMessageHandlers()
{
    if (mRegisteredHandlersState)
    {
        GHandlerVector& handlers = mStateHandlers.find(mRegisteredHandlersState)->second;
        for (GHandlerVector::iterator handler = handlers.begin();
             handler != handlers.end(); ++handler)
            LuaPostOffice::Get().UnregisterHandler((*handler)->message_id(), this);
        mRegisteredHandlersState = 0;
    }
}

int GActivity::ChangeStateFromScript(lua_State* luaState)
{
    GActivity* activity = static_cast<GActivity*>(lua_touserdata(luaState, lua_upvalueindex(1)));
    GState* target = activity->GetStateByName(lua_tostring(luaState, 1));
    new EChangeState(activity->GetCollection(), target->GetCollection());
    return 0;
}

void GActivity::HandleLocalMessage(UCrc32 kind)
{
    LuaMessageDeliveryInfo deliveryInfo(kind, 0, 0);
    deliveryInfo.SetLuaState(LuaRuntime::Get().GetState());
    HandleMessage(&deliveryInfo);
}

void GActivity::PushActivityVars(lua_State* luaState)
{
    if (!mVarsInLuaVM)
        DeserializeVars();
    const char* name = CollectionName();
    lua_pushstring(luaState, name);
    lua_gettable(luaState, LUA_REGISTRYINDEX);
    if (lua_isnil(luaState, -1))
    {
        lua_pop(luaState, 1);
        lua_newtable(luaState);
        lua_pushstring(luaState, name);
        lua_pushvalue(luaState, -2);
        lua_settable(luaState, LUA_REGISTRYINDEX);
    }
    mVarsInLuaVM = true;
}

void GActivity::ClearActivityVars(lua_State* luaState)
{
    lua_pushstring(luaState, CollectionName());
    lua_pushnil(luaState);
    lua_settable(luaState, LUA_REGISTRYINDEX);
    mVarsInLuaVM = false;
}

int GActivity::BuildActivityTables(lua_State* luaState)
{
    int top = lua_gettop(luaState);
    GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(
        lua_newuserdata(luaState, sizeof(GRuntimeInstance*)));
    *storage = this;
    LuaBindery::AttachMetatable(luaState, "GRuntimeInstance");
    PushActivityVars(luaState);
    lua_pushstring(luaState, "ChangeState");
    lua_pushlightuserdata(luaState, this);
    lua_pushcclosure(luaState, ChangeStateFromScript, 1);
    lua_settable(luaState, LUA_GLOBALSINDEX);
    return top;
}

void GActivity::HandleMessage(LuaMessageDeliveryInfo* deliveryInfo)
{
    lua_State* luaState = deliveryInfo->GetLuaState();
    int top = 0;
    bool tablesBuilt = false;
    GHandlerVector& handlers = mStateHandlers.find(mCurrentState)->second;
    for (GHandlerVector::iterator handler = handlers.begin();
         handler != handlers.end(); ++handler)
    {
        if ((*handler)->message_id() == deliveryInfo->GetMessageKind())
        {
            deliveryInfo->SetActivityContext(this);
            deliveryInfo->SetHandlerContext(*handler);
            if ((*handler)->MessagePassesFilters(deliveryInfo))
            {
                deliveryInfo->BuildMessageTable();
                if (!tablesBuilt)
                {
                    top = BuildActivityTables(luaState);
                    tablesBuilt = true;
                }
                (*handler)->HandleMessage(deliveryInfo);
            }
        }
    }
    if (tablesBuilt)
        lua_settop(luaState, top);
}

void GActivity::SerializeVars(bool abandonLuaTable)
{
    if (!mVarsInLuaVM)
        return;
    const char* stateName = mCurrentState ? mCurrentState->Name() : "";
    unsigned int stateNameLength = static_cast<unsigned int>(bStrLen(stateName));
    bool terminal = mCurrentState && mCurrentState->IsTerminalState();
    SerializedHeader header;
    header.mStateNameHash = stateNameLength ? stringhash32(stateName) : 0;
    header.mFlags = 0;
    header.mTableBytes = 0;
    if (mRunning)
        header.mFlags |= 1;
    if (terminal)
        header.mFlags |= 2;
    lua_State* luaState = LuaRuntime::Get().GetState();
    int top = lua_gettop(luaState);
    if (!terminal)
    {
        lua_pushstring(luaState, CollectionName());
        lua_gettable(luaState, LUA_REGISTRYINDEX);
        if (lua_istable(luaState, -1))
            header.mTableBytes = static_cast<unsigned short>(
                LuaRuntime::SerializeTable(luaState, 0, !Persistent()));
    }
    SerializedHeader* block = static_cast<SerializedHeader*>(
        GManager::Get().AllocObjectStateBlock(GetCollection(),
            sizeof(SerializedHeader) + header.mTableBytes, Persistent()));
    if (block)
    {
        *block = header;
        if (header.mTableBytes > 0)
            LuaRuntime::SerializeTable(luaState, reinterpret_cast<unsigned char*>(block + 1),
                                       !Persistent());
    }
    lua_settop(luaState, top);
    if (abandonLuaTable)
        ClearActivityVars(luaState);
}

void GActivity::DeserializeVars()
{
    const SerializedHeader* block = static_cast<const SerializedHeader*>(
        GManager::Get().GetObjectStateBlock(GetCollection()));
    if (!block)
        return;
    bool gathered = mStateHandlers.empty();
    if (gathered)
        GatherStatesAndHandlers();
    SerializedHeader header = *block;
    if (header.mStateNameHash)
    {
        for (StateToHandlers::iterator state = mStateHandlers.begin();
             state != mStateHandlers.end(); ++state)
        {
            if (stringhash32(state->first->Name()) == header.mStateNameHash)
            {
                state->first->Name();
                mCurrentState = state->first;
                break;
            }
        }
    }
    if (header.mTableBytes > 0)
    {
        lua_State* state = LuaRuntime::Get().GetState();
        if (LuaRuntime::DeserializeTable(state,
                reinterpret_cast<unsigned char*>(const_cast<SerializedHeader*>(block + 1)),
                !Persistent()) > 0)
        {
            lua_pushstring(state, CollectionName());
            lua_pushvalue(state, -2);
            lua_settable(state, LUA_REGISTRYINDEX);
            lua_pop(state, 1);
            mVarsInLuaVM = true;
        }
    }
    if (gathered)
        mStateHandlers.clear();
}

GActivity::GActivity(const unsigned int& collection)
    : GRuntimeInstance(collection, kGameplayObjType_Activity),
      mCurrentState(0), mRegisteredHandlersState(0), mRunning(false), mVarsInLuaVM(false)
{
    DeserializeVars();
}

GActivity::GActivity(const Attrib::Instance* instance)
    : GRuntimeInstance(instance, kGameplayObjType_Activity),
      mCurrentState(0), mRegisteredHandlersState(0), mRunning(false), mVarsInLuaVM(false)
{
    DeserializeVars();
}

GActivity::~GActivity()
{
    if (Persistent())
        SerializeVars(true);
    UnregisterMessageHandlers();
    mStateHandlers.clear();
}

#pragma inline_depth(0)
unsigned int GActivity::StoreHandlers(GState* state, GHandlerVector* handlerVec)
{
    unsigned int count = 0;
    for (GObjectIterator<GHandler> iterator(~0u); iterator.IsValid(); iterator.Advance())
    {
        GHandler* handler = iterator.GetInstance();
        if (CollectionIsHandlerForState(state, handler))
        {
            if (handlerVec)
                handlerVec->push_back(handler);
            ++count;
        }
    }
    return count;
}
#pragma inline_depth()

bool GActivity::CollectionIsStateForActivity(GState* state)
{
    unsigned int key = GetParent();
    while (key)
    {
        Attrib::Gen::gameplay parent(key, 0, 0);
        if (state->templateref().GetCollectionKey() == parent.GetCollection())
            return true;
        key = parent.GetParent();
    }
    return false;
}

bool GActivity::CollectionIsHandlerForState(GState* state, GHandler* handler)
{
    if (handler->stateref().GetCollectionKey() != state->GetCollection())
        return false;
    GCollectionKey& owner = handler->handler_owner();
    if (owner.GetCollectionKey() == GetCollection())
        return true;
    Attrib::Gen::gameplay ownerInstance(owner.GetCollectionKey(), 0, 0);
    if (bStrCmp(ownerInstance.CollectionName(), CollectionName()) == 0)
        return true;
    unsigned int key = GetCollection();
    while (key)
    {
        if (key == owner.GetCollectionKey())
            return true;
        Attrib::Gen::gameplay parent(key, 0, 0);
        key = parent.GetParent();
    }
    return false;
}

void GActivity::EnterState(GState* newState)
{
    if (!mVarsInLuaVM)
        DeserializeVars();
    if (newState != mCurrentState)
    {
        if (mCurrentState)
            HandleLocalMessage(MStateExit::_GetKind());
        UnregisterMessageHandlers();
        if (!mVarsInLuaVM)
            DeserializeVars();
        mCurrentState = newState;
        if (newState)
        {
            RegisterMessageHandlers(newState);
            HandleLocalMessage(MStateEnter::_GetKind());
        }
    }
}

void GActivity::EnterStateByName(const char* stateName)
{
    EnterState(GetStateByName(stateName));
}

#include <new>

void GActivity::GatherStatesAndHandlers()
{
    mStateHandlers.clear();
    for(GObjectIterator<GState> iter(~0u);iter.IsValid();iter.Advance())
    {
        GState* state=iter.GetInstance();
        if(CollectionIsStateForActivity(state))
        {
            GHandlerVector& handlerVec=mStateHandlers[state];

            handlerVec.~GHandlerVector();
            ::new (static_cast<void*>(&handlerVec)) GHandlerVector;
        }
    }
    for(StateToHandlers::iterator iterState=mStateHandlers.begin();iterState!=mStateHandlers.end();++iterState)
    {
        GState* state=iterState->first;
        GHandlerVector& handlerVec=iterState->second;
        const unsigned int handlerCount=StoreHandlers(state,0);
        handlerVec.reserve(handlerCount);
        StoreHandlers(state,&handlerVec);
    }
}
