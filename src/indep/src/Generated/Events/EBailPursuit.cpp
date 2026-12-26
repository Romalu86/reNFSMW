#include <new>
#include "../../Main/Event.h"
#include "../../speech/SoundAI.h"
#include "../../interfaces/simables/IAI.h"
extern "C" {
#include <lua.h>
}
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

class EBailPursuit : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fPlayAudio;
        int fDisperseCops;
    };
    EBailPursuit(int pPlayAudio, int pDisperseCops);
    virtual ~EBailPursuit();
    virtual const char* GetEventName() const;
private:
    int fPlayAudio;
    int fDisperseCops;
};

#pragma optimize("w", on)
EBailPursuit::EBailPursuit(int pPlayAudio, int pDisperseCops)
    : Event(16),
      fPlayAudio(pPlayAudio),
      fDisperseCops(pDisperseCops)
{
}
#pragma optimize("", on)

const char* EBailPursuit::GetEventName() const
{
    return "EBailPursuit";
}

void EBailPursuit_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EBailPursuit_MakeEvent_Callback(const void* staticData)
{
    const EBailPursuit::StaticData* data = static_cast<const EBailPursuit::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBailPursuit) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBailPursuit(data->fPlayAudio, data->fDisperseCops);
}

int EBailPursuit_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) EBailPursuit(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<int>(lua_tonumber(luaState, 2)));
    }
    return 0;
}

EBailPursuit::~EBailPursuit()
{
    if (fPlayAudio && SoundAI::Get()) SoundAI::Get()->TerminatePursuit(SoundAI::kForcedBail);
    if (fDisperseCops)
        for (IPursuit** pursuit=IPursuit::GetList().begin();pursuit!=IPursuit::GetList().end();++pursuit)
            (*pursuit)->BailPursuit();
}
