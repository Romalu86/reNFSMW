#pragma once
class ResourceFile;
enum eGarageType { GARAGETYPE_NONE=0, GARAGETYPE_MAIN_FE=1, GARAGETYPE_CAREER_SAFEHOUSE=2, GARAGETYPE_CUSTOMIZATION_SHOP=3, GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM=4, GARAGETYPE_CAR_LOT=5 };
// Native storage0x30 is complete. R20 firstScreenControlMask_ at+0x14 has
// a temporary spelling, recorded separately from original PS2 member names.
class FEManager
{
public:
    static void InitInput();
    static void Init();
    static void Destroy();
    static FEManager* Get();
    void SetFirstScreen(const char*, int);
    void RequestBootFlow();
    void SetGarageType(eGarageType);
    eGarageType GetGarageType();
    eGarageType GetPreviousGarageType();
    const char* GetGarageNameFromType();
    const char* GetGaragePrefixFromType(eGarageType);
    ResourceFile* GetGarageBackground();
    void SetGarageBackground(ResourceFile*);
    void StartFE();
    void StopFE();
    void Render();
    void Update();
    void UpdateJoyInput();
    void SetEATraxDelay(int);
    int GetEATraxDelay();
    void SetEATraxFirstButton(bool);
    void SetEATraxSecondButton();
    static bool IsOkayToRequestPauseSimulation(int, bool, bool);
    static void RequestPauseSimulation(const char*);
    static bool ShouldPauseSimulation(bool);
    static void RequestUnPauseSimulation(const char*);
    static bool IsPaused();
    static int GetNumPauseRequests();
    static const char* GetPauseReason(int);
    void WantControllerError(int);
    void ClearControllerError(int);
    bool WaitingForControllerError();
    void SuppressControllerError(bool);
    void AllowControllerError(bool);
    bool IsAllowingControllerError();
    void ExitOnlineGameplayBasedOnConnection();
    bool IsFirstBoot();
private:
    friend class LoadingTips; // Native prompt preserves the exact saved suppression byte.
    FEManager();
    ~FEManager();
    friend class UIOnlineGameSessionSearch;
    friend class UIOnlineMainMenu;
    friend class MemoryCard;
    static FEManager* mInstance;
    static int mPauseRequest;
    static const char* mPauseReason[8];
    bool bSuppressControllerError, bAllowControllerError, bWantControllerError[8];
    const char* mFirstScreen;
    int mFirstScreenArg;
    unsigned int firstScreenControlMask_;
    eGarageType mGarageType, mPreviousGarageType;
    ResourceFile* mGarageBackground;
    bool mFirstBoot;
    int mEATraxDelay;
    bool mEATraxFirstButton;
};

inline void FEManager::SetEATraxFirstButton(bool onOff)
{
    mEATraxFirstButton=onOff;
}

inline void FEManager::ClearControllerError(int port)
{
    if(port==-1) return;
    if(port==4) for(int i=0;i<8;++i) bWantControllerError[i]=false;
    else bWantControllerError[port]=false;
}

inline void FEManager::SuppressControllerError(bool b)
{
    bSuppressControllerError=b;
}

inline void FEManager::AllowControllerError(bool b)
{
    bAllowControllerError=b;
}

inline bool FEManager::IsAllowingControllerError()
{
    return bAllowControllerError;
}

inline bool FEManager::IsPaused()
{
    return mPauseRequest>0;
}

// Original FEManager.hpp own scope, line40; PC 006BF735..006BF738.
inline eGarageType FEManager::GetPreviousGarageType()
{
    return mPreviousGarageType;
}


// Complete R26 native inline operations in GameFlow garage loading.
inline ResourceFile* FEManager::GetGarageBackground()
{
    return mGarageBackground;
}

inline void FEManager::SetGarageBackground(ResourceFile* pcBackground)
{
    mGarageBackground = pcBackground;
}

// Original header35; native BootFlowManager stores all three PC screen words.
inline void FEManager::SetFirstScreen(const char* screen,int argument)
{
    mFirstScreen=screen;
    mFirstScreenArg=argument;
    firstScreenControlMask_=0;
}

// Original header79; native LoadingScreen reads the first-boot byte at+24.
inline bool FEManager::IsFirstBoot() { return mFirstBoot; }

inline bool FEManager::WaitingForControllerError()
{
    for (int port = 0; port < 8; ++port)
        if (bWantControllerError[port]) return true;
    return false;
}
