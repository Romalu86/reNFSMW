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

// Declaration names: PS2 type record 0x01203110.
class EHideObject : public Event
{
public:
    // Original nested type record 0x01203104.
    struct StaticData : public Event::StaticData
    {
    };
    EHideObject(unsigned int phModel);
    virtual ~EHideObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

// PC 0x00622370; PS2 procedure 0x01203140.
#pragma optimize("w", on)
EHideObject::EHideObject(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x00622390; PS2 procedure 0x012034D0.
const char* EHideObject::GetEventName() const
{
    return "EHideObject";
}

// PC 0x006223A0; PS2 procedure 0x0120365C.
void EHideObject_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062CF20; PS2 procedure 0x01203548.
void EHideObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EHideObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EHideObject(gEventDynamicData.fhModel);
}

// PC 0x0062CF50; PS2 procedure 0x012035C0.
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

// R26 complete event executor; actual native destructor 00638A50..00638AC3.
EHideObject::~EHideObject()
{
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (model)
        model->HideModel();
}
