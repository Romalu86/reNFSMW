
void StartCopDoorAnim(int,float,float,float);
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

// Declaration names: PS2 type record 0x0120CD70.
class ENISCopCarDoors : public Event
{
public:
    // Original nested type record 0x0120CD64.
    struct StaticData : public Event::StaticData
    {
        int fCarDoor;
        float fCarDoorPos;
        float fCarDoorAnimLength;
        float fCarDoorEndPos;
    };
    ENISCopCarDoors(int pCarDoor, float pCarDoorPos, float pCarDoorAnimLength, float pCarDoorEndPos);
    virtual ~ENISCopCarDoors();
    virtual const char* GetEventName() const;
private:
    int fCarDoor;
    float fCarDoorPos;
    float fCarDoorAnimLength;
    float fCarDoorEndPos;
};

// PC 0x00622BF0; PS2 procedure 0x0120CF50.
#pragma optimize("w", on)
ENISCopCarDoors::~ENISCopCarDoors()
{
}
#pragma optimize("", on)

// PC 0x00622C00; PS2 procedure 0x0120CFC8.
const char* ENISCopCarDoors::GetEventName() const
{
    return "ENISCopCarDoors";
}

// PC 0x00622C10; PS2 procedure 0x0120D160.
void ENISCopCarDoors_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DB20; PS2 procedure 0x0120D040.
void ENISCopCarDoors_MakeEvent_Callback(const void* staticData)
{
    const ENISCopCarDoors::StaticData* data = static_cast<const ENISCopCarDoors::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCopCarDoors))) ENISCopCarDoors(data->fCarDoor, data->fCarDoorPos, data->fCarDoorAnimLength, data->fCarDoorEndPos);
}

// PC 0x0062DB80; PS2 procedure 0x0120D0B8.
int ENISCopCarDoors_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 4)
    {
        new (static_cast<int>(sizeof(ENISCopCarDoors))) ENISCopCarDoors(static_cast<int>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)), static_cast<float>(lua_tonumber(L, 4)));
    }
    return 0;
}

// Complete original PC operation 0x622b60; typed C++ control/data/lifetime.
ENISCopCarDoors::ENISCopCarDoors(int pCarDoor, float pCarDoorPos, float pCarDoorAnimLength, float pCarDoorEndPos)
    : Event(32), fCarDoor(pCarDoor), fCarDoorPos(pCarDoorPos), fCarDoorAnimLength(pCarDoorAnimLength), fCarDoorEndPos(pCarDoorEndPos)
{
    if (fCarDoor >= 0 && fCarDoor < 4)
        StartCopDoorAnim(fCarDoor,fCarDoorPos,fCarDoorAnimLength,fCarDoorEndPos);
}
