#include "../../../bware/inc/bware.hpp"
#include "../../animation/AnimPlayer.hpp"
#include "../../animation/AnimEntity_WorldEntity.hpp"
class ReplaySnapshot;
class CAnimWorldScene : public bTNode<CAnimWorldScene> {
public:
    CAnimWorldScene(); virtual ~CAnimWorldScene();
    void ClearAllAnimations(); CWorldAnimEntityTree* GetAnimTree(int instance_id);
    CWorldAnimEntityTree* GetAnimTreeFromHash(unsigned int instanceHash); void UpdateTime(float time_step);
    bMatrix4* GetAnimLocation(int SceneID); CWorldAnimEntityTree* InstantiateAnimTree(WorldAnimInstance* instance);
    void DoSnapshot(ReplaySnapshot* snapshot);
private:
    AnimHandle mHandle;
    bTList<CWorldAnimEntityTree> mInstancedAnimTreeList;
};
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

#pragma optimize("w", on)
ENISWorldAnimTrigger::~ENISWorldAnimTrigger()
{
}
#pragma optimize("", on)

const char* ENISWorldAnimTrigger::GetEventName() const
{
    return "ENISWorldAnimTrigger";
}

void ENISWorldAnimTrigger_MakeEvent_Callback(const void* staticData)
{
    const ENISWorldAnimTrigger::StaticData* data = static_cast<const ENISWorldAnimTrigger::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISWorldAnimTrigger))) ENISWorldAnimTrigger(data->fAnimTreeName, data->fTimeSet, data->fAnimPause, data->fAnimHide);
}

int ENISWorldAnimTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (static_cast<int>(sizeof(ENISWorldAnimTrigger))) ENISWorldAnimTrigger(lua_tostring(luaState, 1), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<int>(lua_tonumber(luaState, 3)), static_cast<int>(lua_tonumber(luaState, 4)));
    }
    return 0;
}

void ENISWorldAnimTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISWorldAnimTrigger::StaticData* data = static_cast<ENISWorldAnimTrigger::StaticData*>(staticData);
    new (&data->fAnimTreeName) CARP::TagReference(context);
}

ENISWorldAnimTrigger::ENISWorldAnimTrigger(const char* pAnimTreeName, float pTimeSet, int pAnimPause, int pAnimHide)
    : Event(32), fAnimTreeName(pAnimTreeName), fTimeSet(pTimeSet), fAnimPause(pAnimPause), fAnimHide(pAnimHide)
{
    CAnimWorldScene* (CAnimPlayer::*getScene)() = &CAnimPlayer::GetWorldAnimScene;
    if (!fAnimTreeName || bStrLen(fAnimTreeName) == 0 || !(TheAnimPlayer.*getScene)())
        return;
    const unsigned int hash = bStringHash(fAnimTreeName);
    CWorldAnimEntityTree* tree = (TheAnimPlayer.*getScene)()->GetAnimTreeFromHash(hash);
    if (!tree) return;
    if (fTimeSet >= 0.0f) tree->SetTime(fTimeSet);
    if (fAnimHide) tree->Stop();
    else if (fAnimPause) tree->Pause();
    else tree->Play();
}
