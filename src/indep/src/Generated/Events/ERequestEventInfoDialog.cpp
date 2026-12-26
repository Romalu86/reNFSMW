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

class ERequestEventInfoDialog : public Event
{
public:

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

#pragma optimize("w", on)
ERequestEventInfoDialog::~ERequestEventInfoDialog()
{
    cFEng::Get()->QueuePackagePush("EngageEventDialog.fng",
        static_cast<int>(reinterpret_cast<std::uintptr_t>(fRaceActivity)),0,false);
}
#pragma optimize("", on)

ERequestEventInfoDialog::ERequestEventInfoDialog(int pJoyPort, GRuntimeInstance* pRaceActivity)
    : Event(16),
      fJoyPort(pJoyPort),
      fRaceActivity(pRaceActivity)
{
}

const char* ERequestEventInfoDialog::GetEventName() const
{
    return "ERequestEventInfoDialog";
}

void ERequestEventInfoDialog_MakeEvent_Callback(const void* staticData)
{
    const ERequestEventInfoDialog::StaticData* data = static_cast<const ERequestEventInfoDialog::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERequestEventInfoDialog) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERequestEventInfoDialog(data->fJoyPort, data->fRaceActivity);
}

int ERequestEventInfoDialog_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ERequestEventInfoDialog(static_cast<int>(lua_tonumber(luaState, 1)), reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(luaState, 2))));
    }
    return 0;
}

void ERequestEventInfoDialog_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ERequestEventInfoDialog::StaticData* data = static_cast<ERequestEventInfoDialog::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}
