#include "../Identifiers/Gameplay.hpp"
#include "SmackableTrigger.h"
#include "../world/WTrigger.h"
#include "../world/WCollisionAssets.h"

SmackableTrigger::SmackableTrigger(HMODEL hmodel, bool virgin,
    const UMath::Matrix4& objectmatrix, const UMath::Vector3& dim,
    unsigned int extra_flags)
{
    CARP::EventList* list = static_cast<CARP::EventList*>(
        gFastMem.Alloc(sizeof(CARP::EventList) + sizeof(CARP::EventStaticData)
            + sizeof(ESpawnSmackable::StaticData), "SmackTrigger"));
    mTrigger = new WTrigger(objectmatrix, dim, list, extra_flags | WORLD_TRIGGER_FLAGS_SMACKABLE_DEFAULTS);
    list->fNumEvents = 1;
    CARP::EventStaticData* event = reinterpret_cast<CARP::EventStaticData*>(list + 1);
    mEventData = reinterpret_cast<ESpawnSmackable::StaticData*>(event + 1);
    event->fDataOffset = sizeof(CARP::EventStaticData);
    event->fEventID = WORLD_EVENT_KEY_E_SPAWN_SMACKABLE;
    event->fPad = 0;
    event->fEventSize = sizeof(CARP::EventStaticData) + sizeof(ESpawnSmackable::StaticData);
    WCollisionAssets::Get().AddTrigger(mTrigger);
    if (!virgin)
        mTrigger->UpdateBox(objectmatrix, dim);
    mEventData->fScenery = hmodel;
    mEventData->fVirginSpawn = virgin;
    VU0_m4toquat(objectmatrix, mEventData->fOrientation);
    mEventData->fPosition.x = objectmatrix.v3.x;
    mEventData->fPosition.y = objectmatrix.v3.y;
    mEventData->fPosition.z = objectmatrix.v3.z;
    mTrigger->Enable();
}

SmackableTrigger::~SmackableTrigger()
{
    gFastMem.Free(mTrigger->fEvents,
        sizeof(CARP::EventList) + sizeof(CARP::EventStaticData)
            + sizeof(ESpawnSmackable::StaticData), "SmackTrigger");
    mTrigger->fEvents = 0;
    WCollisionAssets::Get().RemoveTrigger(mTrigger);
    delete mTrigger;
    mTrigger = 0;
    mEventData = 0;
}

void SmackableTrigger::Fire() { mTrigger->FireEvents(0); }
void SmackableTrigger::Disable() { mTrigger->Disable(); }
void SmackableTrigger::Enable() { mTrigger->Enable(); }
bool SmackableTrigger::IsEnabled() const {
    if(mTrigger->IsEnabled(true)) return true;
    return false;
}

void SmackableTrigger::GetObjectMatrix(UMath::Matrix4& matrix) const
{
    const UMath::Vector4 orientation = mEventData->fOrientation;
    VU0_quattom4(orientation, matrix);
    matrix.v3.x = mEventData->fPosition.x;
    matrix.v3.y = mEventData->fPosition.y;
    matrix.v3.z = mEventData->fPosition.z;
    matrix.v3.w = 1.0f;
}

void SmackableTrigger::Move(const UMath::Matrix4& matrix,
    const UMath::Vector3& dim, bool virgin)
{
    mTrigger->UpdateBox(matrix, dim);
    mEventData->fVirginSpawn = virgin;
    VU0_m4toquat(matrix, mEventData->fOrientation);
    mEventData->fPosition.x = matrix.v3.x;
    mEventData->fPosition.y = matrix.v3.y;
    mEventData->fPosition.z = matrix.v3.z;
}
