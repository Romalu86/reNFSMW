#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../generated/messages/MGamePlayMoment.h"
namespace Attrib { unsigned int StringToKey(const char* str); }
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

#include "EMomentStrm.h"

#pragma optimize("w", on)
EMomentStrm::~EMomentStrm()
{
    if (!fAttribKey && fAttribStrm) fAttribKey=Attrib::StringToKey(fAttribStrm);
    const UCrc32 pc_moment_port("MomentStrm");
    MGamePlayMoment(fPosition,fVector,fVelocity,fhSimable,fAttribKey).Send(pc_moment_port);
}
#pragma optimize("", on)

EMomentStrm::EMomentStrm(UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable, const char* pAttribStrm, unsigned int pAttribKey)
    : Event(80),
      fPosition(pPosition),
      fVector(pVector),
      fVelocity(pVelocity),
      fhSimable(phSimable),
      fAttribStrm(pAttribStrm),
      fAttribKey(pAttribKey)
{
}

const char* EMomentStrm::GetEventName() const
{
    return "EMomentStrm";
}

void EMomentStrm_MakeEvent_Callback(const void* staticData)
{
    const EMomentStrm::StaticData* data = static_cast<const EMomentStrm::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EMomentStrm) + 15U) & ~15U;
    if (memory)
        ::new (memory) EMomentStrm(gEventDynamicData.fPosition, gEventDynamicData.fVector, gEventDynamicData.fVelocity, gEventDynamicData.fhSimable, data->fAttribStrm, data->fAttribKey);
}

int EMomentStrm_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EMomentStrm) + 15U) & ~15U;
        if (memory)
            ::new (memory) EMomentStrm(gEventDynamicData.fPosition, gEventDynamicData.fVector, gEventDynamicData.fVelocity, gEventDynamicData.fhSimable, lua_tostring(luaState, 1), reinterpret_cast<unsigned int>(const_cast<char*>(lua_tostring(luaState, 2))));
    }
    return 0;
}

void EMomentStrm_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EMomentStrm::StaticData* data = static_cast<EMomentStrm::StaticData*>(staticData);
    new (&data->fAttribStrm) CARP::TagReference(context);
}

void* __fastcall InitializeJackKnifeMoment(void* memory,void* unusedContext,UMath::Vector4 position,
    UMath::Vector4 direction,UMath::Vector4 velocity,unsigned int simable,
    const char* attribute,unsigned int key)
{

    return ::new(memory) EMomentStrm(position,direction,velocity,simable,attribute,key);
}
