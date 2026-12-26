#include "../../Identifiers/AudioValues.hpp"
#include "../../Identifiers/EngineLimits.hpp"
#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include "../EAXSndUtil.h"
#include "../Dynamic_Mixer/NFSMixMap.hpp"

#pragma bss_seg(".bss$066")
int g_DMIX_DummyOutputBlock[16];
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$067")
int g_DMIX_DummyInputBlock[16];
#pragma bss_seg(MW_ZERO_SECTION)
#include <new>
#include <cstdint>

NFSMixMap::~NFSMixMap()
{

}

void NFSMixMap::AssignSFXCallbacks(int* (*getptrcb)(int), void (*setsfxoutcb)(int, int*), bool (*setsfxincb)(int, int*), int (*getstaterefcnt)(int), void (*mapreadycb)())
{
mGetOutPtrCB = getptrcb;
mSetSFXOutCB = setsfxoutcb;
mSetSFXInCB = setsfxincb;
mGetStateRefCnt = getstaterefcnt;
mMapReadyCB = mapreadycb;
}

int* (*NFSMixMap::mGetOutPtrCB)(int) = 0;
void (*NFSMixMap::mSetSFXOutCB)(int, int*) = 0;
bool (*NFSMixMap::mSetSFXInCB)(int, int*) = 0;
int (*NFSMixMap::mGetStateRefCnt)(int) = 0;
void (*NFSMixMap::mMapReadyCB)() = 0;

void NFSMixMap::ResetMapData()
{
m_nAssignedMixMapStates = 0;
m_MixCtlsAdded = 0;
m_SharedMixCtlCount = 0;
m_nAssignedMixCtlProc = 0;
m_AssignedMixCtlsShared = 0;
m_AssignedMixCtlsUnique = 0;
m_ScaleParamsAdded = 0;
m_ScaleParamsIDCount = 0;
for (int n = 0; n < 10; ++n) { m_CurveProcsTotal[n][0] = 0; m_CurveProcsTotal[n][1] = 0; }
m_3DMixCtlsAdded = 0;
m_EventCtlsAdded = 0;
m_nAssignedInputBlocks = 0;
m_nAssigned3DMixCtlProc = 0;
m_nAssigned3DMixCtlShared = 0;
m_nAssigned3DMixCtlUnique = 0;
m_nAssignedEvtMixCtlProc = 0;
m_nAssignedEvtMixCtlShared = 0;
m_nAssignedEvtMixCtlUnique = 0;
m_PrevCamState = DMIX_DEFAULT_CAM;
m_CurCamState = DMIX_DEFAULT_CAM;
m_Shared3DMixCtlCount = 0;
m_SharedEvtMixCtlCount = 0;
m_SubMixChannelsAdded = 0;
m_SharedSubMixCount = 0;
m_nAssignedSubMixProc = 0;
m_nAssignedSubMixShared = 0;
m_nAssignedSubMixUnique = 0;
m_MasterChannelsAdded = 0;
m_SharedMasterMixCount = 0;
m_nAssignedMasterMixProc = 0;
m_nAssignedMasterMixShared = 0;
m_nAssignedMasterMixUnique = 0;
m_CurrentStateProcBlockOffset = 0;
m_nTotalMasterChannelInputs = 0;
m_CurrentMasterInputBlockOffset = 0;
m_CurrentSubInputBlockOffset = 0;
m_CurrentMasterOutputBlockOffset = 0;
m_CurrentMasterChannelPtrBlockOffset = 0;
m_CurrentSubChannelPtrBlockOffset = 0;
m_Current3DMixCtlPtrBlockOffset = 0;
m_CurrentEvtMixCtlPtrBlockOffset = 0;
m_nTotalMasterChannel3DOutputs = 0;
m_nTotalSubChannelInputs = 0;
m_nTotalSubChannel3DOutputs = 0;
m_nTotalUniqueMasterChannels = 0;
m_SFXOBJsAdded = 0;
m_SFXCTLsAdded = 0;
m_DataProcsAdded = 0;
m_n3DCamStatesAdded = 0;
m_SharedMixCtlsAssigned = 0;
m_UniqueMixCtlsAssigned = 0;
m_CurveProcsAdded = 0;
m_CurrentMasterInputOffset = 0;
m_CurrentSubInputOffset = 0;
m_pStateProcMemBlock = 0;
m_pDynMixInputBlocks = 0;
m_pScalePtrArray = 0;
m_pCurveDataArray = 0;
m_pMixCtlData_S = 0;
m_pMixCtlData_U = 0;
m_pMixCtlProc = 0;
m_pEvtMixCtlProc = 0;
m_pEvtMixCtlData_S = 0;
m_pEvtMixCtlData_U = 0;
m_p3DMixCtlProc = 0;
m_p3DMixCtlData_S = 0;
m_p3DMixCtlData_U = 0;
m_pSubChData_S = 0;
m_pSubChData_U = 0;
m_pSubChProc = 0;
m_pMasterChData_S = 0;
m_pMasterChData_U = 0;
m_pMasterChProc = 0;
m_pMasterChannelInputs = 0;
m_pSubChannelInputs = 0;
m_pMasterChannelOutputArrayBlock = 0;
}

void NFSMixMap::DestroyMainMixMap()
{
FreeMemory(m_pStateProcs);
m_pStateProcs = 0;
FreeMemory(m_pMasterChannelInputs);
m_pMasterChannelInputs = 0;
FreeMemory(m_pSubChannelInputs);
m_pSubChannelInputs = 0;
FreeMemory(m_pMasterChannelOutputArrayBlock);
m_pMasterChannelOutputArrayBlock = 0;
FreeMemory(m_pStateProcMemBlock);
m_pStateProcMemBlock = 0;
FreeMemory(m_pScalePtrArray);
m_pScalePtrArray = 0;
FreeMemory(m_pCurveDataArray);
m_pCurveDataArray = 0;
FreeMemory(m_pMixCtlData_S);
m_pMixCtlData_S = 0;
FreeMemory(m_pMixCtlData_U);
m_pMixCtlData_U = 0;
FreeMemory(m_pMixCtlProc);
m_pMixCtlProc = 0;
FreeMemory(m_pSubChData_S);
m_pSubChData_S = 0;
FreeMemory(m_pSubChData_U);
m_pSubChData_U = 0;
FreeMemory(m_pSubChProc);
m_pSubChProc = 0;
FreeMemory(m_pMasterChData_S);
m_pMasterChData_S = 0;
FreeMemory(m_pMasterChData_U);
m_pMasterChData_U = 0;
FreeMemory(m_pMasterChProc);
m_pMasterChProc = 0;
FreeMemory(m_p3DMixCtlData_S);
m_p3DMixCtlData_S = 0;
FreeMemory(m_p3DMixCtlData_U);
m_p3DMixCtlData_U = 0;
FreeMemory(m_p3DMixCtlProc);
m_p3DMixCtlProc = 0;
FreeMemory(m_pEvtMixCtlData_S);
m_pEvtMixCtlData_S = 0;
FreeMemory(m_pEvtMixCtlData_U);
m_pEvtMixCtlData_U = 0;
FreeMemory(m_pEvtMixCtlProc);
m_pEvtMixCtlProc = 0;
FreeMemory(m_pDynMixInputBlocks);
m_pDynMixInputBlocks = 0;
}

void NFSMixMap::SetupStateRefCount()
{
int* table = reinterpret_cast<int*>(reinterpret_cast<char*>(m_pMMHdr) + m_pMMHdr->StateTableOffset);
for (int state = 0; state < m_pMMHdr->NumStates; ++table, ++state)
{
    m_StateRefCount[state] = 0;
    if (*table != -1) m_StateRefCount[state] = mGetStateRefCnt(state);
}
}

