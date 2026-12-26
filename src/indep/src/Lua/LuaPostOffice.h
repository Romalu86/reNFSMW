#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../misc/Hermes.h"
#include "LuaRuntime.h"
extern "C" {
#include <lua.h>
}

struct lua_State;
class GActivity;
class GHandler;
struct _type_ID_LuaActivityList;
struct _type_ID_LuaMessageSubscriberMap;

typedef void (*BuildMessageTableFunc)(lua_State*, const Hermes::Message*);
typedef UTL::Std::map<unsigned int,
    UTL::Std::vector<GActivity*, _type_ID_LuaActivityList>,
    _type_ID_LuaMessageSubscriberMap> MessageSubscriberMap;

class IMessageFilterContext : public UTL::COM::IUnknown
{
public:
    static void* _IHandle()
    {
        return reinterpret_cast<void*>(&_IHandle);
    }
    virtual lua_State* GetLuaState() const = 0;
    virtual GActivity* GetActivity() const = 0;
    virtual GHandler* GetHandler() const = 0;
    virtual const Hermes::Message* GetMessage() const = 0;
protected:
    IMessageFilterContext(UTL::COM::Object* object)
        : UTL::COM::IUnknown(object, _IHandle()) {}
    virtual ~IMessageFilterContext() {}
private:
    IMessageFilterContext(const IMessageFilterContext& messageFilterContext);
    IMessageFilterContext& operator=(const IMessageFilterContext& other);
};

class LuaMessageDeliveryInfo : public UTL::COM::Object,
                               public IMessageFilterContext
{
public:
    LuaMessageDeliveryInfo(UCrc32 kind, const Hermes::Message* message,
                           BuildMessageTableFunc buildTable)
        : UTL::COM::Object(1), IMessageFilterContext(this),
          mMessageKind(kind), mMessageBase(message), mBuildTableFunc(buildTable),
          mLuaTableBuilt(false), mLuaState(0), mActivityContext(0),
          mHandlerContext(0)
    {
        LuaRuntime::Get().BeginDelivery();
    }
    virtual ~LuaMessageDeliveryInfo()
    {
        if (mLuaTableBuilt)
            lua_pop(mLuaState, 1);
        LuaRuntime::Get().EndDelivery();
    }
    void BuildMessageTable();
    unsigned int GetMessageKind() const { return mMessageKind.GetValue(); }
    void SetLuaState(lua_State* state) { mLuaState = state; }
    void SetActivityContext(GActivity* activity) { mActivityContext = activity; }
    void SetHandlerContext(GHandler* handler) { mHandlerContext = handler; }
    virtual lua_State* GetLuaState() const { return mLuaState; }
    virtual GActivity* GetActivity() const { return mActivityContext; }
    virtual GHandler* GetHandler() const { return mHandlerContext; }
    virtual const Hermes::Message* GetMessage() const { return mMessageBase; }
private:
    UCrc32 mMessageKind;
    const Hermes::Message* mMessageBase;
    BuildMessageTableFunc mBuildTableFunc;
    bool mLuaTableBuilt;
    lua_State* mLuaState;
    GActivity* mActivityContext;
    GHandler* mHandlerContext;
};

class LuaPostOffice
{
public:
    static void Init();
    static void Shutdown();
    static bool Exists();
    static LuaPostOffice& Get() { return *fObj; }
    void RouteMessage(LuaMessageDeliveryInfo* deliveryInfo);
    void RegisterHandler(unsigned int kind, GActivity* activity);
    void UnregisterHandler(unsigned int kind, GActivity* activity);
private:
    LuaPostOffice();
    ~LuaPostOffice();
    static LuaPostOffice* fObj;
    MessageSubscriberMap mSubscribers;
    Hermes::HandlerVector mBindingHandlers;
};
