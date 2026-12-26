#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simmodels/ISceneryModel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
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

class EWakeObject : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EWakeObject(unsigned int phModel);
    virtual ~EWakeObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

#pragma optimize("w", on)
EWakeObject::EWakeObject(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EWakeObject::GetEventName() const
{
    return "EWakeObject";
}

void EWakeObject_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EWakeObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EWakeObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EWakeObject(gEventDynamicData.fhModel);
}

int EWakeObject_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EWakeObject) + 15U) & ~15U;
        if (memory)
            ::new (memory) EWakeObject(gEventDynamicData.fhModel);
    }
    return 0;
}

EWakeObject::~EWakeObject()
{
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (model) {
        ISceneryModel* scenery;
        model->PcQueryInterface<ISceneryModel>(&scenery);
        if (scenery) {
            scenery->WakeUp();
        } else if (model->GetSimable()) {
            IVehicle* vehicle;
            model->GetSimable()->PcQueryInterface<IVehicle>(&vehicle);
            if (vehicle)
                vehicle->Activate();
        }
    }
}
