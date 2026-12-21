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

// Declaration names: PS2 type record 0x0120FC8C.
class ENISMotionBlur : public Event
{
public:
    // Original nested type record 0120FC80; native payload offset4.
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

// PC 0x00622F10; PS2 procedure 0x0120FDD0.
#pragma optimize("w", on)
ENISMotionBlur::~ENISMotionBlur()
{
}
#pragma optimize("", on)

// PC 00622EE0; complete 12-byte object, allocator span16.
ENISMotionBlur::ENISMotionBlur(int pEnableMotionBlur)
    : Event(16),fEnableMotionBlur(pEnableMotionBlur)
{
    NISMotionBlurEnabled=pEnableMotionBlur!=0;
}

// PC 0062E320; inherited original Event allocator and complete constructor.
void ENISMotionBlur_MakeEvent_Callback(const void* staticData)
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISMotionBlur) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISMotionBlur(static_cast<const ENISMotionBlur::StaticData*>(staticData)->fEnableMotionBlur);
}

// PC 0062E360; argument evaluation remains within the allocation expression.
int ENISMotionBlur_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState)==1)
        new (gCreationPoint) ENISMotionBlur(static_cast<int>(lua_tonumber(luaState,1)));
    return 0;
}



// PC 0x00622F20; PS2 procedure 0x0120FE48.
const char* ENISMotionBlur::GetEventName() const
{
    return "ENISMotionBlur";
}

// PC 0x00622F30; PS2 procedure 0x0120FFD4.
void ENISMotionBlur_ResolveEvent_Callback(void* data , const UGroup* context )
{
}
