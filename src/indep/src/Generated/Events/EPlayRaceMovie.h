#pragma once
#include "../../Main/Event.h"

// Original class declaration0121ACCC; shared header placement is provisional.
class EPlayRaceMovie : public Event
{
public:
    // Original nested type record 0x0121ACC0.
    struct StaticData : public Event::StaticData
    {
        const char* fMovieName;
    };
    EPlayRaceMovie(const char* pMovieName);
    virtual ~EPlayRaceMovie();
    virtual const char* GetEventName() const;
private:
    const char* fMovieName;
};
