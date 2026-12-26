#include <new>
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"
#include "../../Main/EventDynamicData.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"

extern char* gCreationPoint;

class EForceCarStop : public Event
{
public:
    struct StaticData : public Event::StaticData { int fStopInstantly; };
    EForceCarStop(int pStopInstantly,unsigned int phSimable);
    virtual ~EForceCarStop();
    virtual const char* GetEventName() const;
private:
    int fStopInstantly;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EForceCarStop::EForceCarStop(int pStopInstantly,unsigned int phSimable)
: Event(16),fStopInstantly(pStopInstantly),fhSimable(phSimable)
{}
#pragma optimize("", on)

EForceCarStop::~EForceCarStop()
{
    ISimable* isimable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if(isimable)
    {
        IVehicle* vehicle;
        isimable->PcQueryInterface<IVehicle>(&vehicle);
        if(vehicle)vehicle->ForceStopOn(static_cast<char>(fStopInstantly?3:1));
    }
}

const char* EForceCarStop::GetEventName() const
{ return "EForceCarStop"; }

void EForceCarStop_MakeEvent_Callback(const void* staticData)
{
    void* memory=gCreationPoint;
    gCreationPoint += (sizeof(EForceCarStop) + 15U) & ~15U;
    if(memory)
    {
        const unsigned int phSimable=gEventDynamicData.fhSimable;
        const EForceCarStop::StaticData* data=static_cast<const EForceCarStop::StaticData*>(staticData);
        ::new(memory) EForceCarStop(data->fStopInstantly,phSimable);
    }
}

int EForceCarStop_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EForceCarStop(static_cast<int>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

void EForceCarStop_ResolveEvent_Callback(void* staticData,const UGroup* context) {}
