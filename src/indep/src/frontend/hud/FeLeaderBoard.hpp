#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original raw named data; PC stride 78 and byte flags74/75/76 differ from PS2.
struct LeaderBoardRacerData {
    char mRacerName[16]; float mPercentComplete;
    float mRaceTimeOfSegment[20]; float mRaceTimeOfLastLap;
    int mRacerNum; float mTotalPoints; int mNumLapsCompleted;
    bool mHasHeadset, mIsBusted, mIsKoed;
};
// Original named members; PC layout and operations govern platform differences.
class LeaderBoard : public HudElement, public ILeaderBoard {
    int mNumRacers, mNumLaps, mPlayerIndex;
    bool mSplitTimeQueued;
    LeaderBoardRacerData mTopRacers[4];
    int mNumFramesBeforeTogglingPlayerTimes;
    bool mShowingRacerTimes;
    FEGroup* mDataLeaderboardGroup;
    FEString* mDataRacerText[4];
    FEString* mDataRacerNum[4];
    FEImage* mDataRacerIcon[4];
    FEImage* mDataRacerTextBackings[4];
    bool ShowSplitTime(IPlayer*); bool ShowLapTime(IPlayer*) const;
public:
    LeaderBoard(UTL::COM::Object*, const char*, int);
    virtual ~LeaderBoard();
    void Update(IPlayer*) ;
    static const int mTopRacerCount;
    void SetNumRacers(int) ; void SetNumLaps(int) ; void SetPlayerIndex(int) ;
    void SetRacerName(int,const char*) ; void SetRacerNum(int,int) ;
    void SetRacerTotalPoints(int,float) ;
    void SetRacerNumLapsCompleted(int,int,float,IPlayer*) ;
    void SetRacerPercentComplete(int,float,float,IPlayer*) ;
    void SetRacerHasHeadset(int,bool) ; void SetRacerIsBusted(int,bool) ; void SetRacerIsKoed(int,bool) ;
};

// PC 0059F310 | PS2 SetNumRacers__11LeaderBoardi
inline void LeaderBoard::SetNumRacers(int value)
{ mNumRacers=value; }

// PC 0059F320 | PS2 SetNumLaps__11LeaderBoardi
inline void LeaderBoard::SetNumLaps(int value)
{ mNumLaps=value; }

// PC 0059F330 | PS2 SetPlayerIndex__11LeaderBoardi
inline void LeaderBoard::SetPlayerIndex(int value)
{ mPlayerIndex=value; }

// PC 0059F340 | PS2 SetRacerIsBusted__11LeaderBoardib
inline void LeaderBoard::SetRacerIsBusted(int position, bool value)
{ mTopRacers[position].mIsBusted=value; }

// PC 0059F360 | PS2 SetRacerIsKoed__11LeaderBoardib
inline void LeaderBoard::SetRacerIsKoed(int position, bool value)
{ mTopRacers[position].mIsKoed=value; }

// PC 0059F3B0 | PS2 _$_11LeaderBoard
inline LeaderBoard::~LeaderBoard()
{}
