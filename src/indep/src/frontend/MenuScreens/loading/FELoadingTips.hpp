#pragma once
#include <cstddef>
#include "../common/FEMenuScreen.hpp"
#include "FELoadingScreen.hpp"
#include "../../../misc/Timer.hpp"
// Names are original; the PS2 enumerator set does not describe the PC table.
enum eGameTips; enum eGameTipBins; enum eGameTipFlags;
struct GameTipInfo
{
    char* Name; eGameTipBins Bin; eGameTipFlags Type;
    unsigned int controlFlags_; // Temporary PC-only word+0C.
};
// Complete PC60-byte named/registered layout; PC uses one texture hash.
class LoadingTips : public MenuScreen
{
public:
    static void* operator new(std::size_t size, char* msg);
    static void operator delete(void*);
    static void operator delete(void*, char*);
    LoadingTips(ScreenConstructorData*); ~LoadingTips() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void FinishLoadingTexCallback(unsigned int);
    static bool IsDoneShowingLoadingTips();
    // Original named static dependency; PC consumes the loading-type argument.
    static eGameTips WhatTipScreenShouldIUseToday(LoadingScreen::LoadingScreenTypes);
    static void InitLoadingTipsScreen(); static void CloseLoadingTipsScreen();
private:
    void Setup(); void PcShowAcceptPrompt(); void ShowTipInfo(); void StartLoadingTipImage(); GameTipInfo* GetGameTip(eGameTips);
    static bool mDoneShowingLoadingTips; static void* mLoadingTipsScreenPtr;
    unsigned int TipTextureHash; Timer DisplayTime; GameTipInfo* CurrentTip;
    bool acceptPromptShown_,savedControllerSuppression_;
};

inline bool LoadingTips::IsDoneShowingLoadingTips()
{
    return mDoneShowingLoadingTips;
}

// Original header line72. Native complete inline boundary005A4786..005A478C.
// Both size and msg are unused; other original allocation overloads stay pending.
inline void* LoadingTips::operator new(std::size_t size , char* msg )
{
    return mLoadingTipsScreenPtr;
}

// Native deleting destructor ignores its delete flag; CloseLoading*Screen
// owns the separate reserved allocation. Original header delete scopes are empty.
inline void LoadingTips::operator delete(void*) {}
inline void LoadingTips::operator delete(void*,char*) {}
