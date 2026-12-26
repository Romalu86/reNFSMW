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

class EHideObject : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EHideObject(unsigned int phModel);
    virtual ~EHideObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

#pragma optimize("w", on)
EHideObject::EHideObject(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EHideObject::GetEventName() const
{
    return "EHideObject";
}

void EHideObject_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EHideObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EHideObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EHideObject(gEventDynamicData.fhModel);
}

int EHideObject_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EHideObject) + 15U) & ~15U;
        if (memory)
            ::new (memory) EHideObject(gEventDynamicData.fhModel);
    }
    return 0;
}

EHideObject::~EHideObject()
{
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (model)
        model->HideModel();
}
