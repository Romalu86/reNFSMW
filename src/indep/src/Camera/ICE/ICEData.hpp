#pragma once
#include "../../../bware/inc/bList.hpp"
namespace ICE { struct Vector3; }
class ICEGroup; class ICEShakeGroup;
enum ICEContext { eDCE_NIS=0,eDCE_FMV=1,eDCE_REPLAY=2,eDCE_GENERIC=3,eDCE_NUM_CONTEXTS=4,eDCE_NOCONTEXT=4 };
// Original raw declaration and PC serialized strides:132,6640,24,2912.
// vEye/vLook are two arrays of three floats, not three arrays of two.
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
    void GetEye(int,ICE::Vector3*); void GetLook(int,ICE::Vector3*);
};
class ICETrack : public bTNode<ICETrack>
{
public:
    ICETrack(ICEGroup*,char*); ICETrack(ICEGroup*,char*,ICEData*,int,float); 
    bool IsAllocated(); char* GetName(); void SetName(char*);
    int GetNumKeys(); void SetNumKeys(int);
    ICEData* GetKey(int); ICEData* GetKey(float);
    void SetData(ICEData*,int,float); int MemoryImageSize();
    float GetParameter(); float GetParameter(int);
    void SetGroup(ICEGroup*); ICEGroup* GetGroup();
    void SetStart(float); void SetLength(float); float GetStart(); float GetLength();
    int GetKeyNumber(ICEData*); int GetKeyNumber(float);
    void PlatEndianSwap(); int GetContext();
    ICEData* GetCameraData(float*,float*,float*);
    // Keep the parameter comparison with the same rounding as the scene lookup.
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
    void GetName(char*,bool); unsigned int GetHandle(); int GetContext();
    void SetHandle(unsigned int); void SetContext(int); int GetNumTracks();
    ICETrack* GetTrack(int); ICETrack* GetTrack(char*);
    void AddTrack(ICETrack*); void FlushTrack(ICETrack*); void FlushTracks(); void FlushAllocatedTracks();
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
    ICEShakeTrack(ICEShakeGroup*,char*); ICEShakeTrack(ICEShakeGroup*,char*,ICEShakeData*,int); 
    bool IsAllocated(); char* GetName(); void SetName(char*);
    int GetNumKeys(); void SetNumKeys(int); ICEShakeData* GetKey(int);
    void SetData(ICEShakeData*,int); int MemoryImageSize();
    void SetGroup(ICEShakeGroup*); ICEShakeGroup* GetGroup(); int GetKeyNumber(ICEShakeData*); void PlatEndianSwap();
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
    ICEShakeGroup(); ~ICEShakeGroup(); int GetNumTracks(); ICEShakeTrack* GetTrack(int);
    void AddTrack(ICEShakeTrack*); void FlushTracks(); void FlushAllocatedTracks();
    bTList<ICEShakeTrack>* GetTrackList();
private:
    int NumTracks;
    bTList<ICEShakeTrack> TrackList;
};
namespace ICE
{
    bool DataEqual(ICEData*,ICEData*);
    bool KeysShared(ICEData*,int,ICEData*,int);
    bool KeysSharedSpace(ICEData*,int,ICEData*,int);
    bool KeysSharedDOF(ICEData*,int,ICEData*,int);
    bool KeysSharedShake(ICEData*,int,ICEData*,int);
    bool KeysSharedFX(ICEData*,int,ICEData*,int);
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
    bNode* node=TrackList.GetNode(n);
    if (node==&TrackList.HeadNode) node=0;
    return static_cast<ICEShakeTrack*>(node);
}
