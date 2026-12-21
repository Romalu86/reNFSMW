#pragma once
struct stMixMapHeader {
    int MixMapID;         
    int NumStates;        
    int StateTableOffset; 
    int DynamicMapOffset; 
};
struct stMixMapStateHdr {
    int StateIndex;          
    int OffsetMixCtlData;    
    int Offset3DMixCtlData;  
    int OffsetSubMixData;    
    int OffsetMasterMixData; 
    int OffsetPresetData;    
    int OffsetEventCtlData;  
    int Offset_Reserved_07;  
};
struct stCurveDataProc {
    int nINPUTID;     
    int *pInputParam; 
    int dBOutput;     
    int Q15Output;    
};
struct stMixCtlParams {
    int nINPUTID;        
    int nUScaleCntSwing; 
};
struct stMixCtlSharedData {
    stMixCtlParams *pstMixCtlParms; 
    int MIXCTLOBJID;                
    int nOffset;                    
    int nRatio;                     
};
struct stMixCtlUniqueData {
    stCurveDataProc *pstCurveData; 
    int **ppScaleRatios;           
    int CmpdBOut;                  
};
struct stMixCtlProc {
    stMixCtlSharedData *psdata; 
    stMixCtlUniqueData *pudata; 
};
struct st3DStateParams {
    int n3DSTATEINFOID;   
    int nCURVEID_DOPPLER; 
    int nQ0MinMax;        
    int nQ1MinMax;        
    int nQ2MinMax;        
    int nQ3MinMax;        
};
struct st3DMixCtlParams {
    int nINPUTID;                
    st3DStateParams StateParams; 
};
struct st3DMixCtlSharedData {
    st3DMixCtlParams *pMapParams;     
    st3DStateParams *pCurStateParams; 
    int CurCamState;                  
    int PrevCamState;                 
    int msSinceCamTrans;              
};
struct st3DMixCtlUniqueData {
    int nINPUTID;         
    int *pInputs;         
    int azimuth;          
    int dBRolloff;        
    int q15Rolloff;       
    int DopplerCents;     
    float fPrevDist;      
    float fPrevDeltaDist; 
};
struct st3DMixCtlProc {
    st3DMixCtlSharedData *p3DMixCtlData_S; 
    st3DMixCtlUniqueData *p3DMixCtlData_U; 
};
struct stMasterMixChParams {
    int MIXCHID;  
    int MixData;  
    int SFXOBJID; 
};
struct stSubMixChParams {
    int MIXCHID;         
    int UpperLowerSwing; 
};
struct stMasterMixChSharedData {
    stMasterMixChParams *pMapParams; 
    int MIXCHINID;                   
    int NumInputs;                   
    int *pPRESETS;                   
};
struct stMasterMixChUniqueData {
    int outputID;             
    int *pInputs;             
    int Output;               
    st3DMixCtlProc **p3DData; 
    int *pOutputs;            
};
struct stMixChSharedData {
    stSubMixChParams *pMapParams; 
    int MIXCHINID;                
    int NumInputs;                
};
struct stMixChUniqueData {
    int *pInputs; 
    int Output;   
};
struct stSubMixChProc {
    stMixChSharedData *pMixChData_S; 
    stMixChUniqueData *pMixChData_U; 
};
struct stMasterMixChProc {
    stMasterMixChSharedData *pMixChData_S; 
    stMasterMixChUniqueData *pMixChData_U; 
};
struct st3DMixCtlHdr {
    int Num3DMixCtls;        
    int NumMainMap3DMixCtls; 
    int Reserved_02;         
    int Reserved_03;         
};
struct stMixCtlHdr {
    int NumMixCtls;          
    int NumNewMixDataProcs;  
    int NumMainMixDataProcs; 
    int NumMainMixCtlOut;    
};
struct stMixChHdr {
    int NumMixChannels;   
    int NumUniqueSFXOBJs; 
    int NumMainIn;        
    int NumSecIn;         
};
struct stMixEventHdr {
    int NumEvents;   
    int Reserved_01; 
    int Reserved_02; 
    int Reserved_03; 
};
struct stMixEvtParams {
    int nEVTCTLID;       
    int nUScaleCntSwing; 
    int nTriggerID;      
    int nParam_00;       
    int nParam_01;       
    int nParam_02;       
};
struct stEvtMixCtlSharedData {
    stMixEvtParams *pMapParms; 
};
struct stEvtMixCtlUniqueData {
    float msTimeElapsed; 
    float msResetTime;   
    int reset;           
    int reset_level;     
    int *pTriggerPtr;    
    int **ppScaleRatios; 
    int output;          
    int qoutput;         
};
struct stEvtMixCtlProc {
    stEvtMixCtlSharedData *pData_S; 
    stEvtMixCtlUniqueData *pData_U; 
};



