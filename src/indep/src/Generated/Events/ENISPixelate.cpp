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

// Declaration names: PS2 type record 0x01211918.
class ENISPixelate : public Event
{
public:
    // Original nested type record 0x0121190C.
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

// PC 0x00623240; PS2 procedure 0x01211C18.
#pragma optimize("w", on)
ENISPixelate::~ENISPixelate()
{
}
#pragma optimize("", on)

// PC 0x00623250; PS2 procedure 0x01211C90.
const char* ENISPixelate::GetEventName() const
{
    return "ENISPixelate";
}

// PC 0x00623260; PS2 procedure 0x01211E28.
void ENISPixelate_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062E610; PS2 procedure 0x01211D08.
void ENISPixelate_MakeEvent_Callback(const void* staticData)
{
    const ENISPixelate::StaticData* data = static_cast<const ENISPixelate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISPixelate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISPixelate(data->fEnable, data->fWidth, data->fHeight);
}

// PC 0x0062E640; PS2 procedure 0x01211D80.
int ENISPixelate_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 3)
    {
        new (gCreationPoint) ENISPixelate(static_cast<int>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)));
    }
    return 0;
}

// Complete original PC operation 0x6231f0; typed C++ control/data/lifetime.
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
