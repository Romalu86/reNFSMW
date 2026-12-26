#include "../Generated/attribsys/classes/aud_stitch_loop.h"
#include "../../libs/support/utility/UStandard.h"
#include "EAXSound.hpp"
#include "AudioMemoryManager.hpp"
#include "STICH_Playback.h"

#pragma bss_seg(push, ".bss$680")
SlotPool* cSTICH_PlayBack::mSampleRefSlotPool;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$681")
SlotPool* cSTICH_PlayBack::mStitchSlotPool;
#pragma bss_seg(pop)
cSTICH_PlayBack::QueueSampleList cSTICH_PlayBack::mQueuedSampleList[3];

bool cSTICH_PlayBack::AddStich(STICH_TYPE StichType,SND_Stich& NewStichData)
{
    StichList[StichType].AddTail(&NewStichData);
    return true;
}

char* GetStichTypeName(STICH_TYPE CurType )
{
    return const_cast<char*>("");
}

char* GetStitchCollisionName(int stitchnum )
{
    return const_cast<char*>("");
}

bPList<SND_Stich>& cSTICH_PlayBack::GetStichList(STICH_TYPE StichType)
{
    return StichList[StichType];
}

void cSTICH_PlayBack::DEBUG_Update(float t )
{

}

cStichWrapper::cStichWrapper(const SND_Stich& NewStichData)
{
    StichData = &NewStichData;
    for (int i=0; i<18; ++i) ActiveSamplesRefs[i] = 0;
}

void* cStichWrapper::operator new(std::size_t size )
{
    return cSTICH_PlayBack::mStitchSlotPool->Malloc(1, 0);
}

void cStichWrapper::operator delete(void* memory)
{
    if (cSTICH_PlayBack::mStitchSlotPool && memory)
        cSTICH_PlayBack::mStitchSlotPool->Free(memory);
}

void cStichWrapper::Pause()
{

}

int cStichWrapper::GetNumVoicesPlaying()
{
    int count = 0;
    const int number = GetData().Num_SampleRefs;
    for (int i=0; i<number; ++i)
        if (ActiveSamplesRefs[i] && ActiveSamplesRefs[i]->IsPlaying()) ++count;
    return count;
}

void* cSampleWarpper::operator new(std::size_t size )
{
    if (!cSTICH_PlayBack::mSampleRefSlotPool ||
        cSTICH_PlayBack::mSampleRefSlotPool->NumAllocatedSlots == cSTICH_PlayBack::mSampleRefSlotPool->TotalNumSlots)
        return 0;
    return cSTICH_PlayBack::mSampleRefSlotPool->Malloc(1, 0);
}

void cSampleWarpper::operator delete(void* memory)
{
    if (cSTICH_PlayBack::mSampleRefSlotPool && memory)
        cSTICH_PlayBack::mSampleRefSlotPool->Free(memory);
}

void cSampleWarpper::Initialize()
{
    m_eIsPlaying = eSTITCH_PLAY_STATUS_QUEUED;
}

bool cSampleWarpper::SortSamplePriority(SND_SampleRef* FirstSample, SND_SampleRef* SecondSample)
{
    return FirstSample->Priority > SecondSample->Priority;
}

cStitchLoop::~cStitchLoop()
{
    delete m_Stitch[0];
    delete m_Stitch[1];
}

cSTICH_PlayBack::cSTICH_PlayBack()
{
    mSampleRefSlotPool = bNewSlotPool(28, 129, "SampleWrapper SlotPool", AudioMemoryPool);
    mSampleRefSlotPool->Flags |= 1;
    mSampleRefSlotPool->Flags |= 4;
    mStitchSlotPool = bNewSlotPool(108, 45, "Stitch SlotPool", AudioMemoryPool);
    mStitchSlotPool->Flags |= 1;
    mStitchSlotPool->Flags |= 4;
}

cSTICH_PlayBack::~cSTICH_PlayBack()
{
    if (mSampleRefSlotPool) bDeleteSlotPool(mSampleRefSlotPool);
    if (mStitchSlotPool) bDeleteSlotPool(mStitchSlotPool);
}

void cSTICH_PlayBack::DestroyAllStichs()
{
    for (int i=0; i<3; ++i) {
        mQueuedSampleList[i].clear();
        while (!StichList[i].IsEmpty()) StichList[i].RemoveHead();
    }
}

void cSTICH_PlayBack::Update(float t )
{
    for (int i=0; i<3; ++i) {
        QueueSampleList& queue = mQueuedSampleList[i];
        while (queue.size()) {
            SampleQueueItem sample = queue[queue.size()-1];
            queue.pop_back();
            sample.pSample->Play(&sample.pStitch->SndParams);
        }
    }
}

