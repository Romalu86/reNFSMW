#include "../movieplayer/MoviePlayer.hpp"
#include "../../world/TrackStreamer.hpp"
#include "../../misc/Timer.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/allocator/1.5.0/include/allocator/iallocator.h"
#include "../../../libs/rcmp/4.00.11/include/rcmp/rcmp.h"
#include "../../../libs/rcmp/4.00.11/include/rcmp/av/avplayer.h"
#include "../../../libs/realgraph/6.09.01/include/common/realgraph/shape.h"

// Original source-local allocator; PC virtual destructor is after four methods.
class ShapeMemoryAllocator : public EA::Allocator::IAllocator
{
public:
    ShapeMemoryAllocator(); ~ShapeMemoryAllocator() ;
    void* Alloc(unsigned int,const EA::TagValuePair&) ;
    void* Alloc(unsigned int);
    void Free(void*,unsigned int) ;
    int AddRef() ; int Release() ;
private: int mRefcount;
};
#pragma bss_seg(push, ".bss$729")
ShapeMemoryAllocator gShapeMemoryAllocator;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$728")
TextureInfo MovieTextureInfo;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$727")
MoviePlayer* gMoviePlayer;
#pragma bss_seg(pop)
void* RCMPDecodeBuffer;
void* RCMP_PlayerAllocAlign(const char*,int,int,int,int);
void RCMP_PlayerFree(void*);
void eWaitUntilRenderingDone();
unsigned int RCMP_GetMaxFramesOutStanding();
void SYNCTASK_run(); void THREAD_yield(int);
struct MoveVolumeInfo { const char* MovieBaseName; int Volume; };


MoveVolumeInfo MovieVolumeArray[38] = {
    {"MOVIES\\attract_movie", 90},
    {"MOVIES\\drag_tutorial", 85},
    {"MOVIES\\ealogo", 80},
    {"MOVIES\\intro_movie", 75},
    {"MOVIES\\sprint_tutorial", 85},
    {"MOVIES\\tollbooth_tutorial", 85},
    {"MOVIES\\bounty_tutorial", 85},
    {"MOVIES\\pursuit_tutorial", 85},
    {"MOVIES\\speedtrap_tutorial", 85},
    {"MOVIES\\psa", 75},
    {"MOVIES\\blacklist_01", 65},
    {"MOVIES\\blacklist_02", 65},
    {"MOVIES\\blacklist_03", 65},
    {"MOVIES\\blacklist_04", 65},
    {"MOVIES\\blacklist_05", 65},
    {"MOVIES\\blacklist_06", 65},
    {"MOVIES\\blacklist_07", 65},
    {"MOVIES\\blacklist_08", 65},
    {"MOVIES\\blacklist_09", 65},
    {"MOVIES\\blacklist_10", 65},
    {"MOVIES\\blacklist_11", 65},
    {"MOVIES\\blacklist_12", 65},
    {"MOVIES\\blacklist_13", 65},
    {"MOVIES\\blacklist_14", 65},
    {"MOVIES\\blacklist_15", 65},
    {"MOVIES\\storyfmv_bla134", 127},
    {"MOVIES\\storyfmv_bus12", 127},
    {"MOVIES\\storyfmv_cro06_coh06a", 127},
    {"MOVIES\\storyfmv_dda01", 127},
    {"MOVIES\\storyfmv_epi138", 127},
    {"MOVIES\\storyfmv_her136", 127},
    {"MOVIES\\storyfmv_pin11", 127},
    {"MOVIES\\storyfmv_pol17_mot21", 127},
    {"MOVIES\\storyfmv_rap30", 127},
    {"MOVIES\\storyfmv_raz08", 127},
    {"MOVIES\\storyfmv_roc02", 127},
    {"MOVIES\\storyfmv_saf25", 127},
    {"MOVIES\\storyfmv_rac01", 127},
};

ShapeMemoryAllocator::ShapeMemoryAllocator() : mRefcount(1) {}

ShapeMemoryAllocator::~ShapeMemoryAllocator()
{

}

