#include "../../Identifiers/EngineLimits.hpp"
#include "../../Identifiers/Events.hpp"
#include "../SimActivity.h"
#include "../SimTypes.h"
#include "../Simulation.h"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Lua/LuaRuntime.h"
#include "../../Lua/LuaPostOffice.h"
#include "../../Lua/LuaBindery.h"
#include "../../Lua/LuaAttributes.h"
#include "../../Generated/Messages/MNotifySimTick.h"

class GameplayActivity : public Sim::Activity
{
public:
    GameplayActivity(Sim::Param params);
    virtual ~GameplayActivity();
    static Sim::IActivity* Construct(Sim::Param params);
    virtual bool OnTask(HSIMTASK task,float dT);
private:
    static const int kLuaMemPoolSize;
    static const int kMessageBufferSize;
    HSIMTASK mUpdateTask;
};

GameplayActivity::GameplayActivity(Sim::Param params )
    : Sim::Activity(0)
{
    mUpdateTask=AddTask(UCrc32("GameplayActivity"),1.0f,0.0f,Sim::TASK_FRAME_FIXED);
    GManager::Get().ApplyPendingWorldReload();
    GRaceStatus::Init();
    LuaRuntime::Init(GAMEPLAY_LUA_POOL_BYTES);
    LuaPostOffice::Init();
    LuaBindery::Init();
    LuaAttributes::Init();
    LuaBindery::Get().BindToGameCode(LuaRuntime::Get().GetState());
    LuaAttributes::Get().BindAccessors(LuaRuntime::Get().GetState());
    LuaRuntime::Get().TakeResetSnapshot();
    GManager::Get().BeginGameplay();
}

Sim::IActivity* GameplayActivity::Construct(Sim::Param params)
{
    return new GameplayActivity(params);
}

Sim::IActivity::Prototype _GameplayActivity(UCrc32("GameplayActivity"),&GameplayActivity::Construct);

GameplayActivity::~GameplayActivity()
{
    GManager::Get().EndGameplay();
    LuaAttributes::Shutdown();
    LuaBindery::Shutdown();
    LuaPostOffice::Shutdown();
    LuaRuntime::Shutdown();
    GRaceStatus::Shutdown();
    RemoveTask(mUpdateTask);
}

#pragma optimize("s", on)
#pragma auto_inline(off)
bool GameplayActivity::OnTask(HSIMTASK task,float dT)
{
    if(task!=mUpdateTask) return false;
    float simTimeStep=Sim::GetTimeStep();
    float simTime=Sim::GetTime();
    MNotifySimTick(simTime,simTimeStep).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    GManager::Get().Update(dT);
    return true;
}
#pragma auto_inline(on)
#pragma optimize("", on)
