void StartCopDoorAnim(int door,float startPos,float AnimLength,float endPos);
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

class ENISCopCarDoors : public Event
{
public:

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

#pragma optimize("w", on)
ENISCopCarDoors::~ENISCopCarDoors()
{
}
#pragma optimize("", on)

const char* ENISCopCarDoors::GetEventName() const
{
    return "ENISCopCarDoors";
}

void ENISCopCarDoors_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCopCarDoors_MakeEvent_Callback(const void* staticData)
{
    const ENISCopCarDoors::StaticData* data = static_cast<const ENISCopCarDoors::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCopCarDoors))) ENISCopCarDoors(data->fCarDoor, data->fCarDoorPos, data->fCarDoorAnimLength, data->fCarDoorEndPos);
}

int ENISCopCarDoors_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (static_cast<int>(sizeof(ENISCopCarDoors))) ENISCopCarDoors(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<float>(lua_tonumber(luaState, 3)), static_cast<float>(lua_tonumber(luaState, 4)));
    }
    return 0;
}

ENISCopCarDoors::ENISCopCarDoors(int pCarDoor, float pCarDoorPos, float pCarDoorAnimLength, float pCarDoorEndPos)
    : Event(32), fCarDoor(pCarDoor), fCarDoorPos(pCarDoorPos), fCarDoorAnimLength(pCarDoorAnimLength), fCarDoorEndPos(pCarDoorEndPos)
{
    if (fCarDoor >= 0 && fCarDoor < 4)
        StartCopDoorAnim(fCarDoor,fCarDoorPos,fCarDoorAnimLength,fCarDoorEndPos);
}
