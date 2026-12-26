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
    void FlagSegmentRaceDirection(int FirstSegIndex,int SecondSegIndex); void AddRaceSegments(WRoadNav* road_nav);
    bool SegmentCrossesBarrier(WRoadSegment* segment,TrackPathBarrier* barrier);
    bool WillCrossBarrier(int segment_number,int which_node,bool respect_drive_through_barriers);
    void SetRaceFilterValid(bool valid);
    bool IsRaceFilterValid() { return fValidRaceFilter; }
    bool IsValid() { return fValid; }
    bool HasValidTrafficRoads();
    const WRoadNode* GetNode(int index) { return &fNodes[index]; }
    const WRoad* GetRoad(int index) { return &fRoads[index]; }
    const WRoadProfile* GetProfile(int index) { return &fProfiles[index]; }
    const WRoadSegment* GetSegment(int index) { return &fSegments[index]; }

    WRoad* GetRoadNonConst(int index) { return &fRoads[index]; }
    WRoadSegment* GetSegmentNonConst(int index) { return &fSegments[index]; }
    unsigned int GetNumSegments() { return fNumSegments; }
    unsigned int GetNumRoads() { return fNumRoads; }
    unsigned int GetNumNodes();
    short GetSegRoadInd(int index) { return fSegments[index].fRoadID; }
    void IncSegmentStamp() { ++fSegmentStamp; }
    unsigned long GetSegmentStamp();
    int GetSegmentBetweenNodes(const WRoadNode* node1,const WRoadNode* node2);
    void GetSegmentNodes(const WRoadSegment& segment,const WRoadNode** node);
    const WRoadProfile* GetSegmentProfile(const WRoadSegment& segment,int node_index);
    bool GetSegmentProfiles(const WRoadSegment& segment,const WRoadProfile** profile);
    bool GetSegmentTrafficLaneRightSide(const WRoadSegment& segment,int laneInd);
    float GetSegmentProfileOffset(const WRoadSegment& segment,int profile,float timeStep);
    float GetSegmentProfileWidth(const WRoadSegment& segment,int profile,float timeStep);
    int GetSegmentTrafficLaneFirstRight(const WRoadSegment& segment,int nodeInd);
    int GetSegmentTrafficLaneRightmost(const WRoadSegment& segment,int nodeInd);
    int GetSegmentNumTrafficLanesRight(const WRoadSegment& segment,int nodeInd);
    int GetSegmentNumTrafficLanesLeft(const WRoadSegment& segment,int nodeInd);
    int GetSegmentNumTrafficLanes(const WRoadSegment& segment);
    int GetSegmentTrafficLaneInd(const WRoadSegment& segment,int laneCount);
    int GetRightMostTrafficEntrance(int node_number,int onto_segment);
    void GetSegmentForwardVector(int index,UMath::Vector3& vector);
    void GetSegmentForwardVector(const WRoadSegment& segment,UMath::Vector3& vector);
    void GetSegmentEndVecs(int index,UMath::Vector3& start,UMath::Vector3& end);
    void GetSegmentEndVecs(const WRoadSegment& segment,UMath::Vector3& start,UMath::Vector3& end);
    void GetSegmentEndPoints(int index,UMath::Vector3& start,UMath::Vector3& end);
    void GetSegmentEndPoints(const WRoadSegment& segment,UMath::Vector3& start,UMath::Vector3& end);
    void GetSegmentEndPoints(const WRoadSegment& segment,float offset,UMath::Vector3& start,UMath::Vector3& end);
    float GetSegmentLength(int index);
    float GetSegmentLength(const WRoadSegment& segment);
    const WRoadNode* GetSegmentOppNode(int index,const WRoadNode* node);
    const WRoadNode* GetSegmentOppNode(const WRoadSegment& segment,const WRoadNode* node);
    void BuildSegmentSpline(const WRoadSegment& segment,USpline& spline);
    void GetPointOnSegment(int segmentIndex,float fraction,UMath::Vector3& vector);
    void GetPointOnSegment(const WRoadSegment& segment,float u,UMath::Vector3& point);
    void GetPointOnSegment(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float t,UMath::Vector3& point);
    void GetPointOnSegmentDist(int segmentIndex,float distance,UMath::Vector3& vector);
    void GetPointOnSegmentDist(const WRoadSegment& segment,float distance,UMath::Vector3& point);
    void GetPointAndVecOnSegment(int segmentIndex,float fraction,UMath::Vector3& point,UMath::Vector3& direction);
    void GetPointAndVecOnSegment(const WRoadSegment& segment,float d,UMath::Vector3& point,UMath::Vector3& vec);
    void GetPointAndVecOnSegment(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float d,UMath::Vector3& point,UMath::Vector3& vec);
    float GetSegmentPointIntersect(int index,const UMath::Vector3& point,UMath::Vector3& intersection,bool clamp);
    float GetSegmentPointIntersect(const WRoadSegment& segment,const UMath::Vector3& point,UMath::Vector3& intersection,bool clamp);
    float GetLinePointIntersect(const UMath::Vector3& start,const UMath::Vector3& end,const UMath::Vector3& pt,UMath::Vector3& intersect,bool checkBound);
    void GetSegmentCurveStep(int index,float u,UMath::Vector3& point);
    void GetSegmentCurveStep(const WRoadSegment& segment,float u,UMath::Vector3& point);
    void GetSegmentCurveStep(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float u,UMath::Vector3& point);
    unsigned char GetSegmentShortcutNumber(const WRoadSegment* segment);
    friend class WRoadNav;
