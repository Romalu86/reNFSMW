#pragma once

enum GameFlowState
{
    GAMEFLOW_STATE_NONE,
    GAMEFLOW_STATE_LOADING_FRONTEND,
    GAMEFLOW_STATE_UNLOADING_FRONTEND,
    GAMEFLOW_STATE_IN_FRONTEND,
    GAMEFLOW_STATE_LOADING_REGION,
    GAMEFLOW_STATE_LOADING_TRACK,
    GAMEFLOW_STATE_RACING,
    GAMEFLOW_STATE_UNLOADING_TRACK,
    GAMEFLOW_STATE_UNLOADING_REGION,
    GAMEFLOW_STATE_EXIT_DEMO_DISC
};

class GameFlowManager
{
    void (*pSingleFunction)(int);
    int SingleFunctionParam;
    const char* pSingleFunctionName;
    void (*pLoopingFunction)();
    const char* pLoopingFunctionName;
    bool WaitingForCallback;
    const char* pCallbackName;
    int CallbackPhase;
    GameFlowState CurrentGameFlowState;
public:
    GameFlowManager();
    ~GameFlowManager();
    void SetSingleFunction(void (*function)(int),const char* name,int parameter);
    // Original GameFlow.hpp overload; PC inlines it in UnloadFrontend.
    void SetSingleFunction(void (*function)(),const char* name)
    {
        SetSingleFunction(reinterpret_cast<void (*)(int)>(function),name,0);
    }
    void SetWaitingForCallback(const char* name,int phase);
    void ClearWaitingForCallback();
    void Service();
    void SetState(GameFlowState state);
    GameFlowState GetState();
    bool IsInFrontend();
    bool IsInGame() { return CurrentGameFlowState == GAMEFLOW_STATE_RACING; }
    bool IsLoading();
    bool IsPaused();
    void LoadFrontend();
    void UnloadFrontend();
    void LoadTrack();
    void UnloadTrack();
    void SwitchTrack();
    void ReloadTrack();
    // Native006672D0, actual member call from EReloadGame; provisional name.
    void PcReloadTrackForEvent();
    void CheckForDemoDiscTimeout();
};

extern GameFlowManager TheGameFlowManager;
void GetBuildVersionName(char* name);
void CodeOverlayLoadingFrontend(void (*callback)(int),int parameter);
void BeginGameFlowUnloadingFrontEnd();
void EnableBarrierSceneryGroup(const char* name,bool flip);

static_assert(sizeof(GameFlowManager)==36,"PC GameFlowManager: state at0x20");


inline GameFlowState GameFlowManager::GetState() { return CurrentGameFlowState; }


inline bool GameFlowManager::IsInFrontend() { return CurrentGameFlowState==GAMEFLOW_STATE_IN_FRONTEND; }

// Original GameFlow.cpp free-function declaration; implementation remains pending.
void RedoTopologyAndSceneryGroups();

// Native0050DE50..0050DE66; original method declaration is in this header.
inline bool GameFlowManager::IsLoading()
{
    return CurrentGameFlowState==GAMEFLOW_STATE_LOADING_REGION
        || CurrentGameFlowState==GAMEFLOW_STATE_LOADING_TRACK;
}
