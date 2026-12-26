#include "../../Identifiers/Attributes.hpp"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Sim/SimEffect.h"
namespace Attrib {
    unsigned int StringToKey(const char* str);
    const Collection* FindCollection(unsigned int classKey,unsigned int collectionKey);
}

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

class ENISPlayEffect : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fEffect;
        float fPositionX;
        float fPositionY;
        float fPositionZ;
        float fMagnitudeX;
        float fMagnitudeY;
        float fMagnitudeZ;
    };
    ENISPlayEffect(const char* pEffect, float pPositionX, float pPositionY, float pPositionZ, float pMagnitudeX, float pMagnitudeY, float pMagnitudeZ);
    virtual ~ENISPlayEffect();
    virtual const char* GetEventName() const;
private:
    const char* fEffect;
    float fPositionX;
    float fPositionY;
    float fPositionZ;
    float fMagnitudeX;
    float fMagnitudeY;
    float fMagnitudeZ;
};

#pragma optimize("w", on)
ENISPlayEffect::~ENISPlayEffect()
{
    if (fEffect) {
        const Attrib::Collection* effect=Attrib::FindCollection(ATTR_CLASS_EFFECTS,Attrib::StringToKey(fEffect));
        if (effect) {
            UMath::Vector3 magnitude;
            magnitude.x=-fMagnitudeY;
            magnitude.y=fMagnitudeZ;
            magnitude.z=fMagnitudeX;
            UMath::Vector3 position;
            position.x=-fPositionY;
            position.y=fPositionZ;
            position.z=fPositionX;
            Sim::Effect::Fire(effect,position,magnitude,0,0,0,0);
        }
    }
}
#pragma optimize("", on)

ENISPlayEffect::ENISPlayEffect(const char* pEffect, float pPositionX, float pPositionY, float pPositionZ, float pMagnitudeX, float pMagnitudeY, float pMagnitudeZ)
    : Event(48),
      fEffect(pEffect),
      fPositionX(pPositionX),
      fPositionY(pPositionY),
      fPositionZ(pPositionZ),
      fMagnitudeX(pMagnitudeX),
      fMagnitudeY(pMagnitudeY),
      fMagnitudeZ(pMagnitudeZ)
{
}

const char* ENISPlayEffect::GetEventName() const
{
    return "ENISPlayEffect";
}

void ENISPlayEffect_MakeEvent_Callback(const void* staticData)
{
    const ENISPlayEffect::StaticData* data = static_cast<const ENISPlayEffect::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISPlayEffect) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISPlayEffect(data->fEffect, data->fPositionX, data->fPositionY, data->fPositionZ, data->fMagnitudeX, data->fMagnitudeY, data->fMagnitudeZ);
}

int ENISPlayEffect_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 7)
    {
        new (gCreationPoint) ENISPlayEffect(lua_tostring(luaState, 1), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))), static_cast<float>((lua_tonumber(luaState, 5))), static_cast<float>((lua_tonumber(luaState, 6))), static_cast<float>((lua_tonumber(luaState, 7))));
    }
    return 0;
}

void ENISPlayEffect_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISPlayEffect::StaticData* data = static_cast<ENISPlayEffect::StaticData*>(staticData);
    new (&data->fEffect) CARP::TagReference(context);
}
