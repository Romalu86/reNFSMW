#include "../../Main/EventSequencer.h"
#include "../../interfaces/simmodels/IModel.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UCrc.h"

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

// Declaration names: PS2 type record 0x0121D060.
class EProcessAreaStimulus : public Event
{
public:
    // Original nested type record 0x0121D054.
    struct StaticData : public Event::StaticData
    {
        UCrc32 fSystemName;
        UCrc32 fStimulus;
        UCrc32 fQueueMode;
        float fRadius;
    };
    EProcessAreaStimulus(UCrc32 pSystemName, UCrc32 pStimulus, UCrc32 pQueueMode, float pRadius, UMath::Vector4 pPosition);
    virtual ~EProcessAreaStimulus();
    virtual const char* GetEventName() const;
private:
    UCrc32 fSystemName;
    UCrc32 fStimulus;
    UCrc32 fQueueMode;
    float fRadius;
    UMath::Vector4 fPosition;
};

// PC 0x00623E70; PS2 procedure 0x0121D090.
#pragma optimize("w", on)
EProcessAreaStimulus::EProcessAreaStimulus(UCrc32 pSystemName, UCrc32 pStimulus, UCrc32 pQueueMode, float pRadius, UMath::Vector4 pPosition)
    : Event(48),
      fSystemName(pSystemName),
      fStimulus(pStimulus),
      fQueueMode(pQueueMode),
      fRadius(pRadius),
      fPosition(pPosition)
{
}
#pragma optimize("", on)

// PC 0x00623EC0; PS2 procedure 0x0121D8A0.
const char* EProcessAreaStimulus::GetEventName() const
{
    return "EProcessAreaStimulus";
}

// PC 0x00623ED0; PS2 procedure 0x0121DF84.
void EProcessAreaStimulus_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062FB90; PS2 procedure 0x0121D918.
void EProcessAreaStimulus_MakeEvent_Callback(const void* staticData)
{
    const EProcessAreaStimulus::StaticData* data = static_cast<const EProcessAreaStimulus::StaticData*>(staticData);
    new (gCreationPoint) EProcessAreaStimulus(data->fSystemName, data->fStimulus, data->fQueueMode, data->fRadius, gEventDynamicData.fPosition);
}

// PC 0x0062FC20; PS2 procedure 0x0121DB40.
int EProcessAreaStimulus_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (static_cast<int>(sizeof(EProcessAreaStimulus))) EProcessAreaStimulus(UCrc32(lua_tostring(luaState, 1)), UCrc32(lua_tostring(luaState, 2)), UCrc32(lua_tostring(luaState, 3)), (lua_tonumber(luaState, 4)), gEventDynamicData.fPosition);
    }
    return 0;
}

// Existing native call boundaries; declarations add no definition credit.
class EProcessStimulus : public Event
{
public:
    // Original nested type record 0x0121D03C.
    struct StaticData : public Event::StaticData
    {
        UCrc32 fSystemName;
        UCrc32 fStimulus;
        UCrc32 fQueueMode;
    };
    EProcessStimulus(UCrc32 pSystemName, UCrc32 pStimulus, UCrc32 pQueueMode, unsigned int pEventSeqEngine, unsigned int pEventSeqSystem);
    virtual ~EProcessStimulus();
    virtual const char* GetEventName() const;
private:
    UCrc32 fSystemName;
    UCrc32 fStimulus;
    UCrc32 fQueueMode;
    unsigned int fEventSeqEngine;
    unsigned int fEventSeqSystem;
};

// R26 complete event executor; native 0062FA50..0062FB8E.
EProcessAreaStimulus::~EProcessAreaStimulus()
{
    const float r2 = fRadius * fRadius;
    const UMath::Vector4 pos = fPosition;
    for (IModel** iter = IModel::GetList().begin(); iter != IModel::GetList().end(); ++iter) {
        IModel* model = *iter;
        EventSequencer::IEngine* iengine = model->GetEventSequencer();
        if (iengine) {
            UMath::Matrix4 m;
            model->GetTransform(m);
            const float dy = m.v3.y - pos.y;
            const float dx = m.v3.x - pos.x;
            const float dz = m.v3.z - pos.z;
            if ((dz * dz + dx * dx) + dy * dy < r2)
                new (gCreationPoint) EProcessStimulus(fSystemName, fStimulus, fQueueMode,
                    reinterpret_cast<unsigned int>(iengine->GetInstanceHandle()), 0);
        }
    }
}
