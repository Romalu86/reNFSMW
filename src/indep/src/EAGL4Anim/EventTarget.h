#pragma once
#include "SkeletonData.h"
#include "Event.h"
namespace EAGL4Anim {
class EventTarget;
class EventHandler {
public:
    EventHandler();
    virtual void HandleEvent(float eventTime,const Event& event,void* userData);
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
    bool ResolveEventId(const char* symbolName,int& eventId);
    int GetNumEvents() const { return mNumDofs; }
    void InitHandlers(EventHandler** handlerTable,EventHandler* defaultHandler);
    int GetEventId(const char* eventName) const;
    const char* GetEventName(int eventIndex) const;
    bool MissingHandlers(EventHandler** eventHandler) const;
    bool AddHandler(EventHandler** eventHandlers,const char* eventName,EventHandler* handler);
    bool RemoveHandler(EventHandler** eventHandlers,const char* eventName,EventHandler* handler);
    bool RemoveHandler(EventHandler** eventHandlers,const char* eventName);
    void SetIdSizeIncrement(int idSizeIncrement);
    int GetIdSizeIncrement() const;
private:
    struct EventMapping { char* mEventName; int mId; };
    void DeleteMe();
    int GetEventId(const char* eventName,int& index) const;
    EventMapping* mEventMapping;
    const char** mEventNames;
    int mEventMappingSize;
    int mSizeIncrement;
};
}
