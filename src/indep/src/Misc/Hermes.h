#pragma once
#include "../../libs/support/utility/UCrc.h"
#include "../../libs/support/utility/UStandard.h"
#include "../../tools/attribsys/runtime/vechashmap64.h"
#include <cstring>
#include <new>

struct CopManagerBindings;
namespace Hermes
{
class Message;
class PortMessage;
class System;
struct _h_HHANDLER__;
struct _type_ID_HermesHandlerVector;
typedef _h_HHANDLER__* HHANDLER;
typedef UTL::Std::vector<HHANDLER, _type_ID_HermesHandlerVector> HandlerVector;

class Handler
{
public:
    static void Destroy(HHANDLER handler);
    static void SetIDFilter(HHANDLER handler, bool enabled);

    template <class M, class C, class T>
    static HHANDLER PcCreateMember(T* object, void (C::*callback)(const M&), UCrc32 port, unsigned int id);
    template <class M>
    static HHANDLER PcCreateFunction(void (*callback)(const M&), UCrc32 port, unsigned int id);

private:
    friend class PortMessage;

    friend class System;

    template <class M, class C, class T>
    struct MemberHandler
    {
        void (C::*Handler)(const M&);
        T* That;
        static void Call(const Message* msg, Hermes::Handler* handler);
    };

    template <class M>
    struct FunctionHandler
    {
        void (*Callback)(const M&);
        static void Call(const Message* msg, Hermes::Handler* handler)
        {
            const FunctionHandler* function=reinterpret_cast<const FunctionHandler*>(handler->Buffer);
            function->Callback(*static_cast<const M*>(msg));
        }
    };

    unsigned int Buffer[4];
    void (*CallFn)(const Message*,Handler*);
    UCrc32 mKind;
    HHANDLER mKey;
    unsigned int mID;
    bool mNoFilter;
    static unsigned int mKeyNext;
    void Call(const Message* msg);
    HHANDLER _AddToPort(UCrc32 port);
};

class Message
{
    friend struct ::CopManagerBindings;
public:
    void Send(UCrc32 port);
    void Post(UCrc32 port);
    UCrc32 GetKind() const;
    unsigned int GetID() const;

    Message& SetID(unsigned int id) { mID = id; return *this; }

    unsigned int GetSize() const { return mSize; }
protected:
    Message(UCrc32 kind, unsigned int size, unsigned int id)
        : mKind(kind), mPort(), mSize(size), mID(id) {}

private:
    void Deliver();
    UCrc32 mKind;
    UCrc32 mPort;
    unsigned int mSize;
    unsigned int mID;
};
}

namespace Hermes {

class PortMessage
{
public:
    typedef UTL::Std::vector<Handler,_type_vector> Handlers;
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
    PortMessage();

    void RegisterHandler(Handler& handler);
    void UnregisterHandler(HHANDLER key);
    void SetIDFilter(HHANDLER key,bool enabled);
    void HandleMessage(Message* msg);
    bool IsEmpty();
private:
    Handlers mHandlers;
};

struct PortKey {
    unsigned long long key;
    PortMessage* pm;
};

class System
{
public:
    static void Init();
    static void Shutdown();
    static System& Get();
private:
    friend class Message;

    friend HHANDLER Handler::_AddToPort(UCrc32 port);
    friend void Handler::Destroy(HHANDLER handlerKey);
    friend void Handler::SetIDFilter(HHANDLER handlerKey, bool enabled);
    static System* mObj;
    VecHashMap64<PortMessage, TablePolicy_Fixed<DefaultTableAllocFunc, DefaultTableFreeFunc>, false, 16> mPortMessageMap;
    UTL::Std::map<HHANDLER, PortKey, _type_map> mPortKeyMap;
    System();

    unsigned long long CreateKey(UCrc32 port,UCrc32 messageID);
    void AddPortMessage(unsigned long long key, PortMessage* message);
    void RemovePortMessage(unsigned long long key);
    PortMessage* FindPortMessage(unsigned long long key);
    UTL::Std::map<HHANDLER, PortKey, _type_map>& GetPortKeyMap();
};
}

inline void Hermes::Message::Send(UCrc32 port)
{
    mPort=port;
    Deliver();
}

inline UCrc32 Hermes::Message::GetKind() const
{
    return mKind;
}

inline unsigned int Hermes::Message::GetID() const
{
    return mID;
}

inline Hermes::System& Hermes::System::Get()
{
    return *mObj;
}

template <class M, class C, class T>
inline void Hermes::Handler::MemberHandler<M, C, T>::Call(const Message* msg, Hermes::Handler* handler)
{
    const MemberHandler* pmemberhandler = reinterpret_cast<const MemberHandler*>(handler->Buffer);
    (pmemberhandler->That->*pmemberhandler->Handler)(*static_cast<const M*>(msg));
}

template <class M, class C, class T>
inline Hermes::HHANDLER Hermes::Handler::PcCreateMember(T* object, void (C::*callback)(const M&), UCrc32 port, unsigned int id)
{
    Hermes::Handler handler;
    std::memset(&handler, 0, sizeof(handler));
    MemberHandler<M, C, T>* pmemberhandler = new (handler.Buffer) MemberHandler<M, C, T>;
    pmemberhandler->Handler = callback;
    pmemberhandler->That = object;
    handler.CallFn = &MemberHandler<M, C, T>::Call;
    const UCrc32 kind = M::_GetKind();
    handler.mKey = reinterpret_cast<HHANDLER>(mKeyNext);
    handler.mKind = kind;
    ++mKeyNext;
    handler.mID = id;
    return handler._AddToPort(port);
}

template <class M>
inline Hermes::HHANDLER Hermes::Handler::PcCreateFunction(void (*callback)(const M&), UCrc32 port, unsigned int id)
{
    Hermes::Handler handler;
    std::memset(&handler,0,sizeof(handler));
    FunctionHandler<M>* function=new(handler.Buffer) FunctionHandler<M>;
    function->Callback=callback;
    handler.CallFn=&FunctionHandler<M>::Call;
    handler.mKind=M::_GetKind();
    handler.mKey=reinterpret_cast<HHANDLER>(mKeyNext);
    ++mKeyNext;
    handler.mID=id;
    return handler._AddToPort(port);
}

inline void Hermes::Handler::Call(const Message* msg)
{
    if (msg->GetKind().GetValue() == mKind.GetValue() &&
        (msg->GetID() == mID || mNoFilter))
        CallFn(msg, this);
}
