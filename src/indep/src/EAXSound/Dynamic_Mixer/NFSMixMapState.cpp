#include "../../Identifiers/AudioValues.hpp"
#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include "../EAXSndUtil.h"
#include "../Dynamic_Mixer/NFSMixMapState.hpp"
#include "../Dynamic_Mixer/NFSMixMap.hpp"

NFSMixMapState::NFSMixMapState()
{

}

NFSMixMapState::~NFSMixMapState()
{

}

void NFSMixMapState::Initialize(NFSMixMap* pmm, int stateindex, int numstatecopies, int objnum)
{
m_pNFSMixMap = pmm;
m_StateIndex = stateindex;
m_NumStateCopies = numstatecopies;
m_ObjectIndex = objnum;
if (objnum == 0) m_ThisStateRefCnt = 1;
else
{
    ++m_pFirstInstance->m_ThisStateRefCnt;
    for (int n = 0; n < objnum; ++n) m_pFirstInstance[n].m_ThisStateRefCnt = m_pFirstInstance->m_ThisStateRefCnt;
}
}

int NFSMixMapState::GetStateRefCount()
{
return m_pFirstInstance->m_ThisStateRefCnt;
}

void NFSMixMapState::DestroyState()
{
m_NumStateCopies = 0;
m_MixCtlsAdded = 0;
m_EvtMixCtlsAdded = 0;
m_3DMixCtlsAdded = 0;
m_SubMixChannelsAdded = 0;
m_MasterChannelsAdded = 0;
m_pFirstInstance = 0;
if (m_pChOutArrays) m_pChOutArrays = 0;
}

stMixCtlProc* NFSMixMapState::GetMixCtlProc(int nMIXCTLIN_ID, int nInstance)
{
int index = nMIXCTLIN_ID & 255;
NFSMixMapState* state = m_pFirstInstance + nInstance;
return state && index < state->m_MixCtlsAdded ? state->m_MixStateParams.pMixCtlProcs + index : 0;
}

st3DMixCtlProc* NFSMixMapState::Get3DMixCtlProc(int n3DMIXCTLCREATE_ID, int nInstance)
{
int index = n3DMIXCTLCREATE_ID & 255;
NFSMixMapState* state = m_pFirstInstance + nInstance;
return state && index < state->m_3DMixCtlsAdded ? state->m_MixStateParams.p3DMixCtlProc + index : 0;
}

stEvtMixCtlProc* NFSMixMapState::GetEvtMixCtlProc(int nEVENTID, int nInstance)
{
int index = nEVENTID & 255;
NFSMixMapState* state = m_pFirstInstance + nInstance;
return state && index < state->m_EvtMixCtlsAdded ? state->m_MixStateParams.pEvtMixCtlProc + index : 0;
}

stSubMixChProc* NFSMixMapState::GetSubMixChProc(int nMIXCHIN_ID, int nInstance)
{
int index = nMIXCHIN_ID & 255;
NFSMixMapState* state = m_pFirstInstance + nInstance;
return state && index < state->m_SubMixChannelsAdded ? state->m_MixStateParams.pSubMixChProcs + index : 0;
}

stMasterMixChProc* NFSMixMapState::GetMasterMixChProc(int nMIXCHIN_ID, int nInstance)
{
int index = nMIXCHIN_ID & 255;
NFSMixMapState* state = m_pFirstInstance + nInstance;
return state && index < state->m_MasterChannelsAdded ? state->m_MixStateParams.pMasterMixChProcs + index : 0;
}

NFSMixMap* NFSMixMapState::GetConnectMap(int nID)
{
    const int nInputMapID = (nID >> 20) & 15;
    if (!nInputMapID) return m_pNFSMixMap->GetMasterMixMap();
    if (nInputMapID & 1) return m_pNFSMixMap;
    if (nInputMapID == 2) return m_pNFSMixMap->GetSecondaryMap();
    return m_pNFSMixMap;
}

NFSMixMapState* NFSMixMapState::GetMixMapProcAddress()
{
return this;
}

