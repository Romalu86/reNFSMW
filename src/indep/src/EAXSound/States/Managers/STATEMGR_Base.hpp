#pragma once
#include "../../AudioMemBase.hpp"
#include "../../EAXSound.hpp"
#include "../../SndBase.hpp"
#include "../STATE_Base.hpp"
#include "../../../../bware/inc/bList.hpp"
class SFX_Base;
class SFXCTL;
class CSTATEMGR_Base : public AudioMemBase
{
public:
    CSTATEMGR_Base();
    virtual ~CSTATEMGR_Base();
    virtual void Initialize(eMAINMAPSTATES type);
    static void RegisterSFXCTL(SndBase::TypeInfo* typeinfo);
    static void RegisterSFX(SndBase::TypeInfo* typeinfo);
    static void RegisterSTATE(CSTATE_Base::StateInfo* stateinfo);
    static void InitClassLists();
    static void ClearClassLists();
    void SafeConnectOrphanObjects();
    void DisconnectMixMap();
    virtual void EnterWorld(eSndGameMode mode);
    virtual CSTATE_Base* GetFreeState(void* object);
    virtual void UpdateParams(float t);
    virtual void ProcessUpdate();
    virtual void ExitWorld();
    eMAINMAPSTATES GetStateType();
    CSTATE_Base* GetStateObj(int instance);
    CSTATE_Base* GetStateObj(void* attachment);
    int GetStateObjCount() { return m_CurNumStates; }
    int GetAttachedStateCount();
    virtual bool IsDataLoaded();
    static bPList<SndBase::TypeInfo> m_SFXClassList;
    static bPList<SndBase::TypeInfo> m_SFXCTRLClassList;
    static bPList<CSTATE_Base::StateInfo> m_STATEClassList;
public:
    CSTATE_Base* CreateState(int StateInstType, int flags);
    SFX_Base* CreateSFX(int Instance, int SFXObjID);
    SFXCTL* CreateSFXCTL(int Instance, int SFXCtrlID);
protected:
    void Start();
    void Stop();
    float m_CurTime;
    float m_DeltaTime;
    eMAINMAPSTATES m_eStateType;
    CSTATE_Base* m_pHeadStateObj;
    int m_CurNumStates;
    bool bIsInitialized;
};
static_assert(sizeof(CSTATEMGR_Base)==0x1C, "PC audio state manager");


inline void CSTATEMGR_Base::EnterWorld(eSndGameMode)
{
bIsInitialized=true;
}


inline CSTATEMGR_Base::CSTATEMGR_Base()
{
m_eStateType=eMM_MAIN;
m_CurNumStates=0;
m_CurTime=0.0f;
m_DeltaTime=0.0f;
bIsInitialized=false;
m_pHeadStateObj=0;
}


inline CSTATE_Base* CSTATEMGR_Base::GetFreeState(void*)
{
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    if (!state->IsAttached()) return state;
return 0;
}


inline int CSTATEMGR_Base::GetAttachedStateCount()
{
int count=0;
for (CSTATE_Base* state=m_pHeadStateObj; state; state=state->m_pNextState)
    if (state->IsAttached()) ++count;
return count;
}


inline CSTATEMGR_Base::~CSTATEMGR_Base()
{

}