void NFSMixMap::InitMixMap(int* pmixmap, NFSMixMap* pMasterMixMap)
{
m_pMasterMixMap = pMasterMixMap;
m_pMixMap = pmixmap;
m_pMMHdr = reinterpret_cast<stMixMapHeader*>(pmixmap);
m_MapType = *pmixmap;
for (int state = 0; state < m_pMMHdr->NumStates; ++state) m_StateRefCount[state] = 0;
PreProcessMixMap();
}

int* NFSMixMap::GetNextInputBlock(bool bincrement)
{
int* result = reinterpret_cast<int*>(m_pDynMixInputBlocks) + m_nAssignedInputBlocks * 16;
if (bincrement) ++m_nAssignedInputBlocks;
for (int n = 0; n < 16; ++n) result[n] = 0;
return result;
}

NFSMixMapState* NFSMixMap::GetNextMapState(bool bincrement)
{
NFSMixMapState* result = reinterpret_cast<NFSMixMapState*>(reinterpret_cast<char*>(m_pStateProcMemBlock) + m_CurrentStateProcBlockOffset);
if (bincrement) m_CurrentStateProcBlockOffset += sizeof(NFSMixMapState);
return result;
}

int* NFSMixMap::GetMasterChannelInputPtr(int nsize)
{
int* result = m_pMasterChannelInputs + m_CurrentMasterInputBlockOffset;
m_CurrentMasterInputBlockOffset += nsize;
return result;
}

int NFSMixMap::GetMapStateCopies(int nstate)
{
return nstate < m_pMMHdr->NumStates ? m_StateRefCount[nstate] : 0;
}

void NFSMixMap::SetupStateRefCountFromGame(int nstate, int ncopy)
{
m_StateRefCount[nstate] = ncopy;
}

NFSMixMap* NFSMixMap::GetMasterMixMap()
{
    if (!m_pMasterMixMap) return this;
    if (m_pMasterMixMap->GetMasterMixMap()) return m_pMasterMixMap->GetMasterMixMap();
    return m_pMasterMixMap;
}

stCurveDataProc* NFSMixMap::GetCurveDataPtr(stMixCtlParams* pparams)
{
if (!m_pCurveDataArray) return 0;
int curve = (pparams->nINPUTID >> 24) & 15;
int offset = 0;
for (int n = 0; n < curve; ++n) offset += m_CurveProcsTotal[n][0];
stCurveDataProc* result = m_pCurveDataArray + offset;
for (int n = 0; n < m_CurveProcsTotal[curve][1]; ++result, ++n)
    if (result->nINPUTID == pparams->nINPUTID) return result;
++m_CurveProcsTotal[curve][1];
result->nINPUTID = pparams->nINPUTID;
result->pInputParam = 0;
result->dBOutput = 0;
result->Q15Output = AUDIO_Q15_FULL_LEVEL;
return result;
}

void NFSMixMap::AssignMixCtlDataPtrs(stMixCtlProc* pmixctl, stMixCtlParams* pparms, int nstateindex, int ctlcount)
{
if (nstateindex == 0)
    pmixctl->psdata = m_pMixCtlData_S + m_AssignedMixCtlsShared++;
else
{
    const int ncurveid = pparms->nINPUTID;
    const int nOBJIDType = (ncurveid >> 16) & MIXER_OBJECT_TYPE_HIGH_MASK;
    const int nstateid = m_MapType << 8;
    const int MIXCTLOBJID = nOBJIDType | nstateid | (ncurveid & MIXER_OBJECT_MASK_CURVE_AND_STATE) | ctlcount;
    for (int n = 0; n < m_AssignedMixCtlsShared; ++n) {
        stMixCtlSharedData* ps = m_pMixCtlData_S + n;
        if (ps->MIXCTLOBJID == MIXCTLOBJID) pmixctl->psdata = ps;
    }
}
pmixctl->pudata = m_pMixCtlData_U + m_AssignedMixCtlsUnique++;
}

void NFSMixMap::UpdateSubChannels()
{
stSubMixChProc* proc = m_pSubChProc;
for (int n = 0; n < m_SubMixChannelsAdded; ++n, ++proc)
{
    stMixChUniqueData* data = proc->pMixChData_U;
    stMixChSharedData* shared = proc->pMixChData_S;
    if (data->pInputs)
    {
        data->Output = 0;
        int** inputs = reinterpret_cast<int**>(data->pInputs);
        for (int k = 0; k < (shared->NumInputs & 255); ++k) data->Output += *inputs[k];
        int upper = (shared->pMapParams->UpperLowerSwing >> 16) & MIXER_SWING_MAGNITUDE_MASK;
        int lower = shared->pMapParams->UpperLowerSwing | static_cast<int>(MIXER_SWING_NEGATIVE_EXTENSION);
        if (data->Output > upper) data->Output = upper;
        if (data->Output < lower) data->Output = lower;
    }
}
}

void NFSMixMap::UpdateMasterChannels()
{
stMasterMixChProc* proc = m_pMasterChProc;
for (int n = 0; n < m_MasterChannelsAdded; ++n, ++proc)
{
    stMasterMixChUniqueData* data = proc->pMixChData_U;
    stMasterMixChSharedData* shared = proc->pMixChData_S;
    if (data->pOutputs[15] & 1)
    {
        data->Output = static_cast<short>(static_cast<unsigned int>(shared->pMapParams->MixData) >> 16);
        if (data->pInputs)
        {
            int** inputs = reinterpret_cast<int**>(data->pInputs);
            for (int k = 0; k < (shared->NumInputs & 255); ++k) data->Output += *inputs[k];
        }
    }
    else data->Output = -10000;
}
}

void NFSMixMap::SetupStateProcArrays()
{
for (int n = 0; n < m_pMMHdr->NumStates; ++n)
{
    if (m_pStateProcs[n])
        for (int instance = 0; instance < m_pStateProcs[n]->m_ThisStateRefCnt; ++instance)
        {
            m_pStateProcs[n]->GetMixMapProc(instance)->InitializeSubChannels();
            m_pStateProcs[n]->GetMixMapProc(instance)->InitializeMasterChannels();
        }
}
}

void NFSMixMap::CreateMainMapState(eMAINMAPSTATES estate, int numstates, int objnum)
{
if (!m_pStateProcs[estate])
{
    m_pStateProcs[estate] = GetNextMapState(true);
    m_pStateProcs[estate]->Initialize(this, estate, numstates, objnum);
}

m_pStateProcs[estate]->AddMixState(objnum, m_pStateProcs[estate]);
NFSMixMapState* state = m_pStateProcs[estate]->GetMixMapProc(objnum);
int* table = reinterpret_cast<int*>(reinterpret_cast<char*>(m_pMMHdr) + m_pMMHdr->StateTableOffset);
state->SetStateHdr(reinterpret_cast<stMixMapStateHdr*>(reinterpret_cast<char*>(m_pMMHdr) + table[estate]));
state->CreateMixCtls();
state->Create3DMixCtls();
state->CreateEvtMixCtls();
}

void NFSMixMap::AddMapState(eMAINMAPSTATES estate, int numdups)
{
    m_StateRefCount[estate] = 0;
    for (int n = 0; n < numdups; ++n) {
        CreateMainMapState(estate, numdups, n);
        if (n == 0) m_pStateProcs[estate]->m_NumStateCopies = numdups;
    }
    for (int n = 0; n < numdups; ++n) {
        m_pStateProcs[estate]->GetMixMapProc(n)->InitializeSubChannels();
        m_pStateProcs[estate]->GetMixMapProc(n)->InitializeMasterChannels();
    }
}

