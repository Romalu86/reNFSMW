#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
extern "C" {
#include <lua.h>
}
extern bool NISMotionBlurEnabled;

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

class ENISMotionBlur : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fEnableMotionBlur;
    };
    ENISMotionBlur(int pEnableMotionBlur);
    virtual ~ENISMotionBlur();
    virtual const char* GetEventName() const;
private:
    int fEnableMotionBlur;
};

#pragma optimize("w", on)
ENISMotionBlur::~ENISMotionBlur()
{
}
#pragma optimize("", on)

ENISMotionBlur::ENISMotionBlur(int pEnableMotionBlur)
    : Event(16),fEnableMotionBlur(pEnableMotionBlur)
{
    NISMotionBlurEnabled=pEnableMotionBlur!=0;
}

void ENISMotionBlur_MakeEvent_Callback(const void* staticData)
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISMotionBlur) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISMotionBlur(static_cast<const ENISMotionBlur::StaticData*>(staticData)->fEnableMotionBlur);
}

int ENISMotionBlur_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState)==1)
        new (gCreationPoint) ENISMotionBlur(static_cast<int>(lua_tonumber(luaState,1)));
    return 0;
}

const char* ENISMotionBlur::GetEventName() const
{
    return "ENISMotionBlur";
}

void ENISMotionBlur_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}
