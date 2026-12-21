#pragma once
#include "../World/WRoadElem.h"
#include "../Debug/Debugable.h"
#include "../../libs/support/utility/USpline.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../bware/inc/bMath.hpp"
#include <cstddef>
#include "../misc/CookieTrail.h"

class WRoadNav; class AIVehicle; class IBody;
struct TrackPathBarrier;
template<class T,int N> class CookieTrail;

class WRoadNetwork : public Debugable
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size)
    { if(memory)gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
    static WRoadNetwork& Get() { return *fgRoadNetwork; }
    static void Init(); static void Shutdown(); static void Restart();
    void ResetRaceSegments(); void ResetShortcuts(); void ResetBarriers();
    void ResolveShortcuts(); void ResolveBarriers();
    void FlagSegmentRaceDirection(int,int); void AddRaceSegments(WRoadNav*);
    bool SegmentCrossesBarrier(WRoadSegment*,TrackPathBarrier*);
    bool WillCrossBarrier(int,int,bool);
    void SetRaceFilterValid(bool);
    bool IsRaceFilterValid() { return fValidRaceFilter; }
    bool IsValid() { return fValid; }
    bool HasValidTrafficRoads();
    const WRoadNode* GetNode(int index) { return &fNodes[index]; }
    const WRoad* GetRoad(int index) { return &fRoads[index]; }
    const WRoadProfile* GetProfile(int index) { return &fProfiles[index]; }
    const WRoadSegment* GetSegment(int index) { return &fSegments[index]; }
    // Complete native inline address calculations in race-route setup.
    WRoad* GetRoadNonConst(int index) { return &fRoads[index]; }
    WRoadSegment* GetSegmentNonConst(int index) { return &fSegments[index]; }
    unsigned int GetNumSegments() { return fNumSegments; }
    unsigned int GetNumRoads() { return fNumRoads; }
    unsigned int GetNumNodes();
    short GetSegRoadInd(int index) { return fSegments[index].fRoadID; }
    void IncSegmentStamp() { ++fSegmentStamp; }
    unsigned long GetSegmentStamp();
    int GetSegmentBetweenNodes(const WRoadNode*,const WRoadNode*);
    void GetSegmentNodes(const WRoadSegment&,const WRoadNode**);
    const WRoadProfile* GetSegmentProfile(const WRoadSegment&,int);
    bool GetSegmentProfiles(const WRoadSegment&,const WRoadProfile**);
    bool GetSegmentTrafficLaneRightSide(const WRoadSegment&,int);
    float GetSegmentProfileOffset(const WRoadSegment&,int,float);
    float GetSegmentProfileWidth(const WRoadSegment&,int,float);
    int GetSegmentTrafficLaneFirstRight(const WRoadSegment&,int);
    int GetSegmentTrafficLaneRightmost(const WRoadSegment&,int);
    int GetSegmentNumTrafficLanesRight(const WRoadSegment&,int);
    int GetSegmentNumTrafficLanesLeft(const WRoadSegment&,int);
    int GetSegmentNumTrafficLanes(const WRoadSegment&);
    int GetSegmentTrafficLaneInd(const WRoadSegment&,int);
    int GetRightMostTrafficEntrance(int,int);
    void GetSegmentForwardVector(int,UMath::Vector3&);
    void GetSegmentForwardVector(const WRoadSegment&,UMath::Vector3&);
    void GetSegmentEndVecs(int,UMath::Vector3&,UMath::Vector3&);
    void GetSegmentEndVecs(const WRoadSegment&,UMath::Vector3&,UMath::Vector3&);
    void GetSegmentEndPoints(int,UMath::Vector3&,UMath::Vector3&);
    void GetSegmentEndPoints(const WRoadSegment&,UMath::Vector3&,UMath::Vector3&);
    void GetSegmentEndPoints(const WRoadSegment&,float,UMath::Vector3&,UMath::Vector3&);
    float GetSegmentLength(int);
    float GetSegmentLength(const WRoadSegment&);
    const WRoadNode* GetSegmentOppNode(int,const WRoadNode*);
    const WRoadNode* GetSegmentOppNode(const WRoadSegment&,const WRoadNode*);
    void BuildSegmentSpline(const WRoadSegment&,USpline&);
    void GetPointOnSegment(int,float,UMath::Vector3&);
    void GetPointOnSegment(const WRoadSegment&,float,UMath::Vector3&);
    void GetPointOnSegment(const UMath::Vector3&,const UMath::Vector3&,const WRoadSegment&,float,UMath::Vector3&);
    void GetPointOnSegmentDist(int,float,UMath::Vector3&);
    void GetPointOnSegmentDist(const WRoadSegment&,float,UMath::Vector3&);
    void GetPointAndVecOnSegment(int,float,UMath::Vector3&,UMath::Vector3&);
    void GetPointAndVecOnSegment(const WRoadSegment&,float,UMath::Vector3&,UMath::Vector3&);
    void GetPointAndVecOnSegment(const UMath::Vector3&,const UMath::Vector3&,const WRoadSegment&,float,UMath::Vector3&,UMath::Vector3&);
    float GetSegmentPointIntersect(int,const UMath::Vector3&,UMath::Vector3&,bool);
    float GetSegmentPointIntersect(const WRoadSegment&,const UMath::Vector3&,UMath::Vector3&,bool);
    float GetLinePointIntersect(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&,bool);
    void GetSegmentCurveStep(int,float,UMath::Vector3&);
    void GetSegmentCurveStep(const WRoadSegment&,float,UMath::Vector3&);
    void GetSegmentCurveStep(const UMath::Vector3&,const UMath::Vector3&,const WRoadSegment&,float,UMath::Vector3&);
    unsigned char GetSegmentShortcutNumber(const WRoadSegment*);
    friend class WRoadNav;
private:
    // These native action bodies consume the existing inline road identities.
    // The historical spelling of this source access relationship is unproved.
    friend class AIActionTraffic;
    friend class AIActionPursuitOffRoad;
    friend class AIActionRace;
    friend struct VehicleNavigationBindings;
    friend struct VehicleFamilyBindings;
    friend struct SpawnManagerBindings;
    friend struct CopManagerBindings;
    friend struct TrafficManagerBindings;
    WRoadNetwork(); ~WRoadNetwork();
    static WRoad* fRoads;
    static WRoadNode* fNodes;
    static WRoadProfile* fProfiles;
    static WRoadSegment* fSegments;
    static WRoadIntersection* fIntersections;
    static unsigned int fNumRoads,fNumNodes,fNumProfiles,fNumSegments,fNumIntersections;
    static WRoadProfile fInvalidProfile;
    static bool fValid,fValidRaceFilter,fValidTrafficRoads;
    static unsigned long fSegmentStamp;
    static WRoadNetwork* fgRoadNetwork;
    static unsigned int nRoadMemoryUsage,nNodeMemoryUsage,nProfileMemoryUsage,nSegmentMemoryUsage,nIntersectionMemoryUsage,nTotalMemoryUsage;
};