void* ShapeMemoryAllocator::Alloc(unsigned int size, const EA::TagValuePair& flags)
{
    unsigned int params = 0x40;
    int offset = 0;
    for (const EA::TagValuePair* flag = &flags; flag; flag = flag->mNext)
    {
        switch (flag->mTag)
        {
        case 2: params |= (static_cast<unsigned int>(flag->mValue.mInt) & 0x1FFC) << 6; break;
        case 3: offset = flag->mValue.mInt; params |= (static_cast<unsigned int>(offset) & 0x1FFC) << 17; break;
        case 4: params &= ~0x40u; break;
        }
    }
    if (!TheTrackStreamer.HasMemoryPool()) return bMalloc(size, params);
    return TheTrackStreamer.AllocateUserMemory(size, "shape_mem", offset);
}

void* ShapeMemoryAllocator::Alloc(unsigned int size)
{
    if (!TheTrackStreamer.HasMemoryPool()) return bMalloc(size, 0);
    return TheTrackStreamer.AllocateUserMemory(size, "Unnamed shape mem", 0);
}

void ShapeMemoryAllocator::Free(void* memory, unsigned int size )
{
    if (!TheTrackStreamer.HasMemoryPool() || (memory && !TheTrackStreamer.IsUserMemory(memory))) bFree(memory);
    else TheTrackStreamer.FreeUserMemory(memory);
}

int ShapeMemoryAllocator::AddRef()
{
    return ++mRefcount;
}

int ShapeMemoryAllocator::Release()
{
    if (--mRefcount > 0) return mRefcount;
    delete this;
    return 0;
}

void* RCMP_PlayerAllocAlign(const char* name, int size, int alignment, int headerSize, int type )
{
    if (!name || !*name) name = "RCMP_Mem";
    size += headerSize;
    if (TheTrackStreamer.HasMemoryPool()) return TheTrackStreamer.AllocateUserMemory(size, name, headerSize);
    if (!alignment) alignment = 0x80;
    unsigned int params = (((static_cast<unsigned int>(headerSize) & 0x1FFC) << 11) | (static_cast<unsigned int>(alignment) & 0x1FFC) | 1) << 6;
    return bMalloc(size, params);
}

void RCMP_PlayerFree(void* memory)
{
    if (TheTrackStreamer.HasMemoryPool())
    {
        if (!memory) return;
        if (TheTrackStreamer.IsUserMemory(memory)) { TheTrackStreamer.FreeUserMemory(memory); return; }
    }
    bFree(memory);
}

MoviePlayer::MoviePlayer(int memClass) : mSettings()
{
    fCurFrameNum = 0; fStatus = 3; fLiveStatus = 3; fPlayer = 0; CurFrame = 0;
    RCMP::rcmp_sys.m_DefaultMemDir = memClass;
    RCMP::rcmp_sys.AllocMemFunc = RCMP_PlayerAllocAlign;
    RCMP::rcmp_sys.FreeMemFunc = RCMP_PlayerFree;
    RealShape::GraphObject::SetAllocator(&gShapeMemoryAllocator);
}

void MoviePlayer::ResetTimer()
{
    mTicker = 0; mTickerFirstTime = true; mMoviePaused = false;
    mili_seconds = 0; seconds = 0; minutes = 0; milliseconds = 0.0f; prevMilliseconds = 0.0f;
}

void MoviePlayer::Init(Settings& settings)
{
    mSettings = settings;
    mSettings.volume = GetMovieCategoryVolume();
    ResetTimer();
}

void MoviePlayer::Stop()
{
    fStatus = 1; fLiveStatus = 1; ResetTimer();
}

void MoviePlayer::Pause()
{
    if (fPlayer) { eWaitUntilRenderingDone(); if (fPlayer) fPlayer->Pause(); }
}

void MoviePlayer::UnPause()
{
    if (fPlayer) { eWaitUntilRenderingDone(); if (fPlayer) fPlayer->UnPause(); }
}

const char* MoviePlayer::GetMovieFilename()
{ return mSettings.filename != "" ? mSettings.filename : ""; }

unsigned int MoviePlayer::GetMillisecondsPerFrame()
{
    return GetVideoMode() == MODE_PAL ? 20 : 16;
}

void MoviePlayer::HandleFatalError()
{

}

