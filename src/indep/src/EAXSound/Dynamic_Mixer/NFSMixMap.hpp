#pragma once
#include "../AudioMemBase.hpp"
#include "../States/STATE_Base.hpp"
#include "NFSMixMapState.hpp"
enum eCamStates { DMIX_DEFAULT_CAM = 0, DMIX_REAR_CAM = 0, DMIX_NFS_BUMPER_CAM = 1, DMIX_NFS_INCAR_CAM = 2, DMIX_NFS_JUMP_CAM = 3, DMIX_NFS_NIS_CAM = 4, DMIX_NFS_COLLISION_CAM = 5, MAX_DMIX_CAMS = 6 };



class NFSMixMap : public AudioMemBase {
  public:
    NFSMixMap();
    ~NFSMixMap() ;

    void DestroyMainMixMap();
    void ResetMapData();
    void SetupStateRefCount();
    void AllocateMixerMemory();
    void PreProcessMixMap();
    void AllocateInputArrays();
    NFSMixMapState *GetNextMapState(bool bincrement);
    stCurveDataProc *GetCurveDataPtr(stMixCtlParams *pparams);

    int *AddScaleIDs(stMixCtlParams *pmixctl, int instance);
    int *AddScaleIDs(stMixEvtParams *pevtmixctl, int instance);

    stMixCtlProc *GetProcessMixCtlPtr(bool bincrement);

    void AssignMixCtlDataPtrs(stMixCtlProc *pmixctl, stMixCtlParams *pparms, int nstateindex, int ctlcount);

    stSubMixChProc *GetNextSubMixProc(bool bincrement);
    stMixChSharedData *GetNextSubMixShared(bool bincrement);
    stMixChUniqueData *GetNextSubMixUnique(bool bincrement);
    stMasterMixChProc *GetNextMasterMixProc(bool bincrement);
    stMasterMixChSharedData *GetNextMasterMixShared(bool bincrement);
    stMasterMixChUniqueData *GetNextMasterMixUnique(bool bincrement);
    st3DMixCtlProc *GetNext3DMixCtlProc(bool bincrement);
    st3DMixCtlSharedData *GetNext3DMixCtlShared(bool bincrement);
    st3DMixCtlUniqueData *GetNext3DMixCtlUnique(bool bincrement);
    stEvtMixCtlProc *GetNextEvtMixCtlProc(bool bincrement);
    stEvtMixCtlSharedData *GetNextEvtMixCtlShared(bool bincrement);
    stEvtMixCtlUniqueData *GetNextEvtMixCtlUnique(bool bincrement);

    NFSMixMap *GetMasterMixMap();
    NFSMixMap *GetSecondaryMap();

    int GetMapType() { return m_MapType; } 

    virtual void InitMixMap(int *pmixmap, NFSMixMap *pMasterMixMap);

    void CreateMainMapState(eMAINMAPSTATES estate, int numstates, int objnum);

    void InitMainMapStates();

    void AddMapState(eMAINMAPSTATES estate, int numdups);

    int m_StateRefCount[13]; 

    virtual void ProcessMixMap(float dt, eCamStates camstate);

    void Update3DMixCtls();
    void UpdateEvtMixCtls();
    void UpdateATREvent(stEvtMixCtlProc *pProc);
    void UpdateASREvent(stEvtMixCtlProc *pProc);
    void UpdateAREvent(stEvtMixCtlProc *pProc);
    void UpdateLFOEvent(stEvtMixCtlProc *pProc);
    void UpdateSubChannels();
    void UpdateMasterChannels();

    void MixMasterChannels();

    void SetupStateRefCountFromGame(int nstate, int ncopy);
    void SetupStateProcArrays();

    int *GetMasterChannelInputPtr(int nsize);
    int *GetSubChannelInputPtr(int nsize);
    int *GetMasterChannelOutputArrayPtr(int nNumChannels);
    int *GetNextInputBlock(bool bincrement);
    int GetMapStateCopies(int nstate);

    NFSMixMapState* GetStateProc(int nID) { return m_pStateProcs[nID]; } 

    int *GetMixMapPointer(); 

    void ConnectMixMap();

    int *GetObjectPtr(int sfxid, bool busedB, bool bHACKINIT);

    static void AssignSFXCallbacks(int *(*getptrcb)(int), void (*setsfxoutcb)(int, int *), bool (*setsfxincb)(int, int *), int (*getstaterefcnt)(int),
                                   void (*mapreadycb)());

    bool SETSFXID(int id, int *ptr);

    void TestSETAllocationParams();

    static int *(*mGetOutPtrCB)(int);        
    static void (*mSetSFXOutCB)(int, int *); 
    static bool (*mSetSFXInCB)(int, int *);  
    static int (*mGetStateRefCnt)(int);      
    static void (*mMapReadyCB)();            

