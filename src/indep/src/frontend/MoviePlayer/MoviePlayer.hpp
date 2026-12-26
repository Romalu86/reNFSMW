#pragma once
#include "../../Identifiers/MediaLimits.hpp"
struct TextureInfo;
char* bStrNCpy(char* destination,const char* source,int count);
namespace RCMP { class AV_PLAYER; class FRAME; }
namespace RealShape { class Shape; }

class MoviePlayer
{
public:
    class Settings
    {
    public:
        Settings(); ~Settings(); void operator=(const Settings& settings);
        unsigned int volume, bufferSize, activeController;
        int type, movieId;
        bool preload, sound, loop, pal;
        char filename[256];
    };
    MoviePlayer(int memClass); ~MoviePlayer();
    void Init(Settings& newSettings); void Play(); void Stop(); void Pause(); void UnPause(); void Update();
    TextureInfo* GetTexture();
    void SetMoviePause(bool moviePause); void ResetTimer(); RCMP::AV_PLAYER* GetPlayer();
    void PauseMovie(); void UnPauseMovie(); void DisplayTime(); bool IsMoviePaused();
    void FillInTextureInfo(unsigned int* frame_address, TextureInfo* info, RealShape::Shape* shape);
    Settings GetSettings(); int GetStatus(); int GetLiveStatus(); bool IsMoviePlaying();
    const char* GetMovieFilename();
protected:
    static void UpdateBridgeFunction(); static void GetFirstFrameBridge();
    void UpdateFunction(); void GetFirstFrame();
private:
    unsigned int GetMillisecondsPerFrame(); void HandleFatalError();
    void GetInShape(RealShape::Shape* source,RealShape::Shape* destination,int format); int GetMovieCategoryVolume();
    Settings mSettings;
    unsigned int fCurFrameNum; int fStatus,fLiveStatus; unsigned int mTicker;
    bool mTickerFirstTime,mMoviePaused;
    int mili_seconds,seconds,minutes; float milliseconds,prevMilliseconds;
    RCMP::AV_PLAYER* fPlayer; RCMP::FRAME* CurFrame;
};
extern MoviePlayer* gMoviePlayer;
void MoviePlayer_StartUp(); void MoviePlayer_ShutDown(); bool GiveTheMoviePlayerBandwidth();
extern int IsSoundEnabled;

inline MoviePlayer::Settings::Settings()
{
    activeController = 0; bufferSize = MOVIE_PLAYER_DEFAULT_BUFFER_SIZE; preload = false; volume = 0;
    filename[0] = 0; sound = IsSoundEnabled != 0; loop = false; pal = false; type = 0; movieId = 0;
}

inline void MoviePlayer::Settings::operator=(const Settings& settings) {
    activeController = settings.activeController; bufferSize = settings.bufferSize;
    loop = settings.loop; preload = settings.preload; volume = settings.volume;
    sound = settings.sound; pal = settings.pal; type = settings.type; movieId = settings.movieId;
    bStrNCpy(filename, settings.filename, 256);
}

inline bool MoviePlayer::IsMoviePaused()
{ return mMoviePaused; }

inline bool MoviePlayer::IsMoviePlaying()
{ return fStatus == 3 || fStatus == 4 || fStatus == 5; }

inline MoviePlayer::Settings MoviePlayer::GetSettings()
{ return mSettings; }

inline int MoviePlayer::GetStatus()
{ return fStatus; }
