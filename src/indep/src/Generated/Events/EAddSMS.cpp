extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Gameplay/GManager.h"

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

// Declaration names: PS2 type record 0x011E8EA8.
class EAddSMS : public Event
{
public:
    // Original nested type record 0x011E8E9C.
    struct StaticData : public Event::StaticData
    {
        int fNumber;
    };
    EAddSMS(int pNumber);
    virtual ~EAddSMS();
    virtual const char* GetEventName() const;
private:
    int fNumber;
};

// PC00620290..006202E4; dispatch occurs during event destruction.
#pragma optimize("w", on)
EAddSMS::~EAddSMS()
{
    if(GManager::Exists()) GManager::Get().AddSMS(fNumber);
}
#pragma optimize("", on)

// PC 0x00620270; PS2 procedure 0x011E8ED8.
EAddSMS::EAddSMS(int pNumber)
    : Event(16),
      fNumber(pNumber)
{
}

// PC 0x006202F0; PS2 procedure 0x011E91D8.
const char* EAddSMS::GetEventName() const
{
    return "EAddSMS";
}

// PC 0x00620300; PS2 procedure 0x011E9364.
void EAddSMS_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062A6D0; PS2 procedure 0x011E9250.
void EAddSMS_MakeEvent_Callback(const void* staticData)
{
    const EAddSMS::StaticData* data = static_cast<const EAddSMS::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAddSMS) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAddSMS(data->fNumber);
}

// PC 0x0062A700; PS2 procedure 0x011E92C8.
int EAddSMS_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EAddSMS(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}
