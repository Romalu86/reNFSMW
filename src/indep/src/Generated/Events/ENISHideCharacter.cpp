#include "../../interfaces/simactivities/INIS.h"
#include "../../animation/AnimScene.hpp"
#include "../../world/WorldModel.hpp"
#include "../../../bware/inc/bware.hpp"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

class ENISHideCharacter : public Event
{
public:
    // Original nested type record 0x0120EDC8.
    struct StaticData : public Event::StaticData
    {
        const char* fAnimModelName;
        int fAnimShow;
    };
    ENISHideCharacter(const char* pAnimModelName, int pAnimShow);
    virtual ~ENISHideCharacter();
    virtual const char* GetEventName() const;
private:
    const char* fAnimModelName;
    int fAnimShow;
};

#pragma optimize("w", on)
ENISHideCharacter::~ENISHideCharacter()
{
}
#pragma optimize("", on)

const char* ENISHideCharacter::GetEventName() const
{
    return "ENISHideCharacter";
}


void ENISHideCharacter_MakeEvent_Callback(const void* staticData)
{
    const ENISHideCharacter::StaticData* data = static_cast<const ENISHideCharacter::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISHideCharacter))) ENISHideCharacter(data->fAnimModelName, data->fAnimShow);
}

int ENISHideCharacter_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISHideCharacter))) ENISHideCharacter(lua_tostring(L, 1), static_cast<int>(lua_tonumber(L, 2)));
    }
    return 0;
}

void ENISHideCharacter_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISHideCharacter::StaticData* data = static_cast<ENISHideCharacter::StaticData*>(staticData);
    new (&data->fAnimModelName) CARP::TagReference(context);
}



ENISHideCharacter::ENISHideCharacter(const char* pAnimModelName, int pAnimShow)
    : Event(16), fAnimModelName(pAnimModelName), fAnimShow(pAnimShow)
{
    if (fAnimModelName && bStrLen(fAnimModelName)!=0 && INIS::Get())
    {
        if (INIS::Get()->GetAnimScene())
        {
            CAnimScene* scene = INIS::Get()->GetAnimScene();
            IAnimEntity* entity = scene->GetAnimEntityWithModelName(fAnimModelName);
            if (entity && entity->GetWorldModel())
            {
                const bool enabled = fAnimShow != 0;
                entity->GetWorldModel()->SetEnabledFlag(enabled);
            }
        }
    }
}
