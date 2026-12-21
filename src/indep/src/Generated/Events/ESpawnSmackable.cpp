#include "../../Physics/Smackable.h"
#include "../../World/WTrigger.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../Main/Event.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"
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

class ESpawnSmackable : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UMath::Vector3 fPosition;
        HMODEL__* fScenery;
        UMath::Vector4 fOrientation;
        bool fVirginSpawn;
    };
    ESpawnSmackable(UMath::Vector3 pPosition, HMODEL__* pScenery, UMath::Vector4 pOrientation, bool pVirginSpawn, WTrigger* pTrigger, unsigned int phSimable);
    virtual ~ESpawnSmackable();
    virtual const char* GetEventName() const;
private:
    UMath::Vector3 fPosition;
    HMODEL__* fScenery;
    UMath::Vector4 fOrientation;
    bool fVirginSpawn;
    WTrigger* fTrigger;
    unsigned int fhSimable;
};

const char* ESpawnSmackable::GetEventName() const
{
    return "ESpawnSmackable";
}

void ESpawnSmackable_MakeEvent_Callback(const void* staticData)
{
    const ESpawnSmackable::StaticData* data = static_cast<const ESpawnSmackable::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ESpawnSmackable))) ESpawnSmackable(data->fPosition, data->fScenery, data->fOrientation, data->fVirginSpawn, gEventDynamicData.fTrigger, gEventDynamicData.fhSimable);
}



#pragma optimize("w", on)
ESpawnSmackable::ESpawnSmackable(UMath::Vector3 pPosition, HMODEL__* pScenery, UMath::Vector4 pOrientation, bool pVirginSpawn, WTrigger* pTrigger, unsigned int phSimable)
    : Event(64), fPosition(pPosition), fScenery(pScenery), fOrientation(pOrientation), fVirginSpawn(pVirginSpawn), fTrigger(pTrigger), fhSimable(phSimable)
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
        {
            IModel* scenery=IModel::FindInstance(fScenery);
            if (!scenery || scenery->GetWorldID()==simable->GetWorldID()) fScenery=0;
        }
}
#pragma optimize("", on)

ESpawnSmackable::~ESpawnSmackable()
{
    UMath::Matrix4 transform;
    const UMath::Quaternion q = fOrientation;
    UMath::QuaternionToMatrix4(q,transform);
    { const UMath::Vector4 value = {fPosition.x,fPosition.y,fPosition.z,1.0f}; transform.v3 = value; }
    IModel* scenery=IModel::FindInstance(fScenery);
    if (!scenery) return;
    if (scenery->GetSimable())
    {
        fTrigger->fFlags|=1u;
        return;
    }
    SmackableParams parameters(transform,fVirginSpawn,scenery,false);
    if (!ISimable::CreateInstance(UCrc32("Smackable"),parameters) && fTrigger) fTrigger->fFlags|=1u;
}
