#pragma once
#include "../common/FEMenuScreen.hpp"
#include <cstddef>
struct GameTipInfo;

class LoadingControllerScreen : public MenuScreen
{
public:
    static void* operator new(std::size_t size); static void* operator new(std::size_t size,char* allocationName,int sourceLine);
    static void* operator new(std::size_t size,char* allocationName);
    static void operator delete(void* memory); static void operator delete(void* memory,char* allocationName);
    LoadingControllerScreen(ScreenConstructorData* sd); ~LoadingControllerScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int p1,unsigned int p2) ;
    void NotifyLoadingFinished(); void ClearLoadedControllerTexture(); void PrepToShowControllerConfig();
    void FinishLoadingControllerTextureCallback(unsigned int p);
    void HideControllerConfig(); void ShowControllerConfig(); void SetupControllerConfig();
    static void InitLoadingControllerScreen(); static void CloseLoadingControllerScreen();
    int LoadingFinished; GameTipInfo* GameTipToShow; unsigned int WhichControllerTexture;
private:
    static void* mLoadingControllerScreenPtr;
};

inline void LoadingControllerScreen::operator delete(void* memory) {}
inline void LoadingControllerScreen::operator delete(void* memory,char* allocationName) {}
