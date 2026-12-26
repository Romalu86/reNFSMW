#include "../../../Identifiers/SoundFlags.hpp"
#include "STATEMGR_Base.hpp"
#include "../../SFX_base.hpp"
#include "../../sfxctl/SFXCTL.hpp"

bPList<SndBase::TypeInfo> CSTATEMGR_Base::m_SFXClassList;
bPList<SndBase::TypeInfo> CSTATEMGR_Base::m_SFXCTRLClassList;
bPList<CSTATE_Base::StateInfo> CSTATEMGR_Base::m_STATEClassList;

void CSTATEMGR_Base::DisconnectMixMap()
{
if (m_pHeadStateObj)
{
    CSTATE_Base* state=m_pHeadStateObj;
    state->DisconnectMixMap();
    while (state->m_pNextState)
    {
        state=state->m_pNextState;
        state->DisconnectMixMap();
    }
}
}

void CSTATEMGR_Base::SafeConnectOrphanObjects()
{
if (m_pHeadStateObj)
{
    CSTATE_Base* state=m_pHeadStateObj;
    state->SafeConnectOrphanObjects();
    while (state->m_pNextState)
    {
        state=state->m_pNextState;
        state->SafeConnectOrphanObjects();
    }
}
}

void CSTATEMGR_Base::Initialize(eMAINMAPSTATES type)
{
m_eStateType=type;
}

void CSTATEMGR_Base::UpdateParams(float t)
{
if (!bIsInitialized) return;
if (!g_EAXIsPaused())
{
    m_DeltaTime=t;
    m_CurTime+=t;
}
else m_DeltaTime=0.0f;
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    state->UpdateParams(t);
}

void CSTATEMGR_Base::ProcessUpdate()
{
if (bIsInitialized)
    for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
        state->ProcessUpdate();
}

CSTATE_Base* CSTATEMGR_Base::GetStateObj(int instance)
{
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    if (state->m_InstNum==instance) return state;
return 0;
}

CSTATE_Base* CSTATEMGR_Base::GetStateObj(void* attachment)
{
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    if (state->IsAttachedToThis(attachment)) return state;
return 0;
}

void CSTATEMGR_Base::ExitWorld()
{
bIsInitialized=false;
m_CurNumStates=0;
CSTATE_Base* state=m_pHeadStateObj;
while (state)
{
    CSTATE_Base* current=state;
    state=state->m_pNextState;
    current->Detach();
    delete current;
}
m_pHeadStateObj=0;
m_CurNumStates=0;
}

void CSTATEMGR_Base::ClearClassLists()
{
while (!m_SFXClassList.IsEmpty()) m_SFXClassList.RemoveHead();
while (!m_SFXCTRLClassList.IsEmpty()) m_SFXCTRLClassList.RemoveHead();
while (!m_STATEClassList.IsEmpty()) m_STATEClassList.RemoveHead();
}

bool CSTATEMGR_Base::IsDataLoaded()
{
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    if (!state->IsDataLoaded()) return false;
return true;
}

