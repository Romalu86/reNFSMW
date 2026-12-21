#pragma once
#include "NFSMixMap.hpp"
enum eRACETYPE { eRACE_CIRCUIT = 0, eRACE_DRAG = 1, eRACE_TWOCIRC = 2, eRACE_TWODRG = 3 };
enum eMMTYPE { MMTYPE_MAIN = 0, MMTYPE_SECONDARY = 1, MMTYPE_DYNAMIC = 2, MMTYPE_SECONDARYDYNAMIC = 3 };



struct NFSMixChannel;

struct stDynMixMap {
    NFSMixMapState *pNext;   
    NFSMixMapState *pPrev;   
    NFSMixMapState *pMMProc; 
};

class NFSMixMaster : public AudioMemBase {
  public:
    NFSMixMaster();           
    ~NFSMixMaster() ; 

    void CreateMainMainMap(eRACETYPE eMapType); 
    void DestroyMainMainMap();                  

    void SetMainMixMapPtr(int *pmem);
    void ConnectMap();
    void DestroyMap();
    void LoadMixMapFile(eMMTYPE etype, char *pfilename);

    static void LoadDataCallback(int param, int error_status);

    

    void InitMixMap(int param);

    void TestSETAllocationParams();

    static void AssignSFXCallbacks(int *(*getptrcb)(int), void (*setsfxoutcb)(int, int *), bool (*setsfxincb)(int, int *), int (*getstaterefcnt)(int),
                                   void (*mapreadycb)());

    void ProcessMixMap(float dt, eCamStates ecam);

    bool IsMixMapReady() { return m_bMapReady; }

    void AssignMixMap(int *mapfile);

    int m_LoadMapID;               
    stDynMixMap *m_pCurDynMMP;     
    stDynMixMap *m_pHeadDynMMP;    
    stDynMixMap *m_pTailDynMMP;    
    stDynMixMap *m_pSecDynamicMMP; 
    stDynMixMap *m_pSecDynMMPHead; 
    stDynMixMap *m_pSecDynMMPTail; 
    int *m_pMainMixMapData;        
    int *m_pSecondaryMixMapData;   
    NFSMixMap *m_pMainMixMap;      
    NFSMixMap *m_pSecondaryMixMap; 
    NFSMixChannel *m_pSFXMxCh;     
    bool m_bMapReady;              
    int m_StateRefCount[13];       
    int m_nCurNumDMMP;             
    int m_nCurNumSecondaryDMMP;    
};


static_assert(sizeof(NFSMixMaster) == 0x74, "PC mix master layout");
