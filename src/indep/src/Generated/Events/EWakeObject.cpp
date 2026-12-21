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

// Declaration names: PS2 type record 0x01239038.
class EWakeObject : public Event
{
public:
    // Original nested type record 0x0123902C.
    struct StaticData : public Event::StaticData
    {
    };
    EWakeObject(unsigned int phModel);
    virtual ~EWakeObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

// PC 0x00625A00; PS2 procedure 0x01239068.
#pragma optimize("w", on)
EWakeObject::EWakeObject(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x00625A20; PS2 procedure 0x0123962C.
const char* EWakeObject::GetEventName() const
{
    return "EWakeObject";
}

// PC 0x00625A30; PS2 procedure 0x012397B8.
void EWakeObject_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00632270; PS2 procedure 0x012396A4.
void EWakeObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EWakeObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EWakeObject(gEventDynamicData.fhModel);
}

// PC 0x006322A0; PS2 procedure 0x0123971C.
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

// R26 complete event executor; native 0063C210..0063C2C5.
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
