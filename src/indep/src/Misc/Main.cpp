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

// Original global name/type: PS2 FDR20 record 012D9B5C. PC zero-filled storage
// 00925B30 is default-constructed by 00886BF0 and destroyed by 0088E620.
// Definition placement beside FastMemEmergencyInitialization is provisional.
#pragma bss_seg(push, ".bss$A14")
FastMem gFastMem;
#pragma bss_seg(pop)

void eDisplayFrame();
void EnableInterrupts();
// Original PS2 names/types; PC zero-filled timing storage at 00925828..00925837.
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
// R24_CONT_RENDER_T0033: PC-only signed frame counter; original name/owner unknown.
#pragma bss_seg(push, ".bss$777")
int pc_skipped_display_frames;
#pragma bss_seg(pop)

// Original global at012DDB10; native zero-filled storage0092584C.
#pragma bss_seg(push, ".bss$776")
int TweakerPauseCamera;
#pragma bss_seg(pop)

// PC00661430. Joylog preserves the native 32-bit seed on channel10.
void SeedRandomNumber()
{
    int seed;
    if (Joylog::ReplayActive())
        seed=static_cast<int>(Joylog::GetData(32,JOYLOG_CHANNEL_RANDOM));
    else {
        seed=static_cast<int>(bGetTicker()+0x12345678u);
        Joylog::Capture(seed,32,JOYLOG_CHANNEL_RANDOM);
    }
    bSetRandomSeed(static_cast<unsigned int>(seed),&bDefaultSeed);
}

// PC0064A680; original file-static source scope and named static locals.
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

// PC0064A7C0. Original own static timeStep maps to008F8508.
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
// Complete PC0064CFE0..0064CFE1 returns without effects; original identity is unconfirmed.
void PcServiceMiniMainPlatform()
{
}
// Existing descriptive names; native zero-filled DWORDs at 0092601C and 00926018.
unsigned int gPcMiniMainLastTicker;
unsigned int gPcMiniMainCounter;

// Complete PC00663C90..00663D2C. Native intermediate milliseconds round tofloat
// before the ticker refresh; seconds round again before PrepareRealTimestep.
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

// Native defaults used directly by FastMem::Init. The PC allocation sizes
// differ from the PS2 build; the parameter names and owner are debug-proven.
void FastMemEmergencyInitialization(unsigned int& bytes, const char*& name,
                                    unsigned int& expansionsize, unsigned int& trackingsize)
{
    bytes = 0x21F400u;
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

// Native PC storage009257FC/00925C38 is written only by this startup boundary.
// The original identifiers and definition positions have not been recovered.
unsigned int gPcGameInitializationTicker;
unsigned int gPcGameInitializationCount;

// PC0064A650 is the exact RET callback installed by InitializeEverything.
// The original Main_MyAssert declaration is variadic; the PC callback uses
// only the first parameter. The binding, not the empty native body, is provisional.
void Main_MyAssert(const char* format , ...)
{
}

// PC00665FC0..00666195. Original name and owner are independently confirmed
// by the PS2 startup call sequence. PcInstallDefaultDisculator is the existing
// complete operation also emitted inline at00666020..00666061 here.
#pragma inline_depth(0)
void InitializeEverything(int argc, char** argv)
{
    UFoundation_AssertMessage = reinterpret_cast<void (*)(const char*)>(&Main_MyAssert);
    bReserveMemoryPool(7);
    bReserveMemoryPool(8);
    bMemoryCreatePersistentPool(0x1000);
    bInitTicker(60000.0f);
    gPcGameInitializationTicker = bGetTicker();
    bInitSharedStringPool(0x8000);
    InitPlatform(argc, argv);
    FirstBreakpoint();
    bMathTimingTest();
    GetBuildRegion();
    PcInstallDefaultDisculator();
    TheDemoDiscManager.Init(argc, argv);
    bPListInit(0x1800);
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

// Original names independently bound through the PS2 main stores and symbol

int ExitTheGameFlag = 0;       // PC009257EC; original012D9C7C.
int frames_elapsed = 0;        // PC009257B4; original01360388.
int loop_ticker = 0;           // PC00925680; original01360394.
#pragma bss_seg(push, ".bss$W93")
bool Tweak_FullSpeedMode; // PC00925854; original012DE380.
#pragma bss_seg(pop)
bool twkDumpProfileMarks = false; // PC00925855; original012DE38C.
static int last_frame_count = 0;  // PC009257F0; original012D9C88.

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
// Real PC-only boundaries. GraphicsFrame.cpp restores the four per-frame
// operations; shutdown remains an explicit native dependency. Their original
// names and source owner are provisional.
void ResetGraphicsFrameCounters();       //006C6E90
void ReleaseDeferredGraphicsResources(); //006DDC50
void ResetGraphicsFrameState();          //006C7330
int FinishGraphicsFrame();              //006DF8E0
void ShutdownGraphicsAndFileQueues();    //006DFA80

// PC00663D30..00663EF7. Complete native frame order, including both online
// brackets and all platform/render calls. FEDatabase is the actual0091CF90
// pointer; the historically separate gFEDatabase reference is not involved.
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

// PC00666590..00666697 and its cold cleanup00666550..00666583. The strict
// native0.25-ms gate, timer-wrap path, 32000-ms cap, low32-bit fixed conversion
// and _exit() termination are retained. No game-loop sleep is introduced.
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

// PC00661490..006616E7. The three position contributions are the low words
// of the native float representations, not numeric float-to-integer casts.
// Each existing Joylog GetData/AddData keeps its own exhaustion/enable checks.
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
