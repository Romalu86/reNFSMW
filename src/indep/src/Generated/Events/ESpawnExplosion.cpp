#include "../../Identifiers/Attributes.hpp"
#include "../../Main/Event.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../Physics/Bounds.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../Sim/Simtypes.h"
#include "../../Sim/Simulation.h"
struct ExplosionParams : Sim::Param
{
    ExplosionParams(float expansionSpeed,float startRadius,float radius,const UMath::Vector3& position,HMODEL source,bool effectSource,bool damage,unsigned int targets)
        : Sim::Param(TypeName(),UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER),this),fPosition(position),fExpansionSpeed(expansionSpeed),fRadius(radius),fStartRadius(startRadius),fSource(source),fEffectSource(effectSource),fDamage(damage),fTargets(targets) {}
    static UCrc32 TypeName() { static UCrc32 type("ExplosionParams");return type; }
    const UMath::Vector3& fPosition;
    float fExpansionSpeed,fRadius,fStartRadius;
    HMODEL fSource;
    bool fEffectSource,fDamage;
    unsigned int fTargets;
};

extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"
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

class ESpawnExplosion : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fPosition;
        float fSpeed;
        float fRadius;
        float fStartRadius;
        unsigned int fEffectThis;
        unsigned int fDoesDamage;
        unsigned int fIncludePlayers;
        unsigned int fExcludeVehicles;
        unsigned int fExcludeSmackables;
    };
    ESpawnExplosion(UCrc32 pPosition, float pSpeed, float pRadius, float pStartRadius, unsigned int pEffectThis, unsigned int pDoesDamage, unsigned int pIncludePlayers, unsigned int pExcludeVehicles, unsigned int pExcludeSmackables, unsigned int phModel);
    virtual ~ESpawnExplosion();
    virtual const char* GetEventName() const;
private:
    UCrc32 fPosition;
    float fSpeed;
    float fRadius;
    float fStartRadius;
    unsigned int fEffectThis;
    unsigned int fDoesDamage;
    unsigned int fIncludePlayers;
    unsigned int fExcludeVehicles;
    unsigned int fExcludeSmackables;
    unsigned int fhModel;
};

#pragma optimize("w", on)
ESpawnExplosion::ESpawnExplosion(UCrc32 pPosition, float pSpeed, float pRadius, float pStartRadius, unsigned int pEffectThis, unsigned int pDoesDamage, unsigned int pIncludePlayers, unsigned int pExcludeVehicles, unsigned int pExcludeSmackables, unsigned int phModel)
    : Event(48),
      fPosition(pPosition),
      fSpeed(pSpeed),
      fRadius(pRadius),
      fStartRadius(pStartRadius),
      fEffectThis(pEffectThis),
      fDoesDamage(pDoesDamage),
      fIncludePlayers(pIncludePlayers),
      fExcludeVehicles(pExcludeVehicles),
      fExcludeSmackables(pExcludeSmackables),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* ESpawnExplosion::GetEventName() const
{
    return "ESpawnExplosion";
}

void ESpawnExplosion_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESpawnExplosion_MakeEvent_Callback(const void* staticData)
{
    const ESpawnExplosion::StaticData* data = static_cast<const ESpawnExplosion::StaticData*>(staticData);
    new (gCreationPoint) ESpawnExplosion(data->fPosition, data->fSpeed, data->fRadius, data->fStartRadius, data->fEffectThis, data->fDoesDamage, data->fIncludePlayers, data->fExcludeVehicles, data->fExcludeSmackables, gEventDynamicData.fhModel);
}

int ESpawnExplosion_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 9)
    {
        new (static_cast<int>(sizeof(ESpawnExplosion))) ESpawnExplosion(UCrc32(lua_tostring(luaState, 1)), (lua_tonumber(luaState, 2)), (lua_tonumber(luaState, 3)), (lua_tonumber(luaState, 4)), static_cast<unsigned int>(lua_tonumber(luaState, 5)), static_cast<unsigned int>(lua_tonumber(luaState, 6)), static_cast<unsigned int>(lua_tonumber(luaState, 7)), static_cast<unsigned int>(lua_tonumber(luaState, 8)), static_cast<unsigned int>(lua_tonumber(luaState, 9)), gEventDynamicData.fhModel);
    }
    return 0;
}

ESpawnExplosion::~ESpawnExplosion()
{
    if (!fhModel) return;
    IModel* model=IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (!model || fRadius<=0.0f || fSpeed<=0.0f) return;
    const float duration=fRadius/fSpeed;
    if (duration>30.0f || Sim::GetTimeStep()*2.0f>duration || fStartRadius>=fRadius) return;
    UMath::Matrix4 transform;
    model->GetTransform(transform);
    UMath::Vector3 position={transform.v3.x,transform.v3.y,transform.v3.z};
    if (fPosition!=UCrc32::kNull)
    {
        const CollisionGeometry::Bounds* geometry=model->GetCollisionGeometry();
        if (!geometry) return;
        const CollisionGeometry::Bounds* location=geometry->GetChild(fPosition);
        if (!location) return;
        UMath::Vector3 localPosition;
        location->GetPosition(localPosition);
        PcTransformPoint3ByMatrix4(localPosition,transform,position);
    }
    unsigned int targets=fIncludePlayers?7u:3u;
    if (fExcludeVehicles) targets&=~2u;
    if (fExcludeSmackables) targets&=~1u;
    ExplosionParams parameters(fSpeed,fStartRadius,fRadius,position,reinterpret_cast<HMODEL>(fhModel),fEffectThis!=0,fDoesDamage!=0,targets);
    ISimable::CreateInstance(UCrc32("Explosion"),parameters);
}