TextureInfo* MoviePlayer::GetTexture()
{
    return fStatus == 5 ? &MovieTextureInfo : GetTextureInfo(0, 1, 0);
}

void MoviePlayer::GetFirstFrame()
{
    CurFrame = fPlayer->GetFirstFrame(RCMP_GetMaxFramesOutStanding(), GetMillisecondsPerFrame() * 2);
}

void MoviePlayer::UpdateFunction()
{
    static int recurse = 0;
    if (recurse) return;
    recurse = 1;
    SYNCTASK_run(); THREAD_yield(0);
    bool redraw = false;
    if (fPlayer->IsTimeForDecode() && CurFrame)
    {
        fPlayer->GetDecoder()->ReleaseFrame(CurFrame);
        CurFrame = fPlayer->GetFrame(fPlayer->GetGoalFrame());
    }
    else redraw = true;
    if (!CurFrame)
    {
        if (fPlayer->IsAudioFinished()) { eWaitUntilRenderingDone(); fLiveStatus = 0; }
    }
    else if (!redraw) FillInTextureInfo(static_cast<unsigned int*>(RCMPDecodeBuffer), &MovieTextureInfo, CurFrame->GetShape());
    recurse = 0;
}

bool GiveTheMoviePlayerBandwidth()
{
    return gMoviePlayer && gMoviePlayer->IsMoviePlaying();
}

#include "../../misc/Joylog.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../eaxsound/EAXSound.hpp"
void SoundPause(bool,eSNDPAUSE_REASON);
void SetSoundControlState(bool,eSNDCTLSTATE,char*);


void MoviePlayer::Update()
{
    if (fStatus != 5) return;
    UpdateFunction();
    int done = fLiveStatus != 5;
    if (Joylog::IsReplaying())
    {
        int recorded = Joylog::GetData(4, JOYLOG_CHANNEL_MOVIE_PLAYER_STATUS);
        if (recorded && !done) while (fLiveStatus != 0) UpdateFunction();
        done = recorded;
    }
    Joylog::AddData(done, 4, JOYLOG_CHANNEL_MOVIE_PLAYER_STATUS);
    if (done)
    {
        fStatus = fLiveStatus;
        eWaitUntilRenderingDone();
        FEngEnqueueGameMessage(cFEng::Get(), 0xC3960EB9u, 0, 0xFF);
        SoundPause(false, eSNDPAUSE_MOVIE);
        SetSoundControlState(false, SNDSTATE_PAUSE,const_cast<char*>("movie_done"));
        delete fPlayer;
        fPlayer = 0;
        RCMP_PlayerFree(RCMPDecodeBuffer);
        RCMPDecodeBuffer = 0;
        ResetTimer();
    }
}


// Temporary R20 names: original PC globals have no established PS2 spelling.
// See temporary-name records R20_FRONTEND_T0001/T0002.
#pragma bss_seg(push, ".bss$788")
bool gMoviePsaMuted;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$519")
unsigned int gMovieStartTick=0xFFFFFFFFu;
#pragma data_seg(pop)

int MoviePlayer::GetMovieCategoryVolume()
{
    int volume = 127;
    for (int i = 0; i < 38; ++i)
    {
        if (!bStrNICmp(MovieVolumeArray[i].MovieBaseName, mSettings.filename, bStrLen(MovieVolumeArray[i].MovieBaseName)))
        {
            volume = MovieVolumeArray[i].Volume;
            if (gMoviePsaMuted && !bStrNICmp(MovieVolumeArray[i].MovieBaseName, "MOVIES\\psa", bStrLen(MovieVolumeArray[i].MovieBaseName))) volume = 0;
        }
    }
    return volume;
}

void MoviePlayer_ShutDown()
{
    gMovieStartTick = 0xFFFFFFFFu;
    if (gMoviePlayer) { delete gMoviePlayer; gMoviePlayer = 0; }
    TheTrackStreamer.RefreshLoading();
}

// R25 real native render cleanup boundary6DD1D0; its implementation is pending.
void PcReleaseMovieRenderResources();

void MoviePlayer_StartUp()
{
    if(!gMoviePlayer)gMoviePlayer=::new ("MoviePlayer", 0) MoviePlayer(0);
}

