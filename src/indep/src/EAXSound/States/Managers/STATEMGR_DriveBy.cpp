#include "STATEMGR_DriveBy.hpp"
#include "../STATE_DriveBy.hpp"
#include "../../../EAXSound/SndCamera.hpp"
#include "../../EAXCarState.hpp"
#include "../../../generated/attribsys/classes/smackable.h"
#include "../../../interfaces/simmodels/IModel.h"
#include "../../../physics/SmackableTrigger.h"
#include "../../../world/WTrigger.h"
#include "../../../world/VisibleSection.hpp"
#include "../../../world/EventManager.hpp"

extern int IsSoundEnabled;
// PC008EFA24; native forward camera probe distance, initialized to2.0.
float gSmackableWooshCameraLookAhead = 2.0f;


CSTATEMGR_DriveBy::CSTATEMGR_DriveBy()
{
    WooshCheckFrameCntr=4;
}


CSTATEMGR_DriveBy::~CSTATEMGR_DriveBy()
{

}


void CSTATEMGR_DriveBy::EnterWorld(eSndGameMode mode)
{
    for (int n=0; n<6; ++n)
    {
        CSTATE_Base* state=CreateState(0,1);
        state->Setup(1);
    }
    CSTATEMGR_Base::EnterWorld(mode);
}


void CSTATEMGR_DriveBy::UpdateSmackables(float dt )
{

}

// R25 complete PC reconstruction; see lane/evidence audit.
CSTATE_Base* CSTATEMGR_DriveBy::GetFreeState(void* ObjectPtr)
{
    if (g_EAXIsPaused()) return 0;
    const stDriveByInfo* nativeInfo = static_cast<const stDriveByInfo*>(ObjectPtr);
    CSTATE_DriveBy* CurStateObj = static_cast<CSTATE_DriveBy*>(m_pHeadStateObj);
    for (; CurStateObj; CurStateObj = static_cast<CSTATE_DriveBy*>(CurStateObj->m_pNextState)) {
        if (CurStateObj->IsAttached()) {
            if (PcDistanceVector3(&CurStateObj->m_DriveByInfo.vLocation, &nativeInfo->vLocation) < 0.5f)
                return 0;
            if (nativeInfo->UniqueID && nativeInfo->UniqueID == CurStateObj->m_DriveByInfo.UniqueID &&
                nativeInfo->eDriveByType == CurStateObj->m_DriveByInfo.eDriveByType)
                return 0;
        }
    }
    CurStateObj = static_cast<CSTATE_DriveBy*>(m_pHeadStateObj);
    CSTATE_Base* CurReturn = CSTATEMGR_Base::GetFreeState(ObjectPtr);
    if (CurReturn) return CurReturn;
    for (; CurStateObj; CurStateObj = static_cast<CSTATE_DriveBy*>(CurStateObj->m_pNextState)) {
        if (CurStateObj->m_DriveByInfo.eDriveByType <= nativeInfo->eDriveByType) {
            CurStateObj->Detach();
            return CurStateObj;
        }
    }
    return 0;
}

// PC004E5DA0..004E604F. World-model coordinates and audio coordinates
// deliberately use different component orders in the native path.
void TestSmackableForWoosh(IModel* model, int carid)
{
    if (!IsSoundEnabled || model->IsHidden()) return;
    if (model->GetAttributes().GetClass() != 0xCE70D7DBu) return;
    Attrib::Gen::smackable smackattribs(model->GetAttributes());
    if (!smackattribs.IsWooshable()) return;
    UMath::Matrix4 transform;
    model->GetTransform(transform);
    eDRIVE_BY_TYPE driveByType;
    if (transform.v1.y > 0.8f) {
        if (PcMagnitudeVector3(SndCamera::GetV3WorldCarVel(carid)) < 3.0f) return;
        UMath::Vector4 objpos = transform.v3;
        objpos.y = 0.0f;
        UMath::Vector4 cam_pos;
        cam_pos.x = -SndCamera::GetWorldCarPos(carid)->y;
        cam_pos.y = 0.0f;
        cam_pos.z = SndCamera::GetWorldCarPos(carid)->x;
        const UMath::Vector3 objectPosition={objpos.x,objpos.y,objpos.z};
        const UMath::Vector3 cameraPosition={cam_pos.x,cam_pos.y,cam_pos.z};
        if (PcDistanceSquaredUMathVector3(objectPosition,cameraPosition) > 144.0f) return;
        driveByType = smackattribs.WooshType();
    } else {
        UMath::Vector4 objpos = transform.v3;
        bVector3 cameraAhead;
        PcScaleAddVector3(&cameraAhead, SndCamera::GetCamPos(carid),
            SndCamera::GetCamDir(carid), gSmackableWooshCameraLookAhead);
        UMath::Vector3 cam_pos = {-cameraAhead.y, cameraAhead.z, cameraAhead.x};
        const UMath::Vector3 objectPosition={objpos.x,objpos.y,objpos.z};
        if (PcDistanceSquaredUMathVector3(objectPosition,cam_pos) > 16.0f) return;
        driveByType = static_cast<eDRIVE_BY_TYPE>(12);
    }
    stDriveByInfo tmpdrivebypackage;
    tmpdrivebypackage.eDriveByType = driveByType;
    tmpdrivebypackage.pEAXCar = SndCamera::GetPlayerCar(carid);
    tmpdrivebypackage.ClosingVelocity = 0.0f;
    tmpdrivebypackage.vLocation.x = 0.0f;
    tmpdrivebypackage.vLocation.y = 0.0f;
    tmpdrivebypackage.vLocation.z = 0.0f;
    tmpdrivebypackage.UniqueID = 0;
    tmpdrivebypackage.ClosingVelocity = tmpdrivebypackage.pEAXCar->GetPhysCar()->GetVelocityMagnitude();
    tmpdrivebypackage.vLocation.x = transform.v3.z;
    tmpdrivebypackage.vLocation.y = -transform.v3.x;
    tmpdrivebypackage.vLocation.z = transform.v3.y;
    tmpdrivebypackage.UniqueID = reinterpret_cast<unsigned int>(model->GetInstanceHandle());
    CSTATE_Base* ReturnedObj = EAXSound::m_pStateMgr[8]->GetFreeState(&tmpdrivebypackage);
    if (ReturnedObj) ReturnedObj->Attach(&tmpdrivebypackage);
}