private:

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
    void InitAtPoint(const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane,float dirWeight);
    void InitFromOtherNav(WRoadNav* other_nav,bool flip_direction);
    void InitAtPath(const UMath::Vector3& position,bool forceCenterLane);
    void IncNavPosition(float dist,const UMath::Vector3& to,float max_lookahead);
    bool FindClosestOnPath(const UMath::Vector3& position,UMath::Vector3* found_position,UMath::Vector3* found_direction,unsigned short* found_segment,float* found_interval) const;
    void InitAtSegment(short segInd,char laneInd,float timeStep);
    void InitAtSegment(short segInd,const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane);
    float FindClosestOnSpline(const UMath::Vector3& point,UMath::Vector3& intersectPoint,float& timeStep,float incStep,int segInd);
    void InitLaneOffset(const UMath::Vector3& vehicle_pos);
    bool CanTrafficSpawn();
    float GetPathDistanceRemaining();
    void InitAtSegment(short segInd,float timeStep,const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane);
    int FindClosestSegmentInd(const UMath::Vector3& point,const UMath::Vector3& dir,float dirWeight,UMath::Vector3& closestPoint,float& timeValue);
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
    void SetCookieTrail(bool b); void SetCookieTrail(CookieTrail<NavCookie,32>* cookies);
    bool HasCookieTrail() const { return bCookieTrail; }
    void ResetCookieTrail();
    void DetermineVehicleHalfWidth(); void SetVehicle(AIVehicle* ai_vehicle);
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
    bool IsPointInCookieTrail(const UMath::Vector3& position_3d,float margin);
    char HitDeadEnd() const { return fDeadEnd; }
    short GetSegmentInd() const { return fSegmentInd; }
    float GetSegmentTime() const { return fSegTime; }
    void SetSegmentTime(float t);
    short GetRoadInd() const { return WRoadNetwork::Get().GetSegRoadInd(fSegmentInd); }
    unsigned int GetRoadSpeechId();
    const WRoadSegment* GetSegment() const { return WRoadNetwork::Get().GetSegment(fSegmentInd); }
    char GetNodeInd() const { return fNodeInd; }
    char GetLaneInd() const { return fLaneInd; }
    void SetLaneInd(char ind) { fToLaneInd=ind;fLaneInd=ind; }
    char GetToLaneInd() const { return fToLaneInd; }
    void SetToLaneInd(char ind);
    float GetLaneOffset() const { return fLaneOffset; }
    void SetLaneOffset(float offset) { fLaneOffset=offset;fToLaneOffset=offset;fFromLaneOffset=offset; }
    float GetFromLaneOffset() const; void SetFromLaneOffset(float offset);
    float GetToLaneOffset() const; void SetToLaneOffset(float offset);
    void DetermineDragLane() { ChangeDragLanes(0); }
    void ChangeDragLanes(int left_right); void ChangeLanes(float newLaneInd,float dist);
    bool ShiftLane(int direction);
    bool UpdateLaneChange(float distance);
    bool HasPath() const;
    unsigned short GetPathSegment(int index) { return pPathSegments[index]; }
    unsigned short* GetPathSegments() { return pPathSegments; }
    void SetNumPathSegments(int count) { nPathSegments=count; }
    int GetNumPathSegments() { return nPathSegments; }
    int GetMaxPathSegments() { return 510; }
    void SetPathGoal(unsigned short segment_number,float parameter)
    { bCrossedPathGoal=false;nPathGoalSegment=segment_number;fPathGoalParam=parameter; }
    bool IsGoalInCookieTrail() { return IsSegmentInCookieTrail(nPathGoalSegment,true); }
    bool IsSegmentInCookieTrail(int segment_number,bool use_whole_path); bool IsSegmentInPath(int segment_number);
    bool FindingPath(); void CancelPathFinding();
    void UpdateOccludedPosition(bool occlude_avoidables);
    float CookieTrailCurvature(const UMath::Vector3& car_position,const UMath::Vector3& car_velocity);
    bool FindPath(const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,char* shortcut_allowed);
    bool FindPathNow(const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,char* shortcut_allowed);
    unsigned char FirstShortcutInPath(); unsigned char GetShortcutNumber();
    bool MakeShortcutDecision(int shortcut_number,unsigned int* cached,unsigned int* allowed);
    bool IsOnLegalRoad(); bool OnPath() const;
    bool HasTrafficRoadAccess() const;
    bool IsPathSegment(unsigned short path_segment) const;
    void Reverse();
    void SnapToSelectableLane(); float SnapToSelectableLane(float input_offset); float SnapToSelectableLane(float input_offset,int segment_no,char node_index);
    void SetStartEndPos(const WRoadSegment& segment,float startOffset,float endOffset);
    void SetStartEndPos(const WRoadSegment& segment,float offset)
    { SetBoundPos(segment,offset,false);SetBoundPos(segment,offset,true); }
    void SetStartEndPos(const UMath::Vector3& startPosition,const UMath::Vector3& endPosition);
    void SetStartEndControls(const WRoadSegment& segment);void SetControlPos(const WRoadSegment& segment,bool startControl);
    void SetBoundPos(const WRoadSegment& segment,float offset,bool start);
    void RebuildSplines(const WRoadSegment* segment);void EvaluateSplines(const WRoadSegment* segment);