#pragma optimize("s", on)
MoviePlayer::~MoviePlayer()
{
    delete fPlayer;
    fPlayer=0;
    RCMP_PlayerFree(RCMPDecodeBuffer);
    RCMPDecodeBuffer=0;
    PcReleaseMovieRenderResources();
}
#pragma optimize("", on)

#include "../../../../pc/src/Movie/MovieRuntime.hpp"
#include "../../../../pc/src/ecstasy/GraphicsResources.hpp"
#include "../SubTitle.hpp"
#include <cstring>
#include <cstddef>
extern int SkipMovies;
extern bPList<IUnknown> postFrameGraphicsReleases;

namespace {
// Original native broadcast walks the package next link after each queue call.
void QueueMovieCompletion() {
    cFEng* frontend=cFEng::Get();
    FEPackage* package=frontend->GetEngine()->GetPackageList()->GetFirstPackage();
    while (package) {
        frontend->GetEngine()->QueueMessage(0xC3960EB9u,0,package,MsgTarget_Game,0);
        package=static_cast<FEPackage*>(package->GetNext());
    }
}
const unsigned char* MovieShapePixels(RealShape::Shape* shape) {
    return static_cast<const unsigned char*>(reinterpret_cast<RealShape::ShapeElement*>(shape)->GetData());
}
}
namespace MovieRuntime {
struct __declspec(align(16)) MovieTextureState
{
    bNode links;
    unsigned int settings[3];
    D3DFORMAT format;
    IDirect3DTexture9* texture;
};
static_assert(sizeof(MovieTextureState)==32 && offsetof(MovieTextureState,texture)==24,
              "Movie texture platform layout");
MovieTextureState moviePlatform;
}
using MovieRuntime::moviePlatform;

void InitializeMovieTexture(TextureInfo* info,RealShape::Shape* source,bool)
{
    using namespace MovieRuntime;
    info->SetPlatInfo(reinterpret_cast<TextureInfoPlatInfo*>(&moviePlatform));
    MovieNativeTextureInfo = info;
    if (!MovieNativeShape)
    {
        const int width = source->GetTexture()->GetWidth();
        const int height = source->GetTexture()->GetHeight();
        MovieNativeShape = CreateMovieShape(width,height);
        InitializeYuvTables();
    }
    void* image = reinterpret_cast<RealShape::ShapeElement*>(MovieNativeShape)->GetData();
    const int width = MovieNativeShape->GetTexture()->GetWidth();
    const int height = MovieNativeShape->GetTexture()->GetHeight();
    // Setup copies the complete fixed-width name, including text after the terminator.
    static const char name[] = "MovieTexture\0\0\0\0EZ Wheel";
    static_assert(sizeof(name) > sizeof(info->DebugName),"Movie debug name extent");
    info->Setup(name,image,width,height,32,0,0,0,0,0);
    moviePlatform.format = D3DFMT_A8R8G8B8;
    for (unsigned int index=0;index<sizeof(moviePlatform.settings)/sizeof(moviePlatform.settings[0]);++index) moviePlatform.settings[index]=0;
    InitializeProcessorInfo();
    info->Init();
}

// Complete PC542A40..542C45; original MoviePlayer::Play method identity.
void MoviePlayer::Play() {
    if (SkipMovies) { QueueMovieCompletion(); return; }
    const int loadMode=mSettings.preload ? 1 : 0;
    const int soundMode=mSettings.sound ? 0 : 1;
    RCMP::AV_PLAYER* player=MovieRuntime::CreatePlayer(mSettings.filename,static_cast<int>(mSettings.bufferSize),loadMode,soundMode);
    fPlayer=player;
    if (!player) { fStatus=fLiveStatus=2; return; }
    CurFrame=player->GetFirstFrame(RCMP_GetMaxFramesOutStanding(),GetMillisecondsPerFrame()*2);
    if (mSettings.sound) player->SetVol(mSettings.volume);
    ++fCurFrameNum;
    player->Pause();
    if (!CurFrame) { QueueMovieCompletion(); return; }
    InitializeMovieTexture(&MovieTextureInfo,CurFrame->GetShape(),mSettings.type==0);
    SubTitler::NotifyFirstFrame();
    fStatus=fLiveStatus=5;
    player->UnPause();
}

