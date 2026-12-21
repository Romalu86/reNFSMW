#pragma once
#include <cstddef>
#include "../Misc/DemoDisc.hpp"

namespace CARP { struct EventList; struct EventStaticData; }
namespace UTL { namespace Std { template<class T, class Tag> class vector; } }
namespace Hermes {
class Message;
struct _h_HHANDLER__;
struct _type_ID_HermesHandlerVector;
}
class UGroup;
struct lua_State;

extern char* gCreationPoint;
extern "C" char* gDeletionPoint;

#pragma optimize("w", on)
class Event
{
public:
    struct StaticData { unsigned int fEventID; };
    // PC 0x0061FED0; Event(unsigned int) type record 0x011E4D68;
    // original inline source Event.h: N_SOL 0x011E4DC8 and 0x011E4DF8.
    explicit Event(unsigned int size) : fEventSize(size) {}
    // PC 0x0061FEF0; PS2 procedure 0x012BC780.
    virtual ~Event() {}
    static void* operator new(std::size_t size);
    inline static void operator delete(void* mem, std::size_t size)
    {
        gDeletionPoint += static_cast<Event*>(mem)->fEventSize;
    }

    static void* operator new(std::size_t size, std::size_t)
    {
        return Event::operator new(size, gCreationPoint);
    }
    static void operator delete(void* mem, int eventSize);
    static void* operator new(std::size_t size, char*& point)
    {
        void* memory = point;
        point += (size + 15U) & ~15U;
        return memory;
    }
    static void operator delete(void* mem, char*&)
    {
        Event::operator delete(mem, static_cast<Event*>(mem)->GetSize());
    }
    virtual const char* GetEventName() const = 0;
    // PC 0x0061FF00; type 0x011E4D68; inline source N_SOL 0x0125234C.
    unsigned int GetSize() const { return fEventSize; }
    // PC 0x0061FF10; original inline N_SOL 0x0127A804.
    void SetSize(unsigned int size) { fEventSize = size; }
private:
    friend class EventManager;
    unsigned int fEventSize;
};
#pragma optimize("", on)

class EventManager
{
public:
    static void Init();
    static void Shutdown();
    static void Reset();
    static void RunEvents();
    static void FireEventList(const CARP::EventList* eventList, bool verbose);
    static void FireOneEvent(const CARP::EventList* eventList, unsigned int eventToFire, bool verbose);
    static bool ListHasEvent(const CARP::EventList* eventList, unsigned int eventID, const CARP::EventStaticData** result);
    static void AbortCurrentEventList();
    static bool EventsQueued();
    static void BindMessagesToLua(UTL::Std::vector<Hermes::_h_HHANDLER__*,
                                  Hermes::_type_ID_HermesHandlerVector>& handlers);
    static Event* GetCurrentEvent();
    template<class T> static T* EmbedField(Event* event, T* ptr);
private:
    static Event* fgCurrentEvent;
    static bool fgHaltCurrentList;
};


class RegisterEvent
{
public:
    static void (*LookupEvent(unsigned int eventID))(const void*);
    static void (*ResolveEvent(unsigned int eventID))(void*, const UGroup*);
    static int (*GetLuaBinding(unsigned int eventID))(lua_State*);
};


// Declaration names: PS2 type record 0x011ED3A8.
class EAudioWorldTest : public Event
{
public:
    // Original nested type record 0x011ED39C.
    struct StaticData : public Event::StaticData
    {
    };
    EAudioWorldTest();
    virtual ~EAudioWorldTest();
    virtual const char* GetEventName() const;
};

// Declaration names: PS2 type record 0x011F65DC.
class ECommitAudioAssets : public Event
{
public:
    // Original nested type record 0x011F65D0.
    struct StaticData : public Event::StaticData
    {
    };
    ECommitAudioAssets();
    virtual ~ECommitAudioAssets();
    virtual const char* GetEventName() const;
};


// Shared original event contract; declaration placement is journaled.
class EPause : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        int fPlayerIndex;
        int fCalledFromPostRace;
        int fPcPauseMode; // R21 temporary native PC third word.
    };
    EPause(int pPlayerIndex,int pCalledFromPostRace,int pcPauseMode);
    virtual ~EPause();
    virtual const char* GetEventName() const;
private:
    int fPlayerIndex;
    int fCalledFromPostRace;
    int fPcPauseMode;
};

class EShowMilestones : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        int fEnterSafehouseOnExit;
    };
    EShowMilestones(int pEnterSafehouseOnExit);
    virtual ~EShowMilestones();
    virtual const char* GetEventName() const;
