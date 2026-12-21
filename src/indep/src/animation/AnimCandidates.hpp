#pragma once
#include "../../bware/inc/bMath.hpp"
class TrackPositionMarker;
struct CRaceStartAnimCandidate {
    unsigned int mSceneHash;
    unsigned char mCameraTrack,mFlags,mMinimumNumberOfCars,mMaximumNumberOfCars;
    unsigned char mCarConfig,mPad2,mPad3,mPad4;
};
struct CRaceEndAnimCandidate {
    unsigned int mSceneHash;
    unsigned char mCameraTrack,mFlags,mWinnerCarNumber,mLoserCarNumber;
};
struct COnlineRaceStartAnimCandidate {
    unsigned int mSceneHash;
    unsigned char mCameraTrack,mFlags,mMinimumNumberOfCars,mMaximumNumberOfCars;
    unsigned char mCarConfig,mPad2,mPad3,mPad4;
    signed char mPerCarCameraTracks[8];
};
struct CTrackRaceAnimEnableMask {
    unsigned short mTrackNum,mOnlineRaceStartAnimEnable;
    unsigned int mRaceStartAnimEnable1;
    unsigned short mRaceStartAnimEnable2,mRaceEndAnimEnable;
};
struct CMomentAnim { unsigned int mSceneHash,mMomentType; };
struct CSpecialCarListAnimCandidate { unsigned int mSceneHash,mSpecialCarList; };
// Original serialized candidate directory: both PC operations and PS2 type
// records define these actual arrays and their capacities.
class CAnimCandidateData {
public:
    static const char* GetMomentMarkerName(int markerType);
    int GetSceneMomentMarkerType(unsigned int scene);
    TrackPositionMarker* GetClosestMarker(unsigned int scene,bVector3& position,
                                          int* markerIndex,float* distance,unsigned short angle);
    int GetSpecialCarList(unsigned int scene);
    unsigned int mRaceStartAnimCandidateCount,mRaceEndAnimCandidateCount;
    unsigned int mOnlineRaceStartAnimCandidateCount;
    unsigned int mForwardTrackRaceAnimEnableMaskCount,mReverseTrackRaceAnimEnableMaskCount;
    unsigned int mMomentAnimCount,mSpecialCarListCount;
    CRaceStartAnimCandidate mRaceStartAnimCandidates[8];
    CRaceEndAnimCandidate mRaceEndAnimCandidates[8];
    COnlineRaceStartAnimCandidate mOnlineRaceStartAnimCandidates[8];
    CTrackRaceAnimEnableMask mForwardTrackRaceAnimEnableMasks[120];
    CTrackRaceAnimEnableMask mReverseTrackRaceAnimEnableMasks[120];
    CMomentAnim mMomentAnim[64];
    CSpecialCarListAnimCandidate mSpecialCarListAnim[55];
};
static_assert(sizeof(CAnimCandidateData)==4180,"Native candidate resource layout");
extern CAnimCandidateData* TheAnimCandidateData;
extern unsigned int SpecialCarList1[8],SpecialCarList2[8],SpecialCarList3[8];
extern unsigned int SpecialCarList4[8],SpecialCarList5[8],SpecialCarList6[8];
extern unsigned int SpecialCarList7[8],SpecialCarList8[8],SpecialCarList9[8];
