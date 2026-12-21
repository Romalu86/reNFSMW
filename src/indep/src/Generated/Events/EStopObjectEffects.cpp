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

// Declaration names: PS2 type record 0x01234178.
class EStopObjectEffects : public Event
{
public:
    // Original nested type record 0x0123416C.
    struct StaticData : public Event::StaticData
    {
    };
    EStopObjectEffects(unsigned int phModel);
    virtual ~EStopObjectEffects();
    virtual const char* GetEventName() const;
private:
    unsigned int fhModel;
};

// PC 0x006255D0; PS2 procedure 0x012341A8.
#pragma optimize("w", on)
EStopObjectEffects::EStopObjectEffects(unsigned int phModel)
    : Event(16),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x006255F0; PS2 procedure 0x01234538.
const char* EStopObjectEffects::GetEventName() const
{
    return "EStopObjectEffects";
}

// PC 0x00625600; PS2 procedure 0x012346C4.
void EStopObjectEffects_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631D90; PS2 procedure 0x012345B0.
void EStopObjectEffects_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EStopObjectEffects) + 15U) & ~15U;
    if (memory)
        ::new (memory) EStopObjectEffects(gEventDynamicData.fhModel);
}

// PC 0x00631DC0; PS2 procedure 0x01234628.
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

// R26 complete event executor; actual native destructor 0063BA70..0063BAE3.
EStopObjectEffects::~EStopObjectEffects()
{
    IModel* iowner = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (iowner)
        iowner->StopEffects();
}
