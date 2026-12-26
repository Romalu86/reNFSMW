#include "../../../Identifiers/Sound.hpp"
#include "AudioStateManagerTypes.hpp"
#include "STATEMGR_Base.hpp"
#include "STATEMGR_Enviro.hpp"
#include "../../../Interfaces/ISndAttachable.hpp"
#include "../../../EAXSound/SndCamera.hpp"
#include "../../EAXSndUtil.h"
#include "../../../../libs/support/utility/UStandard.h"

CSTATE_Base::StateInfo CSTATE_WorldObject::s_StateInfo = {static_cast<int>(AUDIO_STATE_KEY_WORLD_OBJECT), "CSTATE_WorldObject", &CSTATE_Base::s_StateInfo, &CSTATE_WorldObject::CreateState};

CSTATE_Base::StateInfo* CSTATE_WorldObject::GetStateInfo() const
{
    return &s_StateInfo;
}

const char* CSTATE_WorldObject::GetStateName() const
{
    return s_StateInfo.stateName;
}

CSTATE_WorldObject::~CSTATE_WorldObject()
{
    mSndAttachment=0;
}

void CSTATE_WorldObject::Attach(void* pAttachment)
{
    mSndAttachment = static_cast<ISndAttachable*>(pAttachment);
    CSTATE_Base::Attach(pAttachment);
}

bool CSTATE_WorldObject::Detach()
{
    mSndAttachment = 0;
    return CSTATE_Base::Detach();
}

CSTATE_Base* CSTATE_WorldObject::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_WorldObject;
    return new (s_StateInfo.stateName, true) CSTATE_WorldObject;
}

void CSTATEMGR_Enviro::EnterWorld(eSndGameMode esgm)
{
    for (int n=0; n<5; ++n) {
        CSTATE_Base* NewState=CreateState(0,1);
        NewState->Setup(1);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}

void CSTATEMGR_Enviro::RegisterWorldObjects()
{
    m_WorldObjects.clear();
    AddWorldObject(4734.0f, 933.0f, 17.0f, WORLDOBJECT_FOUNTAIN);
    AddWorldObject(3415.0f, 1024.0f, 76.0f, WORLDOBJECT_FOUNTAIN);
    AddWorldObject(3550.0f, 1359.0f, 92.0f, WORLDOBJECT_FOUNTAIN);
    AddWorldObject(3582.0f, 1079.0f, 85.0f, WORLDOBJECT_FOUNTAIN);
}

void CSTATEMGR_Enviro::UpdateParams(float t)
{
    if (SndCamera::NumPlayers < 1) return;
    for (ISndAttachable** iter = ISndAttachable::GetList().begin(); iter != ISndAttachable::GetList().end(); ++iter) {
        ISndAttachable* psound = *iter;
        EAX_CarState* pClosePlayer = GetClosestPlayerCar(psound->GetPosition());
        const bool IsInRadius = IsCarInRadius(pClosePlayer, psound->GetPosition(), 70.0f);
        CSTATE_Base* pstate = GetStateObj(static_cast<void*>(psound));
        if (pstate) {
            if (!IsInRadius) pstate->Detach();
        } else if (IsInRadius) {
            CSTATE_Base* pFreeState = GetFreeState(psound);
            if (pFreeState) pFreeState->Attach(psound);
        }
    }
    CSTATEMGR_Base::UpdateParams(t);
}

#pragma inline_depth(1)
#pragma inline_depth(1)
#pragma auto_inline(off)
CSTATEMGR_Enviro::CSTATEMGR_Enviro()
{
    RegisterWorldObjects();
}
#pragma auto_inline(on)
#pragma inline_depth()
#pragma inline_depth()

#pragma optimize("y", off)
void CSTATEMGR_Enviro::AddWorldObject(float x, float y, float z, WORLDOBJECT_TYPES type)
{
    bVector3 position;
    position.x = x;
    position.y = y;
    position.z = z;
    m_WorldObjects.push_back(new ("AUD: WorldObject", 0) WorldObject(position, type));
}
#pragma optimize("", on)

#pragma inline_depth(1)
CSTATEMGR_Enviro::~CSTATEMGR_Enviro()
{
    for (UTL::Std::list<WorldObject*>::iterator current = m_WorldObjects.begin(); current != m_WorldObjects.end(); ++current)
        delete *current;
    m_WorldObjects.clear();
}
#pragma inline_depth()
