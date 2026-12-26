#include "../../interfaces/simmodels/IModel.h"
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

class EStopObjectEffects : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EStopObjectEffects(unsigned int phModel);
    virtual ~EStopObjectEffects();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

#pragma optimize("w", on)
EStopObjectEffects::EStopObjectEffects(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EStopObjectEffects::GetEventName() const
{
    return "EStopObjectEffects";
}

void EStopObjectEffects_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EStopObjectEffects_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EStopObjectEffects) + 15U) & ~15U;
    if (memory)
        ::new (memory) EStopObjectEffects(gEventDynamicData.fhModel);
}

int EStopObjectEffects_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EStopObjectEffects) + 15U) & ~15U;
        if (memory)
            ::new (memory) EStopObjectEffects(gEventDynamicData.fhModel);
    }
    return 0;
}

EStopObjectEffects::~EStopObjectEffects()
{
    IModel* iowner = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (iowner)
        iowner->StopEffects();
}
