#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include <cstdint>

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

// Declaration names: PS2 type record 0x01225160.
class ERequestEventInfoDialog : public Event
{
public:
    // Original nested type record 0x01225154.
    struct StaticData : public Event::StaticData
    {
        int fJoyPort;
        GRuntimeInstance* fRaceActivity;
    };
    ERequestEventInfoDialog(int pJoyPort, GRuntimeInstance* pRaceActivity);
    virtual ~ERequestEventInfoDialog();
    virtual const char* GetEventName() const;
private:
    int fJoyPort;
    GRuntimeInstance* fRaceActivity;
};

// PC00624830..00624889. The PC queue ignores the stored fJoyPort here.
#pragma optimize("w", on)
ERequestEventInfoDialog::~ERequestEventInfoDialog()
{
    cFEng::Get()->QueuePackagePush("EngageEventDialog.fng",
        static_cast<int>(reinterpret_cast<std::uintptr_t>(fRaceActivity)),0,false);
}
#pragma optimize("", on)

// PC 0x00624810; PS2 procedure 0x01225190.
ERequestEventInfoDialog::ERequestEventInfoDialog(int pJoyPort, GRuntimeInstance* pRaceActivity)
    : Event(16),
      fJoyPort(pJoyPort),
      fRaceActivity(pRaceActivity)
{
}

// PC 0x00624890; PS2 procedure 0x012253DC.
const char* ERequestEventInfoDialog::GetEventName() const
{
    return "ERequestEventInfoDialog";
}


// PC 0x00630460; PS2 procedure 0x01225454.
void ERequestEventInfoDialog_MakeEvent_Callback(const void* staticData)
{
    const ERequestEventInfoDialog::StaticData* data = static_cast<const ERequestEventInfoDialog::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERequestEventInfoDialog) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERequestEventInfoDialog(data->fJoyPort, data->fRaceActivity);
}

// PC 0x006304A0; PS2 procedure 0x012254CC.
int ERequestEventInfoDialog_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (gCreationPoint) ERequestEventInfoDialog(static_cast<int>(lua_tonumber(L, 1)), reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(L, 2))));
    }
    return 0;
}

// PC 0x006248A0; PS2 procedure 0x01225568.
void ERequestEventInfoDialog_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ERequestEventInfoDialog::StaticData* data = static_cast<ERequestEventInfoDialog::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}
