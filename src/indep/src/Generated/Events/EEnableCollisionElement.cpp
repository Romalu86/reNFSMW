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

// Declaration names: PS2 type record 0x011FA524.
class EEnableCollisionElement : public Event
{
public:
    // Original nested type record 0x011FA518.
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

// PC00621840..0062186A; zero disables, every nonzero value enables.
#pragma optimize("w", on)
EEnableCollisionElement::~EEnableCollisionElement()
{
    if(fColElement) {
        if(fEnable) fColElement->Enable();
        else fColElement->Disable();
    }
}
#pragma optimize("", on)

// PC 0x00621820; PS2 procedure 0x011FA554.
EEnableCollisionElement::EEnableCollisionElement(int pEnable, CARP::CollisionObject* pColElement)
    : Event(16),
      fEnable(pEnable),
      fColElement(pColElement)
{
}

// PC 0x00621870; PS2 procedure 0x011FA860.
const char* EEnableCollisionElement::GetEventName() const
{
    return "EEnableCollisionElement";
}


// PC 0x0062BF80; PS2 procedure 0x011FA8D8.
void EEnableCollisionElement_MakeEvent_Callback(const void* staticData)
{
    const EEnableCollisionElement::StaticData* data = static_cast<const EEnableCollisionElement::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableCollisionElement) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableCollisionElement(data->fEnable, data->fColElement);
}

// PC 0x0062BFC0; PS2 procedure 0x011FA950.
int EEnableCollisionElement_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (gCreationPoint) EEnableCollisionElement(static_cast<int>(lua_tonumber(L, 1)), reinterpret_cast<CARP::CollisionObject*>(const_cast<char*>(lua_tostring(L, 2))));
    }
    return 0;
}

// PC 0x00621880; PS2 procedure 0x011FA9EC.
void EEnableCollisionElement_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnableCollisionElement::StaticData* data = static_cast<EEnableCollisionElement::StaticData*>(staticData);
    new (&data->fColElement) CARP::TagReference(context);
}
