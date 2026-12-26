#include "../../Identifiers/Attributes.hpp"
#include "../../Main/Event.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../Physics/Bounds.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../Sim/SimEffect.h"
#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../../../bware/inc/bMath.hpp"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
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

class EPlayObjectEffect : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fEffect;
        UCrc32 fPosition;
        float fIntensity;
        UCrc32 fID;
        unsigned int fTracking;
        unsigned int fAllowHiddenSpawn;
    };
    EPlayObjectEffect(const char* pEffect, UCrc32 pPosition, float pIntensity, UCrc32 pID, unsigned int pTracking, unsigned int pAllowHiddenSpawn, unsigned int phModel, UMath::Vector4 pVelocity);
    virtual ~EPlayObjectEffect();
    virtual const char* GetEventName() const;
private:
    const char* fEffect;
    UCrc32 fPosition;
    float fIntensity;
    UCrc32 fID;
    unsigned int fTracking;
    unsigned int fAllowHiddenSpawn;
    unsigned int fhModel;
    UMath::Vector4 fVelocity;
};

#pragma optimize("w", on)
EPlayObjectEffect::EPlayObjectEffect(const char* pEffect, UCrc32 pPosition, float pIntensity, UCrc32 pID, unsigned int pTracking, unsigned int pAllowHiddenSpawn, unsigned int phModel, UMath::Vector4 pVelocity)
    : Event(64),
      fEffect(pEffect),
      fPosition(pPosition),
      fIntensity(pIntensity),
      fID(pID),
      fTracking(pTracking),
      fAllowHiddenSpawn(pAllowHiddenSpawn),
      fhModel(phModel),
      fVelocity(pVelocity)
{
}
#pragma optimize("", on)

const char* EPlayObjectEffect::GetEventName() const
{
    return "EPlayObjectEffect";
}

void EPlayObjectEffect_MakeEvent_Callback(const void* staticData)
{
    const EPlayObjectEffect::StaticData* data = static_cast<const EPlayObjectEffect::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPlayObjectEffect) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPlayObjectEffect(data->fEffect, data->fPosition, data->fIntensity, data->fID, data->fTracking, data->fAllowHiddenSpawn, gEventDynamicData.fhModel, gEventDynamicData.fVelocity);
}

int EPlayObjectEffect_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 6)
    {
        new (static_cast<int>(sizeof(EPlayObjectEffect))) EPlayObjectEffect(lua_tostring(luaState, 1), UCrc32(lua_tostring(luaState, 2)), (lua_tonumber(luaState, 3)), UCrc32(lua_tostring(luaState, 4)), static_cast<unsigned int>(lua_tonumber(luaState, 5)), static_cast<unsigned int>(lua_tonumber(luaState, 6)), gEventDynamicData.fhModel, gEventDynamicData.fVelocity);
    }
    return 0;
}

void EPlayObjectEffect_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EPlayObjectEffect::StaticData* data = static_cast<EPlayObjectEffect::StaticData*>(staticData);
    new (&data->fEffect) CARP::TagReference(context);
}

EPlayObjectEffect::~EPlayObjectEffect()
{
    if (!fEffect) return;
    const Attrib::Collection* effect=Attrib::FindCollection(ATTR_CLASS_EFFECTS,Attrib::StringToKey(fEffect));
    if (!effect || !fhModel) return;
    IModel* model=IModel::FindInstance(reinterpret_cast<HMODEL>(fhModel));
    if (!model || (!fAllowHiddenSpawn && model->IsHidden())) return;
    const float intensity=PcClampScalarUpperFirst(fIntensity,0.0f,1.0f);
    UMath::Matrix4 transform;
    model->GetTransform(transform);
    UMath::Vector3 position={transform.v3.x,transform.v3.y,transform.v3.z};
    UMath::Vector3 magnitude={0.0f,intensity,0.0f};
    if (fPosition!=UCrc32::kNull)
    {
        const CollisionGeometry::Bounds* geometry=model->GetCollisionGeometry();
        if (!geometry) return;
        const CollisionGeometry::Bounds* location=geometry->GetChild(fPosition);
        if (!location) return;
        UMath::Vector3 localPosition;
        location->GetPosition(localPosition);
        PcTransformPoint3ByMatrix4(localPosition,transform,position);
        UMath::Vector4 orientation;
        location->GetOrientation(orientation);
        UMath::Vector3 axis;
        UMath::ExtractYAxis(orientation,axis);
        PcRotateVector3ByMatrix4(axis,transform,magnitude);
        PcScaleUMathVector3InPlace(magnitude,intensity);
    }
    if (fID!=UCrc32::kNull)
    {
        if (fTracking)
        {
            UMath::Matrix4 inverse=transform;
            UMath::OrthoInverse(inverse);
            PcTransformPoint3ByMatrix4(position,inverse,position);
            PcRotateVector3ByMatrix4(magnitude,inverse,magnitude);
        }
        model->PlayEffect(fID,effect,position,magnitude,fTracking!=0);
    }
    else Sim::Effect::Fire(effect,position,magnitude,model->GetWorldID(),model->GetAttributes().GetConstCollection(),0,0);
}