SFX_Base* CSTATEMGR_Base::CreateSFX(int Instance, int SFXObjID)
{
SndBase::TypeInfo* found=0;
for (bPNode* node=m_SFXClassList.GetHead(); node!=m_SFXClassList.EndOfList(); node=node->GetNext())
{
    SndBase::TypeInfo* current=static_cast<SndBase::TypeInfo*>(node->GetObject());
    const int objectID=current->ObjectID;
    if (((objectID>>4)&SFX_OBJECT_INDEX_MASK)!=SFXObjID) continue;
    if (((m_eStateType==eMM_AIRACECAR || m_eStateType==eMM_TRAFFIC ||
          m_eStateType==eMM_TRUCK || m_eStateType==eMM_COPCAR) &&
         ((objectID>>16)&SFX_GROUP_INDEX_MASK)==eMM_PLAYERCAR) ||
        ((objectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
    {
        if (!found) found=current;
        if (((objectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
        {
            if (!found) found=current;
            if (((found->ObjectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
            {
                for (SndBase::TypeInfo* base=current->baseTypeInfo; base; base=base->baseTypeInfo)
                    if (base==found) { found=current; break; }
            }
            else found=current;
        }
    }
}
if (found) {
    SFX_Base* object=static_cast<SFX_Base*>(found->CreateObject(0));
    object->SetObjectID((((m_eStateType<<5)|Instance)<<7|SFXObjID)<<4);
    return object;
}
return 0;
}

SFXCTL* CSTATEMGR_Base::CreateSFXCTL(int Instance, int SFXCtrlID)
{
SndBase::TypeInfo* found=0;
for (bPNode* node=m_SFXCTRLClassList.GetHead(); node!=m_SFXCTRLClassList.EndOfList(); node=node->GetNext())
{
    SndBase::TypeInfo* current=static_cast<SndBase::TypeInfo*>(node->GetObject());
    const int objectID=current->ObjectID;
    if (((objectID>>4)&SFX_OBJECT_INDEX_MASK)!=SFXCtrlID) continue;
    if (((m_eStateType==eMM_AIRACECAR || m_eStateType==eMM_TRAFFIC ||
          m_eStateType==eMM_TRUCK || m_eStateType==eMM_COPCAR) &&
         ((objectID>>16)&SFX_GROUP_INDEX_MASK)==eMM_PLAYERCAR) ||
        ((objectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
    {
        if (!found) found=current;
        if (((objectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
        {
            if (!found) found=current;
            if (((found->ObjectID>>16)&SFX_GROUP_INDEX_MASK)==m_eStateType)
            {
                for (SndBase::TypeInfo* base=current->baseTypeInfo; base; base=base->baseTypeInfo)
                    if (base==found) { found=current; break; }
            }
            else found=current;
        }
    }
}
if (found) {
    SFXCTL* object=static_cast<SFXCTL*>(found->CreateObject(0));
    object->SetObjectID((((m_eStateType<<5)|Instance)<<7|SFXCtrlID)<<4);
    return object;
}
return 0;
}

CSTATE_Base* CSTATEMGR_Base::CreateState(int StateInstType, int sfxFlags)
{
CSTATE_Base::StateInfo* found=0;
for (bPNode* node=m_STATEClassList.GetHead(); node!=m_STATEClassList.EndOfList(); node=node->GetNext())
{
    CSTATE_Base::StateInfo* current=static_cast<CSTATE_Base::StateInfo*>(node->GetObject());
    if (((current->StateID>>16)&SFX_GROUP_INDEX_MASK)!=m_eStateType) continue;
    if (!found) found=current;
    if ((current->StateID&SFX_STATE_INSTANCE_MASK)==StateInstType)
    {
        if ((found->StateID&SFX_STATE_INSTANCE_MASK)!=StateInstType) found=current;
        else
            for (CSTATE_Base::StateInfo* base=current->baseStateInfo; base; base=base->baseStateInfo)
                if (base==found) { found=current; break; }
    }
}
if (!found) return 0;
CSTATE_Base* state=found->CreateState(0);
state->m_pStateMgr=this;
state->m_InstNum=m_CurNumStates;
state->m_eStateType=m_eStateType;
state->m_StateInstType=StateInstType;
if (!m_pHeadStateObj) m_pHeadStateObj=state;
else
{
    CSTATE_Base* tail=m_pHeadStateObj;
    while (tail->m_pNextState) tail=tail->m_pNextState;
    state->m_pPreviousState=tail;
    tail->m_pNextState=state;
}
++m_CurNumStates;
return state;
}

void CSTATEMGR_Base::RegisterSFX(SndBase::TypeInfo* typeinfo)
{
    m_SFXClassList.AddTail(typeinfo);
}

void CSTATEMGR_Base::RegisterSFXCTL(SndBase::TypeInfo* typeinfo)
{
    m_SFXCTRLClassList.AddTail(typeinfo);
}

void CSTATEMGR_Base::RegisterSTATE(CSTATE_Base::StateInfo* stateinfo)
{
    m_STATEClassList.AddTail(stateinfo);
}
