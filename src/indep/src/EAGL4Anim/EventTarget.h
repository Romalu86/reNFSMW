#pragma once
#include "SkeletonData.h"
#include "Event.h"
namespace EAGL4Anim {
class EventTarget;
class EventHandler {
public:
    EventHandler();
    virtual void HandleEvent(float,const Event&,void*);
private:
    friend class EventTarget;
    void SetSuccessor(EventHandler* successor) { mpSuccessor=successor; }
    EventHandler* GetSuccessor() { return mpSuccessor; }
    EventHandler* mpSuccessor;
};
class EventTarget : public AnimationTarget {
public:
    EventTarget();
    virtual ~EventTarget();
    bool ResolveEventId(const char*,int&);
    int GetNumEvents() const { return mNumDofs; }
    void InitHandlers(EventHandler**,EventHandler*);
    int GetEventId(const char*) const;
    const char* GetEventName(int) const;
    bool MissingHandlers(EventHandler**) const;
    bool AddHandler(EventHandler**,const char*,EventHandler*);
    bool RemoveHandler(EventHandler**,const char*,EventHandler*);
    bool RemoveHandler(EventHandler**,const char*);
    void SetIdSizeIncrement(int);
    int GetIdSizeIncrement() const;
private:
    struct EventMapping { char* mEventName; int mId; };
    void DeleteMe();
    int GetEventId(const char*,int&) const;
    EventMapping* mEventMapping;
    const char** mEventNames;
    int mEventMappingSize;
    int mSizeIncrement;
};
}
