#pragma once
#include "FEList.h"
#include "FEEvent.h"
#include <cstddef>

class FEKeyTrack;
class FEVector2;
class FEVector3;
class FEQuaternion;
class FEColor;
template<class T, int N> class ObjectPool;

enum FEKeyTrack_Indices
{
    FETrack_Color = 0, FETrack_Pivot = 1, FETrack_Position = 2,
    FETrack_Rotation = 3, FETrack_Size = 4, FETrack_UpperLeft = 5,
    FETrack_LowerRight = 6, FETrack_FrameNumber = 7, FETrack_Color1 = 7,
    FETrack_Color2 = 8, FETrack_Color3 = 9, FETrack_Color4 = 10,
    Num_BaseFETracks = 11
};

class FEScript : public FEMinNode
{
    static ObjectPool<FEScript, 32> NodePool;
public:
    int Length;
    int CurTime;
    unsigned int Flags;
    FEScript* pChainTo;
    unsigned int TrackCount;
    FEKeyTrack* pTracks;
    FEEventList Events;
    char* pName;
    unsigned int ID;

    FEScript() { Init(); }
    FEScript(FEScript& script, bool bReference);
    virtual ~FEScript();
    void Init();
    void operator=(FEScript& script);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size, const char* file, int line);
    static void operator delete(void* pointer);
    static void operator delete(void* pointer, const char* file, int line);
    unsigned int ComputeSize();
    const char* GetName() const { return pName; }
    void SetName(const char* name);
    void SetTrackCount(int count);
    void SetPlayAction(unsigned char ActionType);
    void SetLength(int NewLength);
    void GenerateBaseKeyFrom(FEScript* pSrcScript, int iSrcTime);
    FEKeyTrack* FindTrack(FEKeyTrack_Indices TrackIndex) const;
    bool SetKeyTrackValueAt(int time, unsigned int track, FEVector2& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, FEVector3& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, FEQuaternion& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, FEColor& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, int& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, float& value);
    bool SetKeyTrackValueAt(int time, unsigned int track, bool& value);
    void SetBaseTrackValueAt(int time, unsigned int track, FEVector3& value);
    void ScaleScript(int NewLength);
    FEScript* GetNext() const { return static_cast<FEScript*>(FEMinNode::GetNext()); }
    FEScript* GetPrev() const;
};
