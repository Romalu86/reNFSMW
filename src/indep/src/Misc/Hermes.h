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

// Original named36-byte Handler payload. Member-pointer representation remains
// the target compiler's representation.
class Handler
{
public:
    static void Destroy(HHANDLER handler);
    static void SetIDFilter(HHANDLER handler, bool enabled);
    // R25 provisional name for the complete native typed registration boundary.
    template <class M, class C, class T>
    static HHANDLER PcCreateMember(T* object, void (C::*callback)(const M&), UCrc32 port, unsigned int id);
    template <class M>
    static HHANDLER PcCreateFunction(void (*callback)(const M&), UCrc32 port, unsigned int id);

private:
    friend class PortMessage;
    // Reciprocal declaration access lets System name private _AddToPort in
    // its narrow friend declaration below. Original friend syntax is unknown;
    // no field visibility, runtime operation or object layout is changed.
    friend class System;
    // Original nested member-handler template. Its target-dependent member
    // pointer representation remains the compiler's representation.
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
    void Call(const Message*);
    HHANDLER _AddToPort(UCrc32);
};

class Message
{
    friend struct ::CopManagerBindings;
public:
    void Send(UCrc32 port);
    void Post(UCrc32 port);
    UCrc32 GetKind() const;
    unsigned int GetID() const;
    // PC inline stores00605066 and006050D2; original own Hermes.h line147.
    Message& SetID(unsigned int id) { mID = id; return *this; }
    // PC inline load at 0x006273F0; PS2 type 0x011E496C;
    // original inline source Hermes.h is N_SOL 0x012521A8.
    unsigned int GetSize() const { return mSize; }
protected:
    Message(UCrc32 kind, unsigned int size, unsigned int id)
        : mKind(kind), mPort(), mSize(size), mID(id) {}
    // Native temporary-message lifetimes at0056AB20 and00713E8B have no
    // destruction operation. This default lifecycle adds no authored credit.
    
private:
    void Deliver();
    UCrc32 mKind;
    UCrc32 mPort;
    unsigned int mSize;
    unsigned int mID;
};
}

namespace Hermes {
// Original16-byte port payload, backed by the observed tagged native vector.
class PortMessage
{
public:
    typedef UTL::Std::vector<Handler,_type_vector> Handlers;
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
    PortMessage();
    
    void RegisterHandler(Handler&);
    void UnregisterHandler(HHANDLER);
    void SetIDFilter(HHANDLER,bool);
    void HandleMessage(Message*);
    bool IsEmpty();
private:
    Handlers mHandlers;
};

// Original PortKey members. The64-bit key gives natural8-byte alignment on
// target MSVC x86; no synthetic tail or node padding is introduced.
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
    // Reconstructed access relationships for the complete native Handler
    // operations. Original friend syntax is not preserved by the debug data;
    // fields and APIs retain their original private visibility.
    friend HHANDLER Handler::_AddToPort(UCrc32);
    friend void Handler::Destroy(HHANDLER);
    friend void Handler::SetIDFilter(HHANDLER, bool);
    static System* mObj;
    VecHashMap64<PortMessage, TablePolicy_Fixed<DefaultTableAllocFunc, DefaultTableFreeFunc>, false, 16> mPortMessageMap;
    UTL::Std::map<HHANDLER, PortKey, _type_map> mPortKeyMap;
    System();
    
    unsigned long long CreateKey(UCrc32,UCrc32);
    void AddPortMessage(unsigned long long, PortMessage*);
    void RemovePortMessage(unsigned long long);
    PortMessage* FindPortMessage(unsigned long long);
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

// R25 complete PC reconstruction; see lane/evidence audit.
template <class M, class C, class T>
inline void Hermes::Handler::MemberHandler<M, C, T>::Call(const Message* msg, Hermes::Handler* handler)
{
    const MemberHandler* pmemberhandler = reinterpret_cast<const MemberHandler*>(handler->Buffer);
    (pmemberhandler->That->*pmemberhandler->Handler)(*static_cast<const M*>(msg));
}

// R25 complete PC reconstruction; see lane/evidence audit.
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

// Native function-handler registration006356A0..0063571C. Reuses the real
// Handler36, shared key counter and existing port ownership; no callback copies.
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

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(Hermes::Handler)==36,"Native function-handler payload");
#endif

// R25 complete PC reconstruction; see lane/evidence audit.
inline void Hermes::Handler::Call(const Message* msg)
{
    if (msg->GetKind().GetValue() == mKind.GetValue() &&
        (msg->GetID() == mID || mNoFilter))
        CallFn(msg, this);
}