void KillSample(cSampleWarpper* sampleref)
{
    sampleref->Destroy();
}

void cSTICH_PlayBack::RemoveFromList(SampleQueueItem sample)
{
    QueueSampleList& queue = GetQueueList(static_cast<STICH_TYPE>(sample.pStitch->GetData().eStichType));
    SampleQueueItem* end = queue.end();
    for (SampleQueueItem* item=queue.begin(); item!=end; ++item) {
        if (*item == sample) {
            queue.erase(item, item+1);
            break;
        }
    }
    sample.pSample->Destroy();
}

cSampleWarpper::~cSampleWarpper()
{
    Destroy();
}

void cSampleWarpper::Destroy()
{
    delete AEMS_ActiveSampleWsh;
    AEMS_ActiveSampleWsh = 0;
    delete AEMS_ActiveSampleCol;
    AEMS_ActiveSampleCol = 0;
    delete AEMS_ActiveSampleStatic;
    AEMS_ActiveSampleStatic = 0;
    if (m_eIsPlaying == eSTITCH_PLAY_STATUS_PLAYING)
        UnList(static_cast<STICH_TYPE>(GetData().eStichType));
    m_eIsPlaying = eSTITCH_PLAY_STATUS_OFF;
}

cSampleWarpper::cSampleWarpper(SND_SampleRef& NewRef)
{
    SampleRefData = &NewRef;
    m_eIsPlaying = eSTITCH_PLAY_STATUS_OFF;
    AEMS_ActiveSampleWsh = 0;
    AEMS_ActiveSampleCol = 0;
    AEMS_ActiveSampleStatic = 0;
}

void cStichWrapper::Destroy()
{
    for (int i=0; i<18; ++i) {
        if (ActiveSamplesRefs[i]) {
            if (ActiveSamplesRefs[i]->m_eIsPlaying == cSampleWarpper::eSTITCH_PLAY_STATUS_QUEUED) {
                SampleQueueItem sample;
                sample.pSample = ActiveSamplesRefs[i];
                sample.pStitch = this;
                cSTICH_PlayBack::RemoveFromList(sample);
            }
            delete ActiveSamplesRefs[i];
            ActiveSamplesRefs[i] = 0;
        }
    }
    bIsPlaying = false;
}

cStichWrapper::~cStichWrapper()
{
    Destroy();
}

void cStichWrapper::Update(const SND_Params* parameters)
{
    if (!bIsPlaying) return;
    if (parameters) SndParams = *parameters;
    bIsPlaying = false;
    for (int i=0; i<GetData().Num_SampleRefs; ++i) {
        if (ActiveSamplesRefs[i]) {
            ActiveSamplesRefs[i]->Update(&SndParams);
            if (!ActiveSamplesRefs[i]->IsPlaying()) {
                delete ActiveSamplesRefs[i];
                ActiveSamplesRefs[i] = 0;
            } else {
                bIsPlaying = true;
            }
        }
    }
}

void cStichWrapper::Play(int volume, int pitch, int azimuth)
{
    SndParams.Az = azimuth;
    SndParams.Vol = volume;
    SndParams.Pitch = pitch;
    Play(&SndParams);
}

void cSTICH_PlayBack::QueueSampleRequest(SampleQueueItem& samplereq)
{
    GetQueueList(static_cast<STICH_TYPE>(samplereq.pStitch->GetData().eStichType)).push_back(samplereq);
}

#pragma inline_depth(1)
int cSTICH_PlayBack::Prune(STICH_TYPE type, int priority, int num_to_clear)
{
    if (num_to_clear == 0) return 0;
    int count = 0;
    UTL::Std::list<SampleQueueItem, _type_list> destroyed;
    QueueSampleList& queue = GetQueueList(type);
    for (SampleQueueItem* item=queue.begin(); item!=queue.end(); ++item) {
        SampleQueueItem sample = *item;
        if (sample.pSample->GetData().Priority <= priority) {
            destroyed.push_back(sample);
            ++count;
        }
        if (count == num_to_clear) break;
    }
    for (UTL::Std::list<SampleQueueItem, _type_list>::iterator item=destroyed.begin(); item!=destroyed.end(); ++item)
        RemoveFromList(*item);
    return count;
}
#pragma inline_depth()

#pragma inline_depth(1)
int cSampleWarpper::Prune(STICH_TYPE type, int priority, int num_to_clear)
{
    if (num_to_clear == 0) return 0;
    int count = 0;
    const List& active = GetList(type);
    UTL::Std::list<cSampleWarpper*, _type_list> destroyed;
    for (cSampleWarpper* const* item=active.begin(); item!=active.end(); ++item) {
        cSampleWarpper* sample = *item;
        if (sample->IsPlaying() && sample->GetData().Priority <= priority) {
            destroyed.push_back(sample);
            ++count;
        }
        if (count == num_to_clear) break;
    }
    for (UTL::Std::list<cSampleWarpper*, _type_list>::iterator item=destroyed.begin(); item!=destroyed.end(); ++item)
        KillSample(*item);
    return count;
}
#pragma inline_depth()

