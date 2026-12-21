extern int g_DMIX_DummyOutputBlock[16];
extern int g_DMIX_DummyInputBlock[16];
#include "../../../bware/inc/bware.hpp"
#include "../EAXAemsManager.h"
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL.hpp"
#include "Managers/STATEMGR_Base.hpp"
#include "STATE_Base.hpp"
#include "../SndBase.hpp"
#include "../EAXSound.hpp"
#include <cstring>

// PC 008EF9B4, complete original state-info record.
CSTATE_Base::StateInfo CSTATE_Base::s_StateInfo = {0, "CSTATE_Base", 0, &CSTATE_Base::CreateState};


CSTATE_Base::StateInfo* CSTATE_Base::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_Base::GetStateName() const
{
    return s_StateInfo.stateName;
}


void CSTATE_Base::Setup(int flags)
{
    m_SFXFlags = flags;
    m_pAttachment = 0;
    bIsAttached = false;
    CreateSFXObjs();
    CreateSFXCtrls();
}


void CSTATE_Base::LoadData()
{
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
        object->SetupLoadData();
}


void CSTATE_Base::ProcessUpdate()
{
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
        object->ProcessUpdate();
}


void CSTATE_Base::UpdateParams(float t)
{
    if (!g_EAXIsPaused())
    {
        t_DeltaTime = t;
        t_CurTime += t;
    }
    else
        t_DeltaTime = 0.0f;
    if (bIsAttached)
    {
        for (SndBase* control = m_pHeadSFXCTL; control; control = control->m_pNextSFX)
        {
            control->UpdateParams(t);
            control->UpdateMixerOutputs();
        }
        for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
        {
            object->UpdateParams(t);
            object->UpdateMixerOutputs();
        }
    }
}


void CSTATE_Base::Destroy()
{
    SndBase* object = m_pHeadSFXCTL;
    while (object)
    {
        SndBase* next = object->m_pNextSFX;
        delete object;
        object = next;
    }
    object = m_pHeadSFXObj;
    while (object)
    {
        SndBase* next = object->m_pNextSFX;
        delete object;
        object = next;
    }
    m_pHeadSFXCTL = 0;
    m_pHeadSFXObj = 0;
    m_NumLoadedSFXObj = 0;
    m_NumLoadedSFXCTL = 0;
}


SndBase* CSTATE_Base::GetSFXObject(int id)
{
    SndBase* object = m_pHeadSFXObj;
    while (object)
    {
        if (object->GetSFX_ID() == id)
            break;
        object = object->m_pNextSFX;
    }
    return object;
}


SndBase* CSTATE_Base::GetSFXCTLObject(int id)
{
    SndBase* object = m_pHeadSFXCTL;
    while (object)
    {
        if (object->GetSFX_ID() == id)
            break;
        object = object->m_pNextSFX;
    }
    return object;
}


void CSTATE_Base::CreateSFXCtrls()
{
    m_NumLoadedSFXCTL = 0;
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
    {
        int index = 0;
        while (object->GetController(index) != -1)
        {
            SFXCTL* control = NewSFXCtrl(object->GetController(index));
            object->AttachController(control);
            ++index;
        }
    }
    for (SndBase* object = m_pHeadSFXCTL; object; object = object->m_pNextSFX)
    {
        int index = 0;
        while (object->GetController(index) != -1)
        {
            SFXCTL* control = NewSFXCtrl(object->GetController(index));
            object->AttachController(control);
            ++index;
        }
    }
    SortSFXCtl();
}


void CSTATE_Base::SortSFXCtl()
{
    SndBase* controls[64] = {};
    int count = 0;
    for (SndBase* control = m_pHeadSFXCTL; control; control = control->m_pNextSFX)
        controls[count++] = control;
    m_pHeadSFXCTL = 0;
    SndBase* tail = 0;
    for (;;)
    {
        bool found = false;
        int index = 0;
        int minimum = 64;
        for (int i = 0; i < m_NumLoadedSFXCTL; ++i)
        {
            if (controls[i])
            {
                int id = controls[i]->GetSFX_ID();
                found = true;
                if (id < minimum)
                {
                    minimum = id;
                    index = i;
                }
            }
        }
        if (!found)
            break;
        if (!m_pHeadSFXCTL)
            m_pHeadSFXCTL = controls[index];
        else
            tail->m_pNextSFX = controls[index];
        tail = controls[index];
        tail->m_pNextSFX = 0;
        controls[index] = 0;
    }
}


void CSTATE_Base::DisconnectMixMap()
{
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
    {
        int* inputs = object->GetInputBlockPtr();
        if (inputs)
            for (int i = 0; i < 16; ++i) inputs[i] = 0;
        int* outputs = object->GetOutputBlockPtr();
        if (outputs)
            for (int i = 0; i < 16; ++i) outputs[i] = 0;
        object->SetOutputsPtr(0);
        object->SetInputsPtr(0);
    }
    for (SndBase* object = m_pHeadSFXCTL; object; object = object->m_pNextSFX)
    {
        int* inputs = object->GetInputBlockPtr();
        if (inputs)
            for (int i = 0; i < 16; ++i) inputs[i] = 0;
        int* outputs = object->GetOutputBlockPtr();
        if (outputs)
            for (int i = 0; i < 16; ++i) outputs[i] = 0;
        object->SetInputsPtr(0);
        object->SetOutputsPtr(0);
    }
}


