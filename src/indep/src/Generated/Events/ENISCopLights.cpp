extern bool gTWEAKER_NISLightEnabled;
extern float gTWEAKER_NISLightIntensity,gTWEAKER_NISLightPosX,gTWEAKER_NISLightPosY,gTWEAKER_NISLightPosZ;
extern "C" {
#include <lua.h>
}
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

class ENISCopLights : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fEnable;
        float fLightIntensity;
        float fLightPosX;
        float fLightPosY;
        float fLightPosZ;
    };
    ENISCopLights(int pEnable, float pLightIntensity, float pLightPosX, float pLightPosY, float pLightPosZ);
    virtual ~ENISCopLights();
    virtual const char* GetEventName() const;
private:
    int fEnable;
    float fLightIntensity;
    float fLightPosX;
    float fLightPosY;
    float fLightPosZ;
};

#pragma optimize("w", on)
ENISCopLights::~ENISCopLights()
{
}
#pragma optimize("", on)

const char* ENISCopLights::GetEventName() const
{
    return "ENISCopLights";
}

void ENISCopLights_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCopLights_MakeEvent_Callback(const void* staticData)
{
    const ENISCopLights::StaticData* data = static_cast<const ENISCopLights::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISCopLights) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISCopLights(data->fEnable, data->fLightIntensity, data->fLightPosX, data->fLightPosY, data->fLightPosZ);
}

int ENISCopLights_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 5)
    {
        new (gCreationPoint) ENISCopLights(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<float>(lua_tonumber(luaState, 3)), static_cast<float>(lua_tonumber(luaState, 4)), static_cast<float>(lua_tonumber(luaState, 5)));
    }
    return 0;
}

ENISCopLights::ENISCopLights(int pEnable, float pLightIntensity, float pLightPosX, float pLightPosY, float pLightPosZ)
    : Event(32), fEnable(pEnable), fLightIntensity(pLightIntensity), fLightPosX(pLightPosX), fLightPosY(pLightPosY), fLightPosZ(pLightPosZ)
{
    gTWEAKER_NISLightEnabled=fEnable!=0;
    if (fEnable!=0)
    {
        gTWEAKER_NISLightIntensity=fLightIntensity;
        gTWEAKER_NISLightPosX=fLightPosX;
        gTWEAKER_NISLightPosY=fLightPosY;
        gTWEAKER_NISLightPosZ=fLightPosZ;
    }
}
