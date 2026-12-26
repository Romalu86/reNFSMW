#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../Messages/MSetTrafficSpeed.h"
namespace VehicleClass { extern const UCrc32 TRACTOR; }
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

class ELoadLost : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ELoadLost(unsigned int phSimable);
    virtual ~ELoadLost();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ELoadLost::ELoadLost(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* ELoadLost::GetEventName() const
{
    return "ELoadLost";
}

void ELoadLost_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ELoadLost_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ELoadLost) + 15U) & ~15U;
    if (memory)
        ::new (memory) ELoadLost(gEventDynamicData.fhSimable);
}

int ELoadLost_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(ELoadLost) + 15U) & ~15U;
        if (memory)
            ::new (memory) ELoadLost(gEventDynamicData.fhSimable);
    }
    return 0;
}

ELoadLost::~ELoadLost()
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (const IAttachable::List* attachments=simable->GetAttachments())
                for (IAttachable::List::const_iterator i=attachments->begin();i!=attachments->end();++i)
                    if (IVehicle* vehicle=(*i)->PcQueryInterface<IVehicle>())
                        if (vehicle->GetVehicleClass()==VehicleClass::TRACTOR)
                        {
                            MSetTrafficSpeed message(0.0f,0.0f,1);
                            message.SetID(vehicle->GetSimable()->GetWorldID());
                            message.Post(UCrc32("AIAction"));
                        }
}
