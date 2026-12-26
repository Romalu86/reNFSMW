#pragma once
#include "../../../bware/inc/bList.hpp"
namespace ICE { struct Vector3; }
class ICEGroup; class ICEShakeGroup;
enum ICEContext { eDCE_NIS=0,eDCE_FMV=1,eDCE_REPLAY=2,eDCE_GENERIC=3,eDCE_NUM_CONTEXTS=4,eDCE_NOCONTEXT=4 };

class ICEData
{
public:
    unsigned char nType,bSmooth,bCubicEye,bCubicLook,nSpaceEye,nSpaceLook;
    unsigned char bConstrainToCars,bConstrainToWorld,bIgnoreOrientation,bCarSpaceLag,nOverlay;
    unsigned int nShakeType;
    float fParameter,fTangentLength[2],vEye[2][3],vLook[2][3];
    float fDutch[2],fLens[2],fNearClip[2],fNoiseAmplitude[2],fNoiseFrequency[2],fFocalDistance[2];
    unsigned char fAperture[2],fLetterbox[2],fSimSpeed[2];
    void InitData(); void PlatEndianSwap();
    void GetEye(int i,ICE::Vector3* p); void GetLook(int i,ICE::Vector3* p);
};
class ICETrack : public bTNode<ICETrack>
{
public:
    ICETrack(ICEGroup* iceGroup,char* trackName); ICETrack(ICEGroup* iceGroup,char* trackName,ICEData* iceData,int keyCount,float trackLength);
    bool IsAllocated(); char* GetName(); void SetName(char* name);
    int GetNumKeys(); void SetNumKeys(int numKeys);
    ICEData* GetKey(int n); ICEData* GetKey(float trackTime);
    void SetData(ICEData* iceData,int keyCount,float trackLength); int MemoryImageSize();
    float GetParameter(); float GetParameter(int n);
    void SetGroup(ICEGroup* group); ICEGroup* GetGroup();
    void SetStart(float value); void SetLength(float length); float GetStart(); float GetLength();
    int GetKeyNumber(ICEData* data); int GetKeyNumber(float f_param);
    void PlatEndianSwap(); int GetContext();
    ICEData* GetCameraData(float* p_start,float* p_end,float* p_current);

    static __forceinline bool IsParameterInRange(float value)
    {
        float limited=value>0.0f ? value : 0.0f;
        if(1.0f<limited) limited=1.0f;
        return value==limited;
    }
private:
    ICEGroup* Group;
    float Start,Length;
    short NumKeys;
    signed char Allocated;
    char Name[14];
    ICEData Keys[50];
};
class ICEGroup
{
public:
    ICEGroup(); ~ICEGroup();
    void GetName(char* nameBuffer,bool includeContext); unsigned int GetHandle(); int GetContext();
    void SetHandle(unsigned int handle); void SetContext(int context); int GetNumTracks();
    ICETrack* GetTrack(int n); ICETrack* GetTrack(char* s);
    void AddTrack(ICETrack* track); void FlushTrack(ICETrack* iceTrack); void FlushTracks(); void FlushAllocatedTracks();
    bTList<ICETrack>* GetTrackList();
private:
    unsigned int Handle;
    int Context,NumTracks;
    bTList<ICETrack> TrackList;
};
struct ICEShakeData
{
    ICEShakeData(); void InitData(); void PlatEndianSwap();
    float q[3],p[3];
};
class ICEShakeTrack : public bTNode<ICEShakeTrack>
{
public:
    ICEShakeTrack(ICEShakeGroup* iceShakeGroup,char* trackName); ICEShakeTrack(ICEShakeGroup* iceShakeGroup,char* trackName,ICEShakeData* iceShakeData,int keyCount);
    bool IsAllocated(); char* GetName(); void SetName(char* name);
    int GetNumKeys(); void SetNumKeys(int numKeys); ICEShakeData* GetKey(int index);
    void SetData(ICEShakeData* iceShakeData,int keyCount); int MemoryImageSize();
    void SetGroup(ICEShakeGroup* group); ICEShakeGroup* GetGroup(); int GetKeyNumber(ICEShakeData* f_param); void PlatEndianSwap();
private:
    ICEShakeGroup* Group;
    short NumKeys;
    signed char Allocated;
    char Name[14];
    ICEShakeData Keys[120];
};
class ICEShakeGroup
{
public:
    ICEShakeGroup(); ~ICEShakeGroup(); int GetNumTracks(); ICEShakeTrack* GetTrack(int n);
    void AddTrack(ICEShakeTrack* track); void FlushTracks(); void FlushAllocatedTracks();
    bTList<ICEShakeTrack>* GetTrackList();
private:
    int NumTracks;
    bTList<ICEShakeTrack> TrackList;
};
namespace ICE
{
    bool DataEqual(ICEData* p1,ICEData* p2);
    bool KeysShared(ICEData* p1,int n1,ICEData* p2,int n2);
    bool KeysSharedSpace(ICEData* p1,int n1,ICEData* p2,int n2);
    bool KeysSharedDOF(ICEData* p1,int n1,ICEData* p2,int n2);
    bool KeysSharedShake(ICEData* p1,int n1,ICEData* p2,int n2);
    bool KeysSharedFX(ICEData* p1,int n1,ICEData* p2,int n2);
}

