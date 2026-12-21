#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../generated/messages/MGamePlayMoment.h"
namespace Attrib { unsigned int StringToKey(const char*); }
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

// Declaration names: PS2 type record 0x01208D44.
#include "EMomentStrm.h"

// PC 00622860; hash the port before reading the message payload.
#pragma optimize("w", on)
EMomentStrm::~EMomentStrm()
{
    if (!fAttribKey && fAttribStrm) fAttribKey=Attrib::StringToKey(fAttribStrm);
    const UCrc32 pc_moment_port("MomentStrm");
    MGamePlayMoment(fPosition,fVector,fVelocity,fhSimable,fAttribKey).Send(pc_moment_port);
}
#pragma optimize("", on)

// PC 0x006227D0; PS2 procedure 0x01208D74.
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

// PC 0x00622950; PS2 procedure 0x01209488.
const char* EMomentStrm::GetEventName() const
{
    return "EMomentStrm";
}


// PC 0x0062D8A0; PS2 procedure 0x01209500.
void EMomentStrm_MakeEvent_Callback(const void* staticData)
{
    const EMomentStrm::StaticData* data = static_cast<const EMomentStrm::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EMomentStrm) + 15U) & ~15U;
    if (memory)
        ::new (memory) EMomentStrm(gEventDynamicData.fPosition, gEventDynamicData.fVector, gEventDynamicData.fVelocity, gEventDynamicData.fhSimable, data->fAttribStrm, data->fAttribKey);
}

// PC 0x0062D950; PS2 procedure 0x01209578.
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

// PC 0x00622960; PS2 procedure 0x01209620.
void EMomentStrm_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EMomentStrm::StaticData* data = static_cast<EMomentStrm::StaticData*>(staticData);
    new (&data->fAttribStrm) CARP::TagReference(context);
}

// Binding to the owning constructor, retaining its full real68-byte geometry
// and Event80-byte allocation record. This ABI bridge earns no source credit.
void* __fastcall InitializeJackKnifeMoment(void* memory,void*,UMath::Vector4 position,
    UMath::Vector4 direction,UMath::Vector4 velocity,unsigned int simable,
    const char* attribute,unsigned int key)
{
    static_assert(sizeof(EMomentStrm)==68,"Native complete moment event extent");
    return ::new(memory) EMomentStrm(position,direction,velocity,simable,attribute,key);
}
