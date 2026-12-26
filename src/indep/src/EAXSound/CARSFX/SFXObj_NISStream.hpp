#pragma once
#include "../SFX_base.hpp"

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
    void AttachController(SFXCTL* psfxctl )
    {
    }
    void Destroy() ;
    void ProcessUpdate()
    {
    }
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

    static bool m_bNISButtonThroughAnimationReady;
public:

    static bool m_bNISAudioStreamReady;
public:

    static bool m_bNISButtonThroughReady;
    static bool m_bIsButtonThrough;
public:

public:

    void InitSFX();
public:

    static int m_mstimeelapsed;
public:

    bool QueueNISStream(unsigned int animation, int collection, void (*callback)(unsigned int, int), bool buttonThrough);
public:

    bool QueueNISStream(unsigned int anim_id, int camera_track_number, bool bbuttonthrough, bool btracktime);
public:

    static int m_mslengthofstream;
public:

public:

    void StopStream();
public:

    void NISActivityDone();
public:

    void StartNIS();
    void StartNISButtonThrough();
    void AnimationEnded(bool bunloaded);
    bool IsNISStreamReady();
public:

    void UpdateParams(float t);
public:

    static void PlayNISStream();
    static void PlayNISButtonThroughStream();
public:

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

inline bool SFXObj_NISStream::IsNISStreamReady()
{
    return m_bNISAudioStreamReady;
}
