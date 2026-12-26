#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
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

class EEnableCollisionElement : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fEnable;
        CARP::CollisionObject* fColElement;
    };
    EEnableCollisionElement(int pEnable, CARP::CollisionObject* pColElement);
    virtual ~EEnableCollisionElement();
    virtual const char* GetEventName() const;
private:
    int fEnable;
    CARP::CollisionObject* fColElement;
};

#pragma optimize("w", on)
EEnableCollisionElement::~EEnableCollisionElement()
{
    if(fColElement) {
        if(fEnable) fColElement->Enable();
        else fColElement->Disable();
    }
}
#pragma optimize("", on)

EEnableCollisionElement::EEnableCollisionElement(int pEnable, CARP::CollisionObject* pColElement)
    : Event(16),
      fEnable(pEnable),
      fColElement(pColElement)
{
}

const char* EEnableCollisionElement::GetEventName() const
{
    return "EEnableCollisionElement";
}

void EEnableCollisionElement_MakeEvent_Callback(const void* staticData)
{
    const EEnableCollisionElement::StaticData* data = static_cast<const EEnableCollisionElement::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableCollisionElement) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableCollisionElement(data->fEnable, data->fColElement);
}

int EEnableCollisionElement_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) EEnableCollisionElement(static_cast<int>(lua_tonumber(luaState, 1)), reinterpret_cast<CARP::CollisionObject*>(const_cast<char*>(lua_tostring(luaState, 2))));
    }
    return 0;
}

void EEnableCollisionElement_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnableCollisionElement::StaticData* data = static_cast<EEnableCollisionElement::StaticData*>(staticData);
    new (&data->fColElement) CARP::TagReference(context);
}