void NFSMixMap::AllocateMixerMemory()
{
if (!m_pStateProcs) m_pStateProcs = static_cast<NFSMixMapState**>(AllocateMemory(m_pMMHdr->NumStates * sizeof(NFSMixMapState*), "Dyn Mix Proc Array"));
for (int n = 0; n < m_pMMHdr->NumStates; ++n) m_pStateProcs[n] = 0;
m_pMasterChannelInputs = static_cast<int*>(AllocateMemory((m_nTotalMasterChannelInputs) * sizeof(int), "Master Channel Input Array Block"));
m_pSubChannelInputs = static_cast<int*>(AllocateMemory((m_nTotalSubChannelInputs) * sizeof(int), "Sub Channel Input Array Block"));
m_pMasterChannelOutputArrayBlock = static_cast<int*>(AllocateMemory((m_nTotalUniqueMasterChannels * 16) * sizeof(int), "Master Channel Output Array Block"));
m_pStateProcMemBlock = static_cast<NFSMixMapState**>(AllocateMemory(m_nStateMapCount * sizeof(NFSMixMapState), "NFSMixMapState Object Memory"));
for (int n = 0; n < m_nStateMapCount; ++n) ::new (reinterpret_cast<NFSMixMapState*>(m_pStateProcMemBlock) + n) NFSMixMapState;
m_pScalePtrArray = static_cast<int**>(AllocateMemory((m_ScaleParamsAdded) * sizeof(int*), "Scale Input Ptr Array Block"));
m_pCurveDataArray = static_cast<stCurveDataProc*>(AllocateMemory((m_CurveProcsAdded) * sizeof(stCurveDataProc), "Curve Proc Data Array"));
m_pMixCtlData_S = static_cast<stMixCtlSharedData*>(AllocateMemory((m_SharedMixCtlCount) * sizeof(stMixCtlSharedData), "NFSMixCtl Shared Data Array"));
m_pMixCtlData_U = static_cast<stMixCtlUniqueData*>(AllocateMemory((m_MixCtlsAdded) * sizeof(stMixCtlUniqueData), "NFSMixCtl Unique Data Array"));
m_pMixCtlProc = static_cast<stMixCtlProc*>(AllocateMemory((m_MixCtlsAdded) * sizeof(stMixCtlProc), "NFSMixCtl Process Data Array"));
m_pSubChData_S = static_cast<stMixChSharedData*>(AllocateMemory((m_SharedSubMixCount) * sizeof(stMixChSharedData), "SubMix Shared Data Block"));
m_pSubChData_U = static_cast<stMixChUniqueData*>(AllocateMemory((m_SubMixChannelsAdded) * sizeof(stMixChUniqueData), "SubMix Unique Data Block"));
m_pSubChProc = static_cast<stSubMixChProc*>(AllocateMemory((m_SubMixChannelsAdded) * sizeof(stSubMixChProc), "SubMix Proc Data Block"));
m_pMasterChData_S = static_cast<stMasterMixChSharedData*>(AllocateMemory((m_SharedMasterMixCount) * sizeof(stMasterMixChSharedData), "MasterMix Shared Data Block"));
m_pMasterChData_U = static_cast<stMasterMixChUniqueData*>(AllocateMemory((m_MasterChannelsAdded) * sizeof(stMasterMixChUniqueData), "MasterMix Unique Data Block"));
m_pMasterChProc = static_cast<stMasterMixChProc*>(AllocateMemory((m_MasterChannelsAdded) * sizeof(stMasterMixChProc), "MasterMix Proc Data Block"));
m_p3DMixCtlData_S = static_cast<st3DMixCtlSharedData*>(AllocateMemory((m_Shared3DMixCtlCount) * sizeof(st3DMixCtlSharedData), "3DMixCtl Shared Data Block"));
m_p3DMixCtlData_U = static_cast<st3DMixCtlUniqueData*>(AllocateMemory((m_3DMixCtlsAdded) * sizeof(st3DMixCtlUniqueData), "3DMixCtl Unique Data Block"));
m_p3DMixCtlProc = static_cast<st3DMixCtlProc*>(AllocateMemory((m_3DMixCtlsAdded) * sizeof(st3DMixCtlProc), "3DMixCtl Proc Data Block"));
m_pEvtMixCtlData_S = static_cast<stEvtMixCtlSharedData*>(AllocateMemory((m_SharedEvtMixCtlCount) * sizeof(stEvtMixCtlSharedData), "EvtMixCtl Shared Data Block"));
m_pEvtMixCtlData_U = static_cast<stEvtMixCtlUniqueData*>(AllocateMemory((m_EventCtlsAdded) * sizeof(stEvtMixCtlUniqueData), "EvtMixCtl Unique Data Block"));
m_pEvtMixCtlProc = static_cast<stEvtMixCtlProc*>(AllocateMemory((m_EventCtlsAdded) * sizeof(stEvtMixCtlProc), "EvtMixCtl Proc Data Block"));
}

int DUMMYINPUT = 0;

float F_DT_FRAME_LOCK = 0.033366698771715164f;

int* NFSMixMap::AddScaleIDs(stMixCtlParams* pmixctl, int instance)
{
    const int numscale = (static_cast<unsigned int>(pmixctl->nUScaleCntSwing) >> 16) & 31;
    if (!numscale) return 0;
    int* result = reinterpret_cast<int*>(m_pScalePtrArray + m_ScaleParamsIDCount);
    const int* input = reinterpret_cast<const int*>(pmixctl + 1);
    int total = 0;
    for (int n = 0; n < numscale; ++n) {
        const unsigned int id = static_cast<unsigned int>(*input++);
        const int state = (id >> 16) & 255;
        const int sourceState = (static_cast<unsigned int>(pmixctl->nINPUTID) >> 16) & 255;
        if (state != sourceState) {
            for (int instanceIndex = 0; instanceIndex < m_StateRefCount[state]; ++instanceIndex) {
                reinterpret_cast<int*>(m_pScalePtrArray)[m_ScaleParamsIDCount + n + instanceIndex] =
                    static_cast<int>(id | (static_cast<unsigned int>(instanceIndex) << 11));
                ++total;
            }
        } else {
            reinterpret_cast<int*>(m_pScalePtrArray)[m_ScaleParamsIDCount + n] =
                static_cast<int>(id | (static_cast<unsigned int>(instance) << 11));
            ++total;
        }
    }
    pmixctl->nUScaleCntSwing = static_cast<int>((static_cast<unsigned int>(pmixctl->nUScaleCntSwing) &
                                            MIXER_CLEAR_SCALE_COUNT) | (static_cast<unsigned int>(total) << 24));
    m_ScaleParamsIDCount += total;
    return result;
}

int* NFSMixMap::AddScaleIDs(stMixEvtParams* pevtmixctl, int instance)
{
    if (m_ScaleParamsIDCount == m_ScaleParamsAdded) return 0;
    const int numscale = (static_cast<unsigned int>(pevtmixctl->nUScaleCntSwing) >> 16) & 31;
    if (!numscale) return 0;
    int* result = reinterpret_cast<int*>(m_pScalePtrArray + m_ScaleParamsIDCount);
    const int* input = reinterpret_cast<const int*>(pevtmixctl + 1);
    int total = 0;
    for (int n = 0; n < numscale; ++n) {
        const unsigned int id = static_cast<unsigned int>(*input++);
        const int state = (id >> 16) & 255;
        const int sourceState = (static_cast<unsigned int>(pevtmixctl->nEVTCTLID) >> 16) & 255;
        if (state != sourceState) {
            for (int instanceIndex = 0; instanceIndex < m_StateRefCount[state]; ++instanceIndex) {
                reinterpret_cast<int*>(m_pScalePtrArray)[m_ScaleParamsIDCount + n + instanceIndex] =
                    static_cast<int>(id | (static_cast<unsigned int>(instanceIndex) << 11));
                ++total;
            }
        } else {
            reinterpret_cast<int*>(m_pScalePtrArray)[m_ScaleParamsIDCount + n] =
                static_cast<int>(id | (static_cast<unsigned int>(instance) << 11));
            ++total;
        }
    }
    pevtmixctl->nUScaleCntSwing = static_cast<int>((static_cast<unsigned int>(pevtmixctl->nUScaleCntSwing) &
                                            MIXER_CLEAR_SCALE_COUNT) | (static_cast<unsigned int>(total) << 24));
    m_ScaleParamsIDCount += total;
    return result;
}