inline int ICEShakeTrack::GetNumKeys() { return NumKeys; }
inline ICEShakeData* ICEShakeTrack::GetKey(int index)
{
    int limited=index>0?index:0;
    if(NumKeys-1<limited) limited=NumKeys-1;
    return index==limited?&Keys[index]:0;
}

inline char* ICETrack::GetName()
{
    return Name;
}

inline int ICETrack::GetNumKeys()
{
    return NumKeys;
}

inline float ICETrack::GetStart() { return Start; }
inline float ICETrack::GetLength() { return Length; }
inline void ICETrack::SetStart(float value) { Start=value; }

inline float ICETrack::GetParameter(int n)
{
    if (n<0) return 0.0f;
    if (n>=NumKeys) return 1.0f;
    return Keys[n].fParameter;
}

__forceinline ICEData* ICETrack::GetKey(int n)
{
    const int last=NumKeys-1;
    const int lower=n>0 ? n : 0;
    const int limited=last<lower ? last : lower;
    if(n==limited) return &Keys[n];
    return 0;
}

inline void ICETrack::SetGroup(ICEGroup* group)
{
    Group=group;
}

inline int ICETrack::MemoryImageSize()
{
    return 40+NumKeys*132;
}

inline int ICETrack::GetKeyNumber(ICEData* data)
{
    return static_cast<int>(data-Keys);
}

inline unsigned int ICEGroup::GetHandle()
{
    return Handle;
}

inline int ICEGroup::GetContext()
{
    return Context;
}

inline void ICEGroup::SetHandle(unsigned int handle)
{
    Handle=handle;
}

inline void ICEGroup::SetContext(int context)
{
    Context=context;
}

inline int ICEGroup::GetNumTracks()
{
    return NumTracks;
}

inline void ICEGroup::AddTrack(ICETrack* track)
{
    track->SetGroup(this);
    TrackList.AddTail(track);
    ++NumTracks;
}

inline int ICEShakeTrack::MemoryImageSize()
{
    return 32+NumKeys*24;
}

inline void ICEShakeTrack::SetGroup(ICEShakeGroup* group)
{
    Group=group;
}

inline void ICEShakeGroup::AddTrack(ICEShakeTrack* track)
{
    track->SetGroup(this);
    TrackList.AddTail(track);
    ++NumTracks;
}

inline ICEGroup::ICEGroup()
    : Handle(0), Context(eDCE_NOCONTEXT), NumTracks(0)
{
}

inline ICEShakeGroup::ICEShakeGroup()
    : NumTracks(0)
{
}

inline ICEGroup::~ICEGroup()
{

}

inline ICEShakeGroup::~ICEShakeGroup()
{

}

inline bool ICETrack::IsAllocated()
{
    return Allocated!=0;
}

inline bool ICEShakeTrack::IsAllocated()
{
    return Allocated!=0;
}

inline void ICEGroup::FlushTracks()
{
    NumTracks=0;
    while (!TrackList.IsEmpty())
    {
        ICETrack* track=static_cast<ICETrack*>(TrackList.RemoveHead());
        if (track->IsAllocated()) delete track;
    }
}

inline void ICEShakeGroup::FlushTracks()
{
    NumTracks=0;
    while (!TrackList.IsEmpty())
    {
        ICEShakeTrack* track=static_cast<ICEShakeTrack*>(TrackList.RemoveHead());
        if (track->IsAllocated()) delete track;
    }
}

inline int ICEShakeGroup::GetNumTracks() { return NumTracks; }
inline char* ICEShakeTrack::GetName() { return Name; }

inline ICEShakeTrack* ICEShakeGroup::GetTrack(int n)
{
    bNode* listNode=TrackList.GetNode(n);
    if (listNode==&TrackList.HeadNode) listNode=0;
    return static_cast<ICEShakeTrack*>(listNode);
}
