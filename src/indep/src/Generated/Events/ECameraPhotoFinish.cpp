extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../world/VisualTreatment.h"
#include "../../eaxsound/EAXSound.hpp"
enum eSNDCTLSTATE;
void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);
void SoundPause(bool bpause,eSNDPAUSE_REASON esndpause);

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

class ECameraPhotoFinish : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ECameraPhotoFinish();
    virtual ~ECameraPhotoFinish();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
ECameraPhotoFinish::~ECameraPhotoFinish()
{
    if (IPlayer::Count(PLAYER_ALL)<=1 && IPlayer::First(PLAYER_LOCAL)
        && GRaceStatus::Get().GetRacerCount()==2) {
        IVisualTreatment* ivt=IVisualTreatment::Get();
        if (ivt) ivt->TriggerPulse(0.0f);
        if (g_pEAXSound) {
            g_pEAXSound->bPlayCameraSnapShot=true;
            SoundPause(false,static_cast<eSNDPAUSE_REASON>(10));
            SetSoundControlState(false,static_cast<eSNDCTLSTATE>(1),const_cast<char*>("ECameraPhotoFinish"));
        }
    }
}
#pragma optimize("", on)

ECameraPhotoFinish::ECameraPhotoFinish()
    : Event(16)
{
}

const char* ECameraPhotoFinish::GetEventName() const
{
    return "ECameraPhotoFinish";
}

void ECameraPhotoFinish_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ECameraPhotoFinish_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECameraPhotoFinish) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECameraPhotoFinish();
}

int ECameraPhotoFinish_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(ECameraPhotoFinish) + 15U) & ~15U;
        if (memory)
            ::new (memory) ECameraPhotoFinish();
    }
    return 0;
}