int* NFSMixMap::GetObjectPtr(int sfxid, bool busedB, bool bHACKINIT)
{
    const unsigned int type = static_cast<unsigned int>(sfxid) & MIX_OBJ_TYPE_MASK;
    switch (type) {
    case 0: {
        stMixCtlProc* control = m_pStateProcs[(static_cast<unsigned int>(sfxid) >> 16) & 255]->
            GetMixCtlProc(sfxid & 255, (static_cast<unsigned int>(sfxid) >> 11) & 31);
        return busedB ? &control->pudata->CmpdBOut : &control->pudata->pstCurveData->Q15Output;
    }
    case MIX_OBJ_TYPE_MIXCH_UINT: {
        const int state = (static_cast<unsigned int>(sfxid) >> 16) & 255;
        const int instance = (static_cast<unsigned int>(sfxid) >> 11) & 31;
        if ((sfxid & MIXER_OBJECT_MASK_CHANNEL_TYPE) == 0)
            return &m_pStateProcs[state]->GetMasterMixChProc(sfxid & 255, instance)->pMixChData_U->Output;
        return &m_pStateProcs[state]->GetSubMixChProc(sfxid & 255, instance)->pMixChData_U->Output;
    }
    case MIX_OBJ_TYPE_SFX:
    case MIX_OBJ_TYPE_SFXCTL: {
        int* input = mGetOutPtrCB(sfxid);
        if (!input) {
            input = GetNextInputBlock(true);
            mSetSFXOutCB(sfxid, input);
        }
        return input + (sfxid & 15);
    }
    case MIX_OBJ_TYPE_3DMIXCTL: {
        st3DMixCtlProc* control = m_pStateProcs[(static_cast<unsigned int>(sfxid) >> 16) & 255]->
            Get3DMixCtlProc(sfxid & 255, (static_cast<unsigned int>(sfxid) >> 11) & 31);
        if (bHACKINIT) return reinterpret_cast<int*>(control);
        return busedB ? &control->p3DMixCtlData_U->dBRolloff : &control->p3DMixCtlData_U->q15Rolloff;
    }
    case MIX_OBJ_TYPE_EVT: {
        stEvtMixCtlProc* control = m_pStateProcs[(static_cast<unsigned int>(sfxid) >> 16) & 255]->
            GetEvtMixCtlProc(sfxid & 255, (static_cast<unsigned int>(sfxid) >> 11) & 31);
        return busedB ? &control->pData_U->output : &control->pData_U->qoutput;
    }
    default: return &DUMMYINPUT;
    }
}

void NFSMixMap::ConnectMixMap()
{
    stCurveDataProc* curve = m_pCurveDataArray;
    for (int n = 0; n < m_CurveProcsAdded; ++n, ++curve)
        curve->pInputParam = GetObjectPtr(curve->nINPUTID, false, false);
    for (int n = 0; n < m_ScaleParamsAdded; ++n) {
        const int id = reinterpret_cast<int*>(m_pScalePtrArray)[n];
        m_pScalePtrArray[n] = GetObjectPtr(id, false, false);
    }
    st3DMixCtlProc* position = m_p3DMixCtlProc;
    for (int n = 0; n < m_3DMixCtlsAdded; ++n, ++position) {
        const int id = reinterpret_cast<int>(position->p3DMixCtlData_U->pInputs);
        position->p3DMixCtlData_U->pInputs = GetObjectPtr(id, false, false);
    }
    stEvtMixCtlProc* event = m_pEvtMixCtlProc;
    for (int n = 0; n < m_EventCtlsAdded; ++n, ++event) {
        const int id = reinterpret_cast<int>(event->pData_U->pTriggerPtr);
        event->pData_U->pTriggerPtr = GetObjectPtr(id, false, false);
    }
    for (int n = 0; n < m_nTotalSubChannelInputs; ++n) {
        int* destination = m_pSubChannelInputs + n;
        *destination = reinterpret_cast<int>(GetObjectPtr(*destination, true, false));
    }
    for (int n = 0; n < m_nTotalMasterChannelInputs; ++n) {
        int* destination = m_pMasterChannelInputs + n;
        *destination = reinterpret_cast<int>(GetObjectPtr(*destination, true, true));
    }
}

void NFSMixMap::ProcessMixMap(float dt, eCamStates camstate)
{
    m_fDeltaTimeRatio[1] = m_fDeltaTimeRatio[0];
    const long double frameRatio = (dt) / F_DT_FRAME_LOCK;
    m_fDeltaTime = dt;
    m_PrevCamState = m_CurCamState;
    m_CurCamState = camstate;
    m_fDeltaTimeRatio[0] = static_cast<float>(frameRatio);
    m_msDeltaTime = dt * 1000.0f;
    stCurveDataProc* curve = m_pCurveDataArray;
    for (int n = 0; n < m_CurveProcsAdded; ++n, ++curve) {
        curve->Q15Output = NFSMixShape::GetCurveOutput(static_cast<eMIXTABLEID>(
                            (static_cast<unsigned int>(curve->nINPUTID) >> 24) & 15), *curve->pInputParam, false);
        curve->dBOutput = NFSMixShape::GetdBFromQ15(curve->Q15Output);
    }
    stMixCtlProc* process = m_pMixCtlProc;
    for (int n = 0; n < m_MixCtlsAdded; ++n, ++process) {
        const int value = static_cast<int>((32767u - static_cast<unsigned int>(process->pudata->pstCurveData->Q15Output)) *
                                           static_cast<unsigned int>(process->psdata->nRatio)) >> 15;
        int output = NFSMixShape::GetdBFromQ15(static_cast<int>(32767u - static_cast<unsigned int>(value)));
        output = static_cast<int>(static_cast<unsigned int>(output) + static_cast<unsigned int>(process->psdata->nOffset));
        int scale = 32767;
        if (process->pudata->ppScaleRatios) {
            const int count = (static_cast<unsigned int>(process->psdata->pstMixCtlParms->nUScaleCntSwing) >> 24) & 255;
            for (int i = 0; i < count; ++i)
                scale = static_cast<int>(static_cast<unsigned int>(*process->pudata->ppScaleRatios[i]) *
                                          static_cast<unsigned int>(scale)) >> 15;
        }
        process->pudata->CmpdBOut = static_cast<int>(static_cast<unsigned int>(scale) *
                                                   static_cast<unsigned int>(output)) >> 15;
    }
    Update3DMixCtls();
    UpdateEvtMixCtls();
    UpdateSubChannels();
    UpdateMasterChannels();
    MixMasterChannels();
}

void NFSMixMap::UpdateEvtMixCtls()
{
    stEvtMixCtlProc* process = m_pEvtMixCtlProc;
    for (int n = 0; n < m_EventCtlsAdded; ++n, ++process) {
        stEvtMixCtlUniqueData* data = process->pData_U;
        if (data->msTimeElapsed == 0.0f && *data->pTriggerPtr == 0) {
            data->output = 0;
            data->qoutput = 32767;
            data->reset = 0;
            data->reset_level = -10000;
            continue;
        }
        data->msTimeElapsed = m_msDeltaTime + data->msTimeElapsed;
        const unsigned int type = (static_cast<unsigned int>(process->pData_S->pMapParms->nEVTCTLID) >> 24) & 15;
        switch (type) {
        case 0: UpdateAREvent(process); break;
        case 1: UpdateASREvent(process); break;
        case 2: UpdateATREvent(process); break;
        default: break;
        }
        data = process->pData_U;
        if (data->ppScaleRatios) {
            const int count = (static_cast<unsigned int>(process->pData_S->pMapParms->nUScaleCntSwing) >> 24) & 255;
            int output = data->output;
            for (int i = 0; i < count; ++i)
                output = static_cast<int>(static_cast<unsigned int>(*data->ppScaleRatios[i]) *
                                           static_cast<unsigned int>(output)) >> 15;
            data->output = output;
        }
    }
}