struct NavCookie
{
    UMath::Vector2 Left,Right,Forward;
    float Length,Curvature,LeftOffset,RightOffset;
    unsigned int Flags;
    float Padding;
    UMath::Vector3 Centre;
    short SegmentParameter;
    unsigned short SegmentNumber:15,SegmentNodeInd:1;
    void SetSegmentParameter(float t)
    { if(t>0.0f){if(!(t<1.0f))t=1.0f;}else t=0.0f;SegmentParameter=static_cast<short>(static_cast<int>(t*65535.0f)); }
    float GetSegmentParameter() const
    { return static_cast<float>(SegmentParameter)*(1.0f/65535.0f); }
};

// Named PC storage is complete. USpline's historical list allocator/layout,
// including the full embedded modern ABI, remains an explicit dependency gate.
class WRoadNav
{
public:
    enum ENavType { kTypeNone=0,kTypeTraffic=1,kTypeDirection=2,kTypePath=3 };
    enum EPathType { kPathCop=0,kPathNone=1,kPathRacer=2,kPathGPS=3,kPathPlayer=4,kPathChopper=5,kPathRaceRoute=6 };
    enum ELaneType { kLaneRacing=0,kLaneTraffic=1,kLaneDrag=2,kLaneCop=3,kLaneCopReckless=4,kLaneReset=5,kLaneAny=6,kLaneMax=7 };
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size)
    { if(memory)gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
    WRoadNav(); virtual ~WRoadNav();
    void Reset();
    void InitAtPoint(const UMath::Vector3&,const UMath::Vector3&,bool,float);
    void InitFromOtherNav(WRoadNav*,bool);
    void InitAtPath(const UMath::Vector3&,bool);
    void IncNavPosition(float,const UMath::Vector3&,float);
    bool FindClosestOnPath(const UMath::Vector3&,UMath::Vector3*,UMath::Vector3*,unsigned short*,float*) const;
    void InitAtSegment(short,char,float);
    void InitAtSegment(short,const UMath::Vector3&,const UMath::Vector3&,bool);
    float FindClosestOnSpline(const UMath::Vector3&,UMath::Vector3&,float&,float,int);
    void InitLaneOffset(const UMath::Vector3&);
    bool CanTrafficSpawn();
    float GetPathDistanceRemaining();
    void InitAtSegment(short,float,const UMath::Vector3&,const UMath::Vector3&,bool);
    int FindClosestSegmentInd(const UMath::Vector3&,const UMath::Vector3&,float,UMath::Vector3&,float&);
    bool IsValid() const { return fValid; }
    void SetNavType(ENavType type) { fNavType=type; }
    ENavType GetNavType() const { return fNavType; }
    void SetPathType(EPathType type);
    EPathType GetPathType() const { return fPathType; }
    void SetLaneType(ELaneType type) { fLaneType=type; }
    ELaneType GetLaneType() const { return fLaneType; }
    void SetRaceFilter(bool value) { bRaceFilter=value&&WRoadNetwork::Get().IsRaceFilterValid(); }
    bool GetRaceFilter() { return bRaceFilter&&WRoadNetwork::Get().IsRaceFilterValid(); }
    void SetTrafficFilter(bool value) { bTrafficFilter=value; }
    bool GetTrafficFilter() { return bTrafficFilter; }
    void SetCopFilter(bool value) { bCopFilter=value; }
    bool GetCopFilter() { return bCopFilter; }
    void SetDecisionFilter(bool value) { bDecisionFilter=value; }
    bool GetDecisionFilter() { return bDecisionFilter; }
    void SetCookieTrail(bool); void SetCookieTrail(CookieTrail<NavCookie,32>*);
    bool HasCookieTrail() const { return bCookieTrail; }
    void ResetCookieTrail();
    void DetermineVehicleHalfWidth(); void SetVehicle(AIVehicle*);
    AIVehicle* GetVehicle() { return pAIVehicle; }
    float GetVehicleHalfWidth();
    const NavCookie& GetCurrentCookie() { return mCurrentCookie; }
    float GetOutOfBounds() { return mOutOfBounds; }
    const UMath::Vector3& GetApexPosition() const { return fApexPosition; }
    const UMath::Vector3& GetLeftPosition() const { return fLeftPosition; }
    const UMath::Vector3& GetRightPosition() const { return fRightPosition; }
    const UMath::Vector3& GetOccludedPosition() const { return IsOccluded()?fOccludedPosition:fPosition; }
    int IsOccludedByRoad() const { return bCookieTrail?nRoadOcclusion:0; }
    int IsOccludedByAvoidable() const { return bCookieTrail?nAvoidableOcclusion:0; }
    bool IsOccludedFromBehind() const { return IsOccludedByAvoidable()!=0&&bOccludedFromBehind; }
    bool IsOccluded() const { return bCookieTrail&&(nRoadOcclusion!=0||nAvoidableOcclusion!=0); }
    float GetOccludingTrailSpeed() const { return fOccludingTrailSpeed; }
    bool RespectFullBarriers() { return fPathType!=kPathCop&&fPathType!=kPathChopper; }
    bool RespectDriveThroughBarriers()
    { return fPathType==kPathRacer||fPathType==kPathPlayer||fPathType==kPathGPS||fPathType==kPathRaceRoute; }
    UMath::Vector3& GetPosition() { return fPosition; }
    UMath::Vector3& GetForwardVector() { return fForwardVector; }
    float GetCurvature();
    void PullOver();
    bool LaneOffsetOffRoad();
    bool IsOnShortcut();
    bool IsPointInCookieTrail(const UMath::Vector3&,float);
    char HitDeadEnd() const { return fDeadEnd; }
    short GetSegmentInd() const { return fSegmentInd; }
    float GetSegmentTime() const { return fSegTime; }
    void SetSegmentTime(float);
    short GetRoadInd() const { return WRoadNetwork::Get().GetSegRoadInd(fSegmentInd); }
    unsigned int GetRoadSpeechId();
    const WRoadSegment* GetSegment() const { return WRoadNetwork::Get().GetSegment(fSegmentInd); }
    char GetNodeInd() const { return fNodeInd; }
    char GetLaneInd() const { return fLaneInd; }
    void SetLaneInd(char lane) { fToLaneInd=lane;fLaneInd=lane; }
    char GetToLaneInd() const { return fToLaneInd; }
    void SetToLaneInd(char);
    float GetLaneOffset() const { return fLaneOffset; }
    void SetLaneOffset(float offset) { fLaneOffset=offset;fToLaneOffset=offset;fFromLaneOffset=offset; }
    float GetFromLaneOffset() const; void SetFromLaneOffset(float);
    float GetToLaneOffset() const; void SetToLaneOffset(float);
    void DetermineDragLane() { ChangeDragLanes(0); }
    void ChangeDragLanes(int); void ChangeLanes(float,float);
    bool ShiftLane(int direction);
    bool UpdateLaneChange(float);
    bool HasPath() const;
    unsigned short GetPathSegment(int index) { return pPathSegments[index]; }
    unsigned short* GetPathSegments() { return pPathSegments; }
    void SetNumPathSegments(int count) { nPathSegments=count; }
    int GetNumPathSegments() { return nPathSegments; }
    int GetMaxPathSegments() { return 510; }
    void SetPathGoal(unsigned short segment,float parameter)
    { bCrossedPathGoal=false;nPathGoalSegment=segment;fPathGoalParam=parameter; }
    bool IsGoalInCookieTrail() { return IsSegmentInCookieTrail(nPathGoalSegment,true); }
    bool IsSegmentInCookieTrail(int,bool); bool IsSegmentInPath(int);
    bool FindingPath(); void CancelPathFinding();
    void UpdateOccludedPosition(bool occlude_avoidables);
    float CookieTrailCurvature(const UMath::Vector3&,const UMath::Vector3&);
    bool FindPath(const UMath::Vector3*,const UMath::Vector3*,char*);
    bool FindPathNow(const UMath::Vector3*,const UMath::Vector3*,char*);
    unsigned char FirstShortcutInPath(); unsigned char GetShortcutNumber();
    bool MakeShortcutDecision(int,unsigned int*,unsigned int*);
    bool IsOnLegalRoad(); bool OnPath() const;
    bool HasTrafficRoadAccess() const;
    bool IsPathSegment(unsigned short) const;
    void Reverse();
    void SnapToSelectableLane(); float SnapToSelectableLane(float); float SnapToSelectableLane(float,int,char);
    void SetStartEndPos(const WRoadSegment&,float,float);
    void SetStartEndPos(const WRoadSegment& segment,float offset)
    { SetBoundPos(segment,offset,false);SetBoundPos(segment,offset,true); }
    void SetStartEndPos(const UMath::Vector3&,const UMath::Vector3&);
    void SetStartEndControls(const WRoadSegment&);void SetControlPos(const WRoadSegment&,bool);
    void SetBoundPos(const WRoadSegment&,float,bool);
    void RebuildSplines(const WRoadSegment*);void EvaluateSplines(const WRoadSegment*);
private:
    // Narrow declaration recovery for the original A* constructor's observed
    // race-filter store. The historical friend spelling is not established.
    friend class AStarSearch;
    void ClearCookieTrail(); void UpdateCookieTrail(float); void MaybeAllocatePathSegments();
    void ClampCookieCentres(NavCookie*,int);
    bool CookieCutter(NavCookie&,const UMath::Vector3&,float,bool,unsigned int);
    int ClosestCookieAhead(const UMath::Vector3&,NavCookie*);
    int ClosestCookieAhead(const UMath::Vector3&,NavCookie*,int,NavCookie*);
    void PrivateIncNavPosition(float,const UMath::Vector3&);
    int FetchAvoidables(IBody**,int) const;
    void HolePunchAvoidables(NavCookie*,int,float,float);
    bool ChangeDragDecision(int);
    short GetNextOffset(const UMath::Vector3&,float&,char&,bool&);
    short GetNextTraffic(const UMath::Vector3&,float&,char&,bool&);
    bool IsDrivable(int) const;bool IsSelectable(int) const;
    int nCookieIndex;
    CookieTrail<NavCookie,32>* pCookieTrail;
    NavCookie mCurrentCookie;
    float mOutOfBounds;
    bool fValid,bRaceFilter,bTrafficFilter,bCopFilter,bDecisionFilter,bCookieTrail;
    int nRoadOcclusion,nAvoidableOcclusion;
    bool bOccludedFromBehind;
    float fOccludingTrailSpeed;
    bVector2 vCookieTrailBoxMin,vCookieTrailBoxMax;
    ENavType fNavType;
    EPathType fPathType;
    ELaneType fLaneType;
    AIVehicle* pAIVehicle;
    float fVehicleHalfWidth;
    char fNodeInd;
    short fSegmentInd;
    float fSegTime,fCurvature;
    UMath::Vector3 fPosition,fLeftPosition,fRightPosition,fForwardVector;
    UMath::Vector3 fEndPos,fStartPos,fEndControl,fStartControl;
    UMath::Vector3 fLeftEndPos,fLeftStartPos,fLeftEndControl,fLeftStartControl;
    UMath::Vector3 fRightEndPos,fRightStartPos,fRightEndControl,fRightStartControl;
    UMath::Vector3 fApexPosition,fOccludedPosition;
    USpline fRoadSpline,fLeftSpline,fRightSpline;
    char fDeadEnd,fLaneInd,fFromLaneInd,fToLaneInd;
    float fLaneOffset,fFromLaneOffset,fToLaneOffset,fLaneChangeDist,fLaneChangeInc;
    bool bCrossedPathGoal;
    unsigned short nPathGoalSegment;
    float fPathGoalParam;
    int nPathSegments;
    unsigned short* pPathSegments;
};

// Full named original member; the WRoadNav embedded USpline ABI remains open.
class WRoadNavWithCookies : public WRoadNav
{
public:
    WRoadNavWithCookies() { SetCookieTrail(&mCookieTrail); }
    virtual ~WRoadNavWithCookies() { SetCookieTrail(static_cast<CookieTrail<NavCookie,32>*>(0)); }
private:
    CookieTrail<NavCookie,32> mCookieTrail;
};

inline void WRoadNetwork::SetRaceFilterValid(bool valid)
{
    fValidRaceFilter = valid;
}
