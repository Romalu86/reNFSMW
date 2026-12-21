#include "Hermes.h"
#include <cstdlib>
#include <new>
#include "../Main/Event.h"
#include "../../libs/support/utility/FastMem.h"

class EDeliverMessage : public Event
{
public:
    // Original nested type record 0x011F8370.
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

// Native System allocation006657D6 is28bytes; map nodes allocated by0065CFA0
// are48bytes because their actual PortKey payload has natural8-byte alignment.
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Hermes::Handler) == 36, "Hermes Handler native size");
static_assert(sizeof(Hermes::PortMessage) == 16, "Hermes PortMessage native size");
static_assert(sizeof(Hermes::PortKey) == 16, "Hermes PortKey native size");
static_assert(sizeof(Hermes::System) == 28, "Hermes System native size");
#endif

// PC 006656A0..00665713; initialize the384-entry message map before the tree.
Hermes::System::System() : mPortMessageMap(0x180u), mPortKeyMap() {
}

// PC 006657C0..00665820. Ordinary CRT allocation is the native boundary.
void Hermes::System::Init() {
    void* storage = std::malloc(sizeof(System));
    try {
        mObj = storage ? ::new (storage) System : 0;
    } catch (...) {
        std::free(storage);
        throw;
    }
}

// PC 006661A0..006661C7. Member cleanup precedes CRT free and pointer reset.
void Hermes::System::Shutdown() {
    System* instance = mObj;
    if (mObj) {
        mObj->~System();
        std::free(instance);
    }
    mObj = 0;
}

// PC 0065FB10..0065FB37, also in Handler::_AddToPort.
Hermes::PortMessage* Hermes::System::FindPortMessage(unsigned long long key) {
    return mPortMessageMap.Find(key);
}

// PC 00665441..00665471; keep the generic Add collision-rebuild behavior.
void Hermes::System::AddPortMessage(unsigned long long key, PortMessage* message) {
    mPortMessageMap.Add(key, message);
}

// PC 00664D32..00664D49; both native map call boundaries remain intact.
void Hermes::System::RemovePortMessage(unsigned long long key) {
    mPortMessageMap.RemoveIndex(mPortMessageMap.FindIndex(key));
}

// PC 00664CE0 and0065FB6A; the original tree begins at System+16.
UTL::Std::map<Hermes::HHANDLER, Hermes::PortKey, _type_map>& Hermes::System::GetPortKeyMap() {
    return mPortKeyMap;
}

// PC 0066541D..0066542A; allocate the original16-byte port through FastMem.
void* Hermes::PortMessage::operator new(std::size_t size) {
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

// PC 00664D50..00664D5F; this is class-sized release, with a null tag.
void Hermes::PortMessage::operator delete(void* memory, std::size_t size) {
    gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

// PC 006651F0..00665235. The original constructor reserves eight handlers.
Hermes::PortMessage::PortMessage() {
    mHandlers.reserve(8);
}

// PC 00664D0F..00664D32 tests the native36-byte vector element count.
bool Hermes::PortMessage::IsEmpty() {
    return mHandlers.size() == 0;
}

// PC 00665390..006654B8. Capture the handle before allocation; create a port
// only when absent, insert its key record, then append the handler itself.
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

// PC 00664CC0..00664D76. Keep the original tree reference and iterator across
// port cleanup; remove the map entry only after the empty port is destroyed.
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

// PC 0065FB50..0065FB92. Missing handles leave the port filtering unchanged.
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
    y=(y|(y<<16))&0x0000FFFF0000FFFFULL;
    y=(y|(y<<8))&0x00FF00FF00FF00FFULL;
    y=(y|(y<<4))&0x0F0F0F0F0F0F0F0FULL;
    y=(y|(y<<2))&0x3333333333333333ULL;
    y=(y|(y<<1))&0x5555555555555555ULL;
    x=(x|(x<<16))&0x0000FFFF0000FFFFULL;
    x=(x|(x<<8))&0x00FF00FF00FF00FFULL;
    x=(x|(x<<4))&0x0F0F0F0F0F0F0F0FULL;
    x=(x|(x<<2))&0x3333333333333333ULL;
    x=(x|(x<<1))&0x5555555555555555ULL;
    return y|(x<<1);
}

// R25 native initialized scalar at008F831C; original static member.
unsigned int Hermes::Handler::mKeyNext=1;