void NFSMixMapState::SetFirstStateInst(NFSMixMapState* pstate)
{
m_pFirstInstance = pstate;
}

#pragma inline_depth(0)
void NFSMixMapState::AddMixState(int objnum, NFSMixMapState* pinst0)
{
m_pFirstInstance = pinst0;
if (objnum == 0) Initialize(m_pNFSMixMap, m_StateIndex, 1, 0);
else
{
    NFSMixMapState* state = m_pNFSMixMap->GetNextMapState(true);
    state->SetFirstStateInst(pinst0);
    state->Initialize(m_pNFSMixMap, m_StateIndex, 1, objnum);
}
}
#pragma inline_depth()

void NFSMixMapState::RemoveState()
{
m_pFirstInstance = 0;
}

void NFSMixMapState::CreateSubMixChannels()
{
m_SubMixChannelsAdded = 0;
int offset = m_pMMStateHdr->OffsetSubMixData;
if (offset < 0) return;
m_pSubChHdr = reinterpret_cast<stMixChHdr*>(reinterpret_cast<char*>(m_pMMStateHdr) + offset);
m_SubMixChannelsAdded = 0;
if (m_pSubChHdr->NumMixChannels > 0)
{
    m_MixStateParams.pSubMixChProcs = m_pNFSMixMap->GetNextSubMixProc(false);
    stSubMixChParams* params = reinterpret_cast<stSubMixChParams*>(m_pSubChHdr + 1);
    for (int n = 0; n < m_pSubChHdr->NumMixChannels; ++n)
    {
        stMixChSharedData* shared;
        stSubMixChProc* proc;
        stMixChUniqueData* data;
        if (m_ObjectIndex)
        {
            shared = m_pFirstInstance->m_MixStateParams.pSubMixChProcs[n].pMixChData_S;
            proc = m_pNFSMixMap->GetNextSubMixProc(true);
            data = m_pNFSMixMap->GetNextSubMixUnique(true);
        }
        else
        {
            shared = m_pNFSMixMap->GetNextSubMixShared(true);
            proc = m_pNFSMixMap->GetNextSubMixProc(true);
            data = m_pNFSMixMap->GetNextSubMixUnique(true);
            shared->MIXCHINID = ((params->MIXCHID & MIXER_OBJECT_MASK_CHANNEL_GROUP) << 8) | MIX_OBJ_TYPE_MIXCH | (params->MIXCHID & MIXER_OBJECT_MASK_CHANNEL_TYPE) | n;
            shared->pMapParams = params;
            shared->NumInputs = (params->MIXCHID >> 16) & 255;
        }
        proc->pMixChData_S = shared;
        data->Output = 0;
        data->pInputs = 0;
        proc->pMixChData_U = data;
        ++m_SubMixChannelsAdded;
        params = reinterpret_cast<stSubMixChParams*>(reinterpret_cast<char*>(params) + sizeof(stSubMixChParams) + ((params->MIXCHID >> 16) & 255) * sizeof(int));
    }
}
}

