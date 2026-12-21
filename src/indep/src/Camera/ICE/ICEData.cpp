#include "ICEData.hpp"
#include "../../misc/Timer.hpp"
#include "../../../bware/inc/bware.hpp"


ICETrack* ICEGroup::GetTrack(int n)
{
    bNode* node=TrackList.GetNode(n);
    if (node==&TrackList.HeadNode) node=0;
    return static_cast<ICETrack*>(node);
}


ICETrack* ICEGroup::GetTrack(char* s)
{
    for (bNode* node=TrackList.HeadNode.Next;node!=&TrackList.HeadNode;node=node->Next)
    {
        ICETrack* track=static_cast<ICETrack*>(node);
        if (bStrCmp(s,track->GetName())==0) return track;
    }
    return 0;
}



int ICETrack::GetContext()
{
    return Group ? Group->GetContext() : eDCE_NOCONTEXT;
}


int ICETrack::GetKeyNumber(float parameter)
{
    int n=NumKeys-1;
    while (n>0 && !(Keys[n].fParameter<=parameter)) --n;
    return n;
}


ICEData* ICETrack::GetCameraData(float* p_start,float* p_end,float* p_current)
{
    const float parameter=GetParameter();
    if (!ICETrack::IsParameterInRange(parameter)) return 0;
    const int key=GetKeyNumber(parameter);
    if (p_current) *p_current=parameter;
    if (p_start) *p_start=GetParameter(key);
    if (p_end) *p_end=GetParameter(key+1);
    return GetKey(key);
}

// Original globals FDR4 00990D34/009DA864. Constants are PC8EE430.
bool bMirrorICEData;
static ICEData DefaultICEData={
    0,0,1,1,0,0,0,0,0,0,0, 0,
    0.0f,{1.0f,1.0f},
    {{-4.699999809265137f,0.0f,1.600000023841858f},
     {-4.699999809265137f,0.0f,1.600000023841858f}},
    {{0.0f,0.0f,0.0f},{0.0f,0.0f,0.0f}},
    {0.0f,0.0f},{24.0f,24.0f},{0.5f,0.5f},
    {0.0f,0.0f},{0.0f,0.0f},{0.0f,0.0f},{37,37},{0,0},{100,100}
};


void ICEData::InitData()
{
    *this=DefaultICEData;
    bMirrorICEData=false;
}


bool ICE::DataEqual(ICEData* p1,ICEData* p2)
{
    const unsigned char* a=reinterpret_cast<const unsigned char*>(p1);
    const unsigned char* b=reinterpret_cast<const unsigned char*>(p2);
    for (unsigned int i=0;i<132;++i) if (a[i]!=b[i]) return false;
    return true;
}


