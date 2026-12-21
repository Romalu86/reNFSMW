#pragma once
#include "ug/SndDataParams.hpp"
#include "States/STATE_Base.hpp"
#include "AudioMemBase.hpp"
class CSTATE_Base;
class SFXCTL;
class EAXCar;
class EAX_CarState;
enum DMX_PRESET_TYPE { DMX_VOL=0, DMX_PITCH=1, DMX_FREQ=2, DMX_AZIM=3, DMX_DEPTH=4 };

class SndBase : public AudioMemBase
{
public:
    struct TypeInfo
    {
        int ObjectID;
        char* typeName;
        TypeInfo* baseTypeInfo;
        SndBase* (*createObject)(unsigned int);
        SndBase* CreateObject(unsigned int)
        {
            if (!createObject) return 0;
            return createObject((ObjectID>>24)&15);
        }
    };
    SndBase();
    virtual ~SndBase();
    virtual TypeInfo* GetTypeInfo() const;
    virtual const char* GetTypeName() const;
    static TypeInfo* GetStaticTypeInfo();
    int GetObjectIndex();
    void SetObjectID(int id) { objectID=id; }
    int GetInstanceID();
    int GetGroupID();
    int GetSFX_ID() { return (objectID >> 4) & 0x7f; }
    int GetUniqueID() { return objectID; }
    bool IsOfExactType(const TypeInfo* typeInfo) const;
    bool IsOfType(const TypeInfo* typeInfo) const;
    virtual int GetController(int index ) { return -1; }
    virtual void AttachController(SFXCTL* control ) {}
    virtual void SetupSFX(CSTATE_Base* state);
    virtual void SetupLoadData() { InitSFX(); }
    virtual void InitSFX() { if (m_pInputBlock) m_pInputBlock[15] = 1; }
    virtual void Destroy() {}
    virtual void UpdateParams(float t ) {}
    virtual void ProcessUpdate() {}
    virtual void Detach() {}
    virtual void UpdateMixerOutputs() {}
    void LoadAsset(Attrib::StringKey filename, eSNDDATAPATH path, eSNDDATATYPE dataType, eBANK_SLOT_TYPE slot, bool loadToTop);
    void LoadAsset(stSndAssetQueue& request, eBANK_SLOT_TYPE slot);
    static void LoadCB(int, int);
    void TurnOffMixer();
    bool IsEnabled();
    void Enable();
    void Disable();
    void SetDMIX_Input(int index, int value);
    int GetDMIX_InputValue(int index);
    int* GetOutputBlockPtr() { return m_pOutPutBlock; }
    int* GetInputBlockPtr() { return m_pInputBlock; }
    void SetOutputValue(int index, int value);
    int* GetOutputPtr(int index);
    void SetOutputsPtr(int* ptr) { m_pOutPutBlock = ptr; }
    void SetInputsPtr(int* ptr) { m_pInputBlock = ptr; if (ptr) ptr[15] = 1; }
    int GetDMixOutput(int index, DMX_PRESET_TYPE type);
    int GetDMixLevelOutput(int index);
    int GetDMixPitchOutput(int index);
    int GetDMixAzimuthOutput(int index);
    bool IsMixInConnected();
    bool IsMixOutConnected();
    void BindSoundState(CSTATE_Base* state)
    {
        if (state->m_eStateType == eMM_PLAYERCAR || state->m_eStateType == eMM_AIRACECAR ||
            state->m_eStateType == eMM_COPCAR || state->m_eStateType == eMM_TRUCK ||
            state->m_eStateType == eMM_TRAFFIC)
            m_pEAXCar = reinterpret_cast<EAXCar*>(state);
        else
            m_pEAXCar = 0;
        SetStateBase(state);
    }
    void SetStateBase(CSTATE_Base* state) { m_pStateBase = state; }
    CSTATE_Base* GetStateBase() { return m_pStateBase; }
    EAX_CarState* GetPhysCar();
    void DebugPrintOrphanObjects();
    SndBase* m_pNextSFX;
    static float m_fRunningTime;
    static float m_fDeltaTime;
private:
    bool m_bIsEnabled;
    int* m_pOutPutBlock;
    int* m_pInputBlock;
protected:
    static TypeInfo s_TypeInfo;
    CSTATE_Base* m_pStateBase;
    EAXCar* m_pEAXCar;
    unsigned short m_refCount;
    unsigned short m_allocatorIndex;
    int objectID;
};
static_assert(sizeof(SndBase) == 0x24, "PC SndBase object");
static_assert(sizeof(SndBase::TypeInfo) == 16, "PC SndBase TypeInfo");


inline int SndBase::GetObjectIndex()
{
    return (GetTypeInfo()->ObjectID >> 4) & 0xfff;
}


inline void SndBase::Disable()
{
    m_bIsEnabled = false;
}


inline void SndBase::Enable()
{
    m_bIsEnabled = true;
}


inline bool SndBase::IsEnabled()
{
    return m_bIsEnabled;
}


inline EAX_CarState* SndBase::GetPhysCar()
{
    return m_pStateBase->GetPhysCar();
}


inline void SndBase::TurnOffMixer()
{
    if (m_pInputBlock) m_pInputBlock[15]=0;
}


inline void SndBase::SetDMIX_Input(int index, int value)
{
    m_pOutPutBlock[index]=value;
}


inline int SndBase::GetDMIX_InputValue(int index)
{
    return m_pOutPutBlock[index];
}

// R26 independent standalone carriers for original declared output/group methods.
inline int SndBase::GetGroupID()
{
    return (objectID & 0x00FF0000) >> 16;
}

inline void SndBase::SetOutputValue(int index, int value)
{
    m_pOutPutBlock[index] = value;
}

inline int* SndBase::GetOutputPtr(int index)
{
    return m_pOutPutBlock + index;
}


inline SndBase::SndBase()
{
    m_refCount = 0;
    m_pEAXCar = 0;
    m_pStateBase = 0;
    m_pOutPutBlock = 0;
    m_pInputBlock = 0;
    m_pNextSFX = 0;
    m_bIsEnabled = false;
    m_fDeltaTime = 0.0f;
    m_fRunningTime = 0.0f;
}

#include "EAXAemsManager.h"

inline SndBase::~SndBase()
{
    gAEMSMgr.mWaitForResolve.DeleteRefToAsset(this);
}


inline void CSTATE_Base::Attach(void* attachment)
{
    m_pAttachment = attachment;
    bIsAttached = true;
    for (SndBase* control = m_pHeadSFXCTL; control; control = control->m_pNextSFX)
        control->InitSFX();
    LoadData();
}
