#pragma once
#include "../../Main/Event.h"

class EPlayRaceMovie : public Event
{
public:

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
