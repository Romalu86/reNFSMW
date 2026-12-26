#pragma once

class uiRepSheetRivalFlow
{
public:
    uiRepSheetRivalFlow(); virtual ~uiRepSheetRivalFlow();
    static void Init(); static void Destroy(); static uiRepSheetRivalFlow* Get();
    void StartFlow(int start_stage); void Next(); int GetStage();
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
