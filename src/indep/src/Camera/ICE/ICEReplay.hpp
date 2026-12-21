#pragma once
#include "ICEData.hpp"
#include "ICEAnchor.hpp"
#include "../../../bware/inc/bware.hpp"
struct ICEReplayCategory
{
    char* pCategoryName; unsigned int nCategoryHash;
    char* pSceneName; unsigned int nSceneHash;
    float (*ScoreFunction)(ICEAnchor*); bool (*MirrorFunction)(ICEAnchor*);
    ICEReplayCategory(char*,char*,float (*)(ICEAnchor*),bool (*)(ICEAnchor*));
    float GetScore(ICEAnchor*); bool GetMirror(ICEAnchor*);
};
namespace ICEReplay
{
    extern int nRecentlyUsedIndex;
    extern ICETrack* RecentlyUsedTracks[3];
    bool WasRecentlyUsed(ICETrack*); void ClearRecentlyUsed();
    void ReplayReset(); void AddRecentlyUsed(ICETrack*);
    bool CameraCutIsGood(ICEData*,float,ICEAnchor*);
    ICETrack* ChooseGoodCamera(ICEAnchor*,ICEGroup*,int);
}
namespace ICE
{
    extern ICEReplayCategory ReplayCategoryTable[6];
    int GetReplayCategoryNumElements(); unsigned int GetReplayCategoryHash(int);
    char* GetReplayCategoryName(unsigned int);
    ICEReplayCategory* GetReplayCategory(unsigned int);
}


inline ICEReplayCategory::ICEReplayCategory(char* category,char* scene,float (*score)(ICEAnchor*),bool (*mirror)(ICEAnchor*))
{
    pCategoryName=category; pSceneName=scene;
    ScoreFunction=score; MirrorFunction=mirror;
    nSceneHash=bStringHash(scene); nCategoryHash=bStringHash(category);
}


inline float ICEReplayCategory::GetScore(ICEAnchor* anchor)
{
    return ScoreFunction ? ScoreFunction(anchor) : 0.0f;
}


inline bool ICEReplayCategory::GetMirror(ICEAnchor* anchor)
{
    return MirrorFunction ? MirrorFunction(anchor) : false;
}


inline bool ICEReplay::WasRecentlyUsed(ICETrack* track)
{
    for (int i=0;i<3;++i) if (track==RecentlyUsedTracks[i]) return true;
    return false;
}


inline void ICEReplay::ClearRecentlyUsed()
{
    nRecentlyUsedIndex=0;
    for (int i=0;i<3;++i) RecentlyUsedTracks[i]=0;
}


inline void ICEReplay::AddRecentlyUsed(ICETrack* track)
{
    RecentlyUsedTracks[nRecentlyUsedIndex]=track;
    if (++nRecentlyUsedIndex>=3) nRecentlyUsedIndex=0;
}
