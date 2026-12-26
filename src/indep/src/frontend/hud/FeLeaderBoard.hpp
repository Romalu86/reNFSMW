#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

struct LeaderBoardRacerData {
    char mRacerName[16]; float mPercentComplete;
    float mRaceTimeOfSegment[20]; float mRaceTimeOfLastLap;
    int mRacerNum; float mTotalPoints; int mNumLapsCompleted;
    bool mHasHeadset, mIsBusted, mIsKoed;
};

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
    bool ShowSplitTime(IPlayer* player); bool ShowLapTime(IPlayer* player) const;
public:
    LeaderBoard(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~LeaderBoard();
    void Update(IPlayer* player) ;
    static const int mTopRacerCount;
    void SetNumRacers(int numRacers) ; void SetNumLaps(int numLaps) ; void SetPlayerIndex(int index) ;
    void SetRacerName(int position,const char* name) ; void SetRacerNum(int pos,int num) ;
    void SetRacerTotalPoints(int pos,float points) ;
    void SetRacerNumLapsCompleted(int position,int numLaps,float timeValue,IPlayer* player) ;
    void SetRacerPercentComplete(int position,float percent,float timeValue,IPlayer* player) ;
    void SetRacerHasHeadset(int pos,bool racerHasHeadset) ; void SetRacerIsBusted(int pos,bool busted) ; void SetRacerIsKoed(int pos,bool koed) ;
};

inline void LeaderBoard::SetNumRacers(int numRacers)
{ mNumRacers=numRacers; }

inline void LeaderBoard::SetNumLaps(int numLaps)
{ mNumLaps=numLaps; }

inline void LeaderBoard::SetPlayerIndex(int index)
{ mPlayerIndex=index; }

inline void LeaderBoard::SetRacerIsBusted(int position, bool busted)
{ mTopRacers[position].mIsBusted=busted; }

inline void LeaderBoard::SetRacerIsKoed(int position, bool koed)
{ mTopRacers[position].mIsKoed=koed; }

inline LeaderBoard::~LeaderBoard()
{}