    stMixMapHeader *m_pMMHdr;  
    int m_MapType;             
    eCamStates m_PrevCamState; 
    eCamStates m_CurCamState;  
    float m_fDeltaTime;        
    float m_msDeltaTime;       

    NFSMixMap *m_pMasterMixMap; 

    int *m_pMixMap; 
    int m_dummyout; 

    NFSMixMapState **m_pStateProcs;        
    NFSMixMapState **m_pStateProcMemBlock; 

    int m_nStateMapCount; 

    int m_nAssignedInputBlocks;  
    int m_nAssignedMixMapStates; 
    int m_SharedMixCtlCount;     
    int m_SharedMixCtlsAssigned; 
    int m_UniqueMixCtlsAssigned; 

    int m_CurveProcsAdded;    
    int m_ScaleParamsAdded;   
    int m_ScaleParamsIDCount; 

    int m_CurveProcsTotal[10][2]; 

    int m_SharedSubMixCount;    
    int m_SharedMasterMixCount; 
    int m_Shared3DMixCtlCount;  
    int m_SharedEvtMixCtlCount; 

    int m_nAssignedMixCtlProc;   
    int m_AssignedMixCtlsShared; 
    int m_AssignedMixCtlsUnique; 

    int m_nAssignedSubMixProc;   
    int m_nAssignedSubMixShared; 
    int m_nAssignedSubMixUnique; 

    int m_nAssignedMasterMixProc;   
    int m_nAssignedMasterMixShared; 
    int m_nAssignedMasterMixUnique; 

    int m_nAssigned3DMixCtlProc;   
    int m_nAssigned3DMixCtlShared; 
    int m_nAssigned3DMixCtlUnique; 

    int m_nAssignedEvtMixCtlProc;   
    int m_nAssignedEvtMixCtlShared; 
    int m_nAssignedEvtMixCtlUnique; 

    int *m_pMasterChannelOutputArrayBlock; 
    int **m_pDynMixInputBlocks;            
    int **m_pScalePtrArray;                

    stCurveDataProc *m_pCurveDataArray;  
    stMixCtlSharedData *m_pMixCtlData_S; 
    stMixCtlUniqueData *m_pMixCtlData_U; 
    stMixCtlProc *m_pMixCtlProc;         

    stEvtMixCtlProc *m_pEvtMixCtlProc;         
    stEvtMixCtlSharedData *m_pEvtMixCtlData_S; 
    stEvtMixCtlUniqueData *m_pEvtMixCtlData_U; 

    st3DMixCtlProc *m_p3DMixCtlProc;         
    st3DMixCtlSharedData *m_p3DMixCtlData_S; 
    st3DMixCtlUniqueData *m_p3DMixCtlData_U; 

    stMixChSharedData *m_pSubChData_S; 
    stMixChUniqueData *m_pSubChData_U; 
    stSubMixChProc *m_pSubChProc;      

    stMasterMixChSharedData *m_pMasterChData_S; 
    stMasterMixChUniqueData *m_pMasterChData_U; 
    stMasterMixChProc *m_pMasterChProc;         

    int m_SFXOBJsAdded;        
    int m_SFXCTLsAdded;        
    int m_DataProcsAdded;      
    int m_MixCtlsAdded;        
    int m_3DMixCtlsAdded;      
    int m_SubMixChannelsAdded; 
    int m_MasterChannelsAdded; 
    int m_EventCtlsAdded;      
    int m_n3DCamStatesAdded;   

    int m_nTotalMasterChannelInputs;    
    int m_nTotalMasterChannel3DOutputs; 
    int m_nTotalSubChannelInputs;       
    int m_nTotalSubChannel3DOutputs;    
    int m_nTotalUniqueMasterChannels;   

    int m_CurrentMasterInputOffset; 
    int m_CurrentSubInputOffset;    
    int *m_pMasterChannelInputs;    
    int *m_pSubChannelInputs;       

    int m_CurrentStateProcBlockOffset;        
    int m_CurrentEvtMixCtlPtrBlockOffset;     
    int m_Current3DMixCtlPtrBlockOffset;      
    int m_CurrentSubChannelPtrBlockOffset;    
    int m_CurrentMasterChannelPtrBlockOffset; 
    int m_CurrentMasterInputBlockOffset;      
    int m_CurrentSubInputBlockOffset;         
    int m_CurrentMasterOutputBlockOffset;     

    float m_fDeltaTimeRatio[2]; 
};

extern int g_DMIX_DummyOutputBlock[16];
extern int g_DMIX_DummyInputBlock[16];


static_assert(sizeof(NFSMixMap) == 0x1e0, "PC mix map layout");


inline stMasterMixChProc* NFSMixMap::GetNextMasterMixProc(bool bincrement)
{
stMasterMixChProc* result = m_pMasterChProc + m_nAssignedMasterMixProc;
if (bincrement) ++m_nAssignedMasterMixProc;
return result;
}