void NFSMixMapState::Create3DMixCtls()
{
m_3DMixCtlsAdded = 0;
int offset = m_pMMStateHdr->Offset3DMixCtlData;
if (offset < 0) return;
m_p3DMixCtlHdr = reinterpret_cast<st3DMixCtlHdr*>(reinterpret_cast<char*>(m_pMMStateHdr) + offset);
if (m_p3DMixCtlHdr->Num3DMixCtls > 0)
{
    m_MixStateParams.p3DMixCtlProc = m_pNFSMixMap->GetNext3DMixCtlProc(false);
    st3DMixCtlParams* params = reinterpret_cast<st3DMixCtlParams*>(m_p3DMixCtlHdr + 1);
    for (int n = 0; n < m_p3DMixCtlHdr->Num3DMixCtls; ++n)
    {
        st3DMixCtlSharedData* shared;
        if (m_ObjectIndex) shared = m_pFirstInstance->m_MixStateParams.p3DMixCtlProc[n].p3DMixCtlData_S;
        else
        {
            shared = m_pNFSMixMap->GetNext3DMixCtlShared(true);
            shared->pMapParams = params;
            shared->msSinceCamTrans = 0;
            shared->CurCamState = 0;
            shared->PrevCamState = 0;
        }
        st3DMixCtlProc* proc = m_pNFSMixMap->GetNext3DMixCtlProc(true);
        st3DMixCtlUniqueData* data = m_pNFSMixMap->GetNext3DMixCtlUnique(true);
        proc->p3DMixCtlData_S = shared;
        shared->pCurStateParams = &params->StateParams;
        proc->p3DMixCtlData_U = data;
        proc->p3DMixCtlData_U->azimuth = 0;
        proc->p3DMixCtlData_U->dBRolloff = 0;
        proc->p3DMixCtlData_U->q15Rolloff = AUDIO_Q15_FULL_LEVEL;
        proc->p3DMixCtlData_U->DopplerCents = 0;
        proc->p3DMixCtlData_U->fPrevDeltaDist = 1.0f;
        proc->p3DMixCtlData_U->fPrevDist = 1.0f;
        proc->p3DMixCtlData_U->nINPUTID = (shared->pMapParams->nINPUTID & static_cast<int>(MIXER_CLEAR_INSTANCE_INDEX)) | (m_ObjectIndex << 11);
        proc->p3DMixCtlData_U->pInputs = reinterpret_cast<int*>((shared->pMapParams->nINPUTID & MIXER_OBJECT_MASK_PAYLOAD) | (m_ObjectIndex << 11) | MIX_OBJ_TYPE_SFXCTL_INT);
        ++m_3DMixCtlsAdded;
        params = reinterpret_cast<st3DMixCtlParams*>(reinterpret_cast<char*>(params) + 4 + ((params->nINPUTID >> 24) & 15) * sizeof(st3DStateParams));
    }
}
}

void NFSMixMapState::CreateEvtMixCtls()
{
m_EvtMixCtlsAdded = 0;
int offset = m_pMMStateHdr->OffsetEventCtlData;
if (offset < 0) return;
m_pEvtMixCtlHdr = reinterpret_cast<stMixEventHdr*>(reinterpret_cast<char*>(m_pMMStateHdr) + offset);
if (m_pEvtMixCtlHdr->NumEvents > 0)
{
    stMixEvtParams* params = reinterpret_cast<stMixEvtParams*>(m_pEvtMixCtlHdr + 1);
    m_MixStateParams.pEvtMixCtlProc = m_pNFSMixMap->GetNextEvtMixCtlProc(false);
    for (int n = 0; n < m_pEvtMixCtlHdr->NumEvents; ++n)
    {
        stEvtMixCtlSharedData* shared;
        if (m_ObjectIndex) shared = m_pFirstInstance->m_MixStateParams.pEvtMixCtlProc[n].pData_S;
        else
        {
            shared = m_pNFSMixMap->GetNextEvtMixCtlShared(true);
            shared->pMapParms = params;
        }
        stEvtMixCtlProc* proc = m_pNFSMixMap->GetNextEvtMixCtlProc(true);
        stEvtMixCtlUniqueData* data = m_pNFSMixMap->GetNextEvtMixCtlUnique(true);
        proc->pData_S = shared;
        int type = (shared->pMapParms->nEVTCTLID >> 24) & 15;
        if (type == 0 || type == 1 || type == 2)
        {
            if (!(shared->pMapParms->nParam_00 & MIXER_PARAMETER_PAYLOAD_MASK)) shared->pMapParms->nParam_00 |= 1;
            if (type == 1 && !(shared->pMapParms->nParam_01 & MIXER_PARAMETER_PAYLOAD_MASK)) shared->pMapParms->nParam_01 |= 1;
            if (!(shared->pMapParms->nParam_02 & MIXER_PARAMETER_PAYLOAD_MASK)) shared->pMapParms->nParam_02 |= 1;
        }
        proc->pData_U = data;
        data->msResetTime = 0.0f;
        data->msTimeElapsed = 0.0f;
        data->output = 0;
        data->qoutput = AUDIO_Q15_FULL_LEVEL;
        data->pTriggerPtr = reinterpret_cast<int*>(shared->pMapParms->nTriggerID | (m_ObjectIndex << 11));
        data->ppScaleRatios = reinterpret_cast<int**>(m_pNFSMixMap->AddScaleIDs(shared->pMapParms, m_ObjectIndex));
        ++m_EvtMixCtlsAdded;
        params = reinterpret_cast<stMixEvtParams*>(reinterpret_cast<char*>(params) + sizeof(stMixEvtParams) + ((shared->pMapParms->nUScaleCntSwing >> 16) & 15) * sizeof(int));
    }
}
}

