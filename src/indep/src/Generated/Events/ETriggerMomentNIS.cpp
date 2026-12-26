#include "../../Main/Event.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICause.h"
#include "../../sim/simulation.h"
extern float NisMomentStartTime;
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class ETriggerMomentNIS : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fSceneName;
    };
    ETriggerMomentNIS(const char* pSceneName, unsigned int phModel);
    virtual ~ETriggerMomentNIS();
    virtual const char* GetEventName() const;
private:
    const char* fSceneName;
    unsigned int fhModel;
};

#pragma optimize("w", on)
ETriggerMomentNIS::ETriggerMomentNIS(const char* pSceneName, unsigned int phModel)
    : Event(16),
      fSceneName(pSceneName),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* ETriggerMomentNIS::GetEventName() const
{
    return "ETriggerMomentNIS";
}

void ETriggerMomentNIS_MakeEvent_Callback(const void* staticData)
{
    const ETriggerMomentNIS::StaticData* data = static_cast<const ETriggerMomentNIS::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETriggerMomentNIS) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETriggerMomentNIS(data->fSceneName, gEventDynamicData.fhModel);
}

int ETriggerMomentNIS_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ETriggerMomentNIS(lua_tostring(luaState, 1), gEventDynamicData.fhModel);
    }
    return 0;
}

void ETriggerMomentNIS_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ETriggerMomentNIS::StaticData* data = static_cast<ETriggerMomentNIS::StaticData*>(staticData);
    new (&data->fSceneName) CARP::TagReference(context);
}

ETriggerMomentNIS::~ETriggerMomentNIS()
{
    ISimable* simable;
    if (!fhModel) return;
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (!model) return;
    ICause* cause=ICause::FindInstance(model->GetCausality());
    if (!cause || !cause->PcQueryInterface(&simable)) return;
    if (simable->IsPlayer()) NisMomentStartTime=Sim::GetTime();
}
