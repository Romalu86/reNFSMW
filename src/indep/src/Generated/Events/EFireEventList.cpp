#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

// Original declaration record 0x0120011C.
class EFireEventList : public Event
{
public:
    // Original nested type record 0x01200110.
    struct StaticData : public Event::StaticData
    {
        CARP::EventList* fEventList;
        int fDelayed;
        int fVerbose;
    };
    EFireEventList(CARP::EventList* pEventList, int pDelayed, int pVerbose);
    virtual ~EFireEventList();
    virtual const char* GetEventName() const;
private:
    CARP::EventList* fEventList;
    int fDelayed;
    int fVerbose;
};

// PC 0x00621F10; PS2 procedure 0x0120035C.
const char* EFireEventList::GetEventName() const
{
    return "EFireEventList";
}
// A04 additional original constructor
// PC 0x00638540; PS2 procedure 0x0120014C.
#pragma optimize("w", on)
EFireEventList::EFireEventList(CARP::EventList* pEventList, int pDelayed, int pVerbose)
    : Event(32),
      fEventList(pEventList),
      fDelayed(pDelayed),
      fVerbose(pVerbose)
{
    if (fEventList && !fDelayed)
        EventManager::FireEventList(fEventList, fVerbose != 0);
}
#pragma optimize("", on)

// PC 0x006385C0; PS2 procedure 0x012002C0.
EFireEventList::~EFireEventList()
{
    if (fEventList && fDelayed)
    {
        gEventDynamicData.Clear();
        EventManager::FireEventList(fEventList, fVerbose != 0);
    }
}

// PC 0x00638640; PS2 procedure 0x012003D4.
void EFireEventList_MakeEvent_Callback(const void* staticData)
{
    const EFireEventList::StaticData* data = static_cast<const EFireEventList::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EFireEventList))) EFireEventList(data->fEventList, data->fDelayed, data->fVerbose);
}

// PC 0x006386A0; PS2 procedure 0x0120044C.
int EFireEventList_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 3)
    {
        new (static_cast<int>(sizeof(EFireEventList))) EFireEventList(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(L, 1))), static_cast<int>(lua_tonumber(L, 2)), static_cast<int>(lua_tonumber(L, 3)));
    }
    return 0;
}

// PC 0x00621F20; PS2 procedure 0x012004E8.
void EFireEventList_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EFireEventList::StaticData* data = static_cast<EFireEventList::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}
