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
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
void SoundPause(bool,eSNDPAUSE_REASON);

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

// Declaration names: PS2 type record 0x011F3888.
class ECameraPhotoFinish : public Event
{
public:
    // Original nested type record 0x011F387C.
    struct StaticData : public Event::StaticData
    {
    };
    ECameraPhotoFinish();
    virtual ~ECameraPhotoFinish();
    virtual const char* GetEventName() const;
};

// PC 00640410; IVisualTreatment::Get is an original named dependency.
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

// PC 0x00620F20; PS2 procedure 0x011F38B8.
ECameraPhotoFinish::ECameraPhotoFinish()
    : Event(16)
{
}

// PC 0x00620F30; PS2 procedure 0x011F3C30.
const char* ECameraPhotoFinish::GetEventName() const
{
    return "ECameraPhotoFinish";
}

// PC 0x00620F40; PS2 procedure 0x011F3DBC.
void ECameraPhotoFinish_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062B0A0; PS2 procedure 0x011F3CA8.
void ECameraPhotoFinish_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECameraPhotoFinish) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECameraPhotoFinish();
}

// PC 0x0062B0D0; PS2 procedure 0x011F3D20.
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
