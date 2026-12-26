#include "../../interfaces/simables/ISimable.h"
#include "../../eaxsound/eaxcarstate.hpp"
#include "../Messages/MAIEngineRev.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

class EAIEngineRev : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fCarID;
        unsigned int fPatterPlay;
    };
    EAIEngineRev(unsigned int phSimable, unsigned int pCarID, unsigned int pPatterPlay);
    virtual ~EAIEngineRev();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    unsigned int fCarID;
    unsigned int fPatterPlay;
};

#pragma optimize("w", on)
EAIEngineRev::~EAIEngineRev()
{
}
#pragma optimize("", on)

const char* EAIEngineRev::GetEventName() const
{
    return "EAIEngineRev";
}

void EAIEngineRev_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EAIEngineRev_MakeEvent_Callback(const void* staticData)
{
    const EAIEngineRev::StaticData* data = static_cast<const EAIEngineRev::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EAIEngineRev))) EAIEngineRev(gEventDynamicData.fhSimable, data->fCarID, data->fPatterPlay);
}

int EAIEngineRev_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(EAIEngineRev))) EAIEngineRev(gEventDynamicData.fhSimable, static_cast<unsigned int>(lua_tonumber(luaState, 1)), static_cast<unsigned int>(lua_tonumber(luaState, 2)));
    }
    return 0;
}

EAIEngineRev::EAIEngineRev(unsigned int phSimable, unsigned int pCarID, unsigned int pPatterPlay)
    : Event(32), fhSimable(phSimable), fCarID(pCarID), fPatterPlay(pPatterPlay)
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (EAX_CarState* state=EAX_CarState::Find(simable->GetWorldID()))
                MAIEngineRev(fhSimable,fCarID,state,fPatterPlay).Send(UCrc32("QRev"));
}
