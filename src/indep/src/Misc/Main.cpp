#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/EngineLimits.hpp"
#include "ResourceLoader.hpp"
#pragma bss_seg(".bss$111")
int g_discErrorOccured;
#pragma bss_seg(MW_ZERO_SECTION)
#include "../frontend/FEManager.hpp"
#include "../frontend/RaceStarter.hpp"
#include "../Input/IOModule.h"
#include "../world/TrackStreamer.hpp"
#include "../eaxsound/EAXSound.hpp"
#include "Timer.hpp"
#include "GameFlow.hpp"
#include "Joylog.hpp"
#include "../Sim/Simulation.h"
#include "../camera/CameraAI.hpp"
#include "../camera/Camera.hpp"
#include "../World/WorldConn.h"
#include "../eaxsound/SoundConn.h"
#include "../Render/RenderConn.h"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../libs/support/utility/FastMem.h"
#include "bFile.hpp"
#include "BuildRegion.hpp"
#include "DemoDisc.hpp"
#include "Hermes.h"
#include "../frontend/FEPackageManager.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../ecstasy/EmitterSystem.h"
#include "../Main/Scheduler.h"
#include "../Main/EventSequencer.h"
#include "../Gameplay/GManager.h"
#include "../Gameplay/GRaceDatabase.h"
#include "../Gameplay/GInfractionManager.h"
#include "../physics/SmokeableInfo.hpp"
#include "../physics/PhysicsInfo.hpp"
#include "../world/DebugVehicleSelection.h"
#include "../world/DebugWorld.h"
#include "../world/OnlineManager.hpp"
#include "../World/WWorld.h"
#include "../Camera/ICE/ICEManager.hpp"
#include "../../bware/inc/bList.hpp"
#include "../online/NetworkCore.hpp"
#include "../online/BuddyCore.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include <cstdlib>
#include <process.h>
#include <cstdint>
#include <cstring>
#include "../interfaces/simables/IVehicle.h"
#include "../../libs/support/utility/UMath.h"

#pragma bss_seg(push, ".bss$A14")
FastMem gFastMem;
#pragma bss_seg(pop)

void eDisplayFrame();
void EnableInterrupts();

#pragma bss_seg(push, ".bss$A15")
int RenderTimingStart, RenderTimingEnd;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A16")
int FrameTimingStartTime;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A17")
int FrameTimingEndTime;
#pragma bss_seg(pop)
extern float HackTime;

#pragma bss_seg(push, ".bss$777")
int pc_skipped_display_frames;
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$776")
int TweakerPauseCamera;
#pragma bss_seg(pop)

void SeedRandomNumber()
{
    int seed;
    if (Joylog::ReplayActive())
        seed=static_cast<int>(Joylog::GetData(32,JOYLOG_CHANNEL_RANDOM));
    else {
        seed=static_cast<int>(bGetTicker()+STARTUP_RANDOM_SEED_BIAS);
        Joylog::Capture(seed,32,JOYLOG_CHANNEL_RANDOM);
    }
    bSetRandomSeed(static_cast<unsigned int>(seed),&bDefaultSeed);
}

static float Main_AnimateFrame(float real_dT)
{
    static float camera_dt=0.0f;
    static unsigned int last_sim_tick_animated=0;
    static unsigned int last_render_frame_animated=0;
    if (real_dT<=0.0f) {
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) {
            CameraAI::Update(0.01f);
            Camera::UpdateAll(0.01f);
        }
        return 0.0f;
    }
    float game_dT=0.0f;
    if (!TweakerPauseCamera)
        camera_dt=static_cast<float>(static_cast<float>(camera_dt)+real_dT);
    if (Sim::Exists() && Sim::GetState()==Sim::STATE_ACTIVE
        && last_sim_tick_animated!=Sim::GetTick()
        && last_render_frame_animated!=eFrameCounter) {
        game_dT=Sim::GetFrameTimeElapsed();
        if (game_dT<=0.0f) return 0.0f;
        last_sim_tick_animated=Sim::GetTick();
        last_render_frame_animated=eFrameCounter;
        WorldConn::UpdateServices(game_dT);
        SoundConn::UpdateServices(game_dT);
        RenderConn::UpdateServices(game_dT);
    }
    CameraAI::Update(camera_dt);
    Camera::UpdateAll(camera_dt);
    camera_dt=0.0f;
    return game_dT;
}

