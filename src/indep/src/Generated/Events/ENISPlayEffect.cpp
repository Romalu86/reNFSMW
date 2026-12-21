#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Sim/SimEffect.h"
namespace Attrib {
    unsigned int StringToKey(const char*);
    const Collection* FindCollection(unsigned int,unsigned int);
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

// Declaration names: PS2 type record 0x01211EC4.
class ENISPlayEffect : public Event
{
public:
    // Original nested type record 0x01211EB8.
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

// PC 006232C0; native effect class key and coordinate transforms.
#pragma optimize("w", on)
ENISPlayEffect::~ENISPlayEffect()
{
    if (fEffect) {
        const Attrib::Collection* effect=Attrib::FindCollection(0xEBCEE74Cu,Attrib::StringToKey(fEffect));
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

// PC 0x00623270; PS2 procedure 0x01211EF4.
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

// PC 0x00623370; PS2 procedure 0x012121E8.
const char* ENISPlayEffect::GetEventName() const
{
    return "ENISPlayEffect";
}


// PC 0x0062E6E0; PS2 procedure 0x01212260.
void ENISPlayEffect_MakeEvent_Callback(const void* staticData)
{
    const ENISPlayEffect::StaticData* data = static_cast<const ENISPlayEffect::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISPlayEffect) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISPlayEffect(data->fEffect, data->fPositionX, data->fPositionY, data->fPositionZ, data->fMagnitudeX, data->fMagnitudeY, data->fMagnitudeZ);
}

// PC 0x0062E740; PS2 procedure 0x012122D8.
int ENISPlayEffect_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 7)
    {
        new (gCreationPoint) ENISPlayEffect(lua_tostring(luaState, 1), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))), static_cast<float>((lua_tonumber(luaState, 5))), static_cast<float>((lua_tonumber(luaState, 6))), static_cast<float>((lua_tonumber(luaState, 7))));
    }
    return 0;
}

// PC 0x00623380; PS2 procedure 0x01212380.
void ENISPlayEffect_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISPlayEffect::StaticData* data = static_cast<ENISPlayEffect::StaticData*>(staticData);
    new (&data->fEffect) CARP::TagReference(context);
}