private:

    friend class AStarSearch;
    void ClearCookieTrail(); void UpdateCookieTrail(float cookie_gap); void MaybeAllocatePathSegments();
    void ClampCookieCentres(NavCookie* cookies,int num_cookies);
    bool CookieCutter(NavCookie& cookie,const UMath::Vector3& centre,float projection,bool pass_left,unsigned int cut_flags);
    int ClosestCookieAhead(const UMath::Vector3& position,NavCookie* interpolated_cookie);
    int ClosestCookieAhead(const UMath::Vector3& position,NavCookie* cookies,int num_cookies,NavCookie* interpolated_cookie);
    void PrivateIncNavPosition(float dist,const UMath::Vector3& to);
    int FetchAvoidables(IBody** avoidables,int listsize) const;
    void HolePunchAvoidables(NavCookie* cookies,int num_cookies,float current_offset,float delta_offset);
    bool ChangeDragDecision(int left_right);
    short GetNextOffset(const UMath::Vector3& to,float& nextLaneOffset,char& nodeInd,bool& useOldStartPos);
    short GetNextTraffic(const UMath::Vector3& toVec,float& nextLaneOffset,char& nodeInd,bool& useOldStartPos);
    bool IsDrivable(int lane_type) const;bool IsSelectable(int lane_type) const;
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