void Main_DisplayFrame()
{
    static float timeStep=0.01666f;
    if (pc_skipped_display_frames>0) {
        --pc_skipped_display_frames;
        return;
    }
    FrameTimingStartTime=FrameTimingEndTime;
    FrameTimingEndTime=static_cast<int>(bGetTicker());
    RenderTimingStart=static_cast<int>(bGetTicker());
    eDisplayFrame();
    RenderTimingEnd=static_cast<int>(bGetTicker());
    HackTime=static_cast<float>(static_cast<long double>(timeStep)+HackTime);
    EnableInterrupts();
}

void PcRequestDisplayFrameSkip(int frames)
{
    const int request = static_cast<const volatile int&>(frames);
    const int prior = pc_skipped_display_frames;
    pc_skipped_display_frames = request;
    if (request <= prior) pc_skipped_display_frames = prior;
}

void THREAD_yield(int ticks);

void PcServiceMiniMainPlatform()
{
}

unsigned int gPcMiniMainLastTicker;
unsigned int gPcMiniMainCounter;

void MiniMainLoop()
{
    THREAD_yield(8);
    Sim::PcPauseInputForLoading();
    const float elapsed=bGetTickerDifference(gPcMiniMainLastTicker);
    const unsigned int ticker=bGetTicker();
    gPcMiniMainLastTicker=ticker;
    const float timestep=static_cast<float>(static_cast<float>(elapsed)*0.001f);
    PrepareRealTimestep(timestep);
    ServiceResourceLoading();
    PcServiceMiniMainPlatform();
    IOModule::GetIOModule().Update();
    FEManager::Get()->Update();
    TheTrackStreamer.ServiceGameState();
    TheTrackStreamer.ServiceNonGameState();
    EAXSound* sound=g_pEAXSound;
    if (sound)
        sound->Update(RealTimeElapsed);
    eDisplayFrame();
    AdvanceRealTime();
    --gPcMiniMainCounter;
}

void FastMemEmergencyInitialization(unsigned int& bytes, const char*& name,
                                    unsigned int& expansionsize, unsigned int& trackingsize)
{
    bytes = FAST_MEMORY_EMERGENCY_BYTES;
    name = "gFastMem";
    expansionsize = 8192u;
    trackingsize = 512u;
}

extern void (*UFoundation_AssertMessage)(const char*);
void InitPlatform(int argc, char** argv);
void FirstBreakpoint();
void InitConfig();
void InitJoylog();
void InitQueuedFiles();
void emEventManagerInit();
void eMathInit();
void eInitEngine();
void InitDisplaySystem();
void InitializeSoundDriver();
void LoadGlobalAChunks();
void LoadGlobalChunks();
void UnloadFrontEndVault();
void InitCarRender();
void InitStandardModels();
void InitCarLoader();
void InitVehicleDamage();
void InitStomper();
void InitAnimCtrls();
void InitSpaceNodes();
int PcFileOpenFailureResult(int status);

unsigned int gPcGameInitializationTicker;
unsigned int gPcGameInitializationCount;

void Main_MyAssert(const char* format , ...)
{
}