// PC004FA1A0..004FA329. The player count is captured once; trigger-vector
// end is reloaded after each model callback, as in the native traversal.
void TestAllSmackablesForWhoosh()
{
    const int numcars = SndCamera::NumPlayers;
    for (int n = 0; n < numcars; ++n) {
        UMath::Vector3 pt={-SndCamera::GetV3WorldCarPos(n)->y,
            SndCamera::GetV3WorldCarPos(n)->z, SndCamera::GetV3WorldCarPos(n)->x};
        if (SndCamera::GetWorldCarVel(n) < 10.0f) continue;
        WTriggerList tList;
        tList.reserve(128);
        WTriggerManager::Get().GetIntersectingTriggers(pt, 20.0f, &tList);
        for (WTriggerList::iterator tIter = tList.begin(); tIter != tList.end(); ++tIter) {
            const CARP::EventStaticData* event_data;
            if ((*tIter)->HasEvent(0xEB626F77u, &event_data)) {
                HMODEL handle = reinterpret_cast<const ESpawnSmackable::StaticData*>(
                    event_data->StaticData())->fScenery;
                IModel* model = IModel::FindInstance(handle);
                if (!model->IsHidden()) TestSmackableForWoosh(model, n);
            }
        }
    }
}

// PC004FA330..004FA509. The section LOD read precedes the null-section
// branch in the EXE, and the player count is live on each iteration.
void CSTATEMGR_DriveBy::UpdateParams(float t)
{
    TestAllSmackablesForWhoosh();
    for (int n = 0; n < SndCamera::NumPlayers; ++n) {
        if (SndCamera::GetWorldCarVel(n) < 5.0f) continue;
        const float predict_ahead_time = 0.15f;
        bVector3 futurepos3d;
        PcScaleAddVector3(&futurepos3d, SndCamera::GetV3WorldCarPos(n),
            SndCamera::GetV3WorldCarVel(n), predict_ahead_time);
        bVector2 futurepos2d(futurepos3d.x, futurepos3d.y);
        DrivableScenerySection* scenery_section = TheVisibleSectionManager.FindDrivableSection(&futurepos2d);
        const int lodOffset = TheVisibleSectionManager.GetLODOffset();
        if (!scenery_section) continue;
        emEvent** current_event = emTriggerEventsInSection(&futurepos3d,
            scenery_section->GetSectionNumber() + lodOffset);
        for (; current_event && *current_event; ++current_event) {
            EventTrigger* event_trigger = (*current_event)->pEventTrigger;
            if ((*current_event)->ID != TRIGGER_EVENT_SOUND) continue;
            stDriveByInfo tmpdrivebypackage;
            tmpdrivebypackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(2);
            tmpdrivebypackage.pEAXCar = 0;
            tmpdrivebypackage.ClosingVelocity = 0.0f;
            tmpdrivebypackage.vLocation.x = 0.0f;
            tmpdrivebypackage.vLocation.y = 0.0f;
            tmpdrivebypackage.vLocation.z = 0.0f;
            tmpdrivebypackage.UniqueID = 0;
            const unsigned int uhash = event_trigger->NameHash;
            if (uhash == 0xF40A48EFu || uhash == 0x72F66B23u ||
                uhash == 0xB6BD9C95u || uhash == 0xF3ABE1C2u)
                tmpdrivebypackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(2);
            else if (uhash == 0x001D5D4Fu)
                tmpdrivebypackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(1);
            tmpdrivebypackage.pEAXCar = SndCamera::GetPlayerCar(n);
            tmpdrivebypackage.ClosingVelocity = SndCamera::GetWorldCarVel(n);
            tmpdrivebypackage.vLocation.x = event_trigger->PositionX;
            tmpdrivebypackage.vLocation.y = event_trigger->PositionY;
            tmpdrivebypackage.vLocation.z = event_trigger->PositionZ;
            CSTATE_Base* ReturnedObj = EAXSound::m_pStateMgr[8]->GetFreeState(&tmpdrivebypackage);
            if (ReturnedObj) ReturnedObj->Attach(&tmpdrivebypackage);
        }
    }
    WooshCheckFrameCntr = static_cast<int>(static_cast<unsigned int>(WooshCheckFrameCntr) - 1u);
    if (WooshCheckFrameCntr < 0) WooshCheckFrameCntr = 4;
    CSTATEMGR_Base::UpdateParams(t);
}
