#pragma once
#include "../../Main/Event.h"
class GMarker;

class EPlayRaceNIS : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        GMarker* fStartMarker;
        const char* fSceneName;
        const char* fSceneType;
        int fPlayerIdx;
        int fCameraTrack;
        const char* fPreMovie;
        const char* fPostMovie;
    };
    EPlayRaceNIS(GMarker* pStartMarker, const char* pSceneName, const char* pSceneType, int pPlayerIdx, int pCameraTrack, const char* pPreMovie, const char* pPostMovie);
    virtual ~EPlayRaceNIS();
    virtual const char* GetEventName() const;
private:
    GMarker* fStartMarker;
    const char* fSceneName;
    const char* fSceneType;
    int fPlayerIdx;
    int fCameraTrack;
    const char* fPreMovie;
    const char* fPostMovie;
};