void cStichWrapper::Play(const SND_Params* parameters)
{
    const STICH_TYPE type = static_cast<STICH_TYPE>(GetData().eStichType);
    if (parameters) {
        SndParams = *parameters;
        SndParams.Vol = static_cast<int>(static_cast<unsigned int>(SndParams.Vol) * 32767u) >> 15;
    }
    for (int i=0; i<GetData().Num_SampleRefs; ++i) {
        ActiveSamplesRefs[i] = new cSampleWarpper(GetData().pSampleRefList[i]);
        if (ActiveSamplesRefs[i]) {
            ActiveSamplesRefs[i]->Initialize();
            SampleQueueItem sample;
            sample.pSample = ActiveSamplesRefs[i];
            sample.pStitch = this;
            cSTICH_PlayBack::QueueSampleRequest(sample);
        }
    }
    bIsPlaying = true;
    int number = static_cast<int>(cSTICH_PlayBack::GetQueueList(type).size() + cSampleWarpper::GetList(type).size()) - 25;
    if(number>0) {
        int priority=0;
        do {
            number -= cSTICH_PlayBack::Prune(type, priority, number);
            number -= cSampleWarpper::Prune(type, priority, number);
            if(number==0 || priority==10) break;
            ++priority;
        } while(number!=0);
    }
}

void cSampleWarpper::Update(const SND_Params* parameters)
{
    const int pitch = m_nLocalPitch;
    const int volume = static_cast<int>(static_cast<unsigned int>(m_nLocalVolume) * static_cast<unsigned int>(parameters->Vol)) >> 15;
    if (AEMS_ActiveSampleWsh) {
        AEMS_ActiveSampleWsh->SetAz(static_cast<int>(static_cast<unsigned int>(parameters->Az) + 65536u + GetData().Az) % 65536);
        AEMS_ActiveSampleWsh->SetVol(volume);
        AEMS_ActiveSampleWsh->SetPitch(pitch);
        AEMS_ActiveSampleWsh->SetFilter_WetFX(parameters->RVerb);
        AEMS_ActiveSampleWsh->CommitMemberData();
        if (AEMS_ActiveSampleWsh->GetRefCount() <= 1) Destroy();
    }
    if (AEMS_ActiveSampleCol) {
        AEMS_ActiveSampleCol->SetAz(static_cast<int>(static_cast<unsigned int>(parameters->Az) + 65536u + GetData().Az) % 65536);
        AEMS_ActiveSampleCol->SetVol(volume);
        AEMS_ActiveSampleCol->SetPitch(pitch);
        AEMS_ActiveSampleCol->SetFilter_WetFX(parameters->RVerb);
        AEMS_ActiveSampleCol->CommitMemberData();
        if (AEMS_ActiveSampleCol->GetRefCount() <= 1) Destroy();
    }
    if (AEMS_ActiveSampleStatic) {
        AEMS_ActiveSampleStatic->SetAz(static_cast<int>(static_cast<unsigned int>(parameters->Az) + 65536u + GetData().Az) % 65536);
        AEMS_ActiveSampleStatic->SetVol(volume);
        AEMS_ActiveSampleStatic->SetPitch(pitch);
        AEMS_ActiveSampleStatic->SetFilter_WetFX(parameters->RVerb);
        AEMS_ActiveSampleStatic->CommitMemberData();
        if (AEMS_ActiveSampleStatic->GetRefCount() <= 1) Destroy();
    }
}