#pragma inline_depth(0)
void InitializeEverything(int argc, char** argv)
{
    UFoundation_AssertMessage = reinterpret_cast<void (*)(const char*)>(&Main_MyAssert);
    bReserveMemoryPool(7);
    bReserveMemoryPool(8);
    bMemoryCreatePersistentPool(B_MEMORY_PERSISTENT_POOL_SIZE);
    bInitTicker(60000.0f);
    gPcGameInitializationTicker = bGetTicker();
    bInitSharedStringPool(B_SHARED_STRING_POOL_SIZE);
    InitPlatform(argc, argv);
    FirstBreakpoint();
    bMathTimingTest();
    GetBuildRegion();
    PcInstallDefaultDisculator();
    TheDemoDiscManager.Init(argc, argv);
    bPListInit(B_PLIST_INITIAL_SIZE);
    InitConfig();
    InitJoylog();
    SeedRandomNumber();
    InitQueuedFiles();
    emEventManagerInit();
    eMathInit();
    eInitEngine();
    InitDisplaySystem();
    EmitterSystem::Init();
    InitResourceLoader();
    InitializeSoundDriver();
    FEPackageManager::Init();
    LoadGlobalAChunks();
    FEManager::Init();
    LoadGlobalChunks();
    InitFrontendDatabase();
    TheOnlineManager.Initialize(argc, argv);
    IOModule::GetIOModule().Initialize();
    FEManager::InitInput();
    IOModule::GetIOModule().EnableUpdating(true);
    EventManager::Init();
    Hermes::System::Init();
    Scheduler::Init(0.01666666753590106964111328125f);
    WWorld::Init();
    EventSequencer::Init(0.0f);
    UnloadFrontEndVault();
    GManager::Init("GLOBAL\\GAMEPLAY.BIN");
    GRaceDatabase::Init();
    GManager::Get().InitializeRaceStreaming();
    GInfractionManager::Init();
    SmokeableSpawner::Init();
    InitCarRender();
    InitStandardModels();
    InitCarLoader();
    InitVehicleDamage();
    DebugVehicleSelection::Init();
    DebugWorld::Init();
    InitStomper();
    Physics::Info::Init();
    InitAnimCtrls();
    InitSpaceNodes();
    TheICEManager.Init();
    PcFileOpenFailureResult(0);
    ++gPcGameInitializationCount;
}
#pragma inline_depth()

int ExitTheGameFlag = 0;
int frames_elapsed = 0;
int loop_ticker = 0;
#pragma bss_seg(push, ".bss$W93")
bool Tweak_FullSpeedMode;
#pragma bss_seg(pop)
bool twkDumpProfileMarks = false;
static int last_frame_count = 0;

extern int SkipFE;
bool PcIsProcessCountOverLimit(const char* processName, int limit);
void MainLoopBreakpoint();
void ServicePlatform();
void ServicePreculler();
void emProcessAllEvents();
void World_Service();
void PcHandleTrackLoadingBar();
void TickOverTimeOfday();
void VerifyJoylogChecksum();
void MaybePrintUnusedTextures();
void MaybeDoMemoryProfile();

void ResetGraphicsFrameCounters();
void ReleaseDeferredGraphicsResources();
void ResetGraphicsFrameState();
int FinishGraphicsFrame();
void ShutdownGraphicsAndFileQueues();

void MainLoop(int hardware_ms_fix)
{
    bGetTicker();
    MainLoopBreakpoint();
    const float hardware_ms = static_cast<float>(hardware_ms_fix)*0.0000152587890625f;
    PrepareRealTimestep(static_cast<float>(hardware_ms*0.001f));
    SYNCTASK_run();
    IOModule::GetIOModule().Update();
    if (NetworkCore::Instance().IsInitialized()
        || FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        if (TheOnlineManager.IsOnlineRace() && TheOnlineManager.GetState()==OLS_RACING)
            TheOnlineManager.StartSimFrame();
        BuddyCore::instance()->UpdatePC();
    }
    const float scheduler_time_elapsed = Scheduler::Get().Run(Tweak_FullSpeedMode);
    if (TheOnlineManager.IsOnlineRace() && TheOnlineManager.GetState()==OLS_RACING)
        TheOnlineManager.EndSimFrame();
    Attrib::Database::Get()->CollectGarbage();
    PrepareWorldTimestep(Main_AnimateFrame(scheduler_time_elapsed));
    ResetGraphicsFrameCounters();
    last_frame_count = FrameCounter;
    ServiceJoylog();
    TheGameFlowManager.Service();
    emProcessAllEvents();
    if (Sim::Exists())
        World_Service();
    ServicePlatform();
    ServicePreculler();
    FEManager::Get()->Update();
    EventManager::RunEvents();
    if (g_pEAXSound)
        g_pEAXSound->Update(RealTimeElapsed);
    ServiceResourceLoading();
    ReleaseDeferredGraphicsResources();
    ResetGraphicsFrameState();
    RenderConn::UpdateLoading();
    TheTrackStreamer.ServiceNonGameState();
    PcHandleTrackLoadingBar();
    if (!TheOnlineManager.IsOnlineRace())
        TickOverTimeOfday();
    if (!Tweak_FullSpeedMode)
        Main_DisplayFrame();
    Sim::StartProfile();
    VerifyJoylogChecksum();
    AdvanceWorldTime();
    MaybePrintUnusedTextures();
    MaybeDoMemoryProfile();
    AdvanceRealTime();
    FinishGraphicsFrame();
}

