#include "../eagl4anim/EventTarget.h"
#include "../eagl4anim/eagl4supportdef.h"
#include <cstring>
namespace EAGL4Anim {
void EventTarget::DeleteMe()
{
    if (mEventMapping) {
        for (int i=GetNumEvents()-1;i>=0;--i) {
            char* name=mEventMapping[i].mEventName;
            if (name) EAGL4Internal::EAGL4Free(name,std::strlen(name)+1);
        }
        EAGL4Internal::EAGL4Free(mEventMapping,static_cast<unsigned int>(mEventMappingSize)*8u);
    }
    if (mEventNames) EAGL4Internal::EAGL4Free(mEventNames,static_cast<unsigned int>(mEventMappingSize)*4u);
}

int EventTarget::GetEventId(const char* eventName,int& index) const
{
    index=0;
    int last=GetNumEvents()-1;
    while (index<=last) {
        const int mid=(index+last)>>1;
        const int comparison=std::strcmp(eventName,mEventMapping[mid].mEventName);
        if (comparison>0) index=mid+1;
        else if (comparison<0) last=mid-1;
        else return mEventMapping[mid].mId;
    }
    return -1;
}

int EventTarget::GetEventId(const char* eventName) const
{
    int index;
    return GetEventId(eventName,index);
}

bool EventTarget::ResolveEventId(const char* eventName,int& id)
{
    if (!eventName) return false;
    if (std::strstr(eventName,"event.")==eventName) eventName+=6;
    else if (std::strstr(eventName,"csisEvent.")==eventName) eventName+=10;
    else return false;
    int index;
    id=GetEventId(eventName,index);
    if (id>=0) return true;
    const int oldSize=mEventMappingSize;
    const int count=mNumDofs;
    if (count+1<oldSize) {
        for (int i=count;i>=index;--i) if (i>0) {
            mEventMapping[i].mEventName=mEventMapping[i-1].mEventName;
            mEventMapping[i].mId=mEventMapping[i-1].mId;
        }
        mEventMapping[index].mEventName=static_cast<char*>(EAGL4Internal::EAGL4Malloc(std::strlen(eventName)+1,"eventName"));
        const char* src=eventName;
        char* dst=mEventMapping[index].mEventName;
        do { *dst++=*src; } while (*src++);
        mEventNames[mNumDofs]=mEventMapping[index].mEventName;
        mEventMapping[index].mId=mNumDofs;
    } else {
        EventMapping* oldMapping=mEventMapping;
        const char** oldNames=mEventNames;
        mEventMappingSize+=mSizeIncrement;
        EventMapping* newMapping=static_cast<EventMapping*>(EAGL4Internal::EAGL4Malloc(static_cast<unsigned int>(mEventMappingSize)*8u,"eventMapping"));
        const unsigned int namesBytes=static_cast<unsigned int>(mEventMappingSize)*4u;
        mEventMapping=newMapping;
        mEventNames=static_cast<const char**>(EAGL4Internal::EAGL4Malloc(namesBytes,"eventNames"));
        for (int i=mNumDofs;i>=index;--i) if (i>0) {
            mEventMapping[i].mEventName=oldMapping[i-1].mEventName;
            mEventMapping[i].mId=oldMapping[i-1].mId;
        }
        for (int i=index-1;i>=0;--i) {
            mEventMapping[i].mEventName=oldMapping[i].mEventName;
            mEventMapping[i].mId=oldMapping[i].mId;
        }
        mEventMapping[index].mEventName=static_cast<char*>(EAGL4Internal::EAGL4Malloc(std::strlen(eventName)+1,"eventName"));
        const char* src=eventName;
        char* dst=mEventMapping[index].mEventName;
        do { *dst++=*src; } while (*src++);
        mEventNames[mNumDofs]=mEventMapping[index].mEventName;
        std::memcpy(mEventNames,oldNames,static_cast<unsigned int>(mNumDofs)*4u);
        mEventMapping[index].mId=mNumDofs;
        if (oldMapping) EAGL4Internal::EAGL4Free(oldMapping,static_cast<unsigned int>(oldSize)*8u);
        if (oldNames) EAGL4Internal::EAGL4Free(oldNames,static_cast<unsigned int>(oldSize)*4u);
    }
    ++mNumDofs;
    id=static_cast<int>(mNumDofs)-1;
    return true;
}

bool EventTarget::AddHandler(EventHandler** handlers,const char* eventName,EventHandler* handler)
{
    int index;
    const int id=GetEventId(eventName,index);
    if (id<0) return false;
    EventHandler* old=handlers[id];
    if (old) {
        handler->SetSuccessor(old);
        handlers[id]=handler;
        return true;
    }
    handlers[id]=handler;
    return true;
}

bool EventTarget::RemoveHandler(EventHandler** handlers,const char* eventName,EventHandler* handler)
{
    int index;
    const int id=GetEventId(eventName,index);
    if (id<0) return false;
    EventHandler* current=handlers[id];
    if (current) {
        if (current==handler) handlers[id]=handler->GetSuccessor();
        else {
            while (current->GetSuccessor() && current->GetSuccessor()!=handler) current=current->GetSuccessor();
            if (current->GetSuccessor()==handler) current->SetSuccessor(handler->GetSuccessor());
        }
    }
    return true;
}

bool EventTarget::RemoveHandler(EventHandler** handlers,const char* eventName)
{
    int index;
    const int id=GetEventId(eventName,index);
    if (id<0) return false;
    EventHandler* current=handlers[id];
    while (current) {
        EventHandler* next=current->GetSuccessor();
        current->SetSuccessor(0);
        current=next;
    }
    handlers[id]=0;
    return true;
}

}