void cSampleWarpper::Play(const SND_Params* parameters)
{
    if (AEMS_ActiveSampleCol || AEMS_ActiveSampleWsh || AEMS_ActiveSampleStatic) return;
    AddToList(static_cast<STICH_TYPE>(GetData().eStichType));
    const SND_SampleRef* volumeData = SampleRefData;
    if (volumeData->RND_Vol) {
        const unsigned int random = g_pEAXSound->Random(volumeData->RND_Vol);
        m_nLocalVolume = volumeData->Volume - random;
    } else {
        m_nLocalVolume = volumeData->Volume;
    }
    const int volume = static_cast<int>(static_cast<unsigned int>(parameters->Vol) * static_cast<unsigned int>(m_nLocalVolume)) >> 15;
    const SND_SampleRef* pitchData = SampleRefData;
    if (pitchData->RND_Pitch) {
        int range = pitchData->RND_Pitch;
        if (range < 0) range = -range;
        const unsigned int random = g_pEAXSound->Random(range);
        m_nLocalPitch = pitchData->Pitch - random;
    } else {
        m_nLocalPitch = pitchData->Pitch;
    }
    const int pitchDelta = static_cast<int>(4096u - static_cast<unsigned int>(parameters->Pitch));
    const int pitch = static_cast<int>(static_cast<float>(m_nLocalPitch) * (static_cast<float>(pitchDelta) * 0.000244140625f));
    const int azimuth = parameters->Az;
    m_eIsPlaying = eSTITCH_PLAY_STATUS_OFF;
    if (GetData().eStichType == 0) {
        g_pEAXSound->SetCsisName(GetStichTypeName(static_cast<STICH_TYPE>(0)));
        AEMS_ActiveSampleCol = new Csis::AEMS_StichCollision(GetData().eStichType,
            GetData().SampleIndex, volume, pitch,
            static_cast<int>(static_cast<unsigned int>(azimuth) + 65536u + GetData().Az) % 65536,
            GetData().Offset, 32767, parameters->RVerb, 25000, 0);
        if (AEMS_ActiveSampleCol)
            m_eIsPlaying = AEMS_ActiveSampleCol->GetRefCount() < 3 ? eSTITCH_PLAY_STATUS_OFF : eSTITCH_PLAY_STATUS_PLAYING;
    }
    if (GetData().eStichType == 1) {
        g_pEAXSound->SetCsisName(GetStichTypeName(static_cast<STICH_TYPE>(1)));
        AEMS_ActiveSampleWsh = new Csis::AEMS_StichWoosh(GetData().eStichType,
            GetData().SampleIndex, volume, pitch,
            static_cast<int>(static_cast<unsigned int>(azimuth) + 65536u + GetData().Az) % 65536,
            GetData().Offset, 32767, parameters->RVerb, 25000, 0);
        if (AEMS_ActiveSampleWsh)
            m_eIsPlaying = AEMS_ActiveSampleWsh->GetRefCount() < 3 ? eSTITCH_PLAY_STATUS_OFF : eSTITCH_PLAY_STATUS_PLAYING;
    }
    if (GetData().eStichType == 2) {
        g_pEAXSound->SetCsisName(GetStichTypeName(static_cast<STICH_TYPE>(2)));
        AEMS_ActiveSampleStatic = new Csis::AEMS_StichStatic(GetData().eStichType,
            GetData().SampleIndex, volume, pitch,
            static_cast<int>(static_cast<unsigned int>(azimuth) + 65536u + GetData().Az) % 65536,
            GetData().Offset, 32767, parameters->RVerb, 25000, 0);
        if (AEMS_ActiveSampleStatic)
            m_eIsPlaying = AEMS_ActiveSampleStatic->GetRefCount() < 3 ? eSTITCH_PLAY_STATUS_OFF : eSTITCH_PLAY_STATUS_PLAYING;
    }
}

SND_Stich& cSTICH_PlayBack::GetStich(STICH_TYPE StichType, int index)
{
    return *static_cast<SND_Stich*>(static_cast<bPNode*>(StichList[StichType].GetNode(index))->GetObject());
}

cStitchLoop::cStitchLoop(unsigned int attribute)
{
    m_Stitch[0] = 0;
    m_Stitch[1] = 0;
    m_StitchAttribKey = attribute;
    Attrib::Gen::aud_stitch_loop data(attribute, 0, 0);
    m_StichData = &g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_COLLISION, data.stitch());
    m_tOverlap = static_cast<short>(data.overlap());
    m_tTimeBeforeRepeat = m_tOverlap;
    m_Stitch[0] = new cStichWrapper(*m_StichData);
    m_Stitch[0]->Play(0, 0, 0);
}

void cStitchLoop::Update(const SND_Params* parameters, float dt)
{
    for (int i=0; i<2; ++i) {
        if (m_Stitch[i]) {
            m_Stitch[i]->Update(parameters);
            if (!m_Stitch[i]->IsPlaying()) {
                delete m_Stitch[i];
                m_Stitch[i] = 0;
            }
        }
    }
    m_tTimeBeforeRepeat = static_cast<short>(m_tTimeBeforeRepeat + static_cast<int>(dt * -1000.0f));
    if (m_tTimeBeforeRepeat < 0) {
        m_tTimeBeforeRepeat = m_tOverlap;
        int index = -1;
        if (!m_Stitch[0]) index = 0;
        if (!m_Stitch[1]) index = 1;
        if (index != -1) {
            m_Stitch[index] = new cStichWrapper(*m_StichData);
            m_Stitch[index]->Play(0, 0, 0);
        }
    }
}
