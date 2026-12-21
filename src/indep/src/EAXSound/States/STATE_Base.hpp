#pragma once
#include "../AudioMemBase.hpp"

enum eMAINMAPSTATES
{
    eMM_MAIN=0, eMM_MUSIC=1, eMM_PLAYERCAR=2, eMM_AIRACECAR=3,
    eMM_COPCAR=4, eMM_TRAFFIC=5, eMM_ENVIRONMENT=6, eMM_COLLISION=7,
    eMM_DRIVEBY=8, eMM_PLANE=9, eMM_TRAIN=10, eMM_HELICOPTER=11,
    eMM_TRUCK=12, eMM_MAX_MAIN_MIXSTATES=13
};
class SndBase;
class SFXCTL;
class EAX_CarState;
class CSTATEMGR_Base;
class CSTATE_Base : public AudioMemBase
{
public:
    struct StateInfo
    {
        int StateID;
        const char* stateName;
        StateInfo* baseStateInfo;
        CSTATE_Base* (*createState)(unsigned int);
        CSTATE_Base* CreateState(unsigned int)
        {
            if (!createState) return 0;
            return createState((StateID>>24)&15);
        }
    };
    CSTATE_Base();
    virtual ~CSTATE_Base();
    virtual void Setup(int flags);
    virtual void PreLoadAssets() {}
    virtual void Attach(void* attachment);
    virtual void LoadData();
    virtual void UpdateParams(float t);
    virtual void ProcessUpdate();
    virtual bool Detach();
    virtual void Destroy();
    virtual StateInfo* GetStateInfo() const;
    virtual const char* GetStateName() const;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
    SndBase* GetSFXObject(int id);
    SndBase* GetSFXCTLObject(int id);
    void SafeConnectOrphanObjects();
    void DisconnectMixMap();
    void ForceCreateSFXCtrls(int controls);
    EAX_CarState* GetPhysCar();
    float GetCurTime();
    float GetDeltaTime();
    bool IsDataLoaded();
    bool IsAttached() { return bIsAttached; }
    bool IsAttachedToThis(void* attachment) { return m_pAttachment==attachment; }
    SndBase* GetHeadSFXOBJ();
    CSTATE_Base* m_pNextState;
    CSTATE_Base* m_pPreviousState;
    CSTATEMGR_Base* m_pStateMgr;
    int m_InstNum;
    eMAINMAPSTATES m_eStateType;
    int m_StateInstType;
    void* m_pAttachment;
protected:
    static StateInfo s_StateInfo;
    SndBase* m_pHeadSFXCTL;
    SndBase* m_pHeadSFXObj;
    int m_SFXFlags;
    int m_NumLoadedSFXObj;
    int m_NumLoadedSFXCTL;
    EAX_CarState* m_pCar;
    bool bIsAttached;
    float t_CurTime;
    float t_DeltaTime;
    void CreateSFXCtrls();
    void CreateSFXObjs();
    void NewSFXObj(int id);
    SFXCTL* NewSFXCtrl(int id);
    SFXCTL* HasCtrlBeenAdded(int id);
    void SortSFXCtl();
};
static_assert(sizeof(CSTATE_Base) == 0x44, "PC audio state base");


inline EAX_CarState* CSTATE_Base::GetPhysCar()
{
    return m_pCar;
}


inline float CSTATE_Base::GetCurTime()
{
    return t_CurTime;
}


inline float CSTATE_Base::GetDeltaTime()
{
    return t_DeltaTime;
}

// R26 independent static accessor; dynamic GetStateInfo is a separate native body.
inline CSTATE_Base::StateInfo* CSTATE_Base::GetStaticStateInfo()
{
    return &s_StateInfo;
}


inline CSTATE_Base::CSTATE_Base()
{
    m_pNextState = 0;
    m_pPreviousState = 0;
    m_pStateMgr = 0;
    m_InstNum = 0;
    m_eStateType = eMM_MAIN;
    m_pHeadSFXCTL = 0;
    m_pHeadSFXObj = 0;
    m_NumLoadedSFXObj = 0;
    m_NumLoadedSFXCTL = 0;
    m_pCar = 0;
    t_CurTime = 0.0f;
    t_DeltaTime = 0.0f;
}


inline CSTATE_Base::~CSTATE_Base()
{
    Destroy();
}

#include "../SndBase.hpp"
