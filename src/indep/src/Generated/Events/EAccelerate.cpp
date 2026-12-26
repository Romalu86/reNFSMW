#include <new>
#include "../../Main/Event.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../world/WTrigger.h"
enum FoundationVideoMode { kFoundationVideoMode_Undefined=0,kFoundationVideoMode_NTSC=1,kFoundationVideoMode_PAL=2,kFoundationVideoMode_PAL60=3,kFoundationVideoMode_NumModes=4 };
FoundationVideoMode GetFoundationVideoMode();
#include "../../../libs/support/utility/UVector.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class EAccelerate : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fAccelerationX;
        float fAccelerationY;
        float fAccelerationZ;
        int fLocalToObject;
        int fLocalToTrigger;
        int fPALOnly;
    };
    EAccelerate(float pAccelerationX, float pAccelerationY, float pAccelerationZ, int pLocalToObject, int pLocalToTrigger, int pPALOnly, unsigned int phSimable, WTrigger* pTrigger);
    virtual ~EAccelerate();
    virtual const char* GetEventName() const;
private:
    float fAccelerationX;
    float fAccelerationY;
    float fAccelerationZ;
    int fLocalToObject;
    int fLocalToTrigger;
    int fPALOnly;
    unsigned int fhSimable;
    WTrigger* fTrigger;
};

#pragma optimize("w", on)
EAccelerate::EAccelerate(float pAccelerationX, float pAccelerationY, float pAccelerationZ, int pLocalToObject, int pLocalToTrigger, int pPALOnly, unsigned int phSimable, WTrigger* pTrigger)
    : Event(48),
      fAccelerationX(pAccelerationX),
      fAccelerationY(pAccelerationY),
      fAccelerationZ(pAccelerationZ),
      fLocalToObject(pLocalToObject),
      fLocalToTrigger(pLocalToTrigger),
      fPALOnly(pPALOnly),
      fhSimable(phSimable),
      fTrigger(pTrigger)
{
}
#pragma optimize("", on)

const char* EAccelerate::GetEventName() const
{
    return "EAccelerate";
}

void EAccelerate_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EAccelerate_MakeEvent_Callback(const void* staticData)
{
    const EAccelerate::StaticData* data = static_cast<const EAccelerate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAccelerate) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAccelerate(data->fAccelerationX, data->fAccelerationY, data->fAccelerationZ, data->fLocalToObject, data->fLocalToTrigger, data->fPALOnly, gEventDynamicData.fhSimable, gEventDynamicData.fTrigger);
}

int EAccelerate_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 6)
    {
        new (gCreationPoint) EAccelerate(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<int>(lua_tonumber(luaState, 4)), static_cast<int>(lua_tonumber(luaState, 5)), static_cast<int>(lua_tonumber(luaState, 6)), gEventDynamicData.fhSimable, gEventDynamicData.fTrigger);
    }
    return 0;
}

EAccelerate::~EAccelerate()
{
    if (fPALOnly && GetFoundationVideoMode()!=kFoundationVideoMode_PAL) return;
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (IRigidBody* body=simable->GetRigidBody())
            {
                UVector3 acceleration(fAccelerationX,fAccelerationY,fAccelerationZ);
                if (fLocalToObject) body->ConvertLocalToWorld(acceleration,false);
                else if (fLocalToTrigger && fTrigger)
                {
                    UMath::Matrix4 transform;
                    fTrigger->MakeMatrix(transform,false,false);
                    acceleration*=transform;
                }
                acceleration*=body->GetMass();
                body->ResolveForce(acceleration);
            }
}