int main(int argc, char** argv)
{
    if (PcIsProcessCountOverLimit("speed.exe", 1)) {
        ::_exit(0);
    }
    InitializeEverything(argc, argv);
    if (SkipFE)
        RaceStarter::StartSkipFERace();
    else
        TheGameFlowManager.LoadFrontend();
    frames_elapsed = 1;
    loop_ticker = static_cast<int>(bGetTicker());
    Scheduler::Get().Synchronize(RealTimer);
    while (!ExitTheGameFlag)
    {
        const unsigned int current_tick = bGetTicker();
        long double milliseconds = bGetTickerDifference(
            static_cast<unsigned int>(loop_ticker), current_tick);
        if (current_tick != static_cast<unsigned int>(loop_ticker) && milliseconds <= 0.0L)
        {
            loop_ticker = static_cast<int>(current_tick);
            continue;
        }
        if (milliseconds <= 0.25f)
            continue;
        loop_ticker = static_cast<int>(current_tick);
        if (milliseconds > 32000.0f)
            milliseconds = 32000.0f;
        const std::int64_t milliseconds_fix = static_cast<std::int64_t>(milliseconds*65536.0f);
        MainLoop(static_cast<std::int32_t>(milliseconds_fix));
        if (twkDumpProfileMarks)
            twkDumpProfileMarks = false;
    }
    ShutdownGraphicsAndFileQueues();
    Hermes::System::Shutdown();
    ::_exit(0);
}

void VerifyJoylogChecksum()
{
    if (Joylog::IsCapturing())
        Joylog::AddData(static_cast<int>(bDefaultSeed), 32, JOYLOG_CHANNEL_RANDOM);
    else
    {
        if (!Joylog::IsReplaying())
            return;
        bDefaultSeed = static_cast<unsigned int>(Joylog::GetData(32, JOYLOG_CHANNEL_RANDOM));
    }
    unsigned short world_checksum = 0;
    for (IVehicle** iter = IVehicle::GetList(VEHICLE_ALL).begin();
         iter != IVehicle::GetList(VEHICLE_ALL).end(); ++iter)
    {
        IVehicle* vehicle = *iter;
        const UMath::Vector3& position = vehicle->GetPosition();
        unsigned short positionX, positionY, positionZ;
        std::memcpy(&positionX, &position.x, sizeof(positionX));
        std::memcpy(&positionY, &position.y, sizeof(positionY));
        std::memcpy(&positionZ, &position.z, sizeof(positionZ));
        world_checksum = static_cast<unsigned short>(
            world_checksum + static_cast<unsigned short>(positionZ+positionY+positionX));
    }
    const unsigned short menu_checksum = static_cast<unsigned short>(FEngGetActiveScreensChecksum());
    unsigned short random_seed_checksum = static_cast<unsigned short>(bDefaultSeed);
    if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
        random_seed_checksum = 0;
    const unsigned short real_loop_counter_checksum = static_cast<unsigned short>(RealLoopCounter);
    int checksum_error = 0;
    if (Joylog::IsReplaying())
    {
        if (world_checksum != static_cast<unsigned short>(Joylog::GetData(16, JOYLOG_CHANNEL_CHECKSUM)))
            checksum_error = 1;
        if (menu_checksum != Joylog::GetData(16, JOYLOG_CHANNEL_CHECKSUM))
            ++checksum_error;
        if (random_seed_checksum != Joylog::GetData(16, JOYLOG_CHANNEL_CHECKSUM))
            ++checksum_error;
        if (real_loop_counter_checksum != Joylog::GetData(16, JOYLOG_CHANNEL_CHECKSUM))
            ++checksum_error;
        if (checksum_error)
        {
            bBreak();
            Joylog::StopReplaying();
        }
    }
    else if (Joylog::IsCapturing())
    {
        Joylog::AddData(world_checksum, 16, JOYLOG_CHANNEL_CHECKSUM);
        Joylog::AddData(menu_checksum, 16, JOYLOG_CHANNEL_CHECKSUM);
        Joylog::AddData(random_seed_checksum, 16, JOYLOG_CHANNEL_CHECKSUM);
        Joylog::AddData(real_loop_counter_checksum, 16, JOYLOG_CHANNEL_CHECKSUM);
    }
}