void NFSMixMap::UpdateAREvent(stEvtMixCtlProc* pProc)
{
    const stMixEvtParams* params = pProc->pData_S->pMapParms;
    const float ftstage_0 = static_cast<float>(params->nParam_00 & 4095) * 16.666669845581055f;
    const eMIXTABLEID ncurvestage_0 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_00) >> 12) & 15);
    const float ftstage_2 = static_cast<float>(static_cast<float>(params->nParam_02 & 4095) * 16.666669845581055f);
    const eMIXTABLEID ncurvestage_2 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_02) >> 12) & 15);
    const int nSwing = static_cast<short>(params->nUScaleCntSwing & 65535);
    if (ftstage_0 > pProc->pData_U->msTimeElapsed) {
        const double attackNumerator = static_cast<double>(pProc->pData_U->msTimeElapsed) * 32767.0;
        const int ndt = static_cast<int>(attackNumerator / ftstage_0);
        const int value = NFSMixShape::GetCurveOutput(ncurvestage_0, ndt, false);
        pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
    } else {
        const float elapsed = static_cast<float>(pProc->pData_U->msTimeElapsed) - ftstage_0;
        if (elapsed < ftstage_2) {
            const double releaseNumerator = static_cast<double>(elapsed) * 32767.0;
            const int ndt = static_cast<int>(32767.0 - releaseNumerator / ftstage_2);
            const int value = NFSMixShape::GetCurveOutput(ncurvestage_2, ndt, false);
            pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
        } else {
            pProc->pData_U->msTimeElapsed = 0.0f;
            pProc->pData_U->qoutput = 32767;
        }
    }
    pProc->pData_U->output = static_cast<int>((static_cast<float>(32767.0f) -
                            pProc->pData_U->qoutput) * 0.000030518509447574615f * nSwing);
}

void NFSMixMap::UpdateASREvent(stEvtMixCtlProc* pProc)
{
    const stMixEvtParams* params = pProc->pData_S->pMapParms;
    const float ftstage_0 = static_cast<float>(params->nParam_00 & 4095) * 16.666669845581055f;
    const eMIXTABLEID ncurvestage_0 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_00) >> 12) & 15);
    const float ftstage_2 = static_cast<float>(static_cast<float>(params->nParam_02 & 4095) * 16.666669845581055f);
    const eMIXTABLEID ncurvestage_2 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_02) >> 12) & 15);
    const int nSwing = static_cast<short>(params->nUScaleCntSwing & 65535);
    const float ftstage_1 = static_cast<float>(static_cast<float>(params->nParam_01 & 4095) * 16.666669845581055f);
    if (ftstage_0 > pProc->pData_U->msTimeElapsed) {
        const double attackNumerator = static_cast<double>(pProc->pData_U->msTimeElapsed) * 32767.0;
        const int ndt = static_cast<int>(attackNumerator / ftstage_0);
        const int value = NFSMixShape::GetCurveOutput(ncurvestage_0, ndt, false);
        pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
    } else if (static_cast<float>(pProc->pData_U->msTimeElapsed) - ftstage_0 > ftstage_1) {
        const float elapsed = static_cast<float>(pProc->pData_U->msTimeElapsed) - (ftstage_0 + ftstage_1);
        if (elapsed < ftstage_2) {
            const double releaseNumerator = static_cast<double>(elapsed) * 32767.0;
            const int ndt = static_cast<int>(32767.0 - releaseNumerator / ftstage_2);
            const int value = NFSMixShape::GetCurveOutput(ncurvestage_2, ndt, false);
            pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
        } else {
            pProc->pData_U->msTimeElapsed = 0.0f;
            pProc->pData_U->qoutput = 32767;
        }
    } else {
        pProc->pData_U->qoutput = 0;
    }
    pProc->pData_U->output = static_cast<int>((static_cast<float>(32767.0f) -
                            pProc->pData_U->qoutput) * 0.000030518509447574615f * nSwing);
}

void NFSMixMap::UpdateATREvent(stEvtMixCtlProc* pProc)
{
    const stMixEvtParams* params = pProc->pData_S->pMapParms;
    const float ftstage_0 = static_cast<float>(params->nParam_00 & 4095) * 16.666669845581055f;
    const eMIXTABLEID ncurvestage_0 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_00) >> 12) & 15);
    const float ftstage_2 = static_cast<float>(static_cast<float>(params->nParam_02 & 4095) * 16.666669845581055f);
    const eMIXTABLEID ncurvestage_2 = static_cast<eMIXTABLEID>((static_cast<unsigned int>(params->nParam_02) >> 12) & 15);
    const int nSwing = static_cast<short>(params->nUScaleCntSwing & 65535);
    if (ftstage_0 > pProc->pData_U->msTimeElapsed) {
        if (*pProc->pData_U->pTriggerPtr == 0) {
            pProc->pData_U->reset = 1;
            pProc->pData_U->reset_level = pProc->pData_U->output;
            pProc->pData_U->msTimeElapsed = static_cast<float>(ftstage_0);
            return;
        }
        const double attackNumerator = static_cast<double>(pProc->pData_U->msTimeElapsed) * 32767.0;
        const int ndt = static_cast<int>(attackNumerator / ftstage_0);
        const int value = NFSMixShape::GetCurveOutput(ncurvestage_0, ndt, false);
        pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
    } else if (*pProc->pData_U->pTriggerPtr == 0) {
        if (pProc->pData_U->msResetTime == 0.0f)
            pProc->pData_U->msResetTime = pProc->pData_U->msTimeElapsed;
        if (static_cast<float>(pProc->pData_U->msTimeElapsed) - pProc->pData_U->msResetTime > ftstage_2) {
            pProc->pData_U->reset = 0;
            pProc->pData_U->reset_level = 0;
            pProc->pData_U->msTimeElapsed = 0.0f;
            pProc->pData_U->msResetTime = 0.0f;
            pProc->pData_U->qoutput = 32767;
            return;
        }
        const double releaseNumerator = (static_cast<double>(pProc->pData_U->msTimeElapsed) - pProc->pData_U->msResetTime) * 32767.0;
        const int ndt = static_cast<int>(32767.0 - releaseNumerator / ftstage_2);
        const int value = NFSMixShape::GetCurveOutput(ncurvestage_2, ndt, false);
        pProc->pData_U->qoutput = nSwing < 0 ? value : static_cast<int>(32767u - static_cast<unsigned int>(value));
    } else {
        if (*pProc->pData_U->pTriggerPtr == 1 && pProc->pData_U->msResetTime != 0.0f) {
            pProc->pData_U->reset = 1;
            pProc->pData_U->msTimeElapsed = 0.0f;
            pProc->pData_U->reset_level = pProc->pData_U->output;
            pProc->pData_U->qoutput = 32767;
            pProc->pData_U->msResetTime = 0.0f;
            return;
        }
        pProc->pData_U->reset = 0;
        pProc->pData_U->reset_level = 0;
        pProc->pData_U->msResetTime = 0.0f;
        pProc->pData_U->msTimeElapsed = static_cast<float>(ftstage_0);
        pProc->pData_U->qoutput = 0;
    }
    stEvtMixCtlUniqueData* data = pProc->pData_U;
    if (data->reset) {
        const float ratio = (static_cast<float>(32767.0f) - data->qoutput) * 0.000030518509447574615f;
        if (*data->pTriggerPtr == 0) {
            data->output = static_cast<int>(ratio * data->reset_level);
            return;
        }
        const int difference = static_cast<int>(static_cast<unsigned int>(nSwing) - static_cast<unsigned int>(data->reset_level));
        data->output = static_cast<int>(static_cast<unsigned int>(static_cast<int>(ratio * difference)) +
                                        static_cast<unsigned int>(data->reset_level));
        return;
    }
    data->output = static_cast<int>((static_cast<float>(32767.0f) - data->qoutput) *
                                    0.000030517578125f * nSwing);
}

float g_PcDopplerSmoothingFactor = 0.2f;

