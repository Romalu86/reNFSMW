#pragma once
#include "../SimActivity.h"
#include "../Simulation.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../interfaces/simactivities/IGameState.h"

class ActionQueue;

class QuickGame : public Sim::Activity, public Sim::ITimeManager,
                  private Sim::IStateManager, public IVehicleCache,
                  public IGameState
{
public:
    const char* PcGetVehicleCacheName() const ;
    QuickGame(Sim::Param params);
    virtual ~QuickGame();
    virtual bool InGameBreaker() const;
    virtual bool OnTask(HSIMTASK htask, float dT);
    virtual float OnManageTime(float real_time_delta, float sim_speed);
    virtual Sim::State OnManageState(Sim::State state);
    virtual bool ShouldPauseInput();
    virtual eVehicleCacheResult OnQueryVehicleCache(
        const IVehicle* removethis, const IVehicleCache* whosasking) const;
    virtual void OnRemovedVehicleCache(IVehicle* ivehicle);
    static Sim::IActivity* Construct(Sim::Param params);
    virtual void RaceReset();
private:
    enum eState {
        RACESTATE_LOADING_WORLD=0, RACESTATE_LOADING_PLAYERS=1,
        RACESTATE_LOADING_PLAYER_AUDIO=2, RACESTATE_LOADING_PLAYER_MODELS=3,
        RACESTATE_LOADING_ACTIVITIES=4, RACESTATE_LOADING_UI=5,
        RACESTATE_LOADING_OPPONENT_AUDIO=6, RACESTATE_LOADING_OPPONENT_MODELS=7,
        RACESTATE_LOADING_WAIT_FOR_USER_INPUT=8, RACESTATE_LOADING_NIS=9,
        RACESTATE_READY=10, NUM_RACESTATES=11
    };
    static const char* StateNameTable[];
    HSIMTASK mUpdateTask;
    bool mTestingSplitscreen;
    bool mInGameBreaker;
    UMath::Vector3 mStartLocation;
    UMath::Vector3 mStartDirection;
    eState mState;
    ActionQueue* mActionQ;
    void OnBeginState();
    bool IsStateDone() const;
    bool ArePlayersLoading() const;
    void OnStartTestSplitScreen();
    void OnEndTestSplitScreen();
    void OnUpdate(float dT);
    void CreateCars(const UMath::Vector3& startLoc);
    void CreatePlayers();
    void StartNIS();
    void HandleSkipFEOptions();
    bool SingleStepDebug();
    static const char* GetStateName(eState state);
};

inline bool QuickGame::InGameBreaker() const { return mInGameBreaker; }
