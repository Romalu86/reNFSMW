#pragma once
#include "../../Main/Event.h"

enum FERESULTTYPE { FERESULTTYPE_RACE=0,FERESULTTYPE_PURSUIT=1,FERESULTTYPE_SPEEDTRAP=2 };
class EShowResults : public Event
{
public:
    struct StaticData : public Event::StaticData {
        FERESULTTYPE fResultType;
        bool fCheckPausePermissionPC;
    };
    EShowResults(FERESULTTYPE pResultType,bool checkPausePermission);
    ~EShowResults() ;
    const char* GetEventName() const ;
private:
    FERESULTTYPE fResultType;
    bool checkPausePermission_;
};
