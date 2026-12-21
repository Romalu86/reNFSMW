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

// Original declaration shared with Generated/Events/EChangeState.cpp.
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
            current->GetAttributePointer(0x3E225EC1u, 0));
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

int GActivity::ChangeStateFromScript(lua_State* state)
{
    GActivity* activity = static_cast<GActivity*>(lua_touserdata(state, lua_upvalueindex(1)));
    GState* target = activity->GetStateByName(lua_tostring(state, 1));
    new EChangeState(activity->GetCollection(), target->GetCollection());
    return 0;
}

void GActivity::HandleLocalMessage(UCrc32 kind)
{
    LuaMessageDeliveryInfo deliveryInfo(kind, 0, 0);
    deliveryInfo.SetLuaState(LuaRuntime::Get().GetState());
    HandleMessage(&deliveryInfo);
}

void GActivity::PushActivityVars(lua_State* state)
{
    if (!mVarsInLuaVM)
        DeserializeVars();
    const char* name = CollectionName();
    lua_pushstring(state, name);
    lua_gettable(state, LUA_REGISTRYINDEX);
    if (lua_isnil(state, -1))
    {
        lua_pop(state, 1);
        lua_newtable(state);
        lua_pushstring(state, name);
        lua_pushvalue(state, -2);
        lua_settable(state, LUA_REGISTRYINDEX);
    }
    mVarsInLuaVM = true;
}

void GActivity::ClearActivityVars(lua_State* state)
{
    lua_pushstring(state, CollectionName());
    lua_pushnil(state);
    lua_settable(state, LUA_REGISTRYINDEX);
    mVarsInLuaVM = false;
}

int GActivity::BuildActivityTables(lua_State* state)
{
    int top = lua_gettop(state);
    GRuntimeInstance** storage = static_cast<GRuntimeInstance**>(
        lua_newuserdata(state, sizeof(GRuntimeInstance*)));
    *storage = this;
    LuaBindery::AttachMetatable(state, "GRuntimeInstance");
    PushActivityVars(state);
    lua_pushstring(state, "ChangeState");
    lua_pushlightuserdata(state, this);
    lua_pushcclosure(state, ChangeStateFromScript, 1);
    lua_settable(state, LUA_GLOBALSINDEX);
    return top;
}

void GActivity::HandleMessage(LuaMessageDeliveryInfo* deliveryInfo)
{
    lua_State* state = deliveryInfo->GetLuaState();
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
                    top = BuildActivityTables(state);
                    tablesBuilt = true;
                }
                (*handler)->HandleMessage(deliveryInfo);
            }
        }
    }
    if (tablesBuilt)
        lua_settop(state, top);
}

void GActivity::SerializeVars(bool clear)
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
    lua_State* state = LuaRuntime::Get().GetState();
    int top = lua_gettop(state);
    if (!terminal)
    {
        lua_pushstring(state, CollectionName());
        lua_gettable(state, LUA_REGISTRYINDEX);
        if (lua_istable(state, -1))
            header.mTableBytes = static_cast<unsigned short>(
                LuaRuntime::SerializeTable(state, 0, !Persistent()));
    }
    SerializedHeader* block = static_cast<SerializedHeader*>(
        GManager::Get().AllocObjectStateBlock(GetCollection(),
            sizeof(SerializedHeader) + header.mTableBytes, Persistent()));
    if (block)
    {
        *block = header;
        if (header.mTableBytes > 0)
            LuaRuntime::SerializeTable(state, reinterpret_cast<unsigned char*>(block + 1),
                                       !Persistent());
    }
    lua_settop(state, top);
    if (clear)
        ClearActivityVars(state);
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
unsigned int GActivity::StoreHandlers(GState* state, GHandlerVector* handlers)
{
    unsigned int count = 0;
    for (GObjectIterator<GHandler> iterator(~0u); iterator.IsValid(); iterator.Advance())
    {
        GHandler* handler = iterator.GetInstance();
        if (CollectionIsHandlerForState(state, handler))
        {
            if (handlers)
                handlers->push_back(handler);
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

void GActivity::EnterState(GState* state)
{
    if (!mVarsInLuaVM)
        DeserializeVars();
    if (state != mCurrentState)
    {
        if (mCurrentState)
            HandleLocalMessage(MStateExit::_GetKind());
        UnregisterMessageHandlers();
        if (!mVarsInLuaVM)
            DeserializeVars();
        mCurrentState = state;
        if (state)
        {
            RegisterMessageHandlers(state);
            HandleLocalMessage(MStateEnter::_GetKind());
        }
    }
}

void GActivity::EnterStateByName(const char* name)
{
    EnterState(GetStateByName(name));
}


#include <new>

// Native005F9270..005F93C7, including the two-pass handler allocation.
void GActivity::GatherStatesAndHandlers()
{
    mStateHandlers.clear();
    for(GObjectIterator<GState> iter(~0u);iter.IsValid();iter.Advance())
    {
        GState* state=iter.GetInstance();
        if(CollectionIsStateForActivity(state))
        {
            GHandlerVector& handlerVec=mStateHandlers[state];
            // The native legacy clear releases the buffer and zeros all pointers.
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
