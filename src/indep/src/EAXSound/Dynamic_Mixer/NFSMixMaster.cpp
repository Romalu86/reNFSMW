#include "../Dynamic_Mixer/NFSMixMaster.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../misc/bFile.hpp"

// Original global declaration FDR10/0x00BFFCB4. All four native strings and
// pointer-table entries at 0x008F0394 are recorded in the R24 lane audit.
char* szMixMapFiles[4] = {
    const_cast<char*>("SOUND\\MixMaps\\MAPOUTPUT.mxb"),
    const_cast<char*>("SOUND\\MixMaps\\MAPOUTPUTDRG.mxb"),
    const_cast<char*>("SOUND\\MixMaps\\MAPOUTPUT2CR.mxb"),
    const_cast<char*>("SOUND\\MixMaps\\MAPOUTPUT2DR.mxb")
};


NFSMixMaster::NFSMixMaster()
{
m_pMainMixMap = 0;
m_pSecondaryMixMap = 0;
m_pCurDynMMP = 0;
m_pHeadDynMMP = 0;
m_pTailDynMMP = 0;
m_pSecDynamicMMP = 0;
m_pSecDynMMPHead = 0;
m_pSecDynMMPTail = 0;
m_bMapReady = false;
for (int n = 0; n < 13; ++n) m_StateRefCount[n] = 0;
}


NFSMixMaster::~NFSMixMaster()
{
if (m_pMainMixMap)
{
    delete m_pMainMixMap;
    m_pMainMixMap = 0;
}
}


void NFSMixMaster::DestroyMap()
{
m_pMainMixMap->DestroyMainMixMap();
}


void NFSMixMaster::AssignSFXCallbacks(int* (*getptrcb)(int), void (*setsfxoutcb)(int, int*), bool (*setsfxincb)(int, int*), int (*getstaterefcnt)(int), void (*mapreadycb)())
{
NFSMixMap::AssignSFXCallbacks(getptrcb, setsfxoutcb, setsfxincb, getstaterefcnt, mapreadycb);
}


void NFSMixMaster::ProcessMixMap(float dt, eCamStates ecam)
{
if (m_bMapReady) m_pMainMixMap->ProcessMixMap(dt, ecam);
}


void NFSMixMaster::InitMixMap(int param )
{
m_pMainMixMap->InitMixMap(m_pMainMixMapData, m_pMainMixMap);
m_pMainMixMap->AllocateMixerMemory();
for (int n = 0; n < 13; ++n) m_StateRefCount[n] = m_pMainMixMap->GetMapStateCopies(n);
for (int n = 0; n < 13; ++n)
    for (int instance = 0; instance < m_StateRefCount[n]; ++instance)
        m_pMainMixMap->CreateMainMapState(static_cast<eMAINMAPSTATES>(n), m_StateRefCount[n], instance);
m_pMainMixMap->AllocateInputArrays();
for (int n = 0; n < 13; ++n)
    for (int instance = 0; instance < m_pMainMixMap->m_StateRefCount[n]; ++instance)
    {
        NFSMixMapState* state = m_pMainMixMap->m_pStateProcs[n]->GetMixMapProc(instance);
        state->CreateSubMixChannels();
        state->CreateMasterMixChannels();
    }
m_pMainMixMap->InitMainMapStates();
m_bMapReady = true;
NFSMixMap::mMapReadyCB();
}

// PC 004F1EC0; R24 independent native audit in evidence.
void NFSMixMaster::CreateMainMainMap(eRACETYPE eMapType)
{
    m_bMapReady = false;
    m_pMainMixMap = ::new (__FILE__, __LINE__) NFSMixMap;
    LoadMixMapFile(MMTYPE_MAIN, szMixMapFiles[eMapType]);
}

// PC 004E3F80; R24 independent native audit in evidence.
void NFSMixMaster::DestroyMainMainMap()
{
    if (m_pMainMixMap) {
        m_pMainMixMap->DestroyMainMixMap();
        ::delete m_pMainMixMap;
        m_pMainMixMap = 0;
    }
    if (m_pMainMixMapData) {
        gAudioMemoryManager.FreeMemory(m_pMainMixMapData);
        m_pMainMixMapData = 0;
    }
    m_bMapReady = false;
}

// PC 004EA520; R24 independent native audit in evidence.
void NFSMixMaster::LoadMixMapFile(eMMTYPE etype, char* pfilename)
{
    int nfilesize = bFileSize(pfilename);
    char* memptr = 0;
    switch (etype) {
        case MMTYPE_MAIN:
            m_pMainMixMapData = static_cast<int*>(gAudioMemoryManager.AllocateMemory(nfilesize, "Main Dyn MixMap", false));
            memptr = reinterpret_cast<char*>(m_pMainMixMapData);
            break;
        case MMTYPE_SECONDARY:
            m_pSecondaryMixMapData = static_cast<int*>(::operator new[](static_cast<std::size_t>(nfilesize), __FILE__, __LINE__));
            memptr = reinterpret_cast<char*>(m_pSecondaryMixMapData);
            break;
        case MMTYPE_DYNAMIC:
            break;
        default:
            return;
    }
    m_LoadMapID = etype;
    bFile* file = bOpen(pfilename, 1, 1);
    if (file) {
        bRead(file, memptr, nfilesize);
        bClose(file);
    }
}