void MoviePlayer::GetInShape(RealShape::Shape* source,RealShape::Shape* destination,int format) {
    const unsigned char* luma=MovieShapePixels(source);
    const unsigned char* firstChroma;
    const unsigned char* secondChroma;
    if (mSettings.type==0) {
        const int firstWidth=source->GetTexture()->GetWidth();
        const int firstHeight=source->GetTexture()->GetHeight();
        firstChroma=luma+(firstWidth+96)*(firstHeight+96);
        const int secondWidth=source->GetTexture()->GetWidth();
        const int secondHeight=source->GetTexture()->GetHeight();
        secondChroma=firstChroma+((secondWidth+96)/2)*((secondHeight+96)/2);
        luma+=48*(source->GetTexture()->GetWidth()+97);
        const int chromaOffset=24*(source->GetTexture()->GetWidth()/2+49);
        firstChroma+=chromaOffset;
        secondChroma+=chromaOffset;
        const int destinationWidth=destination->GetTexture()->GetWidth();
        unsigned char* pixels=static_cast<unsigned char*>(reinterpret_cast<RealShape::ShapeElement*>(destination)->GetData());
        const int height=source->GetTexture()->GetHeight();
        const int width=source->GetTexture()->GetWidth();
        const int stride=source->GetTexture()->GetWidth()+96;
        MovieRuntime::ConvertYuv420(luma,firstChroma,secondChroma,stride,width,height,pixels,destinationWidth*4,format);
    } else {
        const int firstWidth=source->GetTexture()->GetWidth();
        const int firstHeight=source->GetTexture()->GetHeight();
        firstChroma=luma+firstWidth*firstHeight;
        const int secondWidth=source->GetTexture()->GetWidth();
        const int secondHeight=source->GetTexture()->GetHeight();
        secondChroma=firstChroma+(secondWidth/2)*(secondHeight/2);
        const int destinationWidth=destination->GetTexture()->GetWidth();
        unsigned char* pixels=static_cast<unsigned char*>(reinterpret_cast<RealShape::ShapeElement*>(destination)->GetData());
        const int height=source->GetTexture()->GetHeight();
        const int width=source->GetTexture()->GetWidth();
        const int stride=source->GetTexture()->GetWidth();
        MovieRuntime::ConvertYuv420(luma,firstChroma,secondChroma,stride,width,height,pixels,destinationWidth*4,format);
    }
}

void MoviePlayer::FillInTextureInfo(unsigned int*,TextureInfo* info,RealShape::Shape* shape) {
    if (!MovieRuntime::MovieNativeShape) return;
    D3DLOCKED_RECT locked;
    moviePlatform.texture->LockRect(0,&locked,0,0);
    GetInShape(shape,MovieRuntime::MovieNativeShape,MovieRuntime::MovieConversionFormat);
    std::memcpy(locked.pBits,MovieShapePixels(MovieRuntime::MovieNativeShape),static_cast<unsigned int>(info->BaseImageSize));
    moviePlatform.texture->UnlockRect(0);
}

unsigned int RCMP_GetMaxFramesOutStanding() { return 2; }

void PcReleaseMovieRenderResources() {
    if (!SkipMovies) {
        MovieRuntime::MovieNativeTextureInfo->Close();
        MovieRuntime::MovieNativeTextureInfo=0;
    }
    if (MovieRuntime::MovieNativeShape) FreeMovieShape(MovieRuntime::MovieNativeShape);
    MovieRuntime::MovieNativeShape=0;
}

// Original complete settings destructor has no member action. The native
// Settings object contains only scalar fields and its filename character array.
MoviePlayer::Settings::~Settings() {}
static_assert(sizeof(MoviePlayer::Settings)==0x118 && sizeof(MoviePlayer)==0x148,"Native movie allocation geometry");
static_assert(sizeof(TextureInfo)==0x7C && offsetof(TextureInfo,BaseImageSize)==0x40,"Native movie texture storage and copy length");
static_assert(sizeof(ShapeMemoryAllocator)==8,"Native movie allocator storage");
