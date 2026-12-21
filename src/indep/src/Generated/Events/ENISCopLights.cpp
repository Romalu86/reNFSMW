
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

// Declaration names: PS2 type record 0x0120D1E4.
class ENISCopLights : public Event
{
public:
    // Original nested type record 0x0120D1D8.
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

// PC 0x00622C90; PS2 procedure 0x0120D3E8.
#pragma optimize("w", on)
ENISCopLights::~ENISCopLights()
{
}
#pragma optimize("", on)

// PC 0x00622CA0; PS2 procedure 0x0120D460.
const char* ENISCopLights::GetEventName() const
{
    return "ENISCopLights";
}

// PC 0x00622CB0; PS2 procedure 0x0120D5F8.
void ENISCopLights_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DC70; PS2 procedure 0x0120D4D8.
void ENISCopLights_MakeEvent_Callback(const void* staticData)
{
    const ENISCopLights::StaticData* data = static_cast<const ENISCopLights::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISCopLights) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISCopLights(data->fEnable, data->fLightIntensity, data->fLightPosX, data->fLightPosY, data->fLightPosZ);
}

// PC 0x0062DCB0; PS2 procedure 0x0120D550.
int ENISCopLights_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 5)
    {
        new (gCreationPoint) ENISCopLights(static_cast<int>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)), static_cast<float>(lua_tonumber(L, 4)), static_cast<float>(lua_tonumber(L, 5)));
    }
    return 0;
}

// Complete original PC operation 0x622c20; typed C++ control/data/lifetime.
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
