#pragma once
#include <cstddef>
#include "../common/FEMenuScreen.hpp"
#include "FELoadingScreen.hpp"
#include "../../../misc/Timer.hpp"

enum eGameTips; enum eGameTipBins; enum eGameTipFlags;
struct GameTipInfo
{
    char* Name; eGameTipBins Bin; eGameTipFlags Type;
    unsigned int controlFlags_;
};

class LoadingTips : public MenuScreen
{
public:
    static void* operator new(std::size_t size, char* msg);
    static void operator delete(void* memory);
    static void operator delete(void* memory, char* allocationName);
    LoadingTips(ScreenConstructorData* sd); ~LoadingTips() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void FinishLoadingTexCallback(unsigned int p);
    static bool IsDoneShowingLoadingTips();

    static eGameTips WhatTipScreenShouldIUseToday(LoadingScreen::LoadingScreenTypes loading_type);
    static void InitLoadingTipsScreen(); static void CloseLoadingTipsScreen();
private:
    void Setup(); void PcShowAcceptPrompt(); void ShowTipInfo(); void StartLoadingTipImage(); GameTipInfo* GetGameTip(eGameTips tip);
    static bool mDoneShowingLoadingTips; static void* mLoadingTipsScreenPtr;
    unsigned int TipTextureHash; Timer DisplayTime; GameTipInfo* CurrentTip;
    bool acceptPromptShown_,savedControllerSuppression_;
};

inline bool LoadingTips::IsDoneShowingLoadingTips()
{
    return mDoneShowingLoadingTips;
}

inline void* LoadingTips::operator new(std::size_t size , char* msg )
{
    return mLoadingTipsScreenPtr;
}

inline void LoadingTips::operator delete(void* memory) {}
inline void LoadingTips::operator delete(void* memory,char* allocationName) {}
