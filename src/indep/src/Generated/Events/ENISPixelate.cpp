#include "../../world/FacePixelate.hpp"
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

class ENISPixelate : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fEnable;
        float fWidth;
        float fHeight;
    };
    ENISPixelate(int pEnable, float pWidth, float pHeight);
    virtual ~ENISPixelate();
    virtual const char* GetEventName() const;
private:
    int fEnable;
    float fWidth;
    float fHeight;
};

#pragma optimize("w", on)
ENISPixelate::~ENISPixelate()
{
}
#pragma optimize("", on)

const char* ENISPixelate::GetEventName() const
{
    return "ENISPixelate";
}

void ENISPixelate_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISPixelate_MakeEvent_Callback(const void* staticData)
{
    const ENISPixelate::StaticData* data = static_cast<const ENISPixelate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISPixelate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISPixelate(data->fEnable, data->fWidth, data->fHeight);
}

int ENISPixelate_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        new (gCreationPoint) ENISPixelate(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<float>(lua_tonumber(luaState, 3)));
    }
    return 0;
}

ENISPixelate::ENISPixelate(int pEnable, float pWidth, float pHeight)
    : Event(32), fEnable(pEnable), fWidth(pWidth), fHeight(pHeight)
{
    if (fEnable == 0)
    {
        FacePixelation::mPixelationOn = false;
        return;
    }
    FacePixelation::mPixelationOn = true;
    const float height = fHeight;
    FacePixelation::mWidth = fWidth;
    FacePixelation::mHeight = height;
}
