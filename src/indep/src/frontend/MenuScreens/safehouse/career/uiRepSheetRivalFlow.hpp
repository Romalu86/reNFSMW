#pragma once
// Complete native8-byte own layout: leading virtual pointer and mStage+4.
class uiRepSheetRivalFlow
{
public:
    uiRepSheetRivalFlow(); virtual ~uiRepSheetRivalFlow();
    static void Init(); static void Destroy(); static uiRepSheetRivalFlow* Get();
    void StartFlow(int); void Next(); int GetStage();
private:
    friend class FEAnyMovieScreen;
    friend class uiRepSheetRivalBio;
    friend class uiSafehouseRegionUnlock;
    int mStage; static uiRepSheetRivalFlow* mInstance;
};

inline uiRepSheetRivalFlow::~uiRepSheetRivalFlow()
{

}


inline int uiRepSheetRivalFlow::GetStage() { return mStage; }

inline void uiRepSheetRivalFlow::StartFlow(int start_stage)
{
    mStage=start_stage-1;Next();
}