void NFSMixMapState::CreateMasterMixChannels()
{
m_MasterChannelsAdded = 0;
int offset = m_pMMStateHdr->OffsetMasterMixData;
if (offset < 0) return;
m_pMixChHdr = reinterpret_cast<stMixChHdr*>(reinterpret_cast<char*>(m_pMMStateHdr) + offset);
m_pChOutArrays = m_pNFSMixMap->GetMasterChannelOutputArrayPtr(m_pMixChHdr->NumUniqueSFXOBJs);
m_MasterChannelsAdded = 0;
if (m_pMixChHdr->NumMixChannels > 0)
{
    m_MixStateParams.pMasterMixChProcs = m_pNFSMixMap->GetNextMasterMixProc(false);
    stMasterMixChParams* params = reinterpret_cast<stMasterMixChParams*>(m_pMixChHdr + 1);
    int lastObject = 0;
    int unique = 0;
    for (int n = 0; n < m_pMixChHdr->NumMixChannels; ++n)
    {
        stMasterMixChSharedData* shared;
        stMasterMixChProc* proc;
        stMasterMixChUniqueData* data;
        if (m_ObjectIndex)
        {
            shared = m_pFirstInstance->m_MixStateParams.pMasterMixChProcs[n].pMixChData_S;
            proc = m_pNFSMixMap->GetNextMasterMixProc(true);
            data = m_pNFSMixMap->GetNextMasterMixUnique(true);
        }
        else
        {
            shared = m_pNFSMixMap->GetNextMasterMixShared(true);
            proc = m_pNFSMixMap->GetNextMasterMixProc(true);
            data = m_pNFSMixMap->GetNextMasterMixUnique(true);
            shared->pMapParams = params;
            shared->MIXCHINID = ((params->MIXCHID & MIXER_OBJECT_MASK_CHANNEL_GROUP) << 8) | MIX_OBJ_TYPE_MIXCH | (params->MIXCHID & MIXER_OBJECT_MASK_CHANNEL_TYPE) | n;
            shared->pPRESETS = 0;
            shared->NumInputs = (params->MIXCHID >> 16) & 255;
        }
        proc->pMixChData_S = shared;
        data->p3DData = 0;
        data->pInputs = 0;
        data->Output = -10000;
        data->outputID = shared->pMapParams->SFXOBJID | (m_ObjectIndex << 11);
        int* output;
        bool connected;
        if (lastObject != shared->pMapParams->SFXOBJID)
        {
            output = m_pChOutArrays + unique * 16;
            connected = m_pNFSMixMap->SETSFXID(data->outputID, output);
            ++unique;
        }
        else
        {
            output = m_pChOutArrays + (unique - 1) * 16;
            connected = m_pNFSMixMap->SETSFXID(data->outputID, output);
        }
        data->pOutputs = output;
        for (int k = 0; k < 15; ++k) output[k] = 0;
        output[15] = connected ? 1 : 0;
        proc->pMixChData_U = data;
        lastObject = shared->pMapParams->SFXOBJID;
        ++m_MasterChannelsAdded;
        params = reinterpret_cast<stMasterMixChParams*>(reinterpret_cast<char*>(params) + sizeof(stMasterMixChParams) + ((params->MIXCHID >> 16) & 255) * sizeof(int));
    }
}
}

