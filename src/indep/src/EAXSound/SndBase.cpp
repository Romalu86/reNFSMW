#include "../Identifiers/SoundFlags.hpp"
#include "EAXSndUtil.h"
#include "../frontend/database/FEDatabase.hpp"
#include "EAXSound.hpp"
#include "ug/SndDataParams.hpp"
#include "EAXAemsManager.h"
#include "SndBase.hpp"
#include "States/STATE_Base.hpp"

SndBase::TypeInfo SndBase::s_TypeInfo = {-1, const_cast<char*>("SndBase"), 0, 0};
#pragma bss_seg(".bss$057")
float SndBase::m_fDeltaTime;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$058")
float SndBase::m_fRunningTime;
#pragma bss_seg(MW_ZERO_SECTION)

SndBase::TypeInfo* SndBase::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SndBase::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

bool SndBase::IsOfExactType(const TypeInfo* typeInfo) const
{
    return typeInfo == GetTypeInfo();
}

bool SndBase::IsOfType(const TypeInfo* typeInfo) const
{
    TypeInfo* type = GetTypeInfo();
    do
    {
        if (type == typeInfo)
            return true;
        type = type->baseTypeInfo;
    } while (type);
    return false;
}

void SndBase::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}

void SndBase::LoadCB(int instance, int err )
{
    reinterpret_cast<SndBase*>(instance)->InitSFX();
}

void SndBase::LoadAsset(Attrib::StringKey filename, eSNDDATAPATH path, eSNDDATATYPE dataType, eBANK_SLOT_TYPE slot, bool loadToTop)
{
    stSndAssetQueue request;
    request.pThis=this;
    request.Asset.FileName=filename;
    request.Asset.DataPath=path;
    request.Asset.eDataType=dataType;
    request.pCar=m_pStateBase->GetPhysCar();
    request.Asset.bLoadToTop=loadToTop;
    if (!request.pCar && ((objectID >> 16) & 255)==2) request.pThis=0;
    LoadAsset(request,slot);
}

void SndBase::LoadAsset(stSndAssetQueue& queueitem, eBANK_SLOT_TYPE SlotType)
{
    gAEMSMgr.QueueFileLoad(queueitem,SlotType);
}

int SndBase::GetDMixOutput(int index, DMX_PRESET_TYPE etype)
{
    if (!m_pInputBlock) return 0;
    int shift=(index&1)<<4;
    int output=m_pInputBlock[index>>1];
    switch (etype) {
    case DMX_VOL: case DMX_FREQ: case DMX_DEPTH: return (output>>shift)&MIXER_LEVEL_MASK;
    case DMX_PITCH: return NFSMixShape::GetIntPitchMultFromCents((output>>shift)&SFX_STATE_INSTANCE_MASK);
    case DMX_AZIM:
        if (g_pEAXSound->GetCurAudioSettings()->AudioMode) return (output>>shift)&SFX_STATE_INSTANCE_MASK;
        break;
    default: break;
    }
    return 0;
}
