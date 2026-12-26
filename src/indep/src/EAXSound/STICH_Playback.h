#pragma once
#include "EAXSound.hpp"
#include "SND_GEN/STITCH_AEMS.h"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../libs/support/utility/UTLVector.h"
#include "../../libs/support/utility/UListable.h"
#include "AudioMemBase.hpp"
#include <cstddef>

enum STICH_TYPE { STICH_TYPE_UNKNOWN=-1, STICH_TYPE_COLLISION=0, STICH_TYPE_WOOSH=1, STICH_TYPE_STATIC=2, MAX_NUM_STICH_TYPE=3 };
struct SND_SampleRef {
    unsigned char SampleIndex;
    signed char eStichType;
    unsigned short Volume, Pitch, Offset, Az, RND_Vol;
    short RND_Pitch;
    unsigned char Priority, eRollOffType;
};
struct SND_Stich {
    unsigned int NameHash;
    unsigned short Volume, StichIndex;
    signed char eStichType;
    unsigned char Num_SampleRefs;
    short RND_Pitch;
    unsigned short RND_Vol;
    SND_SampleRef* pSampleRefList;
};
class cSampleWarpper;
class cStichWrapper : public AudioMemBase {
public:
    cStichWrapper(const SND_Stich& NewStichData);
    ~cStichWrapper() ;
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    void Update(const SND_Params* parameters);
    void Play(const SND_Params* parameters);
    void Play(int volume, int pitch, int azimuth);
    void Pause();
    void Destroy();
    bool IsPlaying();
    const SND_Stich& GetData();
    int GetNumVoicesPlaying();
    SND_Params SndParams;
private:
    const SND_Stich* StichData;
    bool bIsPlaying;
    cSampleWarpper* ActiveSamplesRefs[18];
};

class cSampleWarpper : public UTL::Collections::ListableSet<cSampleWarpper,25,STICH_TYPE,3> {
public:
    friend class cStichWrapper;
    enum eSTITCH_PLAY_STATUS { eSTITCH_PLAY_STATUS_OFF=0, eSTITCH_PLAY_STATUS_QUEUED=1, eSTITCH_PLAY_STATUS_PLAYING=2 };
    cSampleWarpper(SND_SampleRef& NewRef);
    ~cSampleWarpper();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    void Initialize();
    void Update(const SND_Params* parameters);
    void Play(const SND_Params* parameters);
    void Destroy();
    bool IsPlaying();
    const SND_SampleRef& GetData();
protected:
    eSTITCH_PLAY_STATUS m_eIsPlaying;
    static int Prune(STICH_TYPE type, int priority, int num_to_clear);
    static bool SortSamplePriority(SND_SampleRef* FirstSample, SND_SampleRef* SecondSample);
private:
    const SND_SampleRef* SampleRefData;
    Csis::AEMS_StichCollision* AEMS_ActiveSampleCol;
    Csis::AEMS_StichWoosh* AEMS_ActiveSampleWsh;
    Csis::AEMS_StichStatic* AEMS_ActiveSampleStatic;
    int m_nLocalVolume;
    int m_nLocalPitch;
};

class cStitchLoop {
public:
    cStitchLoop(unsigned int attribute);
    ~cStitchLoop();
    void Update(const SND_Params* parameters, float dt);
private:
    unsigned int m_StitchAttribKey;
    const SND_Stich* m_StichData;
    cStichWrapper* m_Stitch[2];
    short m_tOverlap;
    short m_tTimeBeforeRepeat;
};

struct SampleQueueItem {

    bool operator==(const SampleQueueItem& other) const;
    cSampleWarpper* pSample;
    cStichWrapper* pStitch;
};

class cSTICH_PlayBack : public AudioMemBase {
public:
    friend class cStichWrapper;
    cSTICH_PlayBack();
    ~cSTICH_PlayBack() ;
    bool AddStich(STICH_TYPE StichType, SND_Stich& NewStichData);
    void DestroyAllStichs();
    SND_Stich& GetStich(STICH_TYPE StichType, int index);
    bPList<SND_Stich>& GetStichList(STICH_TYPE StichType);
    void Update(float t);
    static SlotPool* mSampleRefSlotPool;
    static SlotPool* mStitchSlotPool;
    typedef UTL::FixedVector<SampleQueueItem,43> QueueSampleList;
private:
    void DEBUG_Update(float t);
    static QueueSampleList mQueuedSampleList[3];
    bPList<SND_Stich> StichList[3];
protected:
    static QueueSampleList& GetQueueList(STICH_TYPE type);
    static void RemoveFromList(SampleQueueItem sample);
    static void QueueSampleRequest(SampleQueueItem& samplereq);
    static int Prune(STICH_TYPE type, int priority, int num_to_clear);
};

char* GetStichTypeName(STICH_TYPE type);
char* GetStitchCollisionName(int type);

inline bool cSampleWarpper::IsPlaying()
{
    return m_eIsPlaying != eSTITCH_PLAY_STATUS_OFF;
}

inline const SND_SampleRef& cSampleWarpper::GetData()
{
    return *SampleRefData;
}

inline bool cStichWrapper::IsPlaying()
{
    return bIsPlaying;
}

inline const SND_Stich& cStichWrapper::GetData()
{
    return *StichData;
}

inline bool SampleQueueItem::operator==(const SampleQueueItem& other) const
{
    return pSample == other.pSample && pStitch == other.pStitch;
}

inline cSTICH_PlayBack::QueueSampleList& cSTICH_PlayBack::GetQueueList(STICH_TYPE type)
{
    return mQueuedSampleList[type];
}
