#include "../../interfaces/simmodels/IModel.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"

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

class EStopObjectEffect : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fID;
    };
    EStopObjectEffect(UCrc32 pID, unsigned int phModel);
    virtual ~EStopObjectEffect();
    virtual const char* GetEventName() const;
private:
    UCrc32 fID;
    unsigned int fhModel;
};

#pragma optimize("w", on)
EStopObjectEffect::EStopObjectEffect(UCrc32 pID, unsigned int phModel)
    : Event(16),
      fID(pID),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EStopObjectEffect::GetEventName() const
{
    return "EStopObjectEffect";
}

void EStopObjectEffect_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EStopObjectEffect_MakeEvent_Callback(const void* staticData)
{
    const EStopObjectEffect::StaticData* data = static_cast<const EStopObjectEffect::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EStopObjectEffect) + 15U) & ~15U;
    if (memory)
        ::new (memory) EStopObjectEffect(data->fID, gEventDynamicData.fhModel);
}

int EStopObjectEffect_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EStopObjectEffect))) EStopObjectEffect(UCrc32(lua_tostring(luaState, 1)), gEventDynamicData.fhModel);
    }
    return 0;
}

EStopObjectEffect::~EStopObjectEffect()
{
    if (fID.GetValue() != UCrc32::kNull.GetValue()) {
        IModel* iowner = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
        if (iowner)
            iowner->StopEffect(fID);
    }
}
