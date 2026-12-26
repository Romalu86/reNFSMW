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

class EFireEventList : public Event
{
public:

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

const char* EFireEventList::GetEventName() const
{
    return "EFireEventList";
}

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

EFireEventList::~EFireEventList()
{
    if (fEventList && fDelayed)
    {
        gEventDynamicData.Clear();
        EventManager::FireEventList(fEventList, fVerbose != 0);
    }
}

void EFireEventList_MakeEvent_Callback(const void* staticData)
{
    const EFireEventList::StaticData* data = static_cast<const EFireEventList::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EFireEventList))) EFireEventList(data->fEventList, data->fDelayed, data->fVerbose);
}

int EFireEventList_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        new (static_cast<int>(sizeof(EFireEventList))) EFireEventList(reinterpret_cast<CARP::EventList*>(const_cast<char*>(lua_tostring(luaState, 1))), static_cast<int>(lua_tonumber(luaState, 2)), static_cast<int>(lua_tonumber(luaState, 3)));
    }
    return 0;
}

void EFireEventList_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EFireEventList::StaticData* data = static_cast<EFireEventList::StaticData*>(staticData);
    new (&data->fEventList) CARP::TagReference(context);
}