void CSTATE_Base::SafeConnectOrphanObjects()
{
    for (SndBase* CurSFXOBj=m_pHeadSFXObj; CurSFXOBj; CurSFXOBj=CurSFXOBj->m_pNextSFX) {
        if (!CurSFXOBj->GetOutputBlockPtr()) CurSFXOBj->SetOutputsPtr(g_DMIX_DummyOutputBlock);
        if (!CurSFXOBj->GetInputBlockPtr()) CurSFXOBj->SetInputsPtr(g_DMIX_DummyInputBlock);
    }
    for (SndBase* CurSFXCtl=m_pHeadSFXCTL; CurSFXCtl; CurSFXCtl=CurSFXCtl->m_pNextSFX) {
        if (!CurSFXCtl->GetOutputBlockPtr()) CurSFXCtl->SetOutputsPtr(g_DMIX_DummyOutputBlock);
        if (!CurSFXCtl->GetInputBlockPtr()) CurSFXCtl->SetInputsPtr(g_DMIX_DummyInputBlock);
    }
}


SFXCTL* CSTATE_Base::HasCtrlBeenAdded(int id)
{
    for (SndBase* control=m_pHeadSFXCTL; control; control=control->m_pNextSFX)
        if (control->GetObjectIndex()==id) return static_cast<SFXCTL*>(control);
    return 0;
}


SFXCTL* CSTATE_Base::NewSFXCtrl(int id)
{
    SFXCTL* NewSFXCTL=HasCtrlBeenAdded(id);
    if (!NewSFXCTL) {
        if (id==-1) return 0;
        NewSFXCTL=m_pStateMgr->CreateSFXCTL(m_InstNum,id);
        NewSFXCTL->SetupSFX(this);
        if (!m_pHeadSFXCTL) m_pHeadSFXCTL=NewSFXCTL;
        else {
            SndBase* LastSFX=m_pHeadSFXCTL;
            while (LastSFX->m_pNextSFX) LastSFX=LastSFX->m_pNextSFX;
            LastSFX->m_pNextSFX=NewSFXCTL;
        }
        ++m_NumLoadedSFXCTL;
    }
    return NewSFXCTL;
}


void CSTATE_Base::NewSFXObj(int id)
{
    SFX_Base* NewlyCreatedSFXObj=m_pStateMgr->CreateSFX(m_InstNum,id);
    if (NewlyCreatedSFXObj) {
        NewlyCreatedSFXObj->SetupSFX(this);
        ++m_NumLoadedSFXObj;
        if (!m_pHeadSFXObj) m_pHeadSFXObj=NewlyCreatedSFXObj;
        else {
            SndBase* LastSFXObj=m_pHeadSFXObj;
            while (LastSFXObj->m_pNextSFX) LastSFXObj=LastSFXObj->m_pNextSFX;
            LastSFXObj->m_pNextSFX=NewlyCreatedSFXObj;
        }
    }
}


void CSTATE_Base::CreateSFXObjs()
{
    for (int n=0; n<32; ++n)
        if (static_cast<unsigned int>(m_SFXFlags)&(1u<<n)) NewSFXObj(n);
}


void CSTATE_Base::ForceCreateSFXCtrls(int controls)
{
    for (int n=0; n<32; ++n)
        if (static_cast<unsigned int>(controls)&(1u<<n)) NewSFXCtrl(n);
}


bool CSTATE_Base::Detach()
{
    m_pAttachment=0;
    bIsAttached=false;
    for (SndBase* CurSFXOBj=m_pHeadSFXObj; CurSFXOBj; CurSFXOBj=CurSFXOBj->m_pNextSFX) {
        CurSFXOBj->Detach();
        CurSFXOBj->TurnOffMixer();
        gAEMSMgr.mWaitForResolve.DeleteRefToAsset(CurSFXOBj);
        if (int* output=CurSFXOBj->GetOutputBlockPtr())
            std::memset(output,0,16*sizeof(*output));
    }
    for (SndBase* CurSFXCtl=m_pHeadSFXCTL; CurSFXCtl; CurSFXCtl=CurSFXCtl->m_pNextSFX) {
        CurSFXCtl->Detach();
        if (int* output=CurSFXCtl->GetOutputBlockPtr())
            std::memset(output,0,16*sizeof(*output));
    }
    return true;
}


bool CSTATE_Base::IsDataLoaded()
{
    SndAssetQueue& cbs=gAEMSMgr.mWaitForResolve;
    for (SndAssetQueue::iterator i=cbs.begin(); i!=cbs.end(); ++i)
        if (i->pThis && i->pThis->GetStateBase()==this) return false;
    return true;
}


CSTATE_Base* CSTATE_Base::CreateState(unsigned int allocator )
{
    return new (s_StateInfo.stateName) CSTATE_Base;
}
