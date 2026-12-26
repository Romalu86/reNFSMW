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

class EHidePart : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fPartName;
    };
    EHidePart(UCrc32 pPartName, unsigned int phModel);
    virtual ~EHidePart();
    virtual const char* GetEventName() const;
private:
    UCrc32 fPartName;
    unsigned int fhModel;
};

#pragma optimize("w", on)
EHidePart::EHidePart(UCrc32 pPartName, unsigned int phModel)
    : Event(16),
      fPartName(pPartName),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EHidePart::GetEventName() const
{
    return "EHidePart";
}

void EHidePart_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EHidePart_MakeEvent_Callback(const void* staticData)
{
    const EHidePart::StaticData* data = static_cast<const EHidePart::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EHidePart) + 15U) & ~15U;
    if (memory)
        ::new (memory) EHidePart(data->fPartName, gEventDynamicData.fhModel);
}

int EHidePart_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EHidePart))) EHidePart(UCrc32(lua_tostring(luaState, 1)), gEventDynamicData.fhModel);
    }
    return 0;
}

EHidePart::~EHidePart()
{
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (model)
        model->HidePart(fPartName);
}
