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

// Declaration names: PS2 type record 0x01233758.
class EStopObjectEffect : public Event
{
public:
    // Original nested type record 0x0123374C.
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

// PC 0x00625590; PS2 procedure 0x01233788.
#pragma optimize("w", on)
EStopObjectEffect::EStopObjectEffect(UCrc32 pID, unsigned int phModel)
    : Event(16),
      fID(pID),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x006255B0; PS2 procedure 0x01233D58.
const char* EStopObjectEffect::GetEventName() const
{
    return "EStopObjectEffect";
}

// PC 0x006255C0; PS2 procedure 0x012340F4.
void EStopObjectEffect_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631CC0; PS2 procedure 0x01233DD0.
void EStopObjectEffect_MakeEvent_Callback(const void* staticData)
{
    const EStopObjectEffect::StaticData* data = static_cast<const EStopObjectEffect::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EStopObjectEffect) + 15U) & ~15U;
    if (memory)
        ::new (memory) EStopObjectEffect(data->fID, gEventDynamicData.fhModel);
}

// PC 0x00631D00; PS2 procedure 0x01233F08.
int EStopObjectEffect_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EStopObjectEffect))) EStopObjectEffect(UCrc32(lua_tostring(L, 1)), gEventDynamicData.fhModel);
    }
    return 0;
}

// R26 complete event executor; native 0063B9E0..0063BA6C.
EStopObjectEffect::~EStopObjectEffect()
{
    if (fID.GetValue() != UCrc32::kNull.GetValue()) {
        IModel* iowner = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
        if (iowner)
            iowner->StopEffect(fID);
    }
}