void NFSMixMap::PreProcessMixMap()
{
    stMixMapHeader* map = reinterpret_cast<stMixMapHeader*>(m_pMixMap);
    int* offsets = reinterpret_cast<int*>(reinterpret_cast<char*>(map) + map->StateTableOffset);
    ResetMapData();
    SetupStateRefCount();
    m_nStateMapCount = 0;
    for (int state = 0; state < map->NumStates; ++state, ++offsets) {
        if (*offsets == -1) continue;
        stMixMapStateHdr* stateHeader = reinterpret_cast<stMixMapStateHdr*>(reinterpret_cast<char*>(map) + *offsets);
        m_nStateMapCount += m_StateRefCount[state];
        if (stateHeader->OffsetMixCtlData != -1) {
            stMixCtlHdr* header = reinterpret_cast<stMixCtlHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->OffsetMixCtlData);
            int* inputIDs = static_cast<int*>(AllocateMemory(static_cast<int>(static_cast<unsigned int>(header->NumMixCtls) << 2), "Temp MIXMAP ALLOC"));
            header = reinterpret_cast<stMixCtlHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->OffsetMixCtlData);
            m_MixCtlsAdded += m_StateRefCount[state] * header->NumMixCtls;
            m_SharedMixCtlCount += header->NumMixCtls;
            m_DataProcsAdded += m_StateRefCount[state] * header->NumNewMixDataProcs;
            stMixCtlParams* params = reinterpret_cast<stMixCtlParams*>(header + 1);
            for (int ctl = 0; ctl < header->NumMixCtls; ++ctl) {
                const int curve = (static_cast<unsigned int>(params->nINPUTID) >> 24) & 15;
                const int scaleCount = (static_cast<unsigned int>(params->nUScaleCntSwing) >> 16) & 15;
                bool unique = true;
                inputIDs[ctl] = params->nINPUTID;
                for (int prior = 0; prior < ctl; ++prior)
                    if (inputIDs[prior] == params->nINPUTID) unique = false;
                if (unique) m_CurveProcsTotal[curve][0] += m_StateRefCount[state];
                const int* input = reinterpret_cast<const int*>(params + 1);
                int expanded = 0;
                for (int scale = 0; scale < scaleCount; ++scale) {
                    const int sourceState = (static_cast<unsigned int>(*input++) >> 16) & 255;
                    if (sourceState == state) ++expanded;
                    else expanded += m_StateRefCount[sourceState];
                }
                m_ScaleParamsAdded += expanded * m_StateRefCount[state];
                params = reinterpret_cast<stMixCtlParams*>(reinterpret_cast<int*>(params + 1) + scaleCount);
            }
            FreeMemory(inputIDs);
        }
        if (stateHeader->Offset3DMixCtlData != -1) {
            st3DMixCtlHdr* header = reinterpret_cast<st3DMixCtlHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->Offset3DMixCtlData);
            const int count = header->Num3DMixCtls & 255;
            m_3DMixCtlsAdded += m_StateRefCount[state] * count;
            m_Shared3DMixCtlCount += count;
            const int* params = reinterpret_cast<const int*>(header + 1);
            int cameraStates = 0;
            for (int ctl = 0; ctl < header->Num3DMixCtls; ++ctl) {
                const int states = (static_cast<unsigned int>(*params) >> 24) & 15;
                cameraStates += states;
                params += states * 6;
            }
            m_n3DCamStatesAdded += cameraStates;
        }
        if (stateHeader->OffsetEventCtlData != -1) {
            stMixEventHdr* header = reinterpret_cast<stMixEventHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->OffsetEventCtlData);
            m_EventCtlsAdded += m_StateRefCount[state] * header->NumEvents;
            m_SharedEvtMixCtlCount += header->NumEvents;
            stMixEvtParams* params = reinterpret_cast<stMixEvtParams*>(header + 1);
            int expanded = 0;
            for (int event = 0; event < header->NumEvents; ++event) {
                const int scaleCount = (static_cast<unsigned int>(params->nUScaleCntSwing) >> 16) & 15;
                const int* input = reinterpret_cast<const int*>(params + 1);
                for (int scale = 0; scale < scaleCount; ++scale) {
                    const int sourceState = (static_cast<unsigned int>(*input++) >> 16) & 255;
                    if (sourceState == state) ++expanded;
                    else expanded += m_StateRefCount[sourceState];
                }
                params = reinterpret_cast<stMixEvtParams*>(reinterpret_cast<int*>(params + 1) + scaleCount);
            }
            m_ScaleParamsAdded += expanded * m_StateRefCount[state];
        }
        if (stateHeader->OffsetSubMixData != -1) {
            stMixChHdr* header = reinterpret_cast<stMixChHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->OffsetSubMixData);
            m_SharedSubMixCount += header->NumMixChannels;
            m_SubMixChannelsAdded += m_StateRefCount[state] * header->NumMixChannels;
            const int* params = reinterpret_cast<const int*>(header + 1);
            for (int channel = 0; channel < header->NumMixChannels; ++channel) {
                const int count = (static_cast<unsigned int>(*params) >> 16) & 255;
                params += 2;
                int expanded = 0;
                for (int input = 0; input < count; ++input) {
                    const int sourceState = (static_cast<unsigned int>(*params++) >> 16) & 255;
                    if (sourceState == state) ++expanded;
                    else expanded += m_StateRefCount[sourceState];
                }
                m_nTotalSubChannelInputs += expanded * m_StateRefCount[state];
            }
        }
        if (stateHeader->OffsetMasterMixData != -1) {
            stMixChHdr* header = reinterpret_cast<stMixChHdr*>(reinterpret_cast<char*>(stateHeader) + stateHeader->OffsetMasterMixData);
            m_nTotalUniqueMasterChannels += (m_StateRefCount[state] + 1) * header->NumUniqueSFXOBJs;
            m_SharedMasterMixCount += header->NumMixChannels;
            m_MasterChannelsAdded += m_StateRefCount[state] * header->NumMixChannels;
            const int* params = reinterpret_cast<const int*>(header + 1);
            for (int channel = 0; channel < header->NumMixChannels; ++channel) {
                const int count = (static_cast<unsigned int>(*params) >> 16) & 255;
                params += 3;
                int expanded = 0;
                for (int input = 0; input < count; ++input) {
                    const int sourceState = (static_cast<unsigned int>(*params++) >> 16) & 255;
                    if (sourceState == state) ++expanded;
                    else expanded += m_StateRefCount[sourceState];
                }
                m_nTotalMasterChannelInputs += expanded * m_StateRefCount[state];
            }
        }
    }
    for (int curve = 0; curve < 10; ++curve) m_CurveProcsAdded += m_CurveProcsTotal[curve][0];
}

