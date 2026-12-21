#pragma once
#include "../../Main/Event.h"
// R25 provisional shared header placement; original own source is EShowResults.cpp.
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
    bool checkPausePermission_; // Historical R21_FRONTEND_T0074, native+C.
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(EShowResults)==16,"Complete native event16 and bool payload+C");
static_assert(sizeof(EShowResults::StaticData)==12,"Native static-data reads enum+4/bool+8");
#endif
