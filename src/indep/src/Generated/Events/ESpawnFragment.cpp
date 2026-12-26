#include "../../Identifiers/Gameplay.hpp"
#include <new>
#include "../../Main/Event.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../Physics/Bounds.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../physics/Smackable.h"
#include "../../world/WorldConn.h"
#include "../../Sim/SimServer.h"
#include "../../interfaces/simables/IRigidBody.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

extern char* gCreationPoint;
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

class ESpawnFragment : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fPartName;
        UCrc32 fCollisionName;
        UCrc32 fAttributeName;
        UCrc32 fJointName;
        unsigned int fAllowDupes;
        float fInheritVelocity;
        unsigned int fHideParent;
        unsigned int fHidePart;
        unsigned int fAllowHiddenSpawn;
        unsigned int fNoPhysics;
        unsigned int fSimplePhysics;
    };
    ESpawnFragment(UCrc32 pPartName, UCrc32 pCollisionName, UCrc32 pAttributeName, UCrc32 pJointName, unsigned int pAllowDupes, float pInheritVelocity, unsigned int pHideParent, unsigned int pHidePart, unsigned int pAllowHiddenSpawn, unsigned int pNoPhysics, unsigned int pSimplePhysics, unsigned int phModel, UMath::Vector4 pVelocity, UMath::Vector4 pAngularVelocity);
    virtual ~ESpawnFragment();
    virtual const char* GetEventName() const;
private:
    UCrc32 fPartName;
    UCrc32 fCollisionName;
    UCrc32 fAttributeName;
    UCrc32 fJointName;
    unsigned int fAllowDupes;
    float fInheritVelocity;
    unsigned int fHideParent;
    unsigned int fHidePart;
    unsigned int fAllowHiddenSpawn;
    unsigned int fNoPhysics;
    unsigned int fSimplePhysics;
    unsigned int fhModel;
    UMath::Vector4 fVelocity;
    UMath::Vector4 fAngularVelocity;
};

#pragma optimize("w", on)
ESpawnFragment::ESpawnFragment(UCrc32 pPartName, UCrc32 pCollisionName, UCrc32 pAttributeName, UCrc32 pJointName, unsigned int pAllowDupes, float pInheritVelocity, unsigned int pHideParent, unsigned int pHidePart, unsigned int pAllowHiddenSpawn, unsigned int pNoPhysics, unsigned int pSimplePhysics, unsigned int phModel, UMath::Vector4 pVelocity, UMath::Vector4 pAngularVelocity)
    : Event(96),
      fPartName(pPartName),
      fCollisionName(pCollisionName),
      fAttributeName(pAttributeName),
      fJointName(pJointName),
      fAllowDupes(pAllowDupes),
      fInheritVelocity(pInheritVelocity),
      fHideParent(pHideParent),
      fHidePart(pHidePart),
      fAllowHiddenSpawn(pAllowHiddenSpawn),
      fNoPhysics(pNoPhysics),
      fSimplePhysics(pSimplePhysics),
      fhModel(phModel),
      fVelocity(pVelocity),
      fAngularVelocity(pAngularVelocity)
{
}
#pragma optimize("", on)

const char* ESpawnFragment::GetEventName() const
{
    return "ESpawnFragment";
}

void ESpawnFragment_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESpawnFragment_MakeEvent_Callback(const void* staticData)
{
    const ESpawnFragment::StaticData* data = static_cast<const ESpawnFragment::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESpawnFragment) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESpawnFragment(data->fPartName, data->fCollisionName, data->fAttributeName, data->fJointName, data->fAllowDupes, data->fInheritVelocity, data->fHideParent, data->fHidePart, data->fAllowHiddenSpawn, data->fNoPhysics, data->fSimplePhysics, gEventDynamicData.fhModel, gEventDynamicData.fVelocity, gEventDynamicData.fAngularVelocity);
}

int ESpawnFragment_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 11)
    {
        new (static_cast<int>(sizeof(ESpawnFragment))) ESpawnFragment(UCrc32(lua_tostring(luaState, 1)), UCrc32(lua_tostring(luaState, 2)), UCrc32(lua_tostring(luaState, 3)), UCrc32(lua_tostring(luaState, 4)), static_cast<unsigned int>(lua_tonumber(luaState, 5)), (lua_tonumber(luaState, 6)), static_cast<unsigned int>(lua_tonumber(luaState, 7)), static_cast<unsigned int>(lua_tonumber(luaState, 8)), static_cast<unsigned int>(lua_tonumber(luaState, 9)), static_cast<unsigned int>(lua_tonumber(luaState, 10)), static_cast<unsigned int>(lua_tonumber(luaState, 11)), gEventDynamicData.fhModel, gEventDynamicData.fVelocity, gEventDynamicData.fAngularVelocity);
    }
    return 0;
}

ESpawnFragment::~ESpawnFragment()
{
    if (!fhModel) return;
    IModel* parent=IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (!parent || (!fAllowHiddenSpawn && !parent->IsPartVisible(fPartName))) return;
    if (!fAllowDupes && parent->GetChildModel(fPartName)) return;
    IModel* fragment=parent->SpawnModel(fPartName,fCollisionName,fAttributeName);
    if (!fragment) return;
    const CollisionGeometry::Bounds* geometry=fragment->GetCollisionGeometry();
    if (!geometry) { fragment->ReleaseModel();return; }
    UMath::Matrix4 parentTransform,localTransform,transform;
    parent->GetTransform(parentTransform);
    geometry->GetTransform(localTransform);
    UMath::Mult(localTransform,parentTransform,transform);
    ISimable* simable=0;
    if (!fNoPhysics)
    {
        SmackableParams parameters(transform,false,fragment,fSimplePhysics!=0);
        simable=ISimable::CreateInstance(UCrc32("Smackable"),parameters);
        if (!simable) { fragment->ReleaseModel();return; }
    }
    else
    {
        WorldConn::Pkt_Body_Send packet(fragment->GetWorldID(),transform);
        Sim::SendService(UCrc32(WORLD_SERVICE_KEY_WORLD),&packet);
    }
    if (fHidePart) parent->HidePart(fPartName);
    if (fHideParent) parent->HideModel();
    if (!simable) return;
    if (fInheritVelocity>0.0f)
    {
        const UMath::Vector3 linear={fVelocity.x*fInheritVelocity,fVelocity.y*fInheritVelocity,fVelocity.z*fInheritVelocity};
        const UMath::Vector3 angular={fAngularVelocity.x*fInheritVelocity,fAngularVelocity.y*fInheritVelocity,fAngularVelocity.z*fInheritVelocity};
        simable->GetRigidBody()->SetLinearVelocity(linear);
        simable->GetRigidBody()->SetAngularVelocity(angular);
    }
    ISimable* parentSimable=parent->GetSimable();
    if (parentSimable && parentSimable->IsPlayer()) return;
    if (fJointName==UCrc32::kNull || !parentSimable) return;
    CollisionGeometry::IBoundable* male=simable->PcQueryInterface<CollisionGeometry::IBoundable>();
    if (!male) return;
    CollisionGeometry::IBoundable* female=parentSimable->PcQueryInterface<CollisionGeometry::IBoundable>();
    if (female) CollisionGeometry::CreateJoint(female,fJointName,male,fJointName,0,0,2);
}