private:
    int fEnterSafehouseOnExit;
};

// Shared original event contract; declaration placement is journaled.
class EWorldMapOn : public Event
{
public:
    // Original nested type record 0x01239C2C.
    struct StaticData : public Event::StaticData
    {
    };
    EWorldMapOn();
    virtual ~EWorldMapOn();
    virtual const char* GetEventName() const;
};

// Shared original event contract; declaration placement is journaled.
class ERaceSheetOn : public Event
{
public:
    // Original nested type record 0x01222604.
    struct StaticData : public Event::StaticData
    {
        int fRivalFlow;
    };
    ERaceSheetOn(int pRivalFlow);
    virtual ~ERaceSheetOn();
    virtual const char* GetEventName() const;
private:
    int fRivalFlow;
};

// Shared original event contract; declaration placement is journaled.
class EShowSMS : public Event
{
public:
    // Original nested type record 0x0122D890.
    struct StaticData : public Event::StaticData
    {
        int fShowMsg;
    };
    EShowSMS(int pShowMsg);
    virtual ~EShowSMS();
    virtual const char* GetEventName() const;
private:
    int fShowMsg;
};

#include "../frontend/FEManager.hpp"

class EQuitToFE : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        eGarageType fGarageType;
        const char* fFirstScreenName;
    };
    EQuitToFE(eGarageType pGarageType,const char* pFirstScreenName);
    virtual ~EQuitToFE();
    virtual const char* GetEventName() const;
private:
    eGarageType fGarageType;
    const char* fFirstScreenName;
};

class EGPSLost : public Event
{
public:
    // Original nested type record 0x01201FF4.
    struct StaticData : public Event::StaticData
    {
    };
    EGPSLost();
    virtual ~EGPSLost();
    virtual const char* GetEventName() const;
};

class EGPSFinished : public Event
{
public:
    // Original nested type record 0x01201D54.
    struct StaticData : public Event::StaticData
    {
    };
    EGPSFinished();
    virtual ~EGPSFinished();
    virtual const char* GetEventName() const;
};

class IPlayer;
class EShowRaceOverMessage : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        IPlayer* fPlayer;
    };
    EShowRaceOverMessage(IPlayer* pPlayer);
    virtual ~EShowRaceOverMessage();
    virtual const char* GetEventName() const;
private:
    IPlayer* fPlayer;
};

class ENISWorldAnimTrigger : public Event
{
public:
    // Original nested type record 0x01215E9C.
    struct StaticData : public Event::StaticData
    {
        const char* fAnimTreeName;
        float fTimeSet;
        int fAnimPause;
        int fAnimHide;
    };
    ENISWorldAnimTrigger(const char* pAnimTreeName, float pTimeSet, int pAnimPause, int pAnimHide);
    virtual ~ENISWorldAnimTrigger();
    virtual const char* GetEventName() const;
private:
    const char* fAnimTreeName;
    float fTimeSet;
    int fAnimPause;
    int fAnimHide;
};


class EUnPause : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
    };
    EUnPause();
    virtual ~EUnPause();
    virtual const char* GetEventName() const;
};

class EAutoSave : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
    };
    EAutoSave();
    virtual ~EAutoSave();
    virtual const char* GetEventName() const;
};

class EFadeScreenOn : public Event
{
public:
    struct StaticData : public Event::StaticData { bool fPcFastFade; };
    explicit EFadeScreenOn(bool pcFastFade);
    virtual ~EFadeScreenOn();
    virtual const char* GetEventName() const;
private:
    bool fPcFastFade;
};

class ECinematicMoment : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        const char* fGenericGroupName;
        const char* fGenericTrackName;
        float fEventRadius;
    };
    ECinematicMoment(const char* pGenericGroupName, const char* pGenericTrackName, float pEventRadius);
    virtual ~ECinematicMoment();
    virtual const char* GetEventName() const;
private:
    const char* fGenericGroupName;
    const char* fGenericTrackName;
    float fEventRadius;
};

class ERestartRace : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ERestartRace();
    virtual ~ERestartRace();
    virtual const char* GetEventName() const;
};

class EQuitDemo : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        DemoDiscEndReason fEndDemoReason;
    };
    EQuitDemo(DemoDiscEndReason pEndDemoReason);
    virtual ~EQuitDemo();
    virtual const char* GetEventName() const;
private:
    DemoDiscEndReason fEndDemoReason;
};