void NFSMixMapState::CreateMixCtls()
{
    m_MixCtlsAdded = 0;
    if (m_pMMStateHdr->OffsetMixCtlData < 0) return;
    m_pMixCtlHdr = reinterpret_cast<stMixCtlHdr*>(reinterpret_cast<char*>(m_pMMStateHdr) +
                                               m_pMMStateHdr->OffsetMixCtlData);
    if (m_pMixCtlHdr->NumMixCtls <= 0) return;
    m_MixStateParams.pMixCtlProcs = m_pNFSMixMap->GetProcessMixCtlPtr(false);
    stMixCtlParams* params = reinterpret_cast<stMixCtlParams*>(m_pMixCtlHdr + 1);
    for (int n = 0; n < m_pMixCtlHdr->NumMixCtls; ++n) {
        stMixCtlParams local;
        local.nINPUTID = static_cast<int>((static_cast<unsigned int>(params->nINPUTID) & MIXER_CLEAR_INSTANCE_INDEX) |
                                        (static_cast<unsigned int>(m_ObjectIndex) << 11));
        local.nUScaleCntSwing = params->nUScaleCntSwing;
        stCurveDataProc* curve = m_pNFSMixMap->GetCurveDataPtr(&local);
        int* scales = m_pNFSMixMap->AddScaleIDs(params, m_ObjectIndex);
        stMixCtlProc* process = m_pNFSMixMap->GetProcessMixCtlPtr(true);
        m_pNFSMixMap->AssignMixCtlDataPtrs(process, params, m_ObjectIndex, n);
        process->psdata->MIXCTLOBJID = static_cast<int>(((static_cast<unsigned int>(params->nINPUTID) >> 16) &
            MIXER_OBJECT_TYPE_HIGH_MASK_UINT) | (static_cast<unsigned int>(m_pNFSMixMap->GetMapType()) << 8) |
            (static_cast<unsigned int>(params->nINPUTID) & MIXER_OBJECT_MASK_CURVE_AND_STATE_UINT) | static_cast<unsigned int>(n));
        process->psdata->pstMixCtlParms = params;
        process->psdata->nOffset = 0;
        process->psdata->nRatio = 0;
        const int swing = params->nUScaleCntSwing;
        if ((swing & MIXER_SWING_SIGN_BIT) == 0) {
            process->psdata->nOffset = swing & MIXER_SWING_MAGNITUDE_MASK;
            process->psdata->nRatio = 32767 - NFSMixShape::GetQ15FromHundredthsdB(-process->psdata->nOffset);
        } else {
            process->psdata->nRatio = 32767 - NFSMixShape::GetQ15FromHundredthsdB(
                static_cast<int>(static_cast<unsigned int>(swing) | MIXER_SWING_NEGATIVE_EXTENSION));
        }
        process->pudata->CmpdBOut = 0;
        process->pudata->pstCurveData = curve;
        process->pudata->ppScaleRatios = reinterpret_cast<int**>(scales);
        ++m_MixCtlsAdded;
        params = reinterpret_cast<stMixCtlParams*>(reinterpret_cast<int*>(params) +
                 2 + ((static_cast<unsigned int>(local.nUScaleCntSwing) >> 16) & 31));
    }
}