struct stMixStateParams {
    stMixCtlProc *pMixCtlProcs;           
    stSubMixChProc *pSubMixChProcs;       
    stMasterMixChProc *pMasterMixChProcs; 
    st3DMixCtlProc *p3DMixCtlProc;        
    stEvtMixCtlProc *pEvtMixCtlProc;      
};

class NFSMixMap;

class NFSMixMapState {
  public:
    NFSMixMapState();

    virtual ~NFSMixMapState();

    virtual void Initialize(NFSMixMap *pmm, int stateindex, int numstatecopies, int objnum);

    void AddMixState(int objnum, NFSMixMapState *pinst0);
    void RemoveState();
    void DestroyState();

    NFSMixMap *GetConnectMap(int nID);
    NFSMixMapState *GetMixMapProc(int refcnt);
    stMixCtlProc *GetMixCtlProc(int nMIXCTLIN_ID, int nInstance);
    st3DMixCtlProc *Get3DMixCtlProc(int n3DMIXCTLCREATE_ID, int nInstance);
    stEvtMixCtlProc *GetEvtMixCtlProc(int nEVENTID, int nInstance);
    stSubMixChProc *GetSubMixChProc(int nMIXCHIN_ID, int nInstance);
    stMasterMixChProc *GetMasterMixChProc(int nMIXCHIN_ID, int nInstance);
    NFSMixMapState *GetMixMapProcAddress();

    void InitializeSubChannels();
    void InitializeMasterChannels();

    int GetNumStateCopies(); 

    int GetNumMixCtlsAdded() { return m_MixCtlsAdded; } 
    int GetNumEvtMixCtlsAdded() { return m_EvtMixCtlsAdded; } 
    int GetNum3DMixCtlsAdded() { return m_3DMixCtlsAdded; } 
    int GetNumSubMixChannelsAdded() { return m_SubMixChannelsAdded; } 
    int GetNumMasterChannelsAdded() { return m_MasterChannelsAdded; } 

    void SetStateHdr(stMixMapStateHdr* phdr) { m_pMMStateHdr = phdr; } 

    void SetFirstStateInst(NFSMixMapState *pstate);

    int GetStateRefCount();

    void CreateMixCtls();
    void Create3DMixCtls();
    void CreateEvtMixCtls();
    void CreateSubMixChannels();
    void CreateMasterMixChannels();

    void ProcessMixMap(float t);

    void UpdateState(float t);

    NFSMixMap *m_pNFSMixMap; 

    stMixStateParams m_MixStateParams; 

    stMixMapStateHdr *m_pMMStateHdr; 
    stMixCtlHdr *m_pMixCtlHdr;       
    st3DMixCtlHdr *m_p3DMixCtlHdr;   
    stMixEventHdr *m_pEvtMixCtlHdr;  
    stMixChHdr *m_pMixChHdr;         
    stMixChHdr *m_pSubChHdr;         

    int *m_pChOutArrays; 

    int m_StateIndex;      
    int m_ThisStateRefCnt; 
    int m_ObjectIndex;     

    int m_NumStateCopies; 

    int m_MixCtlsAdded;               
    int m_3DMixCtlsAdded;             
    int m_EvtMixCtlsAdded;            
    int m_SubMixChannelsAdded;        
    int m_MasterChannelsAdded;        
    NFSMixMapState *m_pFirstInstance; 
};


static_assert(sizeof(NFSMixMapState) == 0x60, "PC mixer state stride");


inline NFSMixMapState* NFSMixMapState::GetMixMapProc(int refcnt)
{
return m_pFirstInstance + refcnt;
}