void NFSMixMap::AllocateInputArrays()
{
    int uniqueCurves = 0;
    for (int curve = 0; curve < m_CurveProcsAdded; ++curve) {
        const unsigned int id = static_cast<unsigned int>(m_pCurveDataArray[curve].nINPUTID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT;
        const unsigned int type = id & MIX_OBJ_TYPE_MASK;
        bool unique = true;
        if (type == MIX_OBJ_TYPE_SFX || type == MIX_OBJ_TYPE_SFXCTL || type == MIX_OBJ_TYPE_3DMIXCTL) {
            for (int prior = 0; prior < curve; ++prior)
                if ((static_cast<unsigned int>(m_pCurveDataArray[prior].nINPUTID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
        } else unique = false;
        if (unique) ++uniqueCurves;
    }
    int uniqueScales = 0;
    for (int scale = 0; scale < m_ScaleParamsAdded; ++scale) {
        const unsigned int id = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(m_pScalePtrArray[scale])) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT;
        const unsigned int type = id & MIX_OBJ_TYPE_MASK;
        bool unique = true;
        if (type == MIX_OBJ_TYPE_SFX || type == MIX_OBJ_TYPE_SFXCTL || type == MIX_OBJ_TYPE_3DMIXCTL) {
            for (int prior = 0; prior < scale; ++prior)
                if ((static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(m_pScalePtrArray[prior])) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
            if (unique) ++uniqueScales;
        }
    }
    int unique3D = 0;
    for (int ctl = 0; ctl < m_3DMixCtlsAdded; ++ctl) {
        const unsigned int id = static_cast<unsigned int>(m_p3DMixCtlProc[ctl].p3DMixCtlData_U->nINPUTID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT;
        bool unique = true;
        for (int prior = 0; prior < ctl; ++prior)
            if ((static_cast<unsigned int>(m_p3DMixCtlProc[prior].p3DMixCtlData_U->nINPUTID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
        if (unique) {
            for (int scale = 0; scale < m_ScaleParamsAdded; ++scale)
                if ((static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(m_pScalePtrArray[scale])) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
        }
        if (unique) ++unique3D;
    }
    int uniqueEvents = 0;
    for (int state = 0; state < m_pMMHdr->NumStates; ++state) {
        NFSMixMapState* process = m_pStateProcs[state];
        if (!process) continue;
        const int count = process->m_EvtMixCtlsAdded;
        for (int event = 0; event < count; ++event) {
            const unsigned int id = static_cast<unsigned int>(process->GetEvtMixCtlProc(event, 0)->pData_S->pMapParms->nTriggerID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT;
            bool unique = true;
            for (int prior = 0; prior < event; ++prior)
                if ((static_cast<unsigned int>(process->GetEvtMixCtlProc(prior, 0)->pData_S->pMapParms->nTriggerID) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
            if (unique) {
                for (int scale = 0; scale < m_ScaleParamsAdded; ++scale)
                    if ((static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(m_pScalePtrArray[scale])) & MIXER_OBJECT_MASK_GROUP_AND_OBJECT) == id) unique = false;
            }
            if (unique) {
                for (int ctl = 0; ctl < m_3DMixCtlsAdded; ++ctl)
                    if (static_cast<unsigned int>(m_p3DMixCtlProc[ctl].p3DMixCtlData_U->nINPUTID) == id) unique = false;
            }
            if (unique) uniqueEvents += process->GetStateRefCount();
        }
    }
    const unsigned int total = static_cast<unsigned int>(uniqueEvents) + static_cast<unsigned int>(unique3D) +
        static_cast<unsigned int>(uniqueScales) + static_cast<unsigned int>(uniqueCurves);
    m_pDynMixInputBlocks = static_cast<int**>(AllocateMemory(static_cast<int>(total << 6), "DMIX SFXOBJ, SFXCTL Input Block"));
}

void NFSMixMap::MixMasterChannels()
{
    stMasterMixChProc* process = m_pMasterChProc;
    for (int channel = 0; channel < m_MasterChannelsAdded; ++channel, ++process) {
        const int* presets = process->pMixChData_S->pPRESETS;
        const unsigned int header = static_cast<unsigned int>(*presets++);
        const int count = header & 15;
        const int type = (header >> 24) & 15;
        int* outputs = process->pMixChData_U->pOutputs;
        if (outputs[15] & 1) {
            for (int preset = 0; preset < count; ++preset, ++presets) {
                const unsigned int value = static_cast<unsigned int>(*presets);
                const int positionalCount = (static_cast<unsigned int>(process->pMixChData_S->NumInputs) >> 16) & 31;
                const unsigned int index = (value >> 26) & 31;
                const unsigned int shift = (index & 1) << 4;
                const unsigned int mask = MIXER_OUTPUT_SLOT_MASK << (((index - 1u) & 1u) << 4);
                int* slot = process->pMixChData_U->pOutputs + (index >> 1);
                const int positionalIndex = (value >> 21) & 31;
                const int volume = static_cast<short>(value);
                int output;
                if (positionalCount > 0 && positionalIndex < positionalCount) {
                    st3DMixCtlProc* positional = process->pMixChData_U->p3DData[positionalIndex];
                    if (static_cast<int>(value) < 0) output = positional->p3DMixCtlData_U->azimuth & MIXER_AZIMUTH_MASK;
                    else switch (type) {
                        case 0:
                        case 4:
                            output = static_cast<int>(static_cast<unsigned int>(positional->p3DMixCtlData_U->dBRolloff) +
                                static_cast<unsigned int>(process->pMixChData_U->Output) + static_cast<unsigned int>(volume));
                            if (output < -10000) output = -10000;
                            if (output > 0) output = 0;
                            output = NFSMixShape::GetQ15FromHundredthsdB(output);
                            break;
                        case 1:
                            output = static_cast<int>(static_cast<unsigned int>(positional->p3DMixCtlData_U->DopplerCents) +
                                static_cast<unsigned int>(process->pMixChData_U->Output) + static_cast<unsigned int>(volume));
                            if (output > 2400) output = 2400;
                            if (output < -4800) output = 0;
                            break;
                        case 2:
                            output = static_cast<int>(static_cast<unsigned int>(process->pMixChData_U->Output) + static_cast<unsigned int>(volume));
                            if (output < -10000) output = -10000;
                            if (output > 0) output = 0;
                            break;
                        default:
                            output = process->pMixChData_U->Output;
                            break;
                    }
                } else {
                    output = static_cast<int>(static_cast<unsigned int>(process->pMixChData_U->Output) + static_cast<unsigned int>(volume));
                    switch (type) {
                        case 0:
                        case 4:
                            if (output < -10000) output = -10000;
                            if (output > 0) output = 0;
                            output = NFSMixShape::GetQ15FromHundredthsdB(output);
                            break;
                        case 1:
                            if (output > 2400) output = 2400;
                            if (output < -4800) output = -4800;
                            break;
                        case 2:
                            if (output < -10000) output = -10000;
                            if (output > 0) output = 0;
                            output = static_cast<int>((NFSMixShape::GetPitchMultFromCents(output)) * 25000.0f);
                            break;
                        default:
                            if (output < 0) output = 0;
                            if (output > 25000) output = 25000;
                            break;
                    }
                }
                *slot = static_cast<int>((static_cast<unsigned int>(*slot) & mask) |
                    ((static_cast<unsigned int>(output) & MIXER_OUTPUT_SLOT_MASK) << shift));
            }
        } else {
            const int output = type == 1 ? 0 : type == 2 ? 25000 : -10000;
            const unsigned int index = (static_cast<unsigned int>(*presets) >> 26) & 31;
            const unsigned int shift = (index & 1) << 4;
            const unsigned int mask = MIXER_OUTPUT_SLOT_MASK << (((index - 1u) & 1u) << 4);
            int* slot = outputs + (index >> 1);
            *slot = static_cast<int>((static_cast<unsigned int>(*slot) & mask) |
                ((static_cast<unsigned int>(output) & MIXER_OUTPUT_SLOT_MASK) << shift));
        }
    }
}

void NFSMixMap::Update3DMixCtls()
{
    if (m_CurCamState != m_PrevCamState) {
        st3DMixCtlSharedData* shared = m_p3DMixCtlData_S;
        for (int ctl = 0; ctl < m_nAssigned3DMixCtlShared; ++ctl, ++shared) {
            const int count = (static_cast<unsigned int>(shared->pMapParams->nINPUTID) >> 24) & 15;
            st3DStateParams* states = &shared->pMapParams->StateParams;
            eCamStates camera = m_CurCamState;
            bool found = false;
            while (!found) {
                for (int state = 0; state < count; ++state) {
                    if (((static_cast<unsigned int>(states[state].n3DSTATEINFOID) >> 24) & 15) == static_cast<unsigned int>(camera)) {
                        shared->pCurStateParams = states + state;
                        shared->PrevCamState = m_PrevCamState;
                        shared->CurCamState = m_CurCamState;
                        shared->msSinceCamTrans = 0;
                        found = true;
                        break;
                    }
                }
                if (!found) camera = DMIX_DEFAULT_CAM;
            }
        }
    }
    st3DMixCtlProc* process = m_p3DMixCtlProc;
    for (int ctl = 0; ctl < m_3DMixCtlsAdded; ++ctl, ++process) {
        int* inputs = process->p3DMixCtlData_U->pInputs;
        if (!(inputs[15] & 1)) {
            process->p3DMixCtlData_U->dBRolloff = -10000;
            process->p3DMixCtlData_U->q15Rolloff = 0;
            process->p3DMixCtlData_U->azimuth = 0;
            process->p3DMixCtlData_U->DopplerCents = 0;
            continue;
        }
        st3DStateParams* params = process->p3DMixCtlData_S->pCurStateParams;
        const unsigned int info = static_cast<unsigned int>(params->n3DSTATEINFOID);
        const int distanceType = (info >> 12) & 15;
        const int azimuthType = (info >> 8) & 15;
        const unsigned int tables = static_cast<unsigned int>(params->nCURVEID_DOPPLER);
        long double firstDistance;
        if (distanceType == 0) firstDistance = static_cast<float>(inputs[1]) * 0.01f;
        else if (distanceType == 1) firstDistance = static_cast<float>(inputs[0]) * 0.01f;
        else firstDistance = -1.0f;
        float secondDistance = static_cast<float>(firstDistance);
        const int azimuth = azimuthType == 0 ? inputs[3] : azimuthType == 1 ? inputs[2] : 0;
        process->p3DMixCtlData_U->azimuth = azimuth;
        const unsigned int quadrant = (static_cast<unsigned int>(azimuth) >> 14) & 3;
        unsigned int firstLimits;
        unsigned int secondLimits;
        eMIXTABLEID table;
        int average;
        switch (quadrant) {
            case 0:
                firstLimits = static_cast<unsigned int>(params->nQ0MinMax);
                secondLimits = static_cast<unsigned int>(params->nQ1MinMax);
                table = static_cast<eMIXTABLEID>((tables >> 28) & 15);
                average = azimuth;
                break;
            case 1:
                firstLimits = static_cast<unsigned int>(params->nQ1MinMax);
                secondLimits = static_cast<unsigned int>(params->nQ2MinMax);
                table = static_cast<eMIXTABLEID>((tables >> 16) & 15);
                average = static_cast<int>(static_cast<unsigned int>(azimuth) - B_ANGLE_QUARTER_TURN_UINT);
                break;
            case 2:
                firstLimits = static_cast<unsigned int>(params->nQ2MinMax);
                secondLimits = static_cast<unsigned int>(params->nQ3MinMax);
                table = static_cast<eMIXTABLEID>((tables >> 24) & 15);
                average = static_cast<int>(static_cast<unsigned int>(azimuth) - B_ANGLE_HALF_TURN);
                break;
            default:
                firstLimits = static_cast<unsigned int>(params->nQ3MinMax);
                secondLimits = static_cast<unsigned int>(params->nQ0MinMax);
                table = static_cast<eMIXTABLEID>((tables >> 20) & 15);
                average = static_cast<int>(static_cast<unsigned int>(azimuth) - B_ANGLE_THREE_QUARTER_TURN_UINT);
                break;
        }
        const float firstMin = static_cast<float>(firstLimits & MIXER_ROLLOFF_DISTANCE_MASK);
        const float firstMax = static_cast<float>((firstLimits >> 16) & MIXER_ROLLOFF_DISTANCE_MASK);
        const float secondMin = static_cast<float>(secondLimits & MIXER_ROLLOFF_DISTANCE_MASK);
        const float secondMax = static_cast<float>((secondLimits >> 16) & MIXER_ROLLOFF_DISTANCE_MASK);
        if (firstDistance > firstMax && firstDistance > secondMax) {
            process->p3DMixCtlData_U->dBRolloff = -10000;
            process->p3DMixCtlData_U->q15Rolloff = 0;
            process->p3DMixCtlData_U->DopplerCents = 0;
            continue;
        }
        if (firstDistance < firstMin) firstDistance = firstMin;
        if (secondDistance < secondMin) secondDistance = secondMin;
        if (firstDistance > firstMax) firstDistance = firstMax;
        if (secondDistance > secondMax) secondDistance = secondMax;
        const long double firstRatio = (firstDistance - firstMin) / (static_cast<long double>(firstMax) - firstMin);
        const volatile float secondRatio = static_cast<float>((static_cast<long double>(secondDistance) - secondMin) /
            (static_cast<long double>(secondMax) - secondMin));
        int distances[2];
        distances[0] = static_cast<int>(firstRatio * 32767.0f);
        distances[1] = static_cast<int>(static_cast<float>(secondRatio) * 32767.0f);
        process->p3DMixCtlData_U->q15Rolloff = NFSMixShape::GetAzimShapeOutput(table, table, distances, average);
        process->p3DMixCtlData_U->dBRolloff = NFSMixShape::GetdBFromQ15(process->p3DMixCtlData_U->q15Rolloff);
        const unsigned int soundSpeed = static_cast<unsigned int>(params->nCURVEID_DOPPLER) & MIXER_DOPPLER_SOUND_SPEED_MASK;
        if (soundSpeed) {
            const float velocityOfSound = static_cast<float>(soundSpeed);
            float currentDistance;
            long double cents = 0.0f;
            if (m_CurCamState <= DMIX_NFS_INCAR_CAM || m_CurCamState == DMIX_NFS_NIS_CAM) {
                currentDistance = static_cast<float>(static_cast<float>(process->p3DMixCtlData_U->pInputs[0]) * 0.01f);
                if (process->p3DMixCtlData_U->pInputs[15] < 0)
                    process->p3DMixCtlData_U->pInputs[15] &= MIXER_CLEAR_CAR_VELOCITY_CHANGE;
                else {
                    long double divisor = static_cast<long double>(process->p3DMixCtlData_U->pInputs[13]) * 0.01f + velocityOfSound;
                    if (divisor <= 0.0f) divisor = velocityOfSound;
                    cents = NFSMixShape::GetCentsFromPitchMult(static_cast<float>(static_cast<long double>(velocityOfSound) / divisor));
                }
            } else {
                currentDistance = static_cast<float>(static_cast<float>(process->p3DMixCtlData_U->pInputs[1]) * 0.01f);
                if (process->p3DMixCtlData_U->pInputs[15] & MIX_OBJ_TYPE_SFX_INT)
                    process->p3DMixCtlData_U->pInputs[15] &= static_cast<int>(MIXER_CLEAR_CAMERA_VELOCITY_CHANGE);
                else {
                    long double divisor = static_cast<long double>(process->p3DMixCtlData_U->pInputs[14]) * 0.01f + velocityOfSound;
                    if (divisor <= 0.0f) divisor = velocityOfSound;
                    cents = NFSMixShape::GetCentsFromPitchMult(static_cast<float>(static_cast<long double>(velocityOfSound) / divisor));
                }
            }
            if (process->p3DMixCtlData_U->fPrevDeltaDist == 0.0f) process->p3DMixCtlData_U->fPrevDeltaDist = 1.0f;
            if (currentDistance > process->p3DMixCtlData_U->fPrevDist)
                process->p3DMixCtlData_U->fPrevDeltaDist = static_cast<float>(static_cast<long double>(currentDistance) - process->p3DMixCtlData_U->fPrevDist);
            else process->p3DMixCtlData_U->fPrevDeltaDist = static_cast<float>(static_cast<long double>(process->p3DMixCtlData_U->fPrevDist) - currentDistance);
            process->p3DMixCtlData_U->fPrevDist = currentDistance;
            const int previous = process->p3DMixCtlData_U->DopplerCents;
            const int change = static_cast<int>((cents - static_cast<long double>(previous)) * g_PcDopplerSmoothingFactor);
            process->p3DMixCtlData_U->DopplerCents = static_cast<int>(static_cast<unsigned int>(previous) + static_cast<unsigned int>(change));
        }
    }
}
