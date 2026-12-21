#pragma once

// Shared declaration extracted from the existing original source consumers.
// The header placement is provisional; class/member identities retain their evidence.
class FEString;
class FEObject;
struct SubtitleInfo { unsigned short startTime; unsigned int stringHash; };

class SubTitler
{
    unsigned int next_; SubtitleInfo* data_; FEString* str_; FEString* secondaryText_; FEObject* back_;
    float timeElapsed; unsigned int lastTime; bool tutorialMovie_; bool mSubtitlePaused;
    static SubTitler* gCurrentSubtitler_;
public:
    SubTitler(); ~SubTitler(); void Unload(); void Load(const char*,const char*);
    void BeginningMovie(const char*,const char*); void Update(unsigned int);
    void Pause(); void UnPause(); bool ShouldShowSubTitles(const char*);
    static void NotifyFirstFrame(); float GetElapsedTime();
private: void Start();
    void ClassifyTutorialMoviePC(const char*);
    void DisplayCurrentSubtitlePC();
};