inline stSubMixChProc* NFSMixMap::GetNextSubMixProc(bool bincrement)
{
stSubMixChProc* result = m_pSubChProc + m_nAssignedSubMixProc;
if (bincrement) ++m_nAssignedSubMixProc;
return result;
}


inline bool NFSMixMap::SETSFXID(int id, int* ptr)
{
return mSetSFXInCB(id, ptr);
}


inline st3DMixCtlProc* NFSMixMap::GetNext3DMixCtlProc(bool bincrement)
{
st3DMixCtlProc* result = m_p3DMixCtlProc + m_nAssigned3DMixCtlProc;
if (bincrement) ++m_nAssigned3DMixCtlProc;
return result;
}


inline stEvtMixCtlProc* NFSMixMap::GetNextEvtMixCtlProc(bool bincrement)
{
stEvtMixCtlProc* result = m_pEvtMixCtlProc + m_nAssignedEvtMixCtlProc;
if (bincrement) ++m_nAssignedEvtMixCtlProc;
return result;
}


inline stMasterMixChUniqueData* NFSMixMap::GetNextMasterMixUnique(bool bincrement)
{
stMasterMixChUniqueData* result = m_pMasterChData_U + m_nAssignedMasterMixUnique;
if (bincrement) ++m_nAssignedMasterMixUnique;
return result;
}


inline stMixChUniqueData* NFSMixMap::GetNextSubMixUnique(bool bincrement)
{
stMixChUniqueData* result = m_pSubChData_U + m_nAssignedSubMixUnique;
if (bincrement) ++m_nAssignedSubMixUnique;
return result;
}


inline stMixCtlProc* NFSMixMap::GetProcessMixCtlPtr(bool bincrement)
{
stMixCtlProc* result = m_pMixCtlProc + m_nAssignedMixCtlProc;
if (bincrement) ++m_nAssignedMixCtlProc;
return result;
}


inline NFSMixMap::NFSMixMap()
{
m_pStateProcs = 0;
m_nStateMapCount = 0;
m_fDeltaTimeRatio[1] = 1.0f;
m_fDeltaTimeRatio[0] = 1.0f;
}


inline void NFSMixMap::InitMainMapStates()
{
SetupStateProcArrays();
ConnectMixMap();
}


inline NFSMixMap* NFSMixMap::GetSecondaryMap()
{
return m_pMasterMixMap ? m_pMasterMixMap : this;
}


inline int* NFSMixMap::GetMasterChannelOutputArrayPtr(int nsize)
{
int* result = m_pMasterChannelOutputArrayBlock + m_CurrentMasterOutputBlockOffset;
m_CurrentMasterOutputBlockOffset += nsize * 16;
return result;
}


inline int* NFSMixMap::GetSubChannelInputPtr(int nsize)
{
int* result = m_pSubChannelInputs + m_CurrentSubInputBlockOffset;
m_CurrentSubInputBlockOffset += nsize;
return result;
}


inline st3DMixCtlSharedData* NFSMixMap::GetNext3DMixCtlShared(bool bincrement)
{
st3DMixCtlSharedData* result = m_p3DMixCtlData_S + m_nAssigned3DMixCtlShared;
if (bincrement) ++m_nAssigned3DMixCtlShared;
return result;
}


inline st3DMixCtlUniqueData* NFSMixMap::GetNext3DMixCtlUnique(bool bincrement)
{
st3DMixCtlUniqueData* result = m_p3DMixCtlData_U + m_nAssigned3DMixCtlUnique;
if (bincrement) ++m_nAssigned3DMixCtlUnique;
return result;
}


inline stEvtMixCtlSharedData* NFSMixMap::GetNextEvtMixCtlShared(bool bincrement)
{
stEvtMixCtlSharedData* result = m_pEvtMixCtlData_S + m_nAssignedEvtMixCtlShared;
if (bincrement) ++m_nAssignedEvtMixCtlShared;
return result;
}


inline stEvtMixCtlUniqueData* NFSMixMap::GetNextEvtMixCtlUnique(bool bincrement)
{
stEvtMixCtlUniqueData* result = m_pEvtMixCtlData_U + m_nAssignedEvtMixCtlUnique;
result->output = 0;
result->qoutput = 0x7fff;
result->reset = 0;
result->reset_level = -10000;
if (bincrement) ++m_nAssignedEvtMixCtlUnique;
return result;
}


inline stMasterMixChSharedData* NFSMixMap::GetNextMasterMixShared(bool bincrement)
{
stMasterMixChSharedData* result = m_pMasterChData_S + m_nAssignedMasterMixShared;
if (bincrement) ++m_nAssignedMasterMixShared;
return result;
}


inline stMixChSharedData* NFSMixMap::GetNextSubMixShared(bool bincrement)
{
stMixChSharedData* result = m_pSubChData_S + m_nAssignedSubMixShared;
if (bincrement) ++m_nAssignedSubMixShared;
return result;
}
