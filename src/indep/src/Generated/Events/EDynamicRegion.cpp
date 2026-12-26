extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../world/TrackPath.hpp"
#include "../../../libs/support/utility/UMath.h"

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

class EDynamicRegion : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fOn;
    };
    EDynamicRegion(int pOn, UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable);
    virtual ~EDynamicRegion();
    virtual const char* GetEventName() const;
private:
    int fOn;
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EDynamicRegion::~EDynamicRegion()
{
    __declspec(align(8)) bVector2 pos2d(fPosition.z, -fPosition.x);
    TrackPathZone* zone=TheTrackPathManager.FindZone(&pos2d,static_cast<eTrackPathZoneType>(10),0);
    while (zone) {
        zone->SetVisitInfo(fOn!=0);
        zone=TheTrackPathManager.FindZone(&pos2d,static_cast<eTrackPathZoneType>(10),zone);
    }
}
#pragma optimize("", on)

EDynamicRegion::EDynamicRegion(int pOn, UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable)
    : Event(64),
      fOn(pOn),
      fPosition(pPosition),
      fVector(pVector),
      fVelocity(pVelocity),
      fhSimable(phSimable)
{
}

const char* EDynamicRegion::GetEventName() const
{
    return "EDynamicRegion";
}

void EDynamicRegion_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDynamicRegion_MakeEvent_Callback(const void* staticData)
{
    const EDynamicRegion::StaticData* data = static_cast<const EDynamicRegion::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDynamicRegion) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDynamicRegion(data->fOn, gEventDynamicData.fPosition, gEventDynamicData.fVector, gEventDynamicData.fVelocity, gEventDynamicData.fhSimable);
}

int EDynamicRegion_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EDynamicRegion) + 15U) & ~15U;
        if (memory)
            ::new (memory) EDynamicRegion(static_cast<int>(lua_tonumber(luaState, 1)), gEventDynamicData.fPosition, gEventDynamicData.fVector, gEventDynamicData.fVelocity, gEventDynamicData.fhSimable);
    }
    return 0;
}
