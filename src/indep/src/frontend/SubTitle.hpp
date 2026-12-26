#pragma once

class FEString;
class FEObject;
struct SubtitleInfo { unsigned short startTime; unsigned int stringHash; };

class SubTitler
{
    unsigned int next_; SubtitleInfo* data_; FEString* str_; FEString* secondaryText_; FEObject* back_;
    float timeElapsed; unsigned int lastTime; bool tutorialMovie_; bool mSubtitlePaused;
    static SubTitler* gCurrentSubtitler_;
public:
    SubTitler(); ~SubTitler(); void Unload(); void Load(const char* movieName,const char* packageName);
    void BeginningMovie(const char* moviename,const char* packagename); void Update(unsigned int msg);
    void Pause(); void UnPause(); bool ShouldShowSubTitles(const char* movie_name);
    static void NotifyFirstFrame(); float GetElapsedTime();
private: void Start();
    void ClassifyTutorialMoviePC(const char* moviename);
    void DisplayCurrentSubtitlePC();
};
