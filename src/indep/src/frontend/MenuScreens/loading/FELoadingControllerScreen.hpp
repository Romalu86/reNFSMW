#pragma once
#include "../common/FEMenuScreen.hpp"
#include <cstddef>
struct GameTipInfo;
// Complete PC56-byte layout, matching the original named fields.
class LoadingControllerScreen : public MenuScreen
{
public:
    static void* operator new(std::size_t); static void* operator new(std::size_t,char*,int);
    static void* operator new(std::size_t,char*);
    static void operator delete(void*); static void operator delete(void*,char*);
    LoadingControllerScreen(ScreenConstructorData*); ~LoadingControllerScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void NotifyLoadingFinished(); void ClearLoadedControllerTexture(); void PrepToShowControllerConfig();
    void FinishLoadingControllerTextureCallback(unsigned int);
    void HideControllerConfig(); void ShowControllerConfig(); void SetupControllerConfig();
    static void InitLoadingControllerScreen(); static void CloseLoadingControllerScreen();
    int LoadingFinished; GameTipInfo* GameTipToShow; unsigned int WhichControllerTexture;
private:
    static void* mLoadingControllerScreenPtr;
};

// Native deleting destructor ignores its delete flag; CloseLoading*Screen
// owns the separate reserved allocation. Original header delete scopes are empty.
inline void LoadingControllerScreen::operator delete(void*) {}
inline void LoadingControllerScreen::operator delete(void*,char*) {}