bool ICE::KeysShared(ICEData* p1,int n1,ICEData* p2,int n2)
{
    float difference=p1->fTangentLength[n1]-p2->fTangentLength[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    difference=p1->fDutch[n1]-p2->fDutch[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    difference=p1->fLens[n1]-p2->fLens[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    return KeysSharedSpace(p1,n1,p2,n2);
}


bool ICE::KeysSharedSpace(ICEData* p1,int n1,ICEData* p2,int n2)
{
    if (p1->nType!=p2->nType) return false;
    if (p1->nSpaceEye!=p2->nSpaceEye) return false;
    if (p1->nSpaceLook!=p2->nSpaceLook) return false;
    for (int i=0;i<3;++i)
    {
        float difference=p1->vEye[n1][i]-p2->vEye[n2][i];
        if (difference<0.0f) difference=-difference;
        if (difference>0.0010000000474974513f) return false;
        difference=p1->vLook[n1][i]-p2->vLook[n2][i];
        if (difference<0.0f) difference=-difference;
        if (difference>0.0010000000474974513f) return false;
    }
    return true;
}


bool ICE::KeysSharedDOF(ICEData* p1,int n1,ICEData* p2,int n2)
{
    float difference=p1->fDutch[n1]-p2->fDutch[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    difference=p1->fLens[n1]-p2->fLens[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    difference=p1->fFocalDistance[n1]-p2->fFocalDistance[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    if (p1->fAperture[n1]==p2->fAperture[n2]) return true;
    return false;
}


bool ICE::KeysSharedShake(ICEData* p1,int n1,ICEData* p2,int n2)
{
    float difference=p1->fNoiseAmplitude[n1]-p2->fNoiseAmplitude[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    difference=p1->fNoiseFrequency[n1]-p2->fNoiseFrequency[n2];
    if (difference<0.0f) difference=-difference;
    if (difference>0.0010000000474974513f) return false;
    return true;
}


bool ICE::KeysSharedFX(ICEData* p1,int n1,ICEData* p2,int n2)
{
    if (!(p1->fLetterbox[n1]==p2->fLetterbox[n2])) return false;
    return static_cast<bool>(p1->fSimSpeed[n1]==p2->fSimSpeed[n2]);
}


void ICEGroup::FlushAllocatedTracks()
{
    bNode* node=TrackList.HeadNode.Next;
    while (node!=&TrackList.HeadNode)
    {
        bNode* next=node->Next;
        ICETrack* track=static_cast<ICETrack*>(node);
        if (track->IsAllocated())
        {
            node->Remove();
            delete track;
            --NumTracks;
        }
        node=next;
    }
}


void ICEShakeGroup::FlushAllocatedTracks()
{
    bNode* node=TrackList.HeadNode.Next;
    while (node!=&TrackList.HeadNode)
    {
        bNode* next=node->Next;
        ICEShakeTrack* track=static_cast<ICEShakeTrack*>(node);
        if (track->IsAllocated())
        {
            node->Remove();
            delete track;
            --NumTracks;
        }
        node=next;
    }
}

#include "ICEManager.hpp"
#include "ICEMath.hpp"
#include "../../animation/AnimScene.hpp"
namespace ICE { ICEScene* FindAnimScene(); }


#pragma inline_depth(0)
float ICETrack::GetParameter()
{
    switch (GetContext()) {
    case eDCE_NIS: {
        ICEScene* scene=ICE::FindAnimScene();
        if (!scene) return 0.0f;
        const float elapsed=scene->GetTimeElapsed();
        const float numerator=static_cast<float>(static_cast<float>(elapsed)-scene->GetTimeStart());
        const float total=scene->GetTimeTotalLength();
        return static_cast<float>(numerator/(static_cast<float>(total)-scene->GetTimeStart()));
    }
    case eDCE_FMV:
    case eDCE_GENERIC: {
        if (!(Length>0.0f)) return 0.0f;
        const float time=TheICEManager.IsUsingRealTime()!=0.0f
            ? RealTimer.GetSeconds() : WorldTimer.GetSeconds();
        const float f_param=(time-Start)/Length;
        return f_param>1.0f ? 1.0f : f_param;
    }
    case eDCE_REPLAY: {
        if (!(Length>0.0f)) return 0.0f;
        const float f_param=(TheICEManager.GetTimerSeconds()-Start)/Length;
        return f_param>1.0f ? 1.0f : f_param;
    }
    default: return 0.0f;
    }
}
#pragma inline_depth()


void ICEData::GetEye(int i,ICE::Vector3* p)
{
    p->x=vEye[i][0];
    p->y=vEye[i][1];
    p->z=vEye[i][2];
    if (bMirrorICEData) p->y=-p->y;
    if (nSpaceEye==3) TheICEManager.FixAnimElevation(p);
}


void ICEData::GetLook(int i,ICE::Vector3* p)
{
    p->x=vLook[i][0];
    p->y=vLook[i][1];
    p->z=vLook[i][2];
    if (bMirrorICEData) p->y=-p->y;
    if (nSpaceLook==3) TheICEManager.FixAnimElevation(p);
}
