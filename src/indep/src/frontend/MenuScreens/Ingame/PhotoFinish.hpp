#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../misc/Timer.hpp"
#include "../../../Generated/Events/EShowResults.hpp"
class FEImage;
struct load_info { FEImage* LoadIntoImage;unsigned int LoadingTexture;bool IsLoaded; };
class SillyTextureStreamerManager
{
public:
    SillyTextureStreamerManager(const char*);~SillyTextureStreamerManager();
    void Load(unsigned int,FEImage*);void Unload(unsigned int);void UnloadAll();bool IsLoaded(unsigned int);bool IsBusyLoading();
private:
    static void MakeSpaceInPoolCallbackBridge(int);void MakeSpaceInPoolCallback();
    static void LoadCallbackBridge(unsigned int);void LoadCallback();
    char BundleFileName[256];load_info LoadInfos[4];bool mCurrentlyLoading;
    bool poolSpaceReady_; // R21 provisional spelling, native byte+0x131.
    int mCurrentLoadingIndex;
};
class PhotoFinishScreen : public MenuScreen
{
public:
    PhotoFinishScreen(ScreenConstructorData*);~PhotoFinishScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static MenuScreen* Create(ScreenConstructorData*);static void SetTrapSpeed(float);
private:
    void Setup();static float mSpeedtrapSpeed;
    Timer mIceCamTimer,mSlowdownTimer;FERESULTTYPE fResultType;int mPhotoHash;
    SillyTextureStreamerManager StreamTex;
};

inline void PhotoFinishScreen::SetTrapSpeed(float speed)
{
    mSpeedtrapSpeed = speed;
}

inline void SillyTextureStreamerManager::MakeSpaceInPoolCallbackBridge(int context)
{
    reinterpret_cast<SillyTextureStreamerManager*>(context)->MakeSpaceInPoolCallback();
}

inline void SillyTextureStreamerManager::LoadCallbackBridge(unsigned int context)
{
    reinterpret_cast<SillyTextureStreamerManager*>(context)->LoadCallback();
}
