#pragma once
class ResourceFile;
enum eGarageType { GARAGETYPE_NONE=0, GARAGETYPE_MAIN_FE=1, GARAGETYPE_CAREER_SAFEHOUSE=2, GARAGETYPE_CUSTOMIZATION_SHOP=3, GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM=4, GARAGETYPE_CAR_LOT=5 };

class FEManager
{
public:
    static void InitInput();
    static void Init();
    static void Destroy();
    static FEManager* Get();
    void SetFirstScreen(const char* screen, int argument);
    void RequestBootFlow();
    void SetGarageType(eGarageType pGarageType);
    eGarageType GetGarageType();
    eGarageType GetPreviousGarageType();
    const char* GetGarageNameFromType();
    const char* GetGaragePrefixFromType(eGarageType pGarageType);
    ResourceFile* GetGarageBackground();
    void SetGarageBackground(ResourceFile* pcBackground);
    void StartFE();
    void StopFE();
    void Render();
    void Update();
    void UpdateJoyInput();
    void SetEATraxDelay(int eATraxDelay);
    int GetEATraxDelay();
    void SetEATraxFirstButton(bool onOff);
    void SetEATraxSecondButton();
    static bool IsOkayToRequestPauseSimulation(int playerIndex, bool useControllerErrors, bool allowWhileAutoSaving);
    static void RequestPauseSimulation(const char* reason);
    static bool ShouldPauseSimulation(bool useControllerErrors);
    static void RequestUnPauseSimulation(const char* reason);
    static bool IsPaused();
    static int GetNumPauseRequests();
    static const char* GetPauseReason(int playerIndex);
    void WantControllerError(int port);
    void ClearControllerError(int port);
    bool WaitingForControllerError();
    void SuppressControllerError(bool b);
    void AllowControllerError(bool b);
    bool IsAllowingControllerError();
    void ExitOnlineGameplayBasedOnConnection();
    bool IsFirstBoot();
private:
    friend class cFEng;
    friend class LoadingTips;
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

inline eGarageType FEManager::GetPreviousGarageType()
{
    return mPreviousGarageType;
}

inline ResourceFile* FEManager::GetGarageBackground()
{
    return mGarageBackground;
}

inline void FEManager::SetGarageBackground(ResourceFile* pcBackground)
{
    mGarageBackground = pcBackground;
}

inline void FEManager::SetFirstScreen(const char* screen,int argument)
{
    mFirstScreen=screen;
    mFirstScreenArg=argument;
    firstScreenControlMask_=0;
}

inline bool FEManager::IsFirstBoot() { return mFirstBoot; }

inline bool FEManager::WaitingForControllerError()
{
    for (int port = 0; port < 8; ++port)
        if (bWantControllerError[port]) return true;
    return false;
}
