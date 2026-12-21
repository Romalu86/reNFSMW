#pragma once
#include "../SFX_base.hpp"

// Original NIS stream class with complete native instance geometry.

class SFXObj_NISStream : public CARSFX
{
public:
    SFXObj_NISStream();
    virtual ~SFXObj_NISStream();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index ) 
    {
        return -1;
    }
    void AttachController(SFXCTL* control ) 
    {
    }
    void Destroy() ;
    void ProcessUpdate() 
    {
    }
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    static bool m_bNISButtonThroughAnimationReady;
public:
    // Original named declaration subset; complete derived ABI remains open.
    static bool m_bNISAudioStreamReady;
public:
    // Original named declaration subset; complete derived ABI remains open.
    static bool m_bNISButtonThroughReady;
    static bool m_bIsButtonThrough;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    static int m_mstimeelapsed;
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool QueueNISStream(unsigned int animation, int collection, void (*callback)(unsigned int, int), bool buttonThrough);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool QueueNISStream(unsigned int anim_id, int camera_track_number, bool bbuttonthrough, bool btracktime);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static int m_mslengthofstream;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void StopStream();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void NISActivityDone();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void StartNIS();
    void StartNISButtonThrough();
    void AnimationEnded(bool bunloaded);
    bool IsNISStreamReady();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void PlayNISStream();
    static void PlayNISButtonThroughStream();
public:
    // Complete original instance storage in audited PC order.
    bool m_bNISAnimationReady;
    bool m_bBackupStreamCleared;
    bool m_bPlayingButtonThrough;
    unsigned int m_animid;
    void (*m_mselapsedtimecb)(unsigned int, int);
};

extern unsigned int uNIS_STRINGHASHMAP[68][3];
int GetCsisEventIndex(unsigned int hash);


inline SndBase::TypeInfo* SFXObj_NISStream::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXObj_NISStream) == 0x34, "PC SFXObj_NISStream size");
static_assert(__alignof(SFXObj_NISStream) == 4, "PC SFXObj_NISStream alignment");
static_assert(offsetof(SFXObj_NISStream, m_bNISAnimationReady) == 0x28, "PC SFXObj_NISStream m_bNISAnimationReady offset");
static_assert(offsetof(SFXObj_NISStream, m_bBackupStreamCleared) == 0x29, "PC SFXObj_NISStream m_bBackupStreamCleared offset");
static_assert(offsetof(SFXObj_NISStream, m_bPlayingButtonThrough) == 0x2a, "PC SFXObj_NISStream m_bPlayingButtonThrough offset");
static_assert(offsetof(SFXObj_NISStream, m_animid) == 0x2c, "PC SFXObj_NISStream m_animid offset");
static_assert(offsetof(SFXObj_NISStream, m_mselapsedtimecb) == 0x30, "PC SFXObj_NISStream m_mselapsedtimecb offset");

// PC 004B8D6C; own original header scope line26.
inline bool SFXObj_NISStream::IsNISStreamReady()
{
    return m_bNISAudioStreamReady;
}
