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

// Declaration names: PS2 type record 0x012036E0.
class EHidePart : public Event
{
public:
    // Original nested type record 0x012036D4.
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

// PC 0x006223B0; PS2 procedure 0x01203710.
#pragma optimize("w", on)
EHidePart::EHidePart(UCrc32 pPartName, unsigned int phModel)
    : Event(16),
      fPartName(pPartName),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x006223D0; PS2 procedure 0x01203B18.
const char* EHidePart::GetEventName() const
{
    return "EHidePart";
}

// PC 0x006223E0; PS2 procedure 0x01203EB4.
void EHidePart_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062CF90; PS2 procedure 0x01203B90.
void EHidePart_MakeEvent_Callback(const void* staticData)
{
    const EHidePart::StaticData* data = static_cast<const EHidePart::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EHidePart) + 15U) & ~15U;
    if (memory)
        ::new (memory) EHidePart(data->fPartName, gEventDynamicData.fhModel);
}

// PC 0x0062CFD0; PS2 procedure 0x01203CC8.
int EHidePart_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EHidePart))) EHidePart(UCrc32(lua_tostring(L, 1)), gEventDynamicData.fhModel);
    }
    return 0;
}

// R26 complete event executor; actual native destructor 00638AD0..00638B47.
EHidePart::~EHidePart()
{
    IModel* model = IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (model)
        model->HidePart(fPartName);
}
