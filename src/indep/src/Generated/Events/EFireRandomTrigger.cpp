#include "../../Identifiers/MathValues.hpp"
#include "../../world/WTrigger.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class EFireRandomTrigger : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger1;
        float fChance1;
        CARP::Trigger* fTrigger2;
        float fChance2;
        CARP::Trigger* fTrigger3;
        float fChance3;
        CARP::Trigger* fTrigger4;
        float fChance4;
    };
    EFireRandomTrigger(CARP::Trigger* pTrigger1, float pChance1, CARP::Trigger* pTrigger2, float pChance2, CARP::Trigger* pTrigger3, float pChance3, CARP::Trigger* pTrigger4, float pChance4, unsigned int phSimable);
    virtual ~EFireRandomTrigger();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger1;
    float fChance1;
    CARP::Trigger* fTrigger2;
    float fChance2;
    CARP::Trigger* fTrigger3;
    float fChance3;
    CARP::Trigger* fTrigger4;
    float fChance4;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EFireRandomTrigger::EFireRandomTrigger(CARP::Trigger* pTrigger1, float pChance1, CARP::Trigger* pTrigger2, float pChance2, CARP::Trigger* pTrigger3, float pChance3, CARP::Trigger* pTrigger4, float pChance4, unsigned int phSimable)
    : Event(48),
      fTrigger1(pTrigger1),
      fChance1(pChance1),
      fTrigger2(pTrigger2),
      fChance2(pChance2),
      fTrigger3(pTrigger3),
      fChance3(pChance3),
      fTrigger4(pTrigger4),
      fChance4(pChance4),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EFireRandomTrigger::GetEventName() const
{
    return "EFireRandomTrigger";
}

void EFireRandomTrigger_MakeEvent_Callback(const void* staticData)
{
    const EFireRandomTrigger::StaticData* data = static_cast<const EFireRandomTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EFireRandomTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EFireRandomTrigger(data->fTrigger1, data->fChance1, data->fTrigger2, data->fChance2, data->fTrigger3, data->fChance3, data->fTrigger4, data->fChance4, gEventDynamicData.fhSimable);
}

int EFireRandomTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 8)
    {
        new (gCreationPoint) EFireRandomTrigger(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))), reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 5))), static_cast<float>((lua_tonumber(luaState, 6))), reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 7))), static_cast<float>((lua_tonumber(luaState, 8))), gEventDynamicData.fhSimable);
    }
    return 0;
}

void EFireRandomTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EFireRandomTrigger::StaticData* data = static_cast<EFireRandomTrigger::StaticData*>(staticData);
    new (&data->fTrigger1) CARP::TagReference(context);
    new (&data->fTrigger2) CARP::TagReference(context);
    new (&data->fTrigger3) CARP::TagReference(context);
    new (&data->fTrigger4) CARP::TagReference(context);
}

#include "../../Render/Common/RRandom.h"

EFireRandomTrigger::~EFireRandomTrigger()
{
    const unsigned int randtemp = RRandom::fastRandom * RRandom::randSeed;
    const int sample = ((static_cast<int>(randtemp) >> 8) & SIM_RANDOM_SAMPLE_MASK);
    RRandom::fastRandom = randtemp & SIM_RANDOM_STATE_MASK;
    const float amount = (static_cast<float>(sample) * 100.0f) * (1.0f / 65536.0f);
    const float cum1 = fChance1;
    const float sum2 = static_cast<float>(cum1) + fChance2;
    const float cum2 = static_cast<float>(sum2);
    const float cum3 = static_cast<float>(sum2 + fChance3);
    CARP::Trigger* fTrigger = 0;
    if (amount <= cum1)
        fTrigger = fTrigger1;
    else if (amount <= cum2)
        fTrigger = fTrigger2;
    else if (amount <= cum3)
        fTrigger = fTrigger3;
    else if (static_cast<float>(cum3) + fChance4 >= amount)
        fTrigger = fTrigger4;
    if (fTrigger)
        static_cast<WTrigger*>(fTrigger)->FireEvents(reinterpret_cast<HSIMABLE__*>(fhSimable));
}
