#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/EngineLimits.hpp"
#include "Hermes.h"
#include <cstdlib>
#include <new>
#include "../Main/Event.h"
#include "../../libs/support/utility/FastMem.h"

class EDeliverMessage : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        Hermes::Message* fMessage;
        UCrc32 fPort;
    };
    EDeliverMessage(Hermes::Message* pMessage, UCrc32 pPort);
    virtual ~EDeliverMessage();
    virtual const char* GetEventName() const;
private:
    Hermes::Message* fMessage;
    UCrc32 fPort;
};

#pragma bss_seg(".bss$350")
int TotalNumHermesHandlers;
#pragma bss_seg(MW_ZERO_SECTION)
Hermes::System* Hermes::System::mObj=0;

Hermes::System::System() : mPortMessageMap(HERMES_PORT_MESSAGE_MAP_CAPACITY), mPortKeyMap() {
}

void Hermes::System::Init() {
    void* storage = std::malloc(sizeof(System));
    try {
        mObj = storage ? ::new (storage) System : 0;
    } catch (...) {
        std::free(storage);
        throw;
    }
}

void Hermes::System::Shutdown() {
    System* instance = mObj;
    if (mObj) {
        mObj->~System();
        std::free(instance);
    }
    mObj = 0;
}

Hermes::PortMessage* Hermes::System::FindPortMessage(unsigned long long key) {
    return mPortMessageMap.Find(key);
}

void Hermes::System::AddPortMessage(unsigned long long key, PortMessage* message) {
    mPortMessageMap.Add(key, message);
}

void Hermes::System::RemovePortMessage(unsigned long long key) {
    mPortMessageMap.RemoveIndex(mPortMessageMap.FindIndex(key));
}

UTL::Std::map<Hermes::HHANDLER, Hermes::PortKey, _type_map>& Hermes::System::GetPortKeyMap() {
    return mPortKeyMap;
}

void* Hermes::PortMessage::operator new(std::size_t size) {
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

void Hermes::PortMessage::operator delete(void* memory, std::size_t size) {
    gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

Hermes::PortMessage::PortMessage() {
    mHandlers.reserve(8);
}

bool Hermes::PortMessage::IsEmpty() {
    return mHandlers.size() == 0;
}

Hermes::HHANDLER Hermes::Handler::_AddToPort(UCrc32 port) {
    const HHANDLER handlerKey = mKey;
    if (handlerKey) {
        const unsigned long long key = System::Get().CreateKey(port, mKind);
        PortMessage* pm = System::Get().FindPortMessage(key);
        if (!pm) {
            pm = new PortMessage;
            System::Get().AddPortMessage(key, pm);
        }
        PortKey pk;
        pk.key = key;
        pk.pm = pm;
        UTL::Std::map<HHANDLER, PortKey, _type_map>& theKeyMap = System::Get().GetPortKeyMap();
        theKeyMap[handlerKey] = pk;
        pm->RegisterHandler(*this);
    }
    return handlerKey;
}

void Hermes::Handler::Destroy(HHANDLER handlerKey) {
    if (!handlerKey)
        return;
    UTL::Std::map<HHANDLER, PortKey, _type_map>& ports = System::Get().GetPortKeyMap();
    UTL::Std::map<HHANDLER, PortKey, _type_map>::iterator found = ports.find(handlerKey);
    if (found == ports.end())
        return;
    PortMessage* message = found->second.pm;
    const unsigned long long key = found->second.key;
    message->UnregisterHandler(handlerKey);
    if (message->IsEmpty()) {
        System::Get().RemovePortMessage(key);
        delete message;
    }
    ports.erase(found);
}

void Hermes::Handler::SetIDFilter(HHANDLER handlerKey, bool enabled) {
    if (!handlerKey)
        return;
    UTL::Std::map<HHANDLER, PortKey, _type_map>& ports = System::Get().GetPortKeyMap();
    UTL::Std::map<HHANDLER, PortKey, _type_map>::iterator found = ports.find(handlerKey);
    if (found != ports.end())
        found->second.pm->SetIDFilter(handlerKey, enabled);
}

void Hermes::Message::Post(UCrc32 port)
{
    mPort=port;
    new EDeliverMessage(this,port);
}

void Hermes::Message::Deliver()
{
    const unsigned long long key = System::Get().CreateKey(mPort, mKind);
    PortMessage* pm = System::Get().FindPortMessage(key);
    if (pm)
        pm->HandleMessage(this);
}

void Hermes::PortMessage::RegisterHandler(Handler& handler)
{
    ++TotalNumHermesHandlers;
    if ((!mHandlers.begin().operator->() ? 0u : mHandlers.size()) ==
        (!mHandlers.begin().operator->() ? 0u : mHandlers.capacity()))
    {
        const unsigned int newCapacity = (!mHandlers.begin().operator->() ? 0u : mHandlers.capacity()) * 2;
        mHandlers.reserve(newCapacity);
    }
    mHandlers.push_back(handler);
}

void Hermes::PortMessage::UnregisterHandler(HHANDLER key)
{
    --TotalNumHermesHandlers;
    for(Handlers::iterator i=mHandlers.begin();i!=mHandlers.end();++i)
    {
        if(i->mKey==key)
        {
            mHandlers.erase(i);
            break;
        }
    }
}

void Hermes::PortMessage::SetIDFilter(HHANDLER key,bool enabled)
{
    for(Handlers::iterator i=mHandlers.begin();i!=mHandlers.end();++i)
    {
        if(i->mKey==key)
        {
            i->mNoFilter=!enabled;
            return;
        }
    }
}

void Hermes::PortMessage::HandleMessage(Message* message)
{
    for(Handlers::iterator i=mHandlers.begin();i!=mHandlers.end();++i)i->Call(message);
}

unsigned long long Hermes::System::CreateKey(UCrc32 port,UCrc32 messageID)
{
    unsigned long long x=messageID.GetValue();
    unsigned long long y=port.GetValue();
    y=(y|(y<<16))&INTERLEAVE_16_BIT_MASK;
    y=(y|(y<<8))&INTERLEAVE_8_BIT_MASK;
    y=(y|(y<<4))&INTERLEAVE_4_BIT_MASK;
    y=(y|(y<<2))&INTERLEAVE_2_BIT_MASK;
    y=(y|(y<<1))&INTERLEAVE_1_BIT_MASK;
    x=(x|(x<<16))&INTERLEAVE_16_BIT_MASK;
    x=(x|(x<<8))&INTERLEAVE_8_BIT_MASK;
    x=(x|(x<<4))&INTERLEAVE_4_BIT_MASK;
    x=(x|(x<<2))&INTERLEAVE_2_BIT_MASK;
    x=(x|(x<<1))&INTERLEAVE_1_BIT_MASK;
    return y|(x<<1);
}

unsigned int Hermes::Handler::mKeyNext=1;
