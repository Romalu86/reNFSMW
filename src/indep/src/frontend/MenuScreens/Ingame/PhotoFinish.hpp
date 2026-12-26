#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../misc/Timer.hpp"
#include "../../../Generated/Events/EShowResults.hpp"
class FEImage;
struct load_info { FEImage* LoadIntoImage;unsigned int LoadingTexture;bool IsLoaded; };
class SillyTextureStreamerManager
{
public:
    SillyTextureStreamerManager(const char* stream_pack);~SillyTextureStreamerManager();
    void Load(unsigned int hash,FEImage* image);void Unload(unsigned int hash);void UnloadAll();bool IsLoaded(unsigned int hash);bool IsBusyLoading();
private:
    static void MakeSpaceInPoolCallbackBridge(int param);void MakeSpaceInPoolCallback();
    static void LoadCallbackBridge(unsigned int param);void LoadCallback();
    char BundleFileName[256];load_info LoadInfos[4];bool mCurrentlyLoading;
    bool poolSpaceReady_;
    int mCurrentLoadingIndex;
};
class PhotoFinishScreen : public MenuScreen
{
public:
    PhotoFinishScreen(ScreenConstructorData* sd);~PhotoFinishScreen() ;
    void NotificationMessage(unsigned int message,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    static MenuScreen* Create(ScreenConstructorData* sd);static void SetTrapSpeed(float mps);
private:
    void Setup();static float mSpeedtrapSpeed;
    Timer mIceCamTimer,mSlowdownTimer;FERESULTTYPE fResultType;int mPhotoHash;
    SillyTextureStreamerManager StreamTex;
};

inline void PhotoFinishScreen::SetTrapSpeed(float mps)
{
    mSpeedtrapSpeed = mps;
}

inline void SillyTextureStreamerManager::MakeSpaceInPoolCallbackBridge(int context)
{
    reinterpret_cast<SillyTextureStreamerManager*>(context)->MakeSpaceInPoolCallback();
}

inline void SillyTextureStreamerManager::LoadCallbackBridge(unsigned int context)
{
    reinterpret_cast<SillyTextureStreamerManager*>(context)->LoadCallback();
}