void NFSMixMapState::InitializeSubChannels()
{
    for (int channel = 0; channel < m_SubMixChannelsAdded; ++channel) {
        stSubMixChProc* process = m_MixStateParams.pSubMixChProcs + channel;
        const stSubMixChParams* params = process->pMixChData_S->pMapParams;
        const int count = (static_cast<unsigned int>(params->MIXCHID) >> 16) & 255;
        const int* input = reinterpret_cast<const int*>(params + 1);
        int expanded = 0;
        for (int n = 0; n < count; ++n) {
            const int state = (static_cast<unsigned int>(*input++) >> 16) & 255;
            if (state == m_StateIndex) ++expanded;
            else expanded += m_pNFSMixMap->m_StateRefCount[state];
        }
        process->pMixChData_U->pInputs = m_pNFSMixMap->GetSubChannelInputPtr(expanded);
        process->pMixChData_S->NumInputs = expanded;
        input = reinterpret_cast<const int*>(process->pMixChData_S->pMapParams + 1);
        int* output = process->pMixChData_U->pInputs;
        for (int written = 0; written < expanded; ++written) {
            const unsigned int id = static_cast<unsigned int>(*input++);
            const int state = (id >> 16) & 255;
            const unsigned int base = id & MIXER_CLEAR_INSTANCE_INDEX;
            if (state == m_StateIndex) {
                *output++ = static_cast<int>(base | (static_cast<unsigned int>(m_ObjectIndex) << 11));
            } else {
                const int copies = m_pNFSMixMap->m_StateRefCount[state];
                --written;
                for (int copy = 0; copy < copies; ++copy) {
                    *output++ = static_cast<int>(base | (static_cast<unsigned int>(copy) << 11));
                    ++written;
                }
            }
        }
    }
}

void NFSMixMapState::InitializeMasterChannels()
{
    int* presets = reinterpret_cast<int*>(reinterpret_cast<char*>(m_pMMStateHdr) + m_pMMStateHdr->OffsetPresetData);
    for (int channel = 0; channel < m_MasterChannelsAdded; ++channel) {
        stMasterMixChProc* process = m_MixStateParams.pMasterMixChProcs + channel;
        const stMasterMixChParams* params = process->pMixChData_S->pMapParams;
        const int count = (static_cast<unsigned int>(params->MIXCHID) >> 16) & 255;
        process->pMixChData_S->pPRESETS = presets;
        const int presetCount = *presets & 31;
        const int* input = reinterpret_cast<const int*>(params + 1);
        int expanded = 0;
        int positional = 0;
        for (int n = 0; n < count; ++n) {
            const unsigned int id = static_cast<unsigned int>(*input++);
            if ((id & MIX_OBJ_TYPE_MASK) == MIX_OBJ_TYPE_3DMIXCTL) ++positional;
            else {
                const int state = (id >> 16) & 255;
                if (state == m_StateIndex) ++expanded;
                else expanded += m_pNFSMixMap->m_StateRefCount[state];
            }
        }
        process->pMixChData_U->pInputs = m_pNFSMixMap->GetMasterChannelInputPtr(expanded + positional);
        process->pMixChData_U->p3DData = positional > 0 ?
            reinterpret_cast<st3DMixCtlProc**>(process->pMixChData_U->pInputs + expanded) : 0;
        process->pMixChData_S->NumInputs = expanded | (positional << 16);
        input = reinterpret_cast<const int*>(process->pMixChData_S->pMapParams + 1);
        int* output3D = reinterpret_cast<int*>(process->pMixChData_U->p3DData);
        for (int n = 0; n < positional; ++n) {
            const unsigned int id = static_cast<unsigned int>(*input++);
            *output3D++ = static_cast<int>((id & MIXER_CLEAR_INSTANCE_INDEX) | (static_cast<unsigned int>(m_ObjectIndex) << 11));
        }
        int* output = process->pMixChData_U->pInputs;
        for (int written = 0; written < expanded; ++written) {
            const unsigned int id = static_cast<unsigned int>(*input++);
            const int state = (id >> 16) & 255;
            const unsigned int base = id & MIXER_CLEAR_INSTANCE_INDEX;
            if (state == m_StateIndex) {
                *output++ = static_cast<int>(base | (static_cast<unsigned int>(m_ObjectIndex) << 11));
            } else {
                const int copies = m_pNFSMixMap->m_StateRefCount[state];
                --written;
                for (int copy = 0; copy < copies; ++copy) {
                    *output++ = static_cast<int>(base | (static_cast<unsigned int>(copy) << 11));
                    ++written;
                }
            }
        }
        presets += presetCount + 1;
    }
}
