#pragma once
#include "../../Main/Event.h"
class GMarker;

class EPlayRaceNIS : public Event
{
public:
    // Original nested type record 0x01217C0C.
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

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(EPlayRaceNIS)==36,"PC payload and authored EH sized-delete36");
#endif
