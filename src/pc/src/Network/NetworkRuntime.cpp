#include "../../../indep/src/Identifiers/AsciiCodes.hpp"
#include "../../../indep/src/Identifiers/NetworkValues.hpp"
#include "../../../indep/src/Identifiers/TextEncoding.hpp"
#include "../../../indep/src/Identifiers/NetworkFlags.hpp"
#include "../../../indep/src/Identifiers/Network.hpp"
#include <C99Format.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WINSOCK_API_LINKAGE
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
#include <nb30.h>
#include <cstdio>
#include <cstdlib>
#include "NetworkRuntime.hpp"

unsigned int NetworkText::DecodeCharacter(const char* source,unsigned short& code)
{
    const unsigned char first=static_cast<unsigned char>(source[0]);
    if(first<UTF8_SINGLE_BYTE_LIMIT) {
        code=first;
        return 1;
    }
    if((first&UTF8_TWO_BYTE_PREFIX_MASK)==UTF8_TWO_BYTE_PREFIX) {
        code=static_cast<unsigned short>(((first&UTF8_TWO_BYTE_PAYLOAD_MASK)<<6)|(static_cast<unsigned char>(source[1])&UTF8_CONTINUATION_PAYLOAD_MASK));
        return 2;
    }
    if((first&UTF8_THREE_BYTE_PREFIX_MASK)==UTF8_THREE_BYTE_PREFIX) {
        code=static_cast<unsigned short>(((static_cast<unsigned int>(first)<<12)|
                                          static_cast<unsigned char>(source[2]))&UTF8_DROP_CONTINUATION_PREFIX);
        code=static_cast<unsigned short>(code|((static_cast<unsigned char>(source[1])&UTF8_CONTINUATION_PAYLOAD_MASK)<<6));
        return 3;
    }
    return 4;
}

#include <new>
#include <cstring>
#include <cstdint>
#include <utility>

union DisplayListEntry
{
    void* data;
    DisplayListEntry* next;
};

struct DisplayListAllocation
{
    DisplayListAllocation* next;
};

struct DispListRef
{
    int expansionIncrement,expansionPercentage;
    int changeCount,dirtyCount,freeCount,shownCount,recordCount;
    int filterArgument;
    void* filterContext;
    int (*filter)(void*,int,void*);
    int sortArgument;
    void* sortContext;
    int (*compare)(void*,int,void*,void*);
    void* data;
    DisplayListEntry* freeEntries;
    DisplayListAllocation* allocations;
    DisplayListEntry** order;
};

namespace {
void IncrementListCounter(int& counter)
{
    counter=static_cast<int>(static_cast<unsigned int>(counter)+1u);
}

int DispListExpand(DispListRef* list)
{
    int growth;
    if(list->expansionPercentage<1) growth=list->expansionIncrement;
    else {
        growth=static_cast<int>(static_cast<unsigned int>(list->recordCount)*100u)/list->expansionPercentage;
        if(list->expansionIncrement) growth=(growth+list->expansionIncrement)/2;
    }
    if(growth<2) growth=2;
    const int allocationSize=(growth+2)*sizeof(DisplayListEntry);
    void* storage=LobbyAlloc(allocationSize);
    if(!storage) return 0;
    std::memset(storage,0,allocationSize);
    DisplayListAllocation* allocation=::new(storage) DisplayListAllocation;
    allocation->next=list->allocations;
    list->allocations=allocation;
    DisplayListEntry* entries=reinterpret_cast<DisplayListEntry*>(allocation+1);
    for(int index=0;index<growth;++index) {
        ::new(entries+index) DisplayListEntry;
        entries[index].next=list->freeEntries;
        list->freeEntries=entries+index;
    }
    ::new(entries+growth) DisplayListEntry;
    entries[growth].next=reinterpret_cast<DisplayListEntry*>(~std::uintptr_t(0));
    list->freeCount+=growth;
    DisplayListEntry** order=static_cast<DisplayListEntry**>(LobbyAlloc((list->freeCount+list->recordCount)*2*sizeof(DisplayListEntry*)));
    if(list->order) {
        std::memcpy(order,list->order,list->recordCount*sizeof(DisplayListEntry*));
        LobbyFree(list->order);
    }
    list->order=order;
    return growth;
}

int DispListCompare(void* context,const void* first,const void* second)
{
    DispListRef* list=static_cast<DispListRef*>(context);
    DisplayListEntry* left=*static_cast<DisplayListEntry* const*>(first);
    DisplayListEntry* right=*static_cast<DisplayListEntry* const*>(second);
    return list->compare(list->sortContext,list->sortArgument,left->data,right->data);
}
}

extern "C" DispListRef* DispListCreate(int initialSize,int expansionIncrement,int expansionPercentage)
{
    DispListRef* list=::new(LobbyAlloc(sizeof(DispListRef))) DispListRef;
    std::memset(list,0,sizeof(*list));
    list->expansionIncrement=initialSize;
    DispListExpand(list);
    list->expansionIncrement=expansionIncrement;
    list->expansionPercentage=expansionPercentage;
    return list;
}

extern "C" __declspec(noinline) void DispListDestroy(DispListRef* list)
{
    while(list->allocations) {
        DisplayListAllocation* allocation=list->allocations;
        list->allocations=allocation->next;
        LobbyFree(allocation);
    }
    LobbyFree(list->order);
    LobbyFree(list);
}

extern "C" void* DispListAdd(DispListRef* list,void* data)
{
    if(!list->freeEntries && DispListExpand(list)<1) return 0;
    DisplayListEntry* entry=list->freeEntries;
    list->freeEntries=entry->next;
    entry->data=data;
    list->order[list->recordCount++]=entry;
    --list->freeCount;
    if(!list->filter || list->filter(list->filterContext,list->filterArgument,entry->data)>0)
        IncrementListCounter(list->changeCount);
    return entry;
}

extern "C" void DispListSet(DispListRef* list,void* handle,void* data)
{
    DisplayListEntry* entry=static_cast<DisplayListEntry*>(handle);
    if(!list->filter || entry->data==data ||
       list->filter(list->filterContext,list->filterArgument,entry->data)>0 ||
       list->filter(list->filterContext,list->filterArgument,data)>0)
        IncrementListCounter(list->changeCount);
    entry->data=data;
}

extern "C" __declspec(noinline) void* DispListGet(DispListRef* displayList,void* handle)
{
    return handle?static_cast<DisplayListEntry*>(handle)->data:0;
}

extern "C" __declspec(noinline) void* DispListDelByIndex(DispListRef* list,int index)
{
    const int count=list->recordCount;
    if(index>=count) return 0;
    DisplayListEntry* entry=list->order[index];
    if(!entry) return 0;
    const int shownCount=list->shownCount;
    if(index<shownCount) {
        const int change=list->changeCount;
        list->changeCount=static_cast<int>(static_cast<unsigned int>(change)+1u);
        list->shownCount=shownCount-1;
    }
    list->recordCount=count-1;
    while(index<list->recordCount) {
        list->order[index]=list->order[index+1];
        ++index;
    }
    void* data=entry->data;
    entry->next=list->freeEntries;
    list->freeEntries=entry;
    ++list->freeCount;
    return data;
}

extern "C" __declspec(noinline) void* DispListDel(DispListRef* list,void* handle)
{
    int index=0;
    while(index<list->recordCount && list->order[index]!=handle) ++index;
    return DispListDelByIndex(list,index);
}

extern "C" __declspec(noinline) int DispListCount(DispListRef* list) { return list->recordCount; }
extern "C" int DispListShown(DispListRef* list) { return list->shownCount; }

extern "C" __declspec(noinline) void* DispListIndex(DispListRef* list,int index)
{
    return list && index>=0 && index<list->recordCount?list->order[index]->data:0;
}

extern "C" __declspec(noinline) void DispListSort(DispListRef* list,void* context,int argument,int (*compare)(void*,int,void*,void*))
{
    if(list->recordCount>0) list->changeCount=1;
    list->sortContext=context;
    list->sortArgument=argument;
    list->compare=compare;
}

extern "C" void DispListFilt(DispListRef* list,void* context,int argument,int (*filter)(void*,int,void*))
{
    if(list->recordCount>0) list->changeCount=1;
    list->filterContext=context;
    list->filterArgument=argument;
    list->filter=filter;
}

extern "C" __declspec(noinline) int DispListChange(DispListRef* list,int changed)
{
    if(changed) IncrementListCounter(list->changeCount);
    return list->changeCount>0;
}

extern "C" int DispListDirty(DispListRef* list,int dirty)
{
    if(dirty) IncrementListCounter(list->dirtyCount);
    return list->dirtyCount>0;
}

extern "C" int DispListOrder(DispListRef* list)
{
    if(static_cast<unsigned int>(list->changeCount)+static_cast<unsigned int>(list->dirtyCount)==0) return 0;
    if(!list->changeCount) { list->dirtyCount=0; return 1; }
    DisplayListEntry** accepted=list->order;
    DisplayListEntry** rejected=list->order+list->recordCount;
    for(DisplayListEntry** current=list->order;current!=list->order+list->recordCount;++current) {
        if(list->filter && list->filter(list->filterContext,list->filterArgument,(*current)->data)<=0) *rejected++=*current;
        else *accepted++=*current;
    }
    list->shownCount=static_cast<int>(accepted-list->order);
    for(DisplayListEntry** current=list->order+list->recordCount;current!=rejected;++current) *accepted++=*current;
    list->recordCount=static_cast<int>(accepted-list->order);
    if(list->compare) LobbyMSort(list,list->order,list->shownCount,sizeof(DisplayListEntry*),&DispListCompare);
    list->changeCount=0;
    list->dirtyCount=0;
    return 2;
}

extern "C" __declspec(noinline) void DispListDataSet(DispListRef* list,void* data) { list->data=data; }
extern "C" __declspec(noinline) void* DispListDataGet(DispListRef* list) { return list->data; }

extern "C" void LobbyMSort(void* context,void* objects,int count,int width,int (*compare)(void*,const void*,const void*))
{
    if(count<2) return;
    int automaticRuns[1024];
    unsigned char* automaticFirst[1024];
    unsigned char* automaticSecond[1024];
    unsigned char automaticElement[4096];
    int* runs=automaticRuns;
    unsigned char** first=automaticFirst;
    unsigned char** second=automaticSecond;
    if(count>=1024) {
        runs=static_cast<int*>(LobbyAlloc(count*sizeof(int)));
        first=static_cast<unsigned char**>(LobbyAlloc(count*sizeof(unsigned char*)));
        second=static_cast<unsigned char**>(LobbyAlloc(count*sizeof(unsigned char*)));
    }
    unsigned char* temporary=width<=4096?automaticElement:static_cast<unsigned char*>(LobbyAlloc(width));
    unsigned char* base=static_cast<unsigned char*>(objects);
    int runCount=1;
    runs[0]=1;
    first[0]=base;
    for(int index=1;index<count;++index) {
        first[index]=base+index*width;
        if(compare(context,first[index-1],first[index])<=0) ++runs[runCount-1];
        else runs[runCount++]=1;
    }
    unsigned char** input=first;
    unsigned char** output=second;
    const bool needsPermutation=runCount>1;
    while(runCount>1) {
        int cursor=0,newRunCount=0;
        for(int run=0;run<runCount;run+=2) {
            int left=cursor;
            const int leftEnd=cursor+runs[run];
            int right=leftEnd;
            const int rightEnd=leftEnd+(run+1<runCount?runs[run+1]:0);
            int destination=cursor;
            while(left<leftEnd || right<rightEnd) {
                if(left==leftEnd) output[destination++]=input[right++];
                else if(right==rightEnd) output[destination++]=input[left++];
                else if(compare(context,input[left],input[right])<=0) output[destination++]=input[left++];
                else output[destination++]=input[right++];
            }
            runs[newRunCount++]=rightEnd-cursor;
            cursor=rightEnd;
        }
        runCount=newRunCount;
        std::swap(input,output);
    }
    if(needsPermutation) {
        for(int start=0;start<count;++start) {
            if(!input[start]) continue;
            std::memcpy(temporary,input[start],width);
            int current=start;
            int next=static_cast<int>((input[current]-base)/width);
            while(next!=start) {
                std::memcpy(input[current],input[next],width);
                const int following=static_cast<int>((input[next]-base)/width);
                input[current]=0;
                current=next;
                next=following;
            }
            std::memcpy(input[current],temporary,width);
            input[current]=0;
        }
    }
    if(count>=1024) { LobbyFree(runs); LobbyFree(first); LobbyFree(second); }
    if(width>4096) LobbyFree(temporary);
}

namespace NetworkSockets {
struct CriticalSection
{
    DWORD volatile owner;
    unsigned int recursion;
    LONG claimed;
    CRITICAL_SECTION section;
};

#pragma bss_seg(push, ".bss$N01")
CriticalSection globalCriticalSection;
CriticalSection idleCriticalSection;
unsigned int socketVersion;
HANDLE volatile idleThread;
int volatile idleThreadState=-1;

struct IdleEntry
{
    void (*function)(void*);
    void* context;
};
IdleEntry idleEntries[32];
int idleEntryCount;
#pragma bss_seg(pop)

void Initialize(int priority);
void Shutdown();

void InitializeCriticalSection(CriticalSection* critical)
{
    if(!critical) critical=&globalCriticalSection;
    critical->owner=0;
    critical->recursion=0;
    critical->claimed=0;
    ::InitializeCriticalSection(&critical->section);
}

__forceinline void DestroyLock(CriticalSection* critical)
{
    if(!critical) critical=&globalCriticalSection;
    critical->claimed=0;
    ::DeleteCriticalSection(&critical->section);
}

__declspec(noinline) void DeleteNetworkCriticalSection(CriticalSection* critical)
{
    DestroyLock(critical);
}

__forceinline int TryAcquireNetworkLock(CriticalSection* critical)
{
    if(!critical) critical=&globalCriticalSection;
    const DWORD thread=GetCurrentThreadId();
    if(critical->owner!=thread) {
        if(InterlockedExchange(&critical->claimed,1)) return 0;
        EnterCriticalSection(&critical->section);
        critical->owner=GetCurrentThreadId();
    }
    ++critical->recursion;
    return 1;
}

__declspec(noinline) int TryEnterNetworkCriticalSection(CriticalSection* critical)
{
    return TryAcquireNetworkLock(critical);
}

__declspec(noinline) void EnterNetworkCriticalSection(CriticalSection* critical)
{
    CriticalSection* lock=critical?critical:&globalCriticalSection;
    while(!TryAcquireNetworkLock(critical)) {
        EnterCriticalSection(&lock->section);
        if(!InterlockedExchange(&lock->claimed,1)) {
            lock->owner=GetCurrentThreadId();
            ++lock->recursion;
            return;
        }
        LeaveCriticalSection(&lock->section);
        Sleep(1);
    }
}

__forceinline void ReleaseLock(CriticalSection* critical)
{
    if(!critical) critical=&globalCriticalSection;
    if(critical->recursion>1) { --critical->recursion; return; }
    critical->owner=0;
    critical->recursion=0;
    critical->claimed=0;
    LeaveCriticalSection(&critical->section);
}

__declspec(noinline) void LeaveNetworkCriticalSection(CriticalSection* critical)
{
    ReleaseLock(critical);
}

void AddRuntimeIdle(void (*function)(void*),void* context)
{
    if(!function || !context) return;
    idleEntries[idleEntryCount].function=function;
    idleEntries[idleEntryCount++].context=context;
}

void RemoveRuntimeIdle(void (*function)(void*),void* context)
{
    if(!function || !context) return;
    for(int index=0;index<idleEntryCount;++index) {
        if(idleEntries[index].function==function && idleEntries[index].context==context) {
            idleEntries[index]=IdleEntry();
            return;
        }
    }
}

void WaitForIdleCallbacks()
{
    EnterNetworkCriticalSection(&idleCriticalSection);
    ReleaseLock(&idleCriticalSection);
}

void CallRuntimeIdle()
{
    if(!TryEnterNetworkCriticalSection(&idleCriticalSection)) return;
    for(int index=0;index<idleEntryCount;) {
        IdleEntry& entry=idleEntries[index];
        if(entry.function && entry.context) {
            entry.function(entry.context);
            ++index;
        } else {
            idleEntries[index]=idleEntries[idleEntryCount-1];
            idleEntries[--idleEntryCount]=IdleEntry();
        }
    }
    LeaveNetworkCriticalSection(&idleCriticalSection);
}

DWORD WINAPI IdleThreadMain(void* threadContext)
{
    idleThreadState=1;
    while(idleThread) { CallRuntimeIdle(); Sleep(50); }
    idleThreadState=0;
    return 0;
}

void StartIdleRuntime(int priority)
{
    idleEntryCount=0;
    idleThreadState=-1;
    InitializeCriticalSection(&globalCriticalSection);
    InitializeCriticalSection(&idleCriticalSection);
    idleThread=reinterpret_cast<HANDLE>(std::uintptr_t(1));
    DWORD threadId;
    HANDLE thread=CreateThread(0,0,&IdleThreadMain,0,0,&threadId);
    idleThread=thread;
    if(thread) { SetThreadPriority(thread,priority); CloseHandle(thread); }
}

void StopIdleRuntime()
{
    int state=idleThreadState;
    idleThread=0;
    while(state>0) {
        Sleep(1);
        state=idleThreadState;
    }
    DestroyLock(&globalCriticalSection);
    DestroyLock(&idleCriticalSection);
}

bool ResolveIPv4Address(const char* hostname,in_addr& result)
{
    addrinfo hints={};
    hints.ai_family=AF_INET;
    addrinfo* addresses=0;
    if(getaddrinfo(hostname,0,&hints,&addresses)!=0 || !addresses) return false;
    result=reinterpret_cast<const sockaddr_in*>(addresses->ai_addr)->sin_addr;
    freeaddrinfo(addresses);
    return true;
}

int FindLocalAddress(sockaddr* local,int localLength,const sockaddr* remote,int remoteLength)
{
    if(localLength!=remoteLength) return -1;
    if(remote->sa_family!=AF_INET) { std::memset(local,0,localLength); return -3; }
    std::memcpy(local,remote,localLength);
    sockaddr_in* address=reinterpret_cast<sockaddr_in*>(local);
    const sockaddr_in* destination=reinterpret_cast<const sockaddr_in*>(remote);
    address->sin_addr.s_addr=0;
    SOCKET socket=::socket(AF_INET,SOCK_DGRAM,0);
    if(socket!=INVALID_SOCKET) {
        if(socketVersion>=NETWORK_SOCKET_VERSION_2) {
            sockaddr_in route={};
            DWORD returned;
            if(WSAIoctl(socket,SIO_ROUTING_INTERFACE_QUERY,const_cast<sockaddr*>(remote),remoteLength,
                        &route,sizeof(route),&returned,0,0)>=0) address->sin_addr=route.sin_addr;
            else WSAGetLastError();
            if(ntohl(address->sin_addr.s_addr)==INADDR_LOOPBACK) address->sin_addr=destination->sin_addr;
        }
        if(!address->sin_addr.s_addr && connect(socket,remote,remoteLength)==0) {
            sockaddr_in route;
            int routeLength=localLength;
            if(getsockname(socket,reinterpret_cast<sockaddr*>(&route),&routeLength)==0) address->sin_addr=route.sin_addr;
        }
        if(!address->sin_addr.s_addr) {
            char hostname[256];
            if(gethostname(hostname,sizeof(hostname))==0) ResolveIPv4Address(hostname,address->sin_addr);
        }
        closesocket(socket);
    }
    return 0;
}

unsigned int LocalAddress()
{
    sockaddr_in local={},remote={};
    remote.sin_family=AF_INET;
    remote.sin_port=htons(79);
    remote.sin_addr.s_addr=htonl(NETWORK_VALUE_LOCAL_FALLBACK_ADDRESS);
    FindLocalAddress(reinterpret_cast<sockaddr*>(&local),sizeof(local),reinterpret_cast<sockaddr*>(&remote),sizeof(remote));
    return ntohl(local.sin_addr.s_addr);
}
}

namespace {
int networkOpen,networkConnected,networkOnline;
struct ConnectionIdleEntry
{
    void (*function)(void*,unsigned int);
    void* context;
};
ConnectionIdleEntry connectionIdleEntries[16];
#pragma bss_seg(push, ".bss$N02")
unsigned int nextConnectionIdleTick;
#pragma bss_seg(pop)
char addressText[20];

struct NetworkAdapterInformation
{
    ADAPTER_STATUS adapter;
    NAME_BUFFER names[10];
};

int ReadNetworkAdapterInformation(NetworkAdapterInformation& information)
{
    NCB control={};
    control.ncb_command=NCBRESET;
    for(control.ncb_lana_num=0;Netbios(&control)!=NRC_GOODRET;++control.ncb_lana_num)
        if(control.ncb_lana_num+1>=10) return -1;
    if(control.ncb_lana_num>=10) return -1;
    const UCHAR adapter=control.ncb_lana_num;
    control=NCB();
    const unsigned char callName[17]={'*',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',0};
    std::memcpy(control.ncb_callname,callName,sizeof(control.ncb_callname));
    control.ncb_name[0]=callName[16];
    control.ncb_lana_num=adapter;
    control.ncb_command=NCBASTAT;
    control.ncb_buffer=reinterpret_cast<PUCHAR>(&information);
    control.ncb_length=sizeof(information);
    return Netbios(&control)==NRC_GOODRET?0:-1;
}
}

extern "C" int NetConnStartup(const char* parameters)
{
    if(networkOpen) return -1;
    NetworkSockets::Initialize(2);
    networkOpen=1;
    networkConnected=networkOnline=0;
    return 0;
}

extern "C" int NetConnConnect(const void* configuration,const char* options,int data)
{
    networkConnected=networkOnline=1;
    return 0;
}

extern "C" __declspec(noinline) int NetConnStatus(int kind,void* buffer,int bufferSize)
{
    if(kind==NET_TAG_OPEN) return networkOpen;
    if(networkOpen!=1) return -1;
    if(kind==NET_TAG_ADDRESS) return static_cast<int>(NetworkSockets::LocalAddress());
    if(kind==NET_TAG_BROADBAND) return 1;
    if(kind==NET_TAG_CONNECT) return networkConnected?NET_TAG_NOTIFY_ONLINE:NET_TAG_DISCONNECT_NOTICE;
    if(kind==NET_TAG_MAC_ADDRESS) {
        NetworkAdapterInformation information;

        if(ReadNetworkAdapterInformation(information)<0)
            std::memset(information.adapter.adapter_address,0,sizeof(information.adapter.adapter_address));
        std::memcpy(buffer,information.adapter.adapter_address,sizeof(information.adapter.adapter_address));
        return 1;
    }
    if(kind==NET_TAG_ONLINE) return networkOnline;
    return kind==NET_TAG_TYPE?4:-1;
}

extern "C" __declspec(noinline) int NetConnIdleAdd(void (*function)(void*,unsigned int),void* context)
{
    for(int idleIndex=0;idleIndex<16;++idleIndex) {
        ConnectionIdleEntry& entry=connectionIdleEntries[idleIndex];
        if(entry.function==function && entry.context==context) return -1;
        if(!entry.function) { entry.context=context; entry.function=function; return 0; }
    }
    return -2;
}

extern "C" __declspec(noinline) int NetConnIdleDel(void (*function)(void*,unsigned int),void* context)
{
    for(int idleIndex=0;idleIndex<16;++idleIndex) {
        ConnectionIdleEntry& entry=connectionIdleEntries[idleIndex];
        if(entry.function==function && entry.context==context) { entry=ConnectionIdleEntry(); return 0; }
    }
    return -1;
}

extern "C" __declspec(noinline) void NetConnIdleProcs()
{
    for(int idleIndex=0;idleIndex<16;++idleIndex) {
        ConnectionIdleEntry& entry=connectionIdleEntries[idleIndex];
        if(entry.function) entry.function(entry.context,GetTickCount());
    }
}

extern "C" __declspec(noinline) unsigned int NetTick() { return GetTickCount(); }

extern "C" void NetConnIdle()
{
    if(NetConnStatus(NET_TAG_OPEN,0,0)) {
        if(NetTick()<nextConnectionIdleTick) return;
        nextConnectionIdleTick=NetTick()+5;
    }
    NetConnIdleProcs();
}

extern "C" __declspec(noinline) void NetConnIdleShutdown()
{
    for(int idleIndex=0;idleIndex<16;++idleIndex) {
        ConnectionIdleEntry& entry=connectionIdleEntries[idleIndex];
        if(entry.function) entry=ConnectionIdleEntry();
    }
    nextConnectionIdleTick=0;
}

extern "C" int NetConnShutdown(unsigned int flags)
{
    NetConnIdleShutdown();
    NetworkSockets::Shutdown();
    networkOpen=0;
    return 0;
}

extern "C" __declspec(noinline) unsigned int SocketHtonl(unsigned int value)
{
    return (value>>24)|((value>>8)&0x0000FF00u)|((value<<8)&0x00FF0000u)|(value<<24);
}

extern "C" unsigned int SocketNtohl(unsigned int value) { return SocketHtonl(value); }

extern "C" char* SocketInAddrGetText(unsigned int address)
{
    C99Format::Print(addressText,sizeof(addressText),"%u.%u.%u.%u",address>>24,(address>>16)&255,(address>>8)&255,address&255);
    return addressText;
}

extern "C" int DirtyAddrFromHostAddr(DirtyAddrT* destination,const void* source)
{
    if(!source || (reinterpret_cast<std::uintptr_t>(source)&3)) return 0;
    unsigned int address;
    std::memcpy(&address,source,sizeof(address));

    address=SocketHtonl(address);
    std::sprintf(destination->strMachineAddr,"$%08x",address);
    return 1;
}

extern "C" int DirtyAddrToHostAddr(void* destination,int length,const DirtyAddrT* source)
{
    if(length<4) return 0;
    const unsigned int address=SocketNtohl(static_cast<unsigned int>(std::strtoul(source->strMachineAddr+1,0,16)));
    std::memcpy(destination,&address,sizeof(address));
    return 9;
}

namespace NetworkSockets {
struct Socket
{
    Socket* next;
    Socket* retiredNext;
    int family,type,protocol;
    signed char opened;
    bool imported;
    unsigned short shutdownFlags;
    SOCKET handle;
    sockaddr localAddress,remoteAddress;
    unsigned int callbackMask,callbackTick,callbackInterval;
    void* callbackContext;
    int (*callback)(Socket*,int,void*);
    WSAOVERLAPPED overlapped;
    CriticalSection criticalSection;
    sockaddr receivedAddress;
    DWORD receivedBytes;
    int receiveError,receivedAddressLength;
    DWORD receiveFlags;
    bool readPending;
    char receiveBuffer[576];
};

struct AddressMapping
{
    unsigned int subnet,mask,replacement;
};
#pragma bss_seg(push, ".bss$N01")
Socket* sockets;
Socket* retiredSockets;
AddressMapping* addressMappings;
unsigned int socketLookupConfiguration;
WSAEVENT receiveWakeEvent;
HANDLE volatile receiveThread;
int volatile receiveThreadState;
#pragma bss_seg(pop)

int TranslateSocketResult(int result,int error)
{
    if(result>=0) return result;
    switch(error) {
    case WSAEWOULDBLOCK: case WSAECONNRESET: case WSA_IO_PENDING:return 0;
    case WSAENETUNREACH: case WSAEHOSTUNREACH:return -5;
    case WSAENOTCONN:return -2;
    case WSAECONNREFUSED:return -6;
    case WSAENOTSOCK:return -11;
    default:return -7;
    }
}

const sockaddr* MapAddress(const sockaddr* address,sockaddr& translated)
{
    if(addressMappings) {
        const unsigned int source=ntohl(reinterpret_cast<const sockaddr_in*>(address)->sin_addr.s_addr);
        for(const AddressMapping* entry=addressMappings;entry->replacement;++entry) {
            if((source&entry->mask)==entry->subnet) {
                translated=*address;
                reinterpret_cast<sockaddr_in&>(translated).sin_addr.s_addr=htonl(entry->replacement);
                return &translated;
            }
        }
    }
    return address;
}

void NotifyRead(Socket* socket)
{
    if(socket->type!=SOCK_STREAM) {
        const unsigned int tick=SocketHtonl(GetTickCount());
        std::memcpy(reinterpret_cast<sockaddr_in&>(socket->receivedAddress).sin_zero,&tick,sizeof(tick));
    }
    if(socket->callbackTick!=~0u && socket->callback && (socket->callbackMask&2)) {
        socket->callbackTick=~0u;
        socket->callback(socket,0,socket->callbackContext);
        socket->callbackTick=GetTickCount();
    }
}

void QueueRead(Socket* socket)
{
    if(socket->receivedBytes || socket->readPending) return;
    WSABUF buffer;
    buffer.len=sizeof(socket->receiveBuffer);
    buffer.buf=socket->receiveBuffer;
    socket->receiveFlags=0;
    int result;
    if(socket->type==SOCK_DGRAM) {
        socket->receivedAddressLength=sizeof(socket->receivedAddress);
        result=WSARecvFrom(socket->handle,&buffer,1,&socket->receivedBytes,&socket->receiveFlags,
                           &socket->receivedAddress,&socket->receivedAddressLength,&socket->overlapped,0);
    } else result=WSARecv(socket->handle,&buffer,1,&socket->receivedBytes,&socket->receiveFlags,&socket->overlapped,0);
    if(result) {
        socket->receivedBytes=static_cast<DWORD>(result);
        socket->receiveError=WSAGetLastError();
        if(socket->receiveError==WSA_IO_PENDING) socket->readPending=true;
    } else if(static_cast<int>(socket->receivedBytes)>0) NotifyRead(socket);
}

void IdleSockets(void* context)
{
    Socket** head=static_cast<Socket**>(context);
    unsigned int now=GetTickCount();
    EnterNetworkCriticalSection(0);
    for(Socket* socket=*head;socket;socket=socket->next) {
        if(socket->callbackInterval && socket->callback && socket->callbackTick!=~0u && now-socket->callbackTick>socket->callbackInterval) {
            socket->callbackTick=~0u;
            socket->callback(socket,0,socket->callbackContext);
            now=GetTickCount();
            socket->callbackTick=now;
        }
    }
    while(retiredSockets) {
        Socket* socket=retiredSockets;
        retiredSockets=socket->retiredNext;
        NetFree(socket);
    }
    LeaveNetworkCriticalSection(0);
}

DWORD WINAPI ReceiveThreadMain(void* threadContext)
{
    WSAEVENT events[WSA_MAXIMUM_WAIT_EVENTS]={};
    receiveThreadState=1;
    while(receiveThread) {
        EnterNetworkCriticalSection(0);
        events[0]=receiveWakeEvent;
        DWORD count=1;
        for(Socket* socket=sockets;socket && count<WSA_MAXIMUM_WAIT_EVENTS;socket=socket->next) {
            if(socket->type!=SOCK_DGRAM && socket->type!=SOCK_RAW) continue;
            EnterNetworkCriticalSection(&socket->criticalSection);
            if(static_cast<int>(socket->receivedBytes)<=0) {
                events[count++]=socket->overlapped.hEvent;
                if(socket->readPending) {
                    if(WSAGetOverlappedResult(socket->handle,&socket->overlapped,&socket->receivedBytes,FALSE,&socket->receiveFlags)==TRUE) {
                        socket->readPending=false;
                        NotifyRead(socket);
                    } else if(WSAGetLastError()!=WSA_IO_INCOMPLETE) socket->readPending=false;
                }
                QueueRead(socket);
            }
            LeaveNetworkCriticalSection(&socket->criticalSection);
        }
        LeaveNetworkCriticalSection(0);
        const DWORD event=WSAWaitForMultipleEvents(count,events,FALSE,WSA_INFINITE,FALSE);
        if(event<count) {
            EnterNetworkCriticalSection(0);
            bool exists=false;
            for(Socket* socket=sockets;socket;socket=socket->next)
                if(socket->overlapped.hEvent==events[event]) { exists=true; break; }
            if(!event || exists) WSAResetEvent(events[event]);
            LeaveNetworkCriticalSection(0);
        }
    }
    receiveThreadState=0;
    return 0;
}

static Socket* WrapSocket(SOCKET handle,int family,int type,int protocol)
{
    if(handle==INVALID_SOCKET) {
        handle=::socket(family,type,protocol);
        if(handle==INVALID_SOCKET) return 0;
    }
    Socket* socket=::new(NetAlloc(sizeof(Socket))) Socket;
    std::memset(socket,0,sizeof(*socket));
    socket->handle=handle;
    u_long nonblocking=1;
    ioctlsocket(handle,FIONBIO,&nonblocking);
    if(type==SOCK_DGRAM) setsockopt(handle,SOL_SOCKET,SO_BROADCAST,reinterpret_cast<const char*>(&nonblocking),sizeof(nonblocking));
    socket->family=family;
    socket->type=type;
    socket->protocol=protocol;
    socket->overlapped.hEvent=WSACreateEvent();
    InitializeCriticalSection(&socket->criticalSection);
    EnterNetworkCriticalSection(0);
    socket->next=sockets;
    sockets=socket;
    LeaveNetworkCriticalSection(0);
    return socket;
}

Socket* Open(int family,int type,int protocol)
{
    SOCKET handle=::socket(family,type,protocol);
    return handle==INVALID_SOCKET?0:WrapSocket(handle,family,type,protocol);
}

static int RemoveSocket(Socket* socket)
{
    bool removed=false;
    EnterNetworkCriticalSection(0);
    for(Socket** link=&sockets;*link;link=&(*link)->next) {
        if(*link==socket) { *link=socket->next; removed=true; break; }
    }
    LeaveNetworkCriticalSection(0);
    if(!removed) return -1;
    WaitForIdleCallbacks();
    DeleteNetworkCriticalSection(&socket->criticalSection);
    WSACloseEvent(socket->overlapped.hEvent);
    socket->overlapped.hEvent=0;
    socket->handle=INVALID_SOCKET;
    socket->opened=0;
    EnterNetworkCriticalSection(0);
    socket->retiredNext=retiredSockets;
    retiredSockets=socket;
    LeaveNetworkCriticalSection(0);
    return 0;
}

__declspec(noinline) int Close(Socket* socket)
{
    const SOCKET handle=socket->handle;
    if(RemoveSocket(socket)<0) return -1;
    shutdown(handle,SD_BOTH);
    closesocket(handle);
    return 0;
}

void Release(Socket* socket) { if(socket->imported) RemoveSocket(socket); }

int ShutdownSocket(Socket* socket,int mode)
{
    socket->shutdownFlags|=static_cast<unsigned short>(mode);
    shutdown(socket->handle,mode);
    return 0;
}

void Initialize(int priority)
{
    StartIdleRuntime(priority);
    AddRuntimeIdle(&IdleSockets,&sockets);
    WSADATA data={};
    addressMappings=0;
    socketLookupConfiguration=0;
    WSAStartup(2,&data);
    socketVersion=static_cast<unsigned int>((data.wVersion>>8)|(data.wVersion<<8))&0xFFFFu;
    receiveWakeEvent=CreateEventA(0,FALSE,FALSE,0);
    receiveThread=reinterpret_cast<HANDLE>(std::uintptr_t(1));
    DWORD threadId;
    HANDLE thread=CreateThread(0,0,&ReceiveThreadMain,0,0,&threadId);
    receiveThread=thread;
    if(thread) { SetThreadPriority(thread,priority); CloseHandle(thread); }
}

void Shutdown()
{
    RemoveRuntimeIdle(&IdleSockets,&sockets);
    WaitForIdleCallbacks();
    receiveThread=0;
    WSASetEvent(receiveWakeEvent);
    while(receiveThreadState>0) Sleep(1);
    CloseHandle(receiveWakeEvent);
    receiveWakeEvent=0;
    while(sockets) {
        Socket* socket=sockets;
        const SOCKET handle=socket->handle;
        if(RemoveSocket(socket)>=0) { shutdown(handle,SD_BOTH); closesocket(handle); }
    }
    IdleSockets(&sockets);
    StopIdleRuntime();
    WSACleanup();
}

int Bind(Socket* socket,const sockaddr* address,int length)
{
    const int result=bind(socket->handle,address,length);
    const int translated=TranslateSocketResult(result,WSAGetLastError());
    if(!translated && (socket->type==SOCK_DGRAM || socket->type==SOCK_RAW)) WSASetEvent(receiveWakeEvent);
    return translated;
}

int Connect(Socket* socket,const sockaddr* address,int length)
{
    socket->opened=0;
    sockaddr translated;
    const int result=connect(socket->handle,MapAddress(address,translated),length);
    const int status=TranslateSocketResult(result,WSAGetLastError());
    if(!status && (socket->type==SOCK_DGRAM || socket->type==SOCK_RAW)) WSASetEvent(receiveWakeEvent);
    return status;
}

int Listen(Socket* socket,int backlog)
{
    const int result=listen(socket->handle,backlog);
    return TranslateSocketResult(result,WSAGetLastError());
}

Socket* Accept(Socket* socket,sockaddr* address,int* length)
{
    Socket* result=0;
    if(socket->handle==INVALID_SOCKET) return 0;
    if(address && *length<sizeof(sockaddr)) return 0;
    if(socket->family==AF_INET) {
        SOCKET accepted=accept(socket->handle,address,length);
        if(accepted!=INVALID_SOCKET) result=WrapSocket(accepted,socket->family,socket->type,socket->protocol);
    }
    return result;
}

int Send(Socket* socket,const char* data,int length,int flags,const sockaddr* to,int toLength)
{
    if(socket->type==SOCK_RAW) {
        const int ttl=static_cast<unsigned char>(data[8]);
        setsockopt(socket->handle,IPPROTO_IP,IP_TTL,reinterpret_cast<const char*>(&ttl),sizeof(ttl));
        const int headerLength=(static_cast<unsigned char>(data[0])&15)*4;
        data+=headerLength;
        length-=headerLength;
        if(length<0) length=0;
    }
    EnterNetworkCriticalSection(&socket->criticalSection);
    int result;
    if(to) { sockaddr translated; result=sendto(socket->handle,data,length,0,MapAddress(to,translated),toLength); }
    else result=send(socket->handle,data,length,0);
    LeaveNetworkCriticalSection(&socket->criticalSection);
    return TranslateSocketResult(result,WSAGetLastError());
}

int Receive(Socket* socket,char* data,int length,int flags,sockaddr* from,int* fromLength)
{
    int received=0,error;
    if(socket->type!=SOCK_DGRAM && socket->type!=SOCK_RAW) {
        received=from?recvfrom(socket->handle,data,length,0,from,fromLength):recv(socket->handle,data,length,0);
        if(from && received>0) {
            const unsigned int tick=SocketHtonl(GetTickCount());
            std::memcpy(reinterpret_cast<sockaddr_in*>(from)->sin_zero,&tick,sizeof(tick));
        }
        error=WSAGetLastError();
    } else {
        EnterNetworkCriticalSection(&socket->criticalSection);
        if(!socket->readPending) {
            received=static_cast<int>(socket->receivedBytes);
            if(received && length>0) {
                if(from) { *from=socket->receivedAddress; *fromLength=sizeof(sockaddr); }
                if(received>0) {
                    if(received>length) received=length;
                    std::memcpy(data,socket->receiveBuffer,received);
                    socket->receiveError=0;
                }
                socket->receivedBytes=0;
            }
            if(socket->receiveError!=WSA_IO_PENDING) {
                socket->receiveError=0;
                WSASetEvent(receiveWakeEvent);
            }
        }
        error=socket->receiveError;
        LeaveNetworkCriticalSection(&socket->criticalSection);
    }
    return received?TranslateSocketResult(received,error):-1;
}

int SetCallback(Socket* socket,unsigned int mask,unsigned int interval,void* context,int (*callback)(Socket*,int,void*))
{
    socket->callbackInterval=interval;
    socket->callbackMask=mask;
    socket->callbackContext=context;
    socket->callback=callback;
    return 0;
}

int Status(Socket* socket,int kind,void* buffer,int length)
{
    if(buffer) std::memset(buffer,0,length);
    if(socket->handle==INVALID_SOCKET) return -7;
    if(kind==NET_TAG_BIND) { getsockname(socket->handle,static_cast<sockaddr*>(buffer),&length); return 0; }
    if(kind==NET_TAG_CONNECT || kind==NET_TAG_PEER) { getpeername(socket->handle,static_cast<sockaddr*>(buffer),&length); return 0; }
    if(kind!=NET_TAG_STATUS) return -1;
    if(!socket->opened) {
        fd_set writable,exceptional;
        writable.fd_count=1;
        writable.fd_array[0]=socket->handle;
        exceptional.fd_count=1;
        exceptional.fd_array[0]=socket->handle;
        timeval timeout={};
        if(select(1,0,&writable,&exceptional,&timeout)) {
            if(exceptional.fd_count) socket->opened=-1;
            if(writable.fd_count) socket->opened=1;
        }
    }
    if(socket->opened>0) {
        sockaddr peer;
        int peerLength=sizeof(peer);
        const int result=getpeername(socket->handle,&peer,&peerLength);
        const int error=WSAGetLastError();
        if(result<0) {
            if(error==WSAENOTCONN) socket->opened=-1;
        } else if(result==-2) socket->opened=-1;
    }
    return socket->opened>0;
}

Socket* Import(SOCKET handle)
{
    EnterNetworkCriticalSection(0);
    Socket* socket=sockets;
    while(socket && reinterpret_cast<SOCKET>(socket)!=handle) socket=socket->next;
    LeaveNetworkCriticalSection(0);
    if(socket) return socket;
    int type,length=sizeof(type);
    if(getsockopt(handle,0,SO_TYPE,reinterpret_cast<char*>(&type),&length)==SOCKET_ERROR) return 0;
    socket=WrapSocket(handle,AF_INET,type,0);
    std::memset(&socket->localAddress,0,sizeof(sockaddr));
    length=sizeof(sockaddr);
    if(socket->handle!=INVALID_SOCKET) getsockname(socket->handle,&socket->localAddress,&length);
    std::memset(&socket->remoteAddress,0,sizeof(sockaddr));
    length=sizeof(sockaddr);
    if(socket->handle!=INVALID_SOCKET) getpeername(socket->handle,&socket->remoteAddress,&length);
    socket->imported=true;
    return socket;
}
}

extern "C" __declspec(noinline) unsigned int SocketInTextGetAddr(const char* text)
{
    unsigned int address=0;
    for(int octet=0;octet<4;++octet) {
        unsigned char value=0;
        while(*text>='0' && *text<='9') value=static_cast<unsigned char>(value*10+(*text++-'0'));
        if(*text!=(octet<3?'.':0)) return 0;
        address=(address<<8)|value;
        ++text;
    }
    return address;
}

#include "../NetworkLinkStatus.hpp"
#include <cstddef>

struct CommRef
{
    CommRef* (*Construct)(int,int,int);
    void (*Destroy)(CommRef*);
    int (*Resolve)(CommRef*,const char*,char*,int,char);
    void (*Unresolve)(CommRef*);
    int (*Listen)(CommRef*,const char*);
    int (*Unlisten)(CommRef*);
    int (*Connect)(CommRef*,const char*);
    int (*Unconnect)(CommRef*);
    void (*Callback)(CommRef*,void (*)(CommRef*,int));
    int (*Status)(CommRef*);
    unsigned int (*Tick)(CommRef*);
    int (*Send)(CommRef*,const void*,int,unsigned int);
    int (*Peek)(CommRef*,void*,int,unsigned int*);
    int (*Recv)(CommRef*,void*,int,unsigned int*);
    void (*SendCallback)(CommRef*,void*,int,unsigned int);
    void (*RecvCallback)(CommRef*,void*,int,unsigned int);
    int userValue;
    void* userReference;
    NetworkSockets::Socket* socket;
    char protocol[16];
    unsigned int volatile bytesSent,bytesReceived,packetsSent,packetsReceived,packetsLost;
    unsigned int hostAddress,peerAddress;
    unsigned short hostPort,peerPort;
};

namespace {
int ResolveUnsupportedNetworkName(CommRef* commRef,const char* hostName,char* addressBuffer,int bufferSize,char separator)
{
    return -1;
}

void FinishSynchronousAddressResolution(CommRef* commRef)
{

    return;
}
}

struct NetGameLinkRefT
{
    CommRef* transport;
    int ownsTransport;
    unsigned int lastSendTick,lastSyncReceiveTick,remoteSyncTick,lastSyncSendTick,pingWindowTick;
    int smoothedRoundTripTime,roundTripDeviation;
    NetworkLinkStatistics statistics;
    unsigned int mostRecentSampleTick,historyIndex;
    struct PingHistory { unsigned short minimum,maximum,average,count; } history[32];
    unsigned int intervalPayloadBytes,intervalPackets,lastTransportBytes,lastTransportPackets;
    unsigned char* receiveBuffer;
    int receiveLength,receiveCapacity;
    NetworkSockets::CriticalSection criticalSection;
    int volatile missedCallbacks;
    void* callbackContext;
    void (*callback)(void*,int);
    int pendingNotifications,receiving,sendEnabled;
};

namespace {
unsigned char* PacketPayload(NetGamePacketT* packet)
{
    return reinterpret_cast<unsigned char*>(packet)+offsetof(NetGamePacketT,body);
}

void UpdateLinkActivity(unsigned int volatile& active,unsigned int volatile& idle,
                        unsigned int now,bool recentlyActive)
{
    const unsigned int activeTick=active;
    if(activeTick && now-activeTick>100) { active=0; idle=now; }
    const unsigned int idleTick=idle;
    if(idleTick && now-idleTick>100 && recentlyActive) { idle=0; active=now; }
}

static int SendLinkPacket(NetGameLinkRefT* link,NetGamePacketT* packet)
{
    const unsigned int now=link->transport->Tick(link->transport);
    if(!link->sendEnabled) return 1;
    if(packet->head.len>512) return -1;
    const bool synchronize=(packet->head.kind&NETWORK_PACKET_SYNC_FLAG)!=0 || now-link->lastSyncSendTick>250;
    unsigned char* payload=PacketPayload(packet);
    if(synchronize) {
        NetGamePacketSyncT sync={};
        std::memset(&sync,0,sizeof(sync));
        sync.repl=SocketHtonl(link->remoteSyncTick-link->lastSyncReceiveTick+now);
        sync.echo=SocketHtonl(now);
        sync.late=static_cast<short>(htons(static_cast<unsigned short>(
            (link->smoothedRoundTripTime+link->roundTripDeviation+1)/2)));
        std::memcpy(payload+packet->head.len,&sync,sizeof(sync));
        packet->head.len+=sizeof(sync);
        packet->head.kind|=NETWORK_PACKET_SYNC_FLAG;
    }
    payload[packet->head.len]=packet->head.kind;
    const unsigned int flags=(packet->head.kind&~NETWORK_PACKET_SYNC_FLAG)==6?1:0;
    const int result=link->transport->Send(link->transport,payload,packet->head.len+1,flags);
    if(synchronize) {
        packet->head.len=static_cast<unsigned short>(packet->head.len-sizeof(NetGamePacketSyncT));
        packet->head.kind^=NETWORK_PACKET_SYNC_FLAG;
    }
    if(result>0) {
        link->lastSendTick=now;
        if(synchronize) link->lastSyncSendTick=now;
        link->intervalPayloadBytes+=packet->head.len+1;
        ++link->intervalPackets;
        link->statistics.sentBytes+=packet->head.len+1;
        link->statistics.lastSendTick=now;
        UpdateLinkActivity(link->statistics.sendActiveTick,link->statistics.sendIdleTick,now,true);
    }
    return result;
}

static int ReceiveLinkPacket(NetGameLinkRefT* link)
{
    if(link->receiveCapacity-link->receiveLength<539) return 0;
    NetGamePacketT& packet=*::new(link->receiveBuffer+link->receiveLength) NetGamePacketT;
    unsigned int receivedTick;
    unsigned char* payload=PacketPayload(&packet);
    const int received=link->transport->Recv(link->transport,payload,528,&receivedTick);
    if(received<=0 || received>527) return 0;
    packet.head.len=static_cast<unsigned short>(received);
    const unsigned int now=link->transport->Tick(link->transport);
    link->statistics.tick=now;
    link->statistics.sequence+=1;
    link->statistics.lastReceiveTick=now;
    link->statistics.receivedBytes+=received;
    UpdateLinkActivity(link->statistics.receiveActiveTick,link->statistics.receiveIdleTick,now,true);
    --packet.head.len;
    packet.head.kind=payload[packet.head.len];
    if(packet.head.kind&NETWORK_PACKET_SYNC_FLAG) {
        packet.head.len=static_cast<unsigned short>(packet.head.len-sizeof(NetGamePacketSyncT));
        NetGamePacketSyncT sync;
        std::memcpy(&sync,payload+packet.head.len,sizeof(sync));
        packet.head.kind^=NETWORK_PACKET_SYNC_FLAG;
        int elapsed=static_cast<int>(receivedTick-link->lastSyncReceiveTick);
        if(elapsed<10) elapsed=10;
        link->lastSyncReceiveTick=receivedTick;
        link->remoteSyncTick=SocketNtohl(sync.echo);
        link->statistics.peerLatency=ntohs(static_cast<unsigned short>(sync.late));
        const short roundTrip=static_cast<short>(receivedTick-SocketNtohl(sync.repl));
        if(roundTrip>=0 && roundTrip<=2500) {
            if(elapsed<1024) {
                const int difference=std::abs(static_cast<int>(roundTrip)-link->smoothedRoundTripTime);
                link->roundTripDeviation=(difference*elapsed+link->roundTripDeviation*(1024-elapsed))/1024;
                link->smoothedRoundTripTime=(link->smoothedRoundTripTime*(1024-elapsed)+roundTrip*elapsed)/1024;
            } else {
                link->smoothedRoundTripTime=roundTrip;
                link->roundTripDeviation=0;
            }
            link->statistics.estimatedRoundTripTime=link->smoothedRoundTripTime+link->roundTripDeviation;
            if(receivedTick-link->pingWindowTick>=250) {
                link->pingWindowTick=receivedTick;
                link->historyIndex=(link->historyIndex+1)&31;
                const unsigned short sample=static_cast<unsigned short>(roundTrip);
                const NetGameLinkRefT::PingHistory history={sample,sample,sample,1};
                link->history[link->historyIndex]=history;
            } else {
                NetGameLinkRefT::PingHistory& history=link->history[link->historyIndex];
                if(roundTrip<history.minimum) history.minimum=roundTrip;
                if(roundTrip>history.maximum) history.maximum=roundTrip;
                history.average=static_cast<unsigned short>((history.average*static_cast<int>(history.count)+roundTrip)/(history.count+1));
                ++history.count;
            }
            link->mostRecentSampleTick=receivedTick;
        }
    }
    if(packet.head.kind==1) {
        if(packet.body.echo.count>0) { --packet.body.echo.count; SendLinkPacket(link,&packet); }
        return 1;
    }
    if(packet.head.kind==3) { link->transport->Unconnect(link->transport); return 1; }
    if(packet.head.kind) {
        packet.head.size=(packet.head.len+11)&NETWORK_VALUE_SEQUENCE_LIMIT;
        link->receiveLength+=packet.head.size;
    }
    return 1;
}

void __fastcall UpdateGameLink(NetGameLinkRefT* link)
{
    while(link->receiving<=0) {
        link->receiving=1;
        const int received=ReceiveLinkPacket(link);
        link->receiving=0;
        if(received<=0) break;
        ++link->pendingNotifications;
    }
    link->missedCallbacks=0;
    const unsigned int now=link->transport->Tick(link->transport);
    link->statistics.tick=now;
    link->statistics.sequence+=1;
    const unsigned int interval=now-link->statistics.rateSampleTick;
    if(interval>=1000) {
        link->statistics.payloadBytesPerSecond=link->intervalPayloadBytes*1000u/interval;
        link->intervalPayloadBytes=0;
        link->statistics.packetsPerSecond=link->intervalPackets*1000u/interval;
        link->intervalPackets=0;
        const unsigned int packets=link->transport->packetsSent;
        const unsigned int bytes=link->transport->bytesSent;
        link->statistics.transportBytesPerSecond=((packets-link->lastTransportPackets)*41u-link->lastTransportBytes+bytes)*1000u/interval;
        link->lastTransportBytes=link->transport->bytesSent;
        link->lastTransportPackets=link->transport->packetsSent;
        link->statistics.rateSampleTick=now;
    }
    UpdateLinkActivity(link->statistics.sendActiveTick,link->statistics.sendIdleTick,now,now-link->statistics.lastSendTick<50);
    UpdateLinkActivity(link->statistics.receiveActiveTick,link->statistics.receiveIdleTick,now,now-link->statistics.lastReceiveTick<50);
    if(now-link->lastSendTick>500) {
        const int queued=link->transport->Send(link->transport,0,0,0);
        if(queued>0 && queued<8) {
            NetGamePacketT packet={};
            packet.head.kind=NETWORK_PACKET_SYNC_FLAG;
            SendLinkPacket(link,&packet);
        }
    }
}

void GameLinkTransportCallback(CommRef* transport,int eventFlags)
{
    NetGameLinkRefT* gameLink=static_cast<NetGameLinkRefT*>(transport->userReference);
    if(NetworkSockets::TryEnterNetworkCriticalSection(&gameLink->criticalSection)) {
        UpdateGameLink(gameLink);
        if(gameLink->receiveLength>0 && gameLink->callback && gameLink->pendingNotifications>0) {
            gameLink->pendingNotifications=0;
            gameLink->callback(gameLink->callbackContext,1);
        }
        NetworkSockets::LeaveNetworkCriticalSection(&gameLink->criticalSection);
    } else gameLink->missedCallbacks+=1;
}
}

extern "C" NetGameLinkRefT* NetGameLinkCreate(CommRef* transport,int ownsTransport,int receiveCapacity)
{
    NetGameLinkRefT* gameLink=::new(NetAlloc(sizeof(NetGameLinkRefT))) NetGameLinkRefT;
    std::memset(gameLink,0,sizeof(*gameLink));
    gameLink->transport=transport;
    gameLink->ownsTransport=ownsTransport;
    if(receiveCapacity<4096) receiveCapacity=4096;
    gameLink->receiveBuffer=static_cast<unsigned char*>(NetAlloc(receiveCapacity));
    gameLink->receiveCapacity=receiveCapacity;
    gameLink->smoothedRoundTripTime=0;
    gameLink->roundTripDeviation=0;
    const unsigned int now=transport->Tick(transport);
    gameLink->statistics.connectionStartTick=now;
    gameLink->statistics.sendIdleTick=now;
    gameLink->statistics.receiveIdleTick=now;
    gameLink->statistics.lastReceiveTick=now;
    gameLink->statistics.lastSendTick=now;
    gameLink->statistics.rateSampleTick=now;
    gameLink->statistics.connecting=false;
    gameLink->statistics.active=false;
    for(int i=0;i<32;++i) {
        gameLink->history[i].minimum=200;
        gameLink->history[i].maximum=200;
        gameLink->history[i].average=200;
        gameLink->history[i].count=1;
    }
    NetworkSockets::InitializeCriticalSection(&gameLink->criticalSection);
    transport->userReference=gameLink;
    transport->Callback(transport,&GameLinkTransportCallback);
    gameLink->sendEnabled=1;
    return gameLink;
}

extern "C" void NetGameLinkDestroy(NetGameLinkRefT* link)
{
    link->transport->Callback(link->transport,0);
    if(link->ownsTransport) link->transport->Destroy(link->transport);
    NetFree(link->receiveBuffer);
    NetworkSockets::DeleteNetworkCriticalSection(&link->criticalSection);
    link->~NetGameLinkRefT();
    NetFree(link);
}

extern "C" void NetGameLinkCallback(NetGameLinkRefT* link,void* context,void (*callback)(void*,int))
{
    link->callbackContext=context;
    link->callback=callback;
}

extern "C" NetworkLinkStatistics* NetGameLinkStatus(NetGameLinkRefT* link)
{
    for(;;) {
        const volatile unsigned int sequence=link->statistics.sequence;
        link->statistics.tick=link->transport->Tick(link->transport);
        const unsigned int currentSequence=link->statistics.sequence;
        if(sequence==currentSequence) break;
    }
    const int status=link->transport->Status(link->transport);
    link->statistics.connecting=status==2;
    link->statistics.active=(status==2 || status==3)?1:0;
    link->statistics.transportPacketsSent=link->transport->packetsSent;
    link->statistics.transportPacketsReceived=link->transport->packetsReceived;
    link->statistics.transportPacketsLost=link->transport->packetsLost;
    return &link->statistics;
}

extern "C" int NetGameLinkSend(NetGameLinkRefT* link,NetGamePacketT* packets,int count)
{
    int sent=0;
    NetworkSockets::EnterNetworkCriticalSection(&link->criticalSection);
    while(count>0) {
        NetGamePacketT* packet=packets;
        if(packet->head.kind==3) link->transport->Unconnect(link->transport);
        else if(SendLinkPacket(link,packet)<=0) break;
        packet->head.size=(packet->head.len+27)&NETWORK_VALUE_SEQUENCE_LIMIT;
        sent+=packet->head.size;
        if(count==1) break;
        count-=packet->head.size;
        packets=reinterpret_cast<NetGamePacketT*>(reinterpret_cast<unsigned char*>(packets)+packet->head.size);
    }
    if(link->missedCallbacks>0) UpdateGameLink(link);
    NetworkSockets::LeaveNetworkCriticalSection(&link->criticalSection);
    return sent;
}

extern "C" int NetGameLinkRecv(NetGameLinkRefT* link,NetGamePacketT* packets,int capacity)
{
    NetworkSockets::EnterNetworkCriticalSection(&link->criticalSection);
    if(!link->receiveLength) {
        int received;
        do {
            if(link->receiving>0) break;
            link->receiving=1;
            received=ReceiveLinkPacket(link);
            link->receiving=0;
        } while(received>0);
    }
    if(!link->receiveLength) {
        NetworkSockets::LeaveNetworkCriticalSection(&link->criticalSection);
        return 0;
    }
    int result=0;
    {
        if(capacity==1) std::memcpy(&capacity,link->receiveBuffer,sizeof(capacity));
        if(link->receiveLength<=capacity) {
            result=link->receiveLength;
            if(packets) std::memcpy(packets,link->receiveBuffer,result);
            link->receiveLength=0;
        } else {
            int recordSize;
            std::memcpy(&recordSize,link->receiveBuffer,sizeof(recordSize));
            while(result+recordSize<=capacity) {
                result+=recordSize;
                std::memcpy(&recordSize,link->receiveBuffer+result,sizeof(recordSize));
            }
            if(result>0) {
                if(packets) std::memcpy(packets,link->receiveBuffer,result);
                link->receiveLength-=result;
                std::memmove(link->receiveBuffer,link->receiveBuffer+result,link->receiveLength);
            }
        }
    }
    NetworkSockets::LeaveNetworkCriticalSection(&link->criticalSection);
    return result;
}

extern "C" int NetGameLinkControl(NetGameLinkRefT* link,int selector,int value)
{
    if(selector==NET_TAG_SEND) { link->sendEnabled=value; return 1; }
    if(selector==NET_TAG_SEND_QUEUE || selector==NET_TAG_SEND_LENGTH) {
        const int length=link->transport->Send(link->transport,0,0,0);
        if(selector!=NET_TAG_SEND_QUEUE) return length;
        if(length<=0) return 1;
        return length==1;
    }
    return -1;
}

namespace {
struct DatagramRecord
{
    int length;
    unsigned int tick,sequence,acknowledgement;
};

struct DatagramPacket : DatagramRecord
{

    DatagramPacket() { length=0; tick=sequence=acknowledgement=0; }
    unsigned char data[536];
};

struct DatagramQueue
{
    int stride,capacity;
    unsigned char* storage;
    int volatile write,read,nextToSend;
    int Next(int index) const { return (index+1)%capacity; }
    int Previous(int index) const { return (index+capacity-1)%capacity; }
    DatagramRecord* At(int index) const
    { return reinterpret_cast<DatagramRecord*>(storage+index*stride); }
    void* Payload(int index) const { return At(index)+1; }
};

struct DatagramTransport : CommRef
{
    DatagramTransport* next;
    sockaddr_in peer;
    int state;
    unsigned int connectionId;
    DatagramQueue incoming,outgoing;
    unsigned int nextReceiveSequence,nextUnreliableReceiveSequence,acknowledgedReceiveSequence,pendingAcknowledgementBytes;
    unsigned int nextSendSequence,nextUnreliableSendSequence;
    int lastSocketError;
    unsigned int lastSendTick,lastReceiveTick,lastIdleCallbackTick;
    int callbackDepth;
    unsigned int eventFlags;
    void (*eventCallback)(CommRef*,int);
};

DatagramTransport* datagramTransports;
NetworkSockets::CriticalSection datagramCriticalSection;
int volatile deferredDatagramCallbacks;
unsigned int datagramRedundancyLimit=DATAGRAM_INITIAL_REDUNDANCY_LIMIT;

bool SameDatagramAddress(const sockaddr_in& left,const sockaddr_in& right)
{
    return left.sin_family==right.sin_family && left.sin_port==right.sin_port &&
           left.sin_addr.s_addr==right.sin_addr.s_addr;
}

unsigned int ParseConnectionAddress(unsigned int& address,unsigned int& firstPort,
                                    unsigned int* secondPort,const char* text)
{
    while(static_cast<signed char>(*text)>0 && static_cast<signed char>(*text)<=32) ++text;
    address=0;
    while((*text>='0' && *text<='9') || *text=='.') {
        if(*text=='.') address<<=8;
        else address+=9u*(address&255u)+static_cast<unsigned int>(*text-'0');
        ++text;
    }
    unsigned int result=address?1:0;
    while(*text && *text!=':') ++text;
    struct Port { static unsigned int Parse(const char*& text,unsigned int& result,unsigned int flag) {
        unsigned int value=0;
        if(*text==':') {
            ++text;
            while(*text>='0' && *text<='9') value=value*10u+static_cast<unsigned int>(*text++-'0');
            result|=flag;
        }
        return value;
    } };
    firstPort=Port::Parse(text,result,2);
    if(secondPort) *secondPort=Port::Parse(text,result,4);
    return result;
}

void SetDatagramConnectionId(DatagramTransport* transport,const char* text)
{
    const char* suffix=std::strchr(text,'#');
    if(!suffix) return;
    unsigned int value=0;
    while(*suffix) {
        value=(value<<5)^static_cast<unsigned int>(static_cast<int>(value)>>27)^static_cast<unsigned int>(static_cast<signed char>(*suffix++));
    }
    transport->connectionId=value;
}

void ResetDatagramQueues(DatagramTransport* transport)
{
    transport->outgoing.write=transport->outgoing.read=transport->outgoing.nextToSend=0;
    transport->incoming.write=transport->incoming.read=0;
    transport->nextSendSequence=transport->nextReceiveSequence=256;
    transport->nextUnreliableSendSequence=transport->nextUnreliableReceiveSequence=128;
    transport->pendingAcknowledgementBytes=0;
    transport->lastSendTick=GetTickCount()-5000;
    transport->lastReceiveTick=GetTickCount()-5000;
}

int SendDatagram(DatagramTransport* transport,DatagramRecord* packet)
{
    const int size=packet->length+8;
    const int result=NetworkSockets::Send(transport->socket,reinterpret_cast<const char*>(&packet->sequence),size,0,
                                         reinterpret_cast<sockaddr*>(&transport->peer),sizeof(transport->peer));
    if(result!=size) { transport->lastSocketError=result; return -1; }
    transport->lastSendTick=GetTickCount();
    transport->bytesSent+=size;
    transport->packetsSent+=1;
    if(packet->sequence>=256) transport->pendingAcknowledgementBytes=0;
    return result;
}

int StopDatagramConnection(DatagramTransport* transport)
{
    if(transport->state==4) {
        DatagramPacket packet=DatagramPacket();
        packet.sequence=3;
        packet.acknowledgement=transport->connectionId;
        SendDatagram(transport,&packet);
    }
    transport->connectionId=0;
    transport->state=5;
    return 0;
}

void UpdateDatagramEndpoints(DatagramTransport* transport,const sockaddr_in& peer)
{
    transport->peerAddress=ntohl(peer.sin_addr.s_addr);
    transport->peerPort=ntohs(peer.sin_port);
    sockaddr_in local={};
    NetworkSockets::Status(transport->socket,NET_TAG_BIND,&local,sizeof(local));
    transport->hostAddress=NetworkSockets::LocalAddress();
    transport->hostPort=ntohs(local.sin_port);
}

void HandleDatagramHandshake(DatagramTransport* transport,DatagramRecord* packet,const sockaddr_in& source)
{
    if(packet->length) return;
    if(packet->acknowledgement!=transport->connectionId) {
        if(packet->sequence==1) transport->state=5;
        return;
    }
    transport->lastReceiveTick=GetTickCount()-1000;
    switch(packet->sequence) {
    case 1:
        UpdateDatagramEndpoints(transport,source);
        packet->sequence=2;
        SendDatagram(transport,packet);
        break;
    case 2:
        if(transport->state==2) { UpdateDatagramEndpoints(transport,source); transport->state=4; }
        break;
    case 3:
        if(transport->state==4) transport->state=5;
        break;
    }
}

void FlushDatagramQueue(DatagramTransport* transport)
{
    DatagramQueue& queue=transport->outgoing;
    int budget=2048;
    for(int index=queue.read;index!=queue.nextToSend;index=queue.Next(index)) budget-=queue.At(index)->length;
    if(queue.read!=queue.nextToSend) {
        if(budget<256 && GetTickCount()-transport->lastSendTick>250) budget=256;
        if(budget<=0) return;
    }
    while(budget>0) {
        int available=budget<536?budget:536;
        int selected=0;
        while(available>0 && queue.nextToSend!=queue.write) {
            const int index=queue.nextToSend;
            DatagramRecord* packet=queue.At(index);
            available-=packet->length+1;
            if(selected>0 && available<=0) break;
            queue.nextToSend=queue.Next(index);
            ++selected;
            if(packet->length>250 || selected>=8) break;
        }
        if(!selected) break;
        int index=queue.Previous(queue.nextToSend);
        DatagramPacket packet=DatagramPacket();
        DatagramRecord* base=queue.At(index);
        std::memcpy(&packet,base,sizeof(DatagramRecord)+base->length);
        struct Packet { static void Append(DatagramTransport* transport,DatagramQueue& queue,DatagramPacket& packet,int previous) {
            DatagramRecord* record=queue.At(previous);
            if(transport->SendCallback) transport->SendCallback(transport,queue.Payload(previous),record->length,0);
            packet.sequence+=DATAGRAM_EXTRA_PACKET_STEP;
            std::memcpy(packet.data+packet.length,queue.Payload(previous),record->length);
            packet.length+=record->length;
            packet.data[packet.length++]=static_cast<unsigned char>(record->length);
        } };
        while(--selected>0) { index=queue.Previous(index); Packet::Append(transport,queue,packet,index); }
        while(index!=queue.read && packet.sequence<=datagramRedundancyLimit) {
            const int previous=queue.Previous(index);
            if(packet.length+queue.At(previous)->length>64) break;
            Packet::Append(transport,queue,packet,previous);
            index=previous;
        }
        if(index==queue.read) datagramRedundancyLimit=DATAGRAM_INITIAL_REDUNDANCY_LIMIT;
        else if(datagramRedundancyLimit<DATAGRAM_REDUNDANCY_HIGH_BIT) datagramRedundancyLimit+=datagramRedundancyLimit;
        else datagramRedundancyLimit=DATAGRAM_MAX_REDUNDANCY;
        transport->acknowledgedReceiveSequence=transport->nextReceiveSequence;
        packet.acknowledgement=transport->nextReceiveSequence-1;
        if(SendDatagram(transport,&packet)<0) break;
        budget-=packet.length;
    }
}

void AcknowledgeDatagrams(DatagramTransport* transport,const DatagramRecord* packet)
{
    const bool resend=packet->sequence==4;
    const unsigned int acknowledged=packet->acknowledgement-(resend?1u:0u);
    DatagramQueue& queue=transport->outgoing;
    while(queue.read!=queue.write) {
        const int index=queue.read;
        if(acknowledged<queue.At(index)->sequence) break;
        if(queue.nextToSend==index) queue.nextToSend=queue.Next(index);
        queue.read=queue.Next(index);
    }
    if(resend) { queue.nextToSend=queue.read; FlushDatagramQueue(transport); }
}

int StoreDatagram(DatagramTransport* transport,DatagramRecord* packet)
{
    DatagramQueue& queue=transport->incoming;
    const int writeIndex=queue.write;
    if(queue.Next(writeIndex)==queue.read) return 2;
    const unsigned int sequence=packet->sequence;
    if(sequence>=128 && sequence<256) {
        const int freeSlots=(queue.capacity-queue.Next(writeIndex)+queue.read)%queue.capacity;
        const unsigned int gap=(sequence-transport->nextUnreliableReceiveSequence)&127;
        if(sequence>transport->nextUnreliableReceiveSequence || gap<32) transport->packetsLost+=gap;
        transport->nextUnreliableReceiveSequence=sequence+1;
        if(transport->nextUnreliableReceiveSequence>=256) transport->nextUnreliableReceiveSequence-=128;
        if(freeSlots<=4) return 2;
    } else {
        if(sequence<transport->nextReceiveSequence) return 0;
        if(sequence>transport->nextReceiveSequence) {
            transport->packetsLost+=sequence-transport->nextReceiveSequence;
            packet->length=0;
            packet->sequence=4;
            packet->acknowledgement=transport->nextReceiveSequence;
            SendDatagram(transport,packet);
            return -1;
        }
        if(!packet->length) return 0;
    }
    DatagramRecord* record=queue.At(writeIndex);
    std::memcpy(record,packet,sizeof(DatagramRecord)+packet->length);
    ++transport->callbackDepth;
    queue.write=queue.Next(writeIndex);
    if(packet->sequence>=256) {
        ++transport->nextReceiveSequence;
        transport->pendingAcknowledgementBytes+=record->length;
    }
    transport->eventFlags|=1;
    if(transport->RecvCallback) transport->RecvCallback(transport,queue.Payload(writeIndex),record->length,record->tick);
    --transport->callbackDepth;
    return 1;
}

void SendDatagramAcknowledgement(DatagramTransport* transport)
{
    DatagramQueue& queue=transport->outgoing;
    if(queue.read!=queue.write && queue.nextToSend==queue.write) {
        queue.nextToSend=queue.Previous(queue.nextToSend);
        FlushDatagramQueue(transport);
    } else {
        DatagramPacket packet=DatagramPacket();
        packet.sequence=transport->nextSendSequence;
        transport->acknowledgedReceiveSequence=transport->nextReceiveSequence;
        packet.acknowledgement=transport->nextReceiveSequence-1;
        SendDatagram(transport,&packet);
    }
}

int PumpDatagrams()
{
    DatagramPacket packet=DatagramPacket();
    packet.length=-1;
    sockaddr_in source={};
    NetworkSockets::Socket* previousSocket=0;
    NetworkSockets::Socket* receivedSocket=0;
    int receivedAny=0;
    for(DatagramTransport* transport=datagramTransports;transport;transport=transport->next) {
        if(!transport->socket || transport->socket==previousSocket) continue;
        previousSocket=transport->socket;
        int sourceLength=sizeof(source);
        const int received=NetworkSockets::Receive(previousSocket,reinterpret_cast<char*>(&packet.sequence),544,0,
                                reinterpret_cast<sockaddr*>(&source),&sourceLength);
        receivedSocket=previousSocket;
        if(received>0) {
            packet.length=received-8;
            unsigned int timestamp;
            std::memcpy(&timestamp,source.sin_zero,sizeof(timestamp));
            packet.tick=ntohl(timestamp);
            receivedAny=1;
            break;
        }
    }
    DatagramTransport* listener=0;
    for(DatagramTransport* transport=datagramTransports;transport;transport=transport->next) {
        unsigned int now=GetTickCount();
        if(!listener && transport->socket==receivedSocket && transport->state==3 &&
           packet.length==0 && packet.sequence==1 && packet.acknowledgement==transport->connectionId) listener=transport;
        if(packet.length>=0 && transport->state!=3 && transport->state!=5 &&
           transport->socket==receivedSocket && SameDatagramAddress(transport->peer,source)) {
            transport->bytesReceived+=packet.length;
            transport->packetsReceived+=1;
            if(packet.sequence==1 || packet.sequence==2 || packet.sequence==3) HandleDatagramHandshake(transport,&packet,source);
            else if(transport->state==4) {
                transport->lastReceiveTick=packet.tick;
                if(packet.sequence==4) AcknowledgeDatagrams(transport,&packet);
                else if(packet.sequence>DATAGRAM_EXTRA_PACKET_STEP) {
                    int remaining=packet.sequence>>28;
                    DatagramPacket part=DatagramPacket();
                    part.tick=packet.tick;
                    part.sequence=(packet.sequence&DATAGRAM_SEQUENCE_MASK)-remaining;
                    part.acknowledgement=packet.acknowledgement;
                    while(remaining>=0) {
                        if(remaining>0) part.length=packet.data[--packet.length];
                        else part.length=packet.length;
                        packet.length-=part.length;
                        std::memcpy(part.data,packet.data+packet.length,part.length);
                        AcknowledgeDatagrams(transport,&part);
                        if(StoreDatagram(transport,&part)<0) remaining=0;
                        ++part.sequence;
                        --remaining;
                    }
                } else {
                    AcknowledgeDatagrams(transport,&packet);
                    StoreDatagram(transport,&packet);
                }
            }
            packet.length=-1;
        }
        if(transport->state==2 && now-transport->lastSendTick>1000) {
            DatagramPacket request=DatagramPacket();
            request.sequence=1;
            request.acknowledgement=transport->connectionId;
            SendDatagram(transport,&request);
        }
        if(transport->state==4 && transport->outgoing.nextToSend!=transport->outgoing.write) FlushDatagramQueue(transport);
        if(transport->state==4 && now-transport->lastReceiveTick>120000 && now-transport->lastSendTick<2000) StopDatagramConnection(transport);
        if(transport->state==3 && transport->peer.sin_family==AF_INET && now>transport->lastSendTick+1000) {
            DatagramPacket discovery=DatagramPacket();
            discovery.sequence=5;
            discovery.acknowledgement=transport->connectionId;
            SendDatagram(transport,&discovery);
        }
        if(!transport->eventFlags && now>transport->lastIdleCallbackTick+250) {
            transport->lastIdleCallbackTick=now;
            transport->eventFlags=4;
        }
        if(!transport->callbackDepth && transport->eventFlags) {
            ++transport->callbackDepth;
            if(transport->eventCallback) transport->eventCallback(transport,transport->eventFlags);
            --transport->callbackDepth;
            transport->eventFlags=0;
            now=GetTickCount();
        }
        if(transport->state==4 && transport->outgoing.nextToSend==transport->outgoing.write) {
            const unsigned int elapsed=now-transport->lastSendTick;
            if((elapsed>100 && (transport->acknowledgedReceiveSequence!=transport->nextReceiveSequence ||
                               transport->outgoing.write!=transport->outgoing.read)) ||
                elapsed>2500 || transport->pendingAcknowledgementBytes>=2048) {
                transport->pendingAcknowledgementBytes=0;
                SendDatagramAcknowledgement(transport);
            }
        }
    }
    if(packet.length>=0 && packet.sequence==5 && source.sin_family==AF_INET) {
        for(DatagramTransport* transport=datagramTransports;transport;transport=transport->next) {
            if(transport->state==2 && transport->peer.sin_family==AF_INET &&
               transport->connectionId==packet.acknowledgement && transport->socket==receivedSocket &&
               transport->peer.sin_addr.s_addr==source.sin_addr.s_addr) {
                transport->peer=source;
                break;
            }
        }
    }
    if(listener && packet.length==0 && listener->connectionId==packet.acknowledgement &&
       (!listener->peer.sin_addr.s_addr || listener->peer.sin_addr.s_addr==source.sin_addr.s_addr)) {
        listener->peer=source;
        listener->state=4;
        HandleDatagramHandshake(listener,&packet,source);
    }
    return receivedAny;
}

int DatagramSocketCallback(NetworkSockets::Socket* socket,int eventFlags,void* context)
{
    if(NetworkSockets::TryEnterNetworkCriticalSection(&datagramCriticalSection)) {
        while(PumpDatagrams()>0) {}
        deferredDatagramCallbacks=0;
        NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
    } else deferredDatagramCallbacks+=1;
    return 0;
}

void RegisterDatagramTransport(DatagramTransport* transport)
{
    if(!datagramTransports) {
        NetworkSockets::InitializeCriticalSection(&datagramCriticalSection);
        deferredDatagramCallbacks=0;
    }
    NetworkSockets::EnterNetworkCriticalSection(&datagramCriticalSection);
    transport->next=datagramTransports;
    datagramTransports=transport;
    NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
}

void DestroyDatagramTransport(CommRef* reference)
{
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    NetworkSockets::EnterNetworkCriticalSection(&datagramCriticalSection);
    DatagramTransport** link=&datagramTransports;
    while(*link!=transport) link=&(*link)->next;
    *link=transport->next;
    NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
    if(transport->state==4) StopDatagramConnection(transport);
    if(transport->socket) {
        DatagramTransport* other=datagramTransports;
        while(other && other->socket!=transport->socket) other=other->next;
        if(!other) { NetworkSockets::Close(transport->socket); transport->socket=0; }
    }

    if(!datagramTransports) NetworkSockets::DeleteNetworkCriticalSection(&datagramCriticalSection);
    NetFree(transport->incoming.storage);
    NetFree(transport->outgoing.storage);
    transport->~DatagramTransport();
    NetFree(transport);
}

void SetDatagramCallback(CommRef* reference,void (*callback)(CommRef*,int))
{
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    NetworkSockets::EnterNetworkCriticalSection(&datagramCriticalSection);
    transport->eventFlags|=2;
    transport->eventCallback=callback;
    NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
}

int DisconnectDatagramTransport(CommRef* reference)
{
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    if(transport->state==3) transport->socket=0;
    if(transport->socket) {
        StopDatagramConnection(transport);
        NetworkSockets::Close(transport->socket);
        transport->socket=0;
    }
    transport->state=1;
    return 0;
}

int DatagramTransportStatus(CommRef* reference)
{
    switch(static_cast<DatagramTransport*>(reference)->state) {
    case 2:case 3:return 2;
    case 1:case 5:return 1;
    case 4:return 3;
    default:return 4;
    }
}

unsigned int DatagramTransportTick(CommRef* commRef) { return GetTickCount(); }

int PeekDatagram(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    DatagramQueue& queue=static_cast<DatagramTransport*>(reference)->incoming;
    const int read=queue.read;
    if(read==queue.write) return -7;
    DatagramRecord* record=queue.At(read);
    std::memcpy(output,queue.Payload(read),record->length<capacity?record->length:capacity);
    if(tick) *tick=record->tick;
    return record->length;
}

int ReceiveDatagram(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    const int result=PeekDatagram(transport,output,capacity,tick);
    if(result>=0) transport->incoming.read=transport->incoming.Next(transport->incoming.read);
    return result;
}

int QueueDatagram(CommRef* reference,const void* input,int length,unsigned int flags)
{
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    if(transport->state!=4) return -2;
    DatagramQueue& queue=transport->outgoing;
    const int write=queue.write;
    if(queue.Next(write)==queue.read) return 0;
    if(length>queue.stride-16) return -6;
    if(!length) return (queue.capacity-queue.read+write)%queue.capacity+1;
    DatagramRecord* record=queue.At(write);
    record->length=length;
    std::memcpy(queue.Payload(write),input,length);
    record->tick=GetTickCount();
    if(flags&1) {
        NetworkSockets::EnterNetworkCriticalSection(&datagramCriticalSection);
        record->sequence=transport->nextUnreliableSendSequence;
        record->acknowledgement=transport->nextReceiveSequence-1;
        SendDatagram(transport,record);
        if(++transport->nextUnreliableSendSequence>=256) transport->nextUnreliableSendSequence=128;
        NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
        return 1;
    }
    record->sequence=transport->nextSendSequence++;
    record->acknowledgement=transport->nextReceiveSequence-1;
    queue.write=queue.Next(write);
    const int pending=(queue.write-queue.read+queue.capacity)%queue.capacity;
    if(pending<16) {
        NetworkSockets::EnterNetworkCriticalSection(&datagramCriticalSection);
        FlushDatagramQueue(transport);
        if(deferredDatagramCallbacks) { while(PumpDatagrams()>0) {} deferredDatagramCallbacks=0; }
        NetworkSockets::LeaveNetworkCriticalSection(&datagramCriticalSection);
    }
    return pending>0?pending:1;
}

int BindDatagramListener(DatagramTransport* transport,NetworkSockets::Socket* socket,const sockaddr_in& local)
{
    if(transport->state!=1) { NetworkSockets::Close(socket); return -2; }
    transport->socket=0;
    ResetDatagramQueues(transport);
    transport->peer=sockaddr_in();
    for(DatagramTransport* other=datagramTransports;other;other=other->next) {
        sockaddr_in bound={};
        if(other!=transport && other->socket &&
           NetworkSockets::Status(other->socket,NET_TAG_BIND,&bound,sizeof(bound))>=0 && SameDatagramAddress(local,bound)) {
            transport->socket=other->socket;
            NetworkSockets::Close(socket);
            transport->state=3;
            return 0;
        }
    }
    const int result=NetworkSockets::Bind(socket,reinterpret_cast<const sockaddr*>(&local),sizeof(local));
    if(result<0) {
        transport->state=0;
        NetworkSockets::Close(socket);
        return result==-11?-9:-5;
    }
    transport->socket=socket;
    NetworkSockets::SetCallback(socket,2,100,0,&DatagramSocketCallback);
    transport->state=3;
    return 0;
}

int ListenDatagramTransport(CommRef* reference,const char* text)
{
    unsigned int address,localPort,peerPort;
    if(!(ParseConnectionAddress(address,localPort,&peerPort,text)&2)) return -3;
    NetworkSockets::Socket* socket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
    if(!socket) return -4;
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(static_cast<unsigned short>(localPort));
    const int result=BindDatagramListener(transport,socket,local);
    SetDatagramConnectionId(transport,text);
    if(!result && address) {
        transport->peer=sockaddr_in();
        transport->peer.sin_family=AF_INET;
        transport->peer.sin_port=htons(static_cast<unsigned short>(peerPort?peerPort:localPort+1));
        transport->peer.sin_addr.s_addr=htonl(address);
    }
    transport->lastSocketError=0;
    return result;
}

int ConnectDatagramTransport(CommRef* reference,const char* text)
{
    unsigned int address,localPort,peerPort;
    if((ParseConnectionAddress(address,localPort,&peerPort,text)&3)!=3) return -3;
    if(!peerPort) { peerPort=localPort; ++localPort; }
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(static_cast<unsigned short>(localPort));
    DatagramTransport* transport=static_cast<DatagramTransport*>(reference);
    SetDatagramConnectionId(transport,text);
    NetworkSockets::Socket* socket=0;
    for(DatagramTransport* other=datagramTransports;other;other=other->next) {
        sockaddr_in bound={};
        if(other!=transport && other->socket && NetworkSockets::Status(other->socket,NET_TAG_BIND,&bound,sizeof(bound))>=0 &&
           SameDatagramAddress(local,bound)) { socket=other->socket; break; }
    }
    if(!socket) {
        socket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
        if(!socket) return -4;
        if(NetworkSockets::Bind(socket,reinterpret_cast<sockaddr*>(&local),sizeof(local))<0) {
            local.sin_port=0;
            if(NetworkSockets::Bind(socket,reinterpret_cast<sockaddr*>(&local),sizeof(local))<0) {
                NetworkSockets::Close(socket);
                return -5;
            }
        }
    }
    transport->lastSocketError=0;
    if(transport->state!=1) { NetworkSockets::Close(socket); return -2; }
    transport->socket=0;
    ResetDatagramQueues(transport);
    transport->peer=sockaddr_in();
    transport->peer.sin_family=AF_INET;
    transport->peer.sin_port=htons(static_cast<unsigned short>(peerPort));
    transport->peer.sin_addr.s_addr=htonl(address);
    transport->socket=socket;
    NetworkSockets::SetCallback(socket,2,100,0,&DatagramSocketCallback);
    transport->state=2;
    return 0;
}

CommRef* CreateDatagramTransport(int maximumWidth,int inputCount,int outputCount)
{
    void* memory=NetAlloc(sizeof(DatagramTransport));
    if(!memory) return 0;
    std::memset(memory,0,sizeof(DatagramTransport));
    DatagramTransport* transport=::new(memory) DatagramTransport();
    transport->Construct=&CreateDatagramTransport;
    transport->Resolve=&ResolveUnsupportedNetworkName;
    transport->Unresolve=&FinishSynchronousAddressResolution;
    transport->Unlisten=&DisconnectDatagramTransport;
    std::memcpy(transport->protocol,"UDP ",sizeof("UDP "));
    transport->Destroy=&DestroyDatagramTransport;
    transport->Listen=&ListenDatagramTransport;
    transport->Connect=&ConnectDatagramTransport;
    transport->Unconnect=&DisconnectDatagramTransport;
    transport->Callback=&SetDatagramCallback;
    transport->Status=&DatagramTransportStatus;
    transport->Tick=&DatagramTransportTick;
    transport->Send=&QueueDatagram;
    transport->Peek=&PeekDatagram;
    transport->Recv=&ReceiveDatagram;
    const int stride=(maximumWidth+19)&NETWORK_VALUE_SEQUENCE_LIMIT;
    transport->incoming.stride=transport->outgoing.stride=stride;
    transport->incoming.capacity=inputCount;
    transport->outgoing.capacity=outputCount;
    transport->incoming.storage=static_cast<unsigned char*>(NetAlloc(stride*inputCount));
    transport->outgoing.storage=static_cast<unsigned char*>(NetAlloc(stride*outputCount));
    for(int index=0;index<inputCount;++index) ::new(transport->incoming.At(index)) DatagramRecord;
    for(int index=0;index<outputCount;++index) ::new(transport->outgoing.At(index)) DatagramRecord;
    transport->state=1;
    RegisterDatagramTransport(transport);
    return transport;
}
}

namespace {
__declspec(noinline) int CopyLobbyText(char* output,int capacity,const char* input)
{
    int remaining=capacity;
    while(remaining>1 && *input) {
        *output++=*input++;
        --remaining;
    }
    if(remaining>0) *output=0;
    return capacity-remaining;
}

void CopyFixedNetworkField(char* destination,const char* source,std::size_t width)
{
    std::size_t copied=0;
    while(copied<width && source[copied]) {
        destination[copied]=source[copied];
        ++copied;
    }
    if(copied<width) std::memset(destination+copied,0,width-copied);
}

struct AdvertisementMessage
{
    char signature[3];
    unsigned char interval;
    unsigned int instanceId;
    char kind[32],name[32],note[192],address[120];
};

struct AdvertisementRecord
{
    AdvertisementMessage message;
    unsigned int deadline;
    char sourceText[16];
    unsigned int sourceAddress,routeAddress;
    int local;
    AdvertisementRecord* next;
};

struct AdvertisementService
{
    NetworkSockets::CriticalSection criticalSection;
    AdvertisementRecord* published;
    AdvertisementRecord* cache;
    int cacheCount,pendingQueries;
    NetworkSockets::Socket* socket;
    sockaddr_in broadcast;
    unsigned int generation;
};

AdvertisementService* advertisementService;
int advertisementReferences;

int CompareAdvertisementText(const char* left,const char* right)
{
    for(;;) {
        signed char leftChar=*left++,rightChar=*right++;
        if(leftChar>='A' && leftChar<='Z') leftChar^=32;
        if(rightChar>='A' && rightChar<='Z') rightChar^=32;
        const int difference=leftChar-rightChar;
        if(!leftChar || difference) return difference;
    }
}

void SendAdvertisementQuery(AdvertisementService* service)
{
    AdvertisementMessage message={};
    message.signature[0]='g';message.signature[1]='E';message.signature[2]='A';
    message.kind[0]='?';
    NetworkSockets::Send(service->socket,reinterpret_cast<const char*>(&message),sizeof(message),0,
                         reinterpret_cast<sockaddr*>(&service->broadcast),sizeof(service->broadcast));
}

int AdvertisementSocketCallback(NetworkSockets::Socket* sourceSocket,int eventFlags,void* context)
{
    AdvertisementService* service=static_cast<AdvertisementService*>(context);
    if(!NetworkSockets::TryEnterNetworkCriticalSection(&service->criticalSection)) return 0;
    while(service->socket) {
        if(service->pendingQueries>0) { service->pendingQueries=0; SendAdvertisementQuery(service); }
        AdvertisementMessage message={};
        sockaddr_in source={};
        int sourceLength=sizeof(source);
        const int received=NetworkSockets::Receive(service->socket,reinterpret_cast<char*>(&message),sizeof(message),0,
                                                    reinterpret_cast<sockaddr*>(&source),&sourceLength);
        if(received<=0 || !message.kind[0]) break;
        sockaddr_in route={};
        NetworkSockets::FindLocalAddress(reinterpret_cast<sockaddr*>(&route),sizeof(route),
                                        reinterpret_cast<sockaddr*>(&source),sizeof(source));
        const bool local=SameDatagramAddress(route,source) && route.sin_family==AF_INET;
        if(message.signature[0]!='g' || message.signature[1]!='E' || message.signature[2]!='A') continue;
        if(message.kind[0]=='?' && !message.kind[1]) {
            const unsigned int deadline=GetTickCount()+1000;
            for(AdvertisementRecord* record=service->published;record;record=record->next)
                if(record->deadline>deadline) record->deadline=deadline;
            continue;
        }
        if(!message.name[0]) continue;
        AdvertisementRecord* freeRecord=0;
        AdvertisementRecord* record=0;
        for(int index=0;index<service->cacheCount;++index) {
            AdvertisementRecord* candidate=service->cache+index;
            if(!freeRecord && !candidate->message.name[0]) freeRecord=candidate;
            if(!CompareAdvertisementText(message.kind,candidate->message.kind) &&
               !CompareAdvertisementText(message.name,candidate->message.name) &&
               message.instanceId==candidate->message.instanceId) { record=candidate; break; }
        }
        if(!record && freeRecord) {
            record=freeRecord;
            *record=AdvertisementRecord();
            record->message.instanceId=message.instanceId;
            CopyLobbyText(record->message.kind,sizeof(record->message.kind),message.kind);
            CopyLobbyText(record->message.name,sizeof(record->message.name),message.name);
            CopyLobbyText(record->message.note,sizeof(record->message.note),message.note);
            ++service->generation;
        }
        if(record) {
            CopyLobbyText(record->message.address,sizeof(record->message.address),message.address);
            CopyLobbyText(record->message.note,sizeof(record->message.note),message.note);
            record->deadline=GetTickCount()+message.interval*2000u+1000u;
            record->local=local;
            record->sourceAddress=ntohl(source.sin_addr.s_addr);
            record->routeAddress=ntohl(route.sin_addr.s_addr);
            const unsigned int address=record->sourceAddress;
            C99Format::Print(record->sourceText,sizeof(record->sourceText),"%u.%u.%u.%u",
                          address>>24,(address>>16)&255,(address>>8)&255,address&255);
            ++service->generation;
        }
    }
    const unsigned int now=GetTickCount();
    for(int index=0;index<service->cacheCount;++index) {
        AdvertisementRecord& record=service->cache[index];
        if(record.message.name[0] && (!record.message.address[0] || !record.deadline || now>record.deadline)) {
            record.message.name[0]=record.message.kind[0]=0;
            ++service->generation;
        }
    }
    AdvertisementRecord** link=&service->published;
    while(*link) {
        AdvertisementRecord* record=*link;
        if(!record->deadline) {
            *link=record->next;
            record->message.address[0]=0;
            NetworkSockets::Send(service->socket,reinterpret_cast<const char*>(&record->message),sizeof(record->message),0,
                                 reinterpret_cast<sockaddr*>(&service->broadcast),sizeof(service->broadcast));
            NetFree(record);
        } else link=&record->next;
    }
    const unsigned int sendTick=GetTickCount();
    for(AdvertisementRecord* record=service->published;record;record=record->next) {
        if(sendTick>record->deadline) {
            NetworkSockets::Send(service->socket,reinterpret_cast<const char*>(&record->message),sizeof(record->message),0,
                                 reinterpret_cast<sockaddr*>(&service->broadcast),sizeof(service->broadcast));
            record->deadline=sendTick+record->message.interval*1000u;
        }
    }
    NetworkSockets::LeaveNetworkCriticalSection(&service->criticalSection);
    return 0;
}

AdvertisementService* CreateAdvertisementService(int capacity)
{
    if(advertisementService) { ++advertisementReferences; return advertisementService; }
    void* memory=NetAlloc(sizeof(AdvertisementService));
    if(!memory) return 0;
    AdvertisementService* service=::new(memory) AdvertisementService;
    std::memset(service,0,sizeof(*service));
    if(capacity<4) capacity=4;
    service->cache=static_cast<AdvertisementRecord*>(NetAlloc(capacity*sizeof(AdvertisementRecord)));
    if(!service->cache) { NetFree(service); return 0; }
    service->cacheCount=capacity;
    for(int index=0;index<capacity;++index) {
        AdvertisementRecord* entry=::new(service->cache+index) AdvertisementRecord;
        std::memset(entry,0,sizeof(*entry));
    }
    service->generation=1;
    NetworkSockets::Socket* socket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
    if(!socket) { NetFree(service); return 0; }
    advertisementService=service;
    advertisementReferences=1;
    NetworkSockets::InitializeCriticalSection(&service->criticalSection);
    NetworkSockets::EnterNetworkCriticalSection(&service->criticalSection);
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(9999);
    NetworkSockets::Bind(socket,reinterpret_cast<sockaddr*>(&local),sizeof(local));
    service->broadcast=local;
    service->broadcast.sin_addr.s_addr=INADDR_BROADCAST;
    service->pendingQueries=1;
    service->socket=socket;
    NetworkSockets::SetCallback(socket,2,100,service,&AdvertisementSocketCallback);
    NetworkSockets::LeaveNetworkCriticalSection(&service->criticalSection);
    SendAdvertisementQuery(service);
    return service;
}

int PublishAdvertisement(AdvertisementService* service,const char* kind,const char* name,
                         const char* note,const char* address,int interval)
{
    if(!interval) interval=30;
    else if(interval<2) interval=2;
    else if(interval>250) interval=250;
    if(!kind || !*kind || std::strlen(kind)>31) return -1;
    if(!name || !*name || std::strlen(name)>31) return -2;
    if(!note || std::strlen(note)>191) return -3;
    if(!address || std::strlen(address)>119) return -4;
    AdvertisementRecord* record=service->published;
    while(record && (CompareAdvertisementText(kind,record->message.kind) ||
                     CompareAdvertisementText(name,record->message.name))) record=record->next;
    if(!record) {
        record=::new(NetAlloc(sizeof(AdvertisementRecord))) AdvertisementRecord;
        std::memset(record,0,sizeof(*record));
        record->deadline=GetTickCount();
        record->message.signature[0]='g';record->message.signature[1]='E';record->message.signature[2]='A';
        record->message.interval=static_cast<unsigned char>(interval);
        record->message.instanceId=htonl(record->deadline);
        CopyLobbyText(record->message.kind,sizeof(record->message.kind),kind);
        CopyLobbyText(record->message.name,sizeof(record->message.name),name);
        CopyLobbyText(record->message.address,sizeof(record->message.address),address);
        CopyLobbyText(record->message.note,sizeof(record->message.note),note);
        NetworkSockets::Send(service->socket,reinterpret_cast<const char*>(&record->message),sizeof(record->message),0,
                             reinterpret_cast<sockaddr*>(&service->broadcast),sizeof(service->broadcast));
        record->deadline=GetTickCount()+250;
        NetworkSockets::EnterNetworkCriticalSection(&service->criticalSection);
        record->next=service->published;
        service->published=record;
        NetworkSockets::LeaveNetworkCriticalSection(&service->criticalSection);
    } else {
        if(CompareAdvertisementText(address,record->message.address)) {
            CopyLobbyText(record->message.address,sizeof(record->message.address),address);
            record->deadline=GetTickCount()-1;
        }
        if(CompareAdvertisementText(note,record->message.note)) {
            CopyLobbyText(record->message.note,sizeof(record->message.note),note);
            record->deadline=GetTickCount()-1;
        }
    }
    return 0;
}

int CancelAdvertisement(AdvertisementService* service,const char* kind,const char* name)
{
    NetworkSockets::EnterNetworkCriticalSection(&service->criticalSection);
    AdvertisementRecord* record=service->published;
    while(record && ((kind && CompareAdvertisementText(kind,record->message.kind)) ||
                     (name && CompareAdvertisementText(name,record->message.name)))) record=record->next;
    if(record) record->deadline=0;
    NetworkSockets::LeaveNetworkCriticalSection(&service->criticalSection);
    return record?0:-1;
}

void DestroyAdvertisementService(AdvertisementService* service)
{
    if(!service) return;
    if(advertisementReferences>1) { --advertisementReferences; return; }
    advertisementService=0;
    advertisementReferences=0;
    while(service->published) {
        CancelAdvertisement(service,service->published->message.kind,service->published->message.name);
        AdvertisementSocketCallback(service->socket,0,service);
    }
    NetworkSockets::EnterNetworkCriticalSection(&service->criticalSection);
    NetworkSockets::Socket* socket=service->socket;
    service->socket=0;
    NetworkSockets::LeaveNetworkCriticalSection(&service->criticalSection);
    NetworkSockets::Close(socket);
    NetworkSockets::DeleteNetworkCriticalSection(&service->criticalSection);
    for(int index=0;index<service->cacheCount;++index) service->cache[index].~AdvertisementRecord();
    NetFree(service->cache);
    service->~AdvertisementService();
    NetFree(service);
}

unsigned int FindAdvertisementAddress(AdvertisementService* service,const char* kind,const char* name,
                                       unsigned int* route,unsigned int fallback)
{
    if(!service) return fallback;
    for(int index=0;index<service->cacheCount;++index) {
        AdvertisementRecord& record=service->cache[index];
        if(!record.message.name[0] || record.local ||
           (kind && *kind && CompareAdvertisementText(kind,record.message.kind)) ||
           (name && *name && CompareAdvertisementText(name,record.message.name)) || !record.sourceAddress) continue;
        if(route) *route=record.routeAddress;
        return record.sourceAddress;
    }
    return fallback;
}

int ListAdvertisements(AdvertisementService* service,const char* kind,const char* protocols,
                        char* output,int capacity,int includeLocal)
{
    if(capacity<5) return -1;
    *output=0;
    int count=0;
    for(int index=0;index<service->cacheCount;++index) {
        AdvertisementRecord& record=service->cache[index];
        if(!record.message.name[0] || CompareAdvertisementText(kind,record.message.kind) ||
           (!includeLocal && record.local)) continue;
        const char* source=record.message.address;
        while(*source) {
            char address[256];
            char* end=address;
            while(*source && *source!='\t') *end++=*source++;
            *end=0;
            if(*source=='\t') ++source;
            if(end-address<5 || address[3]!=':') continue;
            address[3]=0;
            if(*protocols && !std::strstr(protocols,address)) continue;
            address[3]=':';
            char row[512];
            CopyLobbyText(row,sizeof(row),record.message.name);
            end=row+std::strlen(row);
            *end++='\t';
            CopyLobbyText(end,static_cast<int>(row+sizeof(row)-end),record.message.note);
            end+=std::strlen(end);
            *end++='\t';
            const char* token=address;
            while(*token) {
                if(*token=='~' && token[1]=='1') {
                    if(!record.sourceText[0]) break;
                    if(static_cast<std::size_t>(row+sizeof(row)-end)<std::strlen(record.sourceText)+2) break;
                    CopyLobbyText(end,static_cast<int>(row+sizeof(row)-end),record.sourceText);
                    end+=std::strlen(end);
                    token+=2;
                } else if(*token=='~' && token[1]=='2') break;
                else if(row+sizeof(row)-end>=3) *end++=*token++;
                else break;
            }
            if(*token) continue;
            *end++='\n';*end=0;
            const int length=static_cast<int>(end-row);
            if(length+5>capacity) { std::memcpy(output,"...\n",5); return count; }
            std::memcpy(output,row,length+1);
            output+=length;
            capacity-=length;
            ++count;
        }
    }
    return count;
}
}

CommRef* CreateStreamTransport(int maximumWidth,int inputCount,int outputCount);
CommRef* CreatePacketStreamTransport(int maximumWidth,int inputCount,int outputCount);
CommRef* CreateTelephonyTransport(int width,int inputCount,int outputCount);

struct NetGameUtilRefT
{
    const char* advertisementNames;
    char group[32],endpoint[128];
    AdvertisementService* advertising;
    AdvertisementService* discovery;
    int joining;
    unsigned int hostAddress,hostPort,peerAddress,peerPort;
    NetworkSockets::Socket* socket;
    unsigned int protocolMask;
    int maximumWidth,maximumOutput,maximumInput,advertisementInterval;
    struct TransportAttempt { CommRef* transport; unsigned int readyTick,delay; } attempts[4];
};

namespace {
const char defaultAdvertisementNames[]="00-e0-98-8f-f8-e4:Greg's PC\n00-e0-98-84-ce-cc:PS2 Dev Box\n";
const char advertisedTransportAddresses[]="TCP:~1:1024\tUDP:~1:1024";

void ResetGameUtility(NetGameUtilRefT* utility)
{
    for(int attemptIndex=0;attemptIndex<4;++attemptIndex) {
        NetGameUtilRefT::TransportAttempt& attempt=utility->attempts[attemptIndex];
        if(attempt.transport) attempt.transport->Destroy(attempt.transport);
        attempt.transport=0;
    }
    if(utility->discovery) { DestroyAdvertisementService(utility->discovery); utility->discovery=0; }
    if(utility->advertising) { DestroyAdvertisementService(utility->advertising); utility->advertising=0; }
    utility->protocolMask=0;
}
}

extern "C" __declspec(noinline) NetGameUtilRefT* NetGameUtilCreate()
{
    NetGameUtilRefT* utility=::new(NetAlloc(sizeof(NetGameUtilRefT))) NetGameUtilRefT;
    std::memset(utility,0,sizeof(*utility));
    utility->maximumInput=utility->maximumOutput=32;
    utility->maximumWidth=254;
    return utility;
}

extern "C" __declspec(noinline) void NetGameUtilDestroy(NetGameUtilRefT* utility)
{
    ResetGameUtility(utility);
    utility->~NetGameUtilRefT();
    NetFree(utility);
}

extern "C" void NetGameUtilControl(NetGameUtilRefT* utility,int selector,int value)
{
    switch(selector) {
    case NET_TAG_MAX_PACKET_WIDTH: if(value<=512) utility->maximumWidth=value+14;break;
    case NET_TAG_INPUT_LIMIT: utility->maximumInput=value;break;
    case NET_TAG_OUTPUT_LIMIT: utility->maximumOutput=value;break;
    case NET_TAG_ADVERTISEMENT_INTERVAL: utility->advertisementInterval=value;break;
    }
}

extern "C" int NetGameUtilConnect(NetGameUtilRefT* utility,int flags,const char* endpoint)
{
    if(!(flags&3) || !(flags&TRANSPORT_TYPE_TRANSPORT_MASK)) return -1;
    CopyLobbyText(utility->endpoint,sizeof(utility->endpoint),endpoint);
    utility->joining=(flags>>1)&1;
    utility->protocolMask=static_cast<unsigned int>(flags)&~3u;
    for(int attemptIndex=0;attemptIndex<4;++attemptIndex) {
        NetGameUtilRefT::TransportAttempt& attempt=utility->attempts[attemptIndex];
        if(attempt.transport) attempt.transport->Destroy(attempt.transport);
        attempt.transport=0;
        attempt.readyTick=0;
    }
    if((flags&3)==3) {
        if(!utility->discovery) utility->discovery=CreateAdvertisementService(8);
        PublishAdvertisement(utility->discovery,"GmUtil",endpoint,"",advertisedTransportAddresses,0);
        return 0;
    }
    const int width=utility->maximumWidth,input=utility->maximumInput,output=utility->maximumOutput;
    if(flags&TRANSPORT_TYPE_DATAGRAM) { utility->attempts[0].transport=CreateDatagramTransport(width,input,output); utility->attempts[0].delay=0; }
    if(flags&TRANSPORT_TYPE_PACKET_STREAM) { utility->attempts[1].transport=CreatePacketStreamTransport(width,input,output); utility->attempts[1].delay=0; }
    if(flags&TRANSPORT_TYPE_STREAM) {
        utility->attempts[2].transport=CreateStreamTransport(width,input,output);
        utility->attempts[2].delay=(utility->attempts[0].transport || utility->attempts[1].transport)?5000:0;
    }
    if(flags&TRANSPORT_TYPE_TELEPHONY) { utility->attempts[3].transport=CreateTelephonyTransport(width,input,output); utility->attempts[3].delay=0; }
    int result=0;
    for(int attemptIndex=0;attemptIndex<4;++attemptIndex) {
        NetGameUtilRefT::TransportAttempt& attempt=utility->attempts[attemptIndex];
        if(result<0) return result;
        if(attempt.transport) {
            if(flags&2) result=attempt.transport->Connect(attempt.transport,endpoint);
            else if(flags&1) result=attempt.transport->Listen(attempt.transport,endpoint);
        }
    }
    return result;
}

extern "C" CommRef* NetGameUtilComplete(NetGameUtilRefT* utility)
{
    if(utility->discovery) {
        bool haveTransport=false;
        for(int testIndex=0;testIndex<4;++testIndex) if(utility->attempts[testIndex].transport) { haveTransport=true;break; }
        if(!haveTransport) {
            unsigned int localAddress;
            const unsigned int peerAddress=FindAdvertisementAddress(utility->discovery,"GmUtil",utility->endpoint,&localAddress,0);
            if(peerAddress) {
                char endpoint[256];
                if(peerAddress>localAddress) {
                    utility->peerAddress=localAddress;
                    utility->hostAddress=peerAddress;
                    C99Format::Print(endpoint,sizeof(endpoint),"%u.%u.%u.%u%s",peerAddress>>24,(peerAddress>>16)&255,(peerAddress>>8)&255,
                                 peerAddress&255,utility->endpoint);
                    NetGameUtilConnect(utility,utility->protocolMask|2,endpoint);
                } else {
                    utility->hostAddress=localAddress;
                    utility->peerAddress=peerAddress;
                    CopyLobbyText(endpoint,sizeof(endpoint),utility->endpoint);
                    NetGameUtilConnect(utility,utility->protocolMask|1,endpoint);
                }
            }
        }
    }
    unsigned int now=0;
    int selected=-1;
    for(int index=0;index<4;++index) {
        NetGameUtilRefT::TransportAttempt& attempt=utility->attempts[index];
        if(!attempt.transport) continue;
        if(!now) now=attempt.transport->Tick(attempt.transport);
        if(attempt.transport->Status(attempt.transport)!=3) continue;
        if(!attempt.readyTick) attempt.readyTick=now;
        if(now>=attempt.readyTick+attempt.delay) { selected=index;break; }
    }
    if(selected<0) return 0;
    CommRef* transport=utility->attempts[selected].transport;
    utility->hostAddress=transport->hostAddress;
    utility->hostPort=transport->hostPort;
    utility->peerAddress=transport->peerAddress;
    utility->peerPort=transport->peerPort;
    utility->socket=transport->socket;
    for(int index=0;index<4;++index) {
        NetGameUtilRefT::TransportAttempt& attempt=utility->attempts[index];
        if(index!=selected && attempt.transport) {
            attempt.transport->Destroy(attempt.transport);
            attempt.transport=0;
        }
    }
    if(utility->advertising) { DestroyAdvertisementService(utility->advertising); utility->advertising=0; }
    if(utility->discovery) { DestroyAdvertisementService(utility->discovery); utility->discovery=0; }
    return transport;
}

extern "C" int NetGameUtilStatus(NetGameUtilRefT* utility,int selector)
{
    switch(selector) {
    case NET_TAG_HOST:return utility->joining==0;
    case NET_TAG_JOIN:return utility->joining==1;
    case NET_TAG_HOST_ADDRESS:return utility->hostAddress;
    case NET_TAG_HOST_PORT:return utility->hostPort;
    case NET_TAG_PEER_ADDRESS:return utility->peerAddress;
    case NET_TAG_PEER_PORT:return utility->peerPort;
    case NET_TAG_SOCKET:return static_cast<int>(reinterpret_cast<std::uintptr_t>(utility->socket));
    default:return 0;
    }
}

extern "C" __declspec(noinline) int NetGameUtilAdvert2(NetGameUtilRefT* utility,const char* kind,const char* name,const char* note)
{
    if(!utility->advertising) utility->advertising=CreateAdvertisementService(16);
    char defaultName[256];
    if(!name || !*name) {
        CopyLobbyText(defaultName,sizeof(defaultName),"Default Name");
        const char* names=utility->advertisementNames?utility->advertisementNames:defaultAdvertisementNames;
        if(const char* found=std::strstr(names,defaultName)) {
            const char* display=std::strchr(found,':')+1;
            char* destination=defaultName;
            while(static_cast<signed char>(*display)>=32) *destination++=*display++;
            *destination=0;
        }
        name=defaultName;
    }
    CopyLobbyText(utility->group,sizeof(utility->group),kind);
    return PublishAdvertisement(utility->advertising,kind,name,note,advertisedTransportAddresses,utility->advertisementInterval);
}

extern "C" unsigned int NetGameUtilFind(NetGameUtilRefT* utility,const char* kind,const char* name)
{
    if(!utility->advertising) utility->advertising=CreateAdvertisementService(16);
    if(!utility->advertising) return 0;
    return FindAdvertisementAddress(utility->advertising,kind?kind:utility->group,name,0,0);
}

extern "C" __declspec(noinline) int NetGameUtilQuery(NetGameUtilRefT* utility,const char* kind,char* output,int capacity)
{
    if(!utility->advertising) utility->advertising=CreateAdvertisementService(16);
    if(!utility->advertising) return 0;
    return ListAdvertisements(utility->advertising,kind?kind:utility->group,"",output,capacity,0);
}

#include <string>
struct PortMappingClient;
struct VoipRefT;
PortMappingClient* CreatePortMappingClient(const char* server,int port,const char* feature,const char* key);
void DestroyPortMappingClient(PortMappingClient* client);
__declspec(noinline) int ConfigurePortMappingClient(PortMappingClient* client,int selector,int value,int secondaryValue,void* data);
int ReadPortMappingStatus(PortMappingClient* client,int selector,void* buffer,int bufferSize);
void UpdatePortMappingClient(PortMappingClient* client);
int CompletePortMapping(PortMappingClient* client,unsigned int* address,int* port);
void BeginPortMapping(PortMappingClient* client,int port,const char* session);
void BeginPortMappingOnSocket(PortMappingClient* client,NetworkSockets::Socket* socket,const char* session);
void ReportPortMapping(PortMappingClient* client,int failure,int latency);
void ReleaseVoiceTransport(VoipRefT* voice);
void ConfigureVoiceTransport(VoipRefT* voice,int selector,int value);
int ConnectVoiceTransportPeer(VoipRefT* voice,int slot,const char* name,unsigned int address,int remotePort,int localPort);
void DisconnectVoiceTransportPeer(VoipRefT* voice,int index);
int GetVoiceTransportPeerState(VoipRefT* voice,int index);
int ReadVoiceTransportStatus(VoipRefT* voice,int selector,int index);

struct ConnApiRefT
{
    void (*callback)(ConnApiRefT*,ConnApiCbInfoT*,void*);
    void* callbackContext;
    char applicationName[32];
    int gamePort,connectionTypes,linkBufferSize;
    NetGameUtilRefT* advertising;
    PortMappingClient* mapper;
    char mappingServer[48];
    VoipRefT* voice;
    int ownsVoice;
    char localName[32];
    DirtyAddrT localAddress;
    int localClientIndex;
    unsigned int sessionId;
    int connectionTimeout,mappingTimeout,inputLimit,outputLimit,widthOverride;
    char sessionText[128];
    int mappingReportPending,mappingEnabled,peerTopology,insideCallback,automaticUpdate;
    NetworkSockets::Socket* gameSocket;
    NetworkSockets::Socket* voiceSocket;
    int state;
    ConnApiClientListT clientList;
};

namespace {
__declspec(noinline) char* CopyConnectionText(char* destination,const char* source,int capacity)
{
    std::strncpy(destination,source,capacity);
    destination[capacity-1]=0;
    return destination;
}

void DefaultConnectionCallback(ConnApiRefT* connections,ConnApiCbInfoT* callbackInfo,void* context) {}

static int FindConnectionClient(const ConnApiClientListT& list,const char* name)
{
    for(int index=0;index<list.iNumClients;++index)
        if(!std::strcmp(list.Clients[index].UserInfo.strName,name)) return index;
    return -1;
}

static void InitializeConnectionClient(ConnApiRefT* connections,ConnApiClientT& client,const ConnApiUserInfoT& user)
{
    std::memset(&client,0,sizeof(client));
    client.UserInfo=user;
    client.iVoipConnId=-1;
    client.GameInfo.uMnglPort=static_cast<unsigned short>(connections->gamePort);
    client.VoipInfo.uMnglPort=6000;
    C99Format::Print(client.UserInfo.strUniqueId,sizeof(client.UserInfo.strUniqueId),"$%08x$%08x",client.UserInfo.uAddr,client.UserInfo.uLocalAddr);
}

static void UpdateClientConnectionMasks(ConnApiRefT* connections)
{
    for(int index=0;index<connections->clientList.iNumClients;++index) {
        ConnApiClientT& client=connections->clientList.Clients[index];
        client.uConnFlags=static_cast<unsigned short>(connections->connectionTypes);
        if(index && connections->peerTopology!=1) client.uConnFlags&=CONNECTION_CLEAR_GAME_LINK;
    }
}

void PopulateConnectionClients(ConnApiRefT* connections,const ConnApiUserInfoT* users,int count)
{
    if(count>connections->clientList.iMaxClients) count=connections->clientList.iMaxClients;
    connections->localClientIndex=-1;
    for(int index=0;index<count;++index) {
        ConnApiClientT& client=connections->clientList.Clients[index];
        InitializeConnectionClient(connections,client,users[index]);
        if(!std::strcmp(client.UserInfo.strName,connections->localName)) {
            connections->localAddress=client.UserInfo.DirtyAddr;
            connections->localClientIndex=index;
        }
    }
    connections->clientList.iNumClients=count;
    UpdateClientConnectionMasks(connections);
}

void RefreshLanConnectionAddresses(ConnApiRefT* connections)
{
    char records[512];
    int count=NetGameUtilQuery(connections->advertising,connections->applicationName,records,sizeof(records));
    char* cursor=records;
    while(count-->0) {
        char* first=std::strchr(cursor,'\t');
        *first=0;
        char name[32];
        CopyConnectionText(name,cursor,sizeof(name));
        cursor=first+1;
        char* second=std::strchr(cursor,'\t');
        *second=0;
        char note[32];
        CopyConnectionText(note,cursor,sizeof(note));
        cursor=second+5;
        char* newline=std::strchr(cursor,'\n');
        *newline=0;
        char endpoint[32];
        CopyConnectionText(endpoint,cursor,sizeof(endpoint));
        cursor=newline+1;
        *std::strchr(endpoint,':')=0;
        const unsigned int address=SocketInTextGetAddr(endpoint);
        for(int index=0;index<connections->clientList.iNumClients;++index) {
            ConnApiClientT& client=connections->clientList.Clients[index];
            if(!std::strcmp(client.UserInfo.strName,name) && client.UserInfo.uLocalAddr!=address) client.UserInfo.uLocalAddr=address;
        }
    }
}

void CloseGamePeer(ConnApiClientT& client)
{
    if(client.pGameLinkRef) { NetGameLinkDestroy(client.pGameLinkRef);client.pGameLinkRef=0; }
    if(client.pGameUtilRef) { NetGameUtilDestroy(client.pGameUtilRef);client.pGameUtilRef=0; }
    client.GameInfo.eStatus=CONNAPI_STATUS_DISC;
}

void CloseVoicePeer(ConnApiRefT* connections,ConnApiClientT& client)
{
    if(client.iVoipConnId>=0) {
        DisconnectVoiceTransportPeer(connections->voice,client.iVoipConnId);
        client.iVoipConnId=-1;
    }
    client.VoipInfo.eStatus=CONNAPI_STATUS_DISC;
}

static __declspec(noinline) void CloseConnectionPeer(ConnApiRefT* connections,ConnApiClientT& client)
{
    CloseGamePeer(client);
    CloseVoicePeer(connections,client);
}

void ReportConnectionMapping(ConnApiRefT* connections,ConnApiConnInfoT& info,int failure)
{
    if(info.bDemangling==1) {
        ReportPortMapping(connections->mapper,failure,-1);
        connections->mappingReportPending=1;
        info.bDemangling=0;
    }
}

void NotifyConnectionStatus(ConnApiRefT* connections,int index,ConnApiCbTypeE type,
                            ConnApiConnStatusE oldStatus,ConnApiConnStatusE newStatus)
{
    if(oldStatus==newStatus) return;
    ConnApiCbInfoT info={index,type,oldStatus,newStatus};
    connections->insideCallback=1;
    connections->callback(connections,&info,connections->callbackContext);
    connections->insideCallback=0;
}

int SelectGameConnectionMode(ConnApiRefT* connections,const ConnApiClientT& remote,char* output,int capacity)
{
    const ConnApiClientT& local=connections->clientList.Clients[connections->localClientIndex];
    const bool listen=connections->peerTopology?std::strcmp(remote.UserInfo.strUniqueId,local.UserInfo.strUniqueId)<0:connections->state==1;
    C99Format::Print(output,capacity,"%s-%s",listen?local.UserInfo.strUniqueId:remote.UserInfo.strUniqueId,
                                      listen?remote.UserInfo.strUniqueId:local.UserInfo.strUniqueId);
    return listen?TRANSPORT_TYPE_DATAGRAM_LISTEN:TRANSPORT_TYPE_DATAGRAM_CONNECT;
}

unsigned int ConnectionPeerAddress(ConnApiRefT* connections,const ConnApiClientT& client)
{
    return connections->clientList.Clients[connections->localClientIndex].UserInfo.uAddr==client.UserInfo.uAddr?
           client.UserInfo.uLocalAddr:client.UserInfo.uAddr;
}

int UpdateGamePeer(ConnApiRefT* connections,ConnApiClientT& client,int index)
{
    ConnApiConnInfoT& info=client.GameInfo;
    const ConnApiConnStatusE oldStatus=info.eStatus;
    if(!(connections->connectionTypes&1)) {
        if(info.eStatus==CONNAPI_STATUS_INIT || info.eStatus==CONNAPI_STATUS_DISC) return 0;
        CloseGamePeer(client);
    }
    if(info.eStatus==CONNAPI_STATUS_INIT) {
        client.pGameUtilRef=NetGameUtilCreate();
        if(client.pGameUtilRef) {
            if(connections->inputLimit) NetGameUtilControl(client.pGameUtilRef,NET_TAG_INPUT_LIMIT,connections->inputLimit);
            if(connections->outputLimit) NetGameUtilControl(client.pGameUtilRef,NET_TAG_OUTPUT_LIMIT,connections->outputLimit);
            if(connections->widthOverride) NetGameUtilControl(client.pGameUtilRef,NET_TAG_MAX_PACKET_WIDTH,connections->widthOverride);
            char key[64],endpoint[128];
            const int mode=SelectGameConnectionMode(connections,client,key,sizeof(key));
            const char* address=SocketInAddrGetText(ConnectionPeerAddress(connections,client));
            C99Format::Print(endpoint,sizeof(endpoint),"%s:%d:%d#%s",address,connections->gamePort,client.GameInfo.uMnglPort,key);
            NetGameUtilConnect(client.pGameUtilRef,mode,endpoint);
            info.eStatus=CONNAPI_STATUS_CONN;
            client.iConnStart=static_cast<int>(GetTickCount());
        } else info.eStatus=CONNAPI_STATUS_DISC;
    }
    if(info.eStatus==CONNAPI_STATUS_CONN) {
        if(CommRef* transport=NetGameUtilComplete(client.pGameUtilRef)) {
            client.pGameLinkRef=NetGameLinkCreate(transport,0,connections->linkBufferSize);
            if(client.pGameLinkRef) {
                ReportConnectionMapping(connections,info,0);
                connections->gameSocket=reinterpret_cast<NetworkSockets::Socket*>(static_cast<std::uintptr_t>(
                    static_cast<unsigned int>(NetGameUtilStatus(client.pGameUtilRef,NET_TAG_SOCKET))));
                info.eStatus=CONNAPI_STATUS_ACTV;
            } else info.eStatus=CONNAPI_STATUS_DISC;
        }
        if(static_cast<int>(GetTickCount()-static_cast<unsigned int>(client.iConnStart))>10000) {
            CloseGamePeer(client);
            if(!info.bDemangling) info.eStatus=connections->mappingEnabled?CONNAPI_STATUS_MNGL:CONNAPI_STATUS_DISC;
            else { ReportConnectionMapping(connections,info,1);info.eStatus=CONNAPI_STATUS_DISC; }
        }
    }
    if(info.eStatus==CONNAPI_STATUS_ACTV) {
        NetworkLinkStatistics* statistics=NetGameLinkStatus(client.pGameLinkRef);
        if(!statistics->active || static_cast<int>(statistics->tick-statistics->lastReceiveTick)>connections->connectionTimeout)
            CloseGamePeer(client);
    }
    NotifyConnectionStatus(connections,index,CONNAPI_CBTYPE_GAMEEVENT,oldStatus,info.eStatus);
    return info.eStatus!=CONNAPI_STATUS_DISC;
}

int UpdateVoicePeer(ConnApiRefT* connections,ConnApiClientT& client,int index)
{
    ConnApiConnInfoT& info=client.VoipInfo;
    const ConnApiConnStatusE oldStatus=info.eStatus;
    if(!(connections->connectionTypes&2)) {
        if(info.eStatus==CONNAPI_STATUS_INIT || info.eStatus==CONNAPI_STATUS_DISC) return 0;
        CloseVoicePeer(connections,client);
    }
    if(info.eStatus==CONNAPI_STATUS_INIT) {
        const int id=ConnectVoiceTransportPeer(connections->voice,-1,client.UserInfo.strUniqueId,
                                                ConnectionPeerAddress(connections,client),info.uMnglPort,6000);
        if(id>=0) { client.iVoipConnId=id;info.eStatus=CONNAPI_STATUS_CONN; }
        else info.eStatus=CONNAPI_STATUS_DISC;
    }
    int peerState=0;
    if(info.eStatus==CONNAPI_STATUS_CONN || info.eStatus==CONNAPI_STATUS_ACTV)
        peerState=GetVoiceTransportPeerState(connections->voice,client.iVoipConnId);
    if(info.eStatus==CONNAPI_STATUS_CONN) {
        if(peerState&1) {
            ReportConnectionMapping(connections,info,0);
            connections->voiceSocket=reinterpret_cast<NetworkSockets::Socket*>(static_cast<std::uintptr_t>(
                static_cast<unsigned int>(ReadVoiceTransportStatus(connections->voice,NET_TAG_SOCKET,0))));
            info.eStatus=CONNAPI_STATUS_ACTV;
        } else if(static_cast<signed char>(peerState)<0) {
            if(info.bDemangling==1) {
                ReportConnectionMapping(connections,info,1);
                info.eStatus=CONNAPI_STATUS_DISC;
                client.iVoipConnId=-1;
            } else info.eStatus=connections->mappingEnabled?CONNAPI_STATUS_MNGL:CONNAPI_STATUS_DISC;
        }
    }
    if(info.eStatus==CONNAPI_STATUS_ACTV && static_cast<signed char>(peerState)<0) {
        info.eStatus=CONNAPI_STATUS_DISC;
        client.iVoipConnId=-1;
    }
    NotifyConnectionStatus(connections,index,CONNAPI_CBTYPE_VOIPEVENT,oldStatus,info.eStatus);
    return info.eStatus!=CONNAPI_STATUS_DISC;
}

void AdvanceConnectionMapping(ConnApiRefT* connections,ConnApiClientT& client,int index,int type)
{
    if(!(connections->connectionTypes&(type?2:1))) return;
    for(int peer=0;peer<connections->clientList.iNumClients;++peer) {
        const ConnApiClientT& other=connections->clientList.Clients[peer];
        if(other.GameInfo.eStatus==CONNAPI_STATUS_CONN || other.VoipInfo.eStatus==CONNAPI_STATUS_CONN) return;
    }
    ConnApiConnInfoT& info=type?client.VoipInfo:client.GameInfo;
    info.bDemangling=1;
    if(ReadPortMappingStatus(connections->mapper,NET_TAG_IDLE,0,0)) {
        const char* first=connections->localClientIndex<index?connections->localName:client.UserInfo.strName;
        const char* second=connections->localClientIndex<index?client.UserInfo.strName:connections->localName;
        char token[64];
        C99Format::Print(token,sizeof(token),"%s-%s-%s-%08x",first,second,type?"voip":"game",connections->sessionId);
        NetworkSockets::Socket* socket=type?connections->voiceSocket:connections->gameSocket;
        if(socket) BeginPortMappingOnSocket(connections->mapper,socket,token);
        else BeginPortMapping(connections->mapper,type?6000:connections->gamePort,token);
    } else {
        UpdatePortMappingClient(connections->mapper);
        unsigned int address;
        int port;
        const int result=CompletePortMapping(connections->mapper,&address,&port);
        if(!result) return;
        const ConnApiConnStatusE oldStatus=info.eStatus;
        if(result>0) {
            client.UserInfo.uAddr=client.UserInfo.uLocalAddr=address;
            info.uMnglPort=static_cast<unsigned short>(port);
            info.eStatus=CONNAPI_STATUS_INIT;
        } else info.eStatus=CONNAPI_STATUS_DISC;
        NotifyConnectionStatus(connections,index,static_cast<ConnApiCbTypeE>(type),oldStatus,info.eStatus);
    }
}

static void RemoveFlaggedConnectionClients(ConnApiRefT* connections)
{
    for(int index=0;index<connections->clientList.iNumClients;++index) {
        ConnApiClientT* client=connections->clientList.Clients+index;
        if(!(client->uFlags&1)) continue;
        CloseConnectionPeer(connections,*client);
        const int remaining=connections->clientList.iNumClients-index-1;
        if(remaining) std::memmove(client,client+1,remaining*sizeof(*client));
        --connections->clientList.iNumClients;
        connections->localClientIndex=FindConnectionClient(connections->clientList,connections->localName);
        --index;
    }
}

int UpdateConnectionManager(ConnApiRefT* connections)
{
    if(connections->mappingReportPending) {
        UpdatePortMappingClient(connections->mapper);
        unsigned int address;
        int port;
        if(CompletePortMapping(connections->mapper,&address,&port)) connections->mappingReportPending=0;
    }
    int pending=connections->mappingReportPending;
    int active=0;
    for(int index=0;index<connections->clientList.iNumClients;++index) {
        if(index==connections->localClientIndex) continue;
        active+=UpdateGamePeer(connections,connections->clientList.Clients[index],index);
        if(connections->state!=1 && !connections->peerTopology) break;
    }
    for(int index=0;index<connections->clientList.iNumClients;++index)
        if(index!=connections->localClientIndex) active+=UpdateVoicePeer(connections,connections->clientList.Clients[index],index);
    for(int index=0;index<connections->clientList.iNumClients;++index) {
        if(index==connections->localClientIndex) continue;
        ConnApiClientT& client=connections->clientList.Clients[index];
        if(client.GameInfo.eStatus==CONNAPI_STATUS_MNGL && !pending) AdvanceConnectionMapping(connections,client,index,0);
        pending|=client.GameInfo.bDemangling;
        if(connections->state!=1 && !connections->peerTopology) break;
    }
    for(int index=0;index<connections->clientList.iNumClients;++index) {
        if(index==connections->localClientIndex) continue;
        ConnApiClientT& client=connections->clientList.Clients[index];
        if(client.VoipInfo.eStatus==CONNAPI_STATUS_MNGL && !pending) AdvanceConnectionMapping(connections,client,index,1);
        pending|=client.VoipInfo.bDemangling;
    }
    return active;
}

void ConnectionManagerIdle(void* context,unsigned int tick)
{
    ConnApiRefT* connections=static_cast<ConnApiRefT*>(context);
    if(connections->automaticUpdate==1) {
        UpdateClientConnectionMasks(connections);
        UpdateConnectionManager(connections);
        RemoveFlaggedConnectionClients(connections);
    }
}
}

extern "C" void ConnApiHost(ConnApiRefT* connections,const ConnApiUserInfoT* users,int count,int sessionId)
{
    if(connections->state) return;
    connections->sessionId=static_cast<unsigned int>(sessionId);
    PopulateConnectionClients(connections,users,count);
    RefreshLanConnectionAddresses(connections);
    connections->state=1;
}

extern "C" void ConnApiConnect(ConnApiRefT* connections,const ConnApiUserInfoT* users,int count,int sessionId)
{
    if(connections->state) return;
    connections->sessionId=static_cast<unsigned int>(sessionId);
    PopulateConnectionClients(connections,users,count);
    RefreshLanConnectionAddresses(connections);
    connections->state=2;
}

extern "C" void ConnApiAddClient(ConnApiRefT* connections,const ConnApiUserInfoT* user)
{
    if(!connections->state || connections->clientList.iNumClients==connections->clientList.iMaxClients) return;
    InitializeConnectionClient(connections,connections->clientList.Clients[connections->clientList.iNumClients],*user);
    ++connections->clientList.iNumClients;
    RefreshLanConnectionAddresses(connections);
}

extern "C" void ConnApiRemoveClient(ConnApiRefT* connections,const char* name,int index)
{
    if(name) { index=FindConnectionClient(connections->clientList,name);if(index<0) return; }
    if((!index && !connections->peerTopology) || index==connections->localClientIndex) return;
    ConnApiClientT& client=connections->clientList.Clients[index];
    client.uFlags|=1;
    if(!connections->insideCallback) RemoveFlaggedConnectionClients(connections);
}

extern "C" void ConnApiDisconnect(ConnApiRefT* connections)
{
    if(!connections->state) return;
    for(int index=0;index<connections->clientList.iNumClients;++index)
        if(index!=connections->localClientIndex) CloseConnectionPeer(connections,connections->clientList.Clients[index]);
    connections->clientList.iNumClients=0;
    std::memset(connections->clientList.Clients,0,sizeof(ConnApiClientT));
    connections->gameSocket=0;
    connections->voiceSocket=0;
    connections->state=0;
}

extern "C" const ConnApiClientListT* ConnApiGetClientList(ConnApiRefT* connections)
{ return &connections->clientList; }

extern "C" int ConnApiStatus2(ConnApiRefT* connections,int selector,void* output,int capacity)
{
    if(selector==NET_TAG_CALLBACK_FUNCTION) {
        if(!output || capacity<4) return -1;
        std::memcpy(output,&connections->callback,sizeof(connections->callback));return 0;
    }
    if(selector==NET_TAG_CALLBACK_CONTEXT) {
        if(!output || capacity<4) return -1;
        std::memcpy(output,&connections->callbackContext,sizeof(connections->callbackContext));return 0;
    }
    if(selector==NET_TAG_MAPPING_TIMEOUT) return connections->mappingTimeout;
    if(selector==NET_TAG_IN_GAME) return connections->state!=0;
    if(selector==NET_TAG_LINK_BUFFER_SIZE) return connections->linkBufferSize;
    if(selector==NET_TAG_INPUT_LIMIT) return connections->inputLimit;
    if(selector==NET_TAG_PORT_MAPPING) return connections->mappingEnabled;
    if(selector==NET_TAG_OUTPUT_LIMIT) return connections->outputLimit;
    if(selector==NET_TAG_MAX_PACKET_WIDTH) return connections->outputLimit;
    if(selector==NET_TAG_PEER) return connections->peerTopology;
    if(selector==NET_TAG_SESSION) { CopyConnectionText(static_cast<char*>(output),connections->sessionText,capacity);return 0; }
    if(selector==NET_TAG_TYPE) return connections->connectionTypes;
    return -1;
}

extern "C" int ConnApiControl(ConnApiRefT* connections,int selector,int value,int secondaryValue,void* pointer)
{
    if(selector==NET_TAG_AUTOMATIC) { connections->automaticUpdate=value;return 0; }
    if(selector==NET_TAG_CALLBACK_FUNCTION) { std::memcpy(&connections->callback,&pointer,sizeof(pointer));return 0; }
    if(selector==NET_TAG_CALLBACK_CONTEXT) { connections->callbackContext=pointer;return 0; }
    if(selector==NET_TAG_DISTANCE) {
        if(value>=connections->clientList.iNumClients) return -1;
        connections->clientList.Clients[value].pGameDistRef=static_cast<NetGameDistRefT*>(pointer);return 0;
    }
    if(selector==NET_TAG_MAPPING_SERVER) { CopyConnectionText(connections->mappingServer,static_cast<const char*>(pointer),sizeof(connections->mappingServer));return 0; }
    if(selector==NET_TAG_MAPPING_TIMEOUT) {
        connections->mappingTimeout=value;
        if(connections->mapper) {
            int timeout=static_cast<int>(static_cast<unsigned int>(value)*static_cast<unsigned int>(connections->clientList.iMaxClients));
            if(timeout>60000) timeout=60000;
            ConfigurePortMappingClient(connections->mapper,NET_TAG_TIME,timeout,0,0);
        }
        return 0;
    }
    if(selector==NET_TAG_LINK_BUFFER_SIZE) { connections->linkBufferSize=value;return 0; }
    if(selector==NET_TAG_INPUT_LIMIT) { connections->inputLimit=value;return 0; }
    if(selector==NET_TAG_PORT_MAPPING) { connections->mappingEnabled=value;return 0; }
    if(selector==NET_TAG_OUTPUT_LIMIT) { connections->outputLimit=value;return 0; }
    if(selector==NET_TAG_MAX_PACKET_WIDTH) { connections->outputLimit=value;return 0; }
    if(selector==NET_TAG_PEER) { connections->peerTopology=value;return 0; }
    if(selector==NET_TAG_TIME) {
        connections->connectionTimeout=value;
        if(connections->voice) ConfigureVoiceTransport(connections->voice,NET_TAG_TIME,value);
        return 0;
    }
    if(selector==NET_TAG_TYPE) { connections->connectionTypes=value;return 0; }
    return -1;
}

extern "C" ConnApiRefT* ConnApiCreate(const char* application,int port,int maximumClients,
                                      void (*callback)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context)
{
    const int size=sizeof(ConnApiRefT)+maximumClients*sizeof(ConnApiClientT);
    void* memory=NetAlloc(size);
    if(!memory) return 0;
    std::memset(memory,0,size);
    ConnApiRefT* connections=::new(memory) ConnApiRefT;
    for(int index=1;index<=maximumClients;++index) ::new(connections->clientList.Clients+index) ConnApiClientT;
    CopyConnectionText(connections->applicationName,application,sizeof(connections->applicationName));
    connections->gamePort=port;
    connections->clientList.iMaxClients=maximumClients;
    connections->callback=callback?callback:&DefaultConnectionCallback;
    connections->callbackContext=context;
    ::_strlwr(connections->applicationName);
    connections->connectionTimeout=15000;
    connections->mappingTimeout=15000;
    connections->mappingEnabled=1;
    connections->automaticUpdate=1;
    connections->connectionTypes=3;
    connections->linkBufferSize=1024;
    CopyConnectionText(connections->mappingServer,"demangler.ea.com",sizeof(connections->mappingServer));
    NetConnIdleAdd(&ConnectionManagerIdle,connections);
    return connections;
}

extern "C" void ConnApiOnline(ConnApiRefT* connections,const char* name,const DirtyAddrT* address)
{
    connections->advertising=NetGameUtilCreate();
    if(!connections->advertising) return;
    if(connections->mappingEnabled) {
        connections->mapper=CreatePortMappingClient(connections->mappingServer,3658,connections->applicationName,"");
        if(!connections->mapper) connections->mappingEnabled=0;
    }
    ConnApiControl(connections,NET_TAG_TIME,connections->connectionTimeout,0,0);
    ConnApiControl(connections,NET_TAG_MAPPING_TIMEOUT,connections->mappingTimeout,0,0);
    CopyConnectionText(connections->localName,name,sizeof(connections->localName));
    connections->localAddress=*address;
    NetGameUtilAdvert2(connections->advertising,connections->applicationName,connections->localName,"");
}

extern "C" void ConnApiDestroy(ConnApiRefT* connections)
{
    ConnApiDisconnect(connections);
    NetConnIdleDel(&ConnectionManagerIdle,connections);
    if(connections->voice && connections->ownsVoice==1) ReleaseVoiceTransport(connections->voice);
    if(connections->advertising) NetGameUtilDestroy(connections->advertising);
    if(connections->mapper) DestroyPortMappingClient(connections->mapper);
    connections->~ConnApiRefT();
    NetFree(connections);
}

struct HostentT
{
    int volatile done;
    unsigned int addr;
    int (*Done)(HostentT*);
    void (*Free)(HostentT*);
    char name[64];
    int sema;
    LONG thread;
    unsigned int timeout;
};

namespace NetworkSockets {
int HostLookupDone(HostentT* lookup) { return lookup->done; }

void ReleaseHostLookup(HostentT* lookup)
{
    if(InterlockedExchange(&lookup->thread,1)) {
        lookup->~HostentT();
        NetFree(lookup);
    }
}

DWORD WINAPI ResolveHostName(void* context)
{
    HostentT* lookup=static_cast<HostentT*>(context);
    in_addr address={};
    if(ResolveIPv4Address(lookup->name,address)) {
        lookup->addr=ntohl(address.s_addr);
        lookup->done=1;
    } else lookup->done=-1;
    ReleaseHostLookup(lookup);
    return 0;
}

HostentT* LookupHost(const char* name,int timeout)
{
    if(timeout<0) return 0;
    HostentT* lookup=::new(NetAlloc(sizeof(HostentT))) HostentT;
    std::memset(lookup,0,sizeof(*lookup));
    lookup->Done=&HostLookupDone;
    lookup->Free=&ReleaseHostLookup;
    const char* text=name;
    while(*text && (*text=='.' || (*text>='0' && *text<='9'))) ++text;
    if(!*text) {
        const char* digit=name;
        for(int octet=0;octet<4;++octet) {
            unsigned int value=0;
            while(*digit>='0' && *digit<='9') value=value*10u+unsigned(*digit++-'0');
            if(*digit!=(octet<3?'.':0) || static_cast<int>(value)>255) {
                lookup->done=-2; lookup->addr=0; lookup->thread=1; return lookup;
            }
            lookup->addr=(lookup->addr<<8)|value;
            ++digit;
            lookup->done=1;
        }
        lookup->thread=1;
        return lookup;
    }
    std::strncpy(lookup->name,name,sizeof(lookup->name)-1);
    DWORD threadId;
    HANDLE thread=CreateThread(0,0,&ResolveHostName,lookup,0,&threadId);
    if(thread) CloseHandle(thread);
    return lookup;
}
}

namespace {
struct MappingHttpClient
{
    NetworkSockets::Socket* socket;
    HostentT* lookup;
    char host[256];
    unsigned int address;
    int port,state,status;
    int connectionClose,headerLength,contentLength;
    char* buffer;
    int capacity,bodyOffset,received,bodyReceived,retries;
    unsigned int timeout,deadline;
    bool timedOut;
};

int CompareMappingText(const char* left,const char* right)
{
    int difference;
    do {
        signed char leftChar=*left++,rightChar=*right++;
        if(leftChar>='A' && leftChar<='Z') leftChar^=ASCII_LOWERCASE_BIT;
        if(rightChar>='A' && rightChar<='Z') rightChar^=ASCII_LOWERCASE_BIT;
        difference=leftChar-rightChar;
        if(!leftChar) break;
    } while(!difference);
    return difference;
}

void CloseMappingHttpSocket(MappingHttpClient& http)
{
    if(http.socket) {
        NetworkSockets::ShutdownSocket(http.socket,2);
        NetworkSockets::Close(http.socket);
        http.socket=0;
    }
}

int ReadMappingHttpBytes(MappingHttpClient& http,char* destination,int count)
{
    const int result=NetworkSockets::Receive(http.socket,destination,count,0,0,0);
    if(result>0) http.deadline=GetTickCount()+http.timeout;
    return result;
}

unsigned int ReadMappingDecimal(const char*& text)
{
    unsigned int number=0;
    while(*text>='0' && *text<='9') number=number*10u+unsigned(*text++-'0');
    return number;
}

const char* UpdateMappingHttp(MappingHttpClient& http)
{
    if(http.state && http.state!=7 && http.state!=8 && static_cast<int>(GetTickCount()-http.deadline)>=0) {
        http.state=8;
        http.timedOut=true;
    }
    if(http.state==1 && http.lookup) {
        const int state=http.lookup->done;
        if(state<0) {
            NetworkSockets::ReleaseHostLookup(http.lookup);
            http.lookup=0;
            http.state=8;
        } else if(state>0) {
            http.address=http.lookup->addr;
            NetworkSockets::ReleaseHostLookup(http.lookup);
            http.lookup=0;
        }
    }
    if(http.state==1 && http.address) {
        CloseMappingHttpSocket(http);
        const int retries=http.retries--;
        if(retries<0) { http.state=8; return 0; }
        http.socket=NetworkSockets::Open(AF_INET,SOCK_STREAM,0);
        if(http.socket) {
            sockaddr_in destination={};
            destination.sin_family=AF_INET;
            destination.sin_addr.s_addr=htonl(http.address);
            destination.sin_port=htons(static_cast<unsigned short>(http.port));
            NetworkSockets::Connect(http.socket,reinterpret_cast<sockaddr*>(&destination),sizeof(destination));
            http.received=0;
            http.state=2;
            http.deadline=GetTickCount()+http.timeout;
        }
    }
    if(http.state==2 && NetworkSockets::Status(http.socket,NET_TAG_STATUS,0,0)>0) http.state=3;
    if(http.state==3) {
        if(NetworkSockets::Send(http.socket,http.buffer,static_cast<int>(std::strlen(http.buffer)),0,0,0)>0)
            http.deadline=GetTickCount()+http.timeout;
        http.state=4;
    }
    if(http.state==4) {
        char first;
        const int result=NetworkSockets::Receive(http.socket,&first,1,0,0,0);
        if(result>0) {
            http.deadline=GetTickCount()+http.timeout;
            http.buffer[0]=first;
            http.received=1;
            http.state=5;
        } else if(result<0) { http.state=1; return 0; }
    }
    if(http.state==5) {
        const int result=ReadMappingHttpBytes(http,http.buffer+http.received,http.capacity-http.received);
        if(result<0) { http.state=8; CloseMappingHttpSocket(http); return 0; }
        http.received+=result;
        if(http.received<=4) return 0;
        char* end=0;
        for(int index=0;index<http.received-3;++index)
            if(!std::memcmp(http.buffer+index,"\r\n\r\n",4)) { end=http.buffer+index; break; }
        if(!end) return 0;
        http.headerLength=static_cast<int>(end-http.buffer)+4;
        end[2]=end[3]=0;
        if(std::strncmp(http.buffer,"HTTP",4)) { CloseMappingHttpSocket(http); http.state=8; return 0; }
        const char* text=http.buffer;
        while(*text && static_cast<signed char>(*text)>32) ++text;
        while(*text && static_cast<signed char>(*text)<=32) ++text;
        http.status=static_cast<int>(ReadMappingDecimal(text));
        http.contentLength=-1;
        text=std::strstr(http.buffer,"\nContent-Length:");
        if(text) {
            ++text;
            while(static_cast<signed char>(*text)>=32 && (*text<'0' || *text>'9')) ++text;
            http.contentLength=static_cast<int>(ReadMappingDecimal(text));
        }
        http.connectionClose=std::strstr(http.buffer,"\nConnection: close")!=0;
        end[2]='\r'; end[3]='\n';
        const int bodyBytes=http.received-http.headerLength;
        if(http.contentLength>=0 && bodyBytes==http.contentLength) {
            http.bodyOffset=http.headerLength;
            http.state=7;
            http.buffer[http.received]=0;
            return http.buffer+http.bodyOffset;
        }
        http.state=6;
        http.bodyReceived=bodyBytes;
    }
    if(http.state==6) {
        const int available=http.capacity-http.received;
        if(available<=0) return 0;
        const int result=ReadMappingHttpBytes(http,http.buffer+http.received,available);
        if(!result) return 0;
        if(result==-1) {
            if(http.contentLength!=-1 && http.contentLength!=http.bodyReceived) {
                http.state=8;
                CloseMappingHttpSocket(http);
            } else {
                http.contentLength=http.bodyReceived;
                CloseMappingHttpSocket(http);
                http.state=7;
            }
        } else if(result<0) { http.state=8; CloseMappingHttpSocket(http); }
        else { http.received+=result; http.bodyReceived+=result; }
        if(http.contentLength>=0 && http.bodyReceived>=http.contentLength) {
            http.state=7;
            http.buffer[http.received]=0;
            return http.buffer+http.bodyOffset;
        }
    }
    return 0;
}

int BeginMappingHttp(MappingHttpClient& http,const char* host,int port,const char* request)
{
    if(std::strlen(host)>=256) return -1;
    if(std::strlen(request)+1>static_cast<unsigned int>(http.capacity)) return -2;
    if(CompareMappingText(host,http.host) || port!=http.port) { CloseMappingHttpSocket(http); http.state=0; }
    if(http.state!=7 || http.connectionClose || !http.socket) { CloseMappingHttpSocket(http); http.state=0; }
    CopyLobbyText(http.buffer,http.capacity,request);
    http.retries=3;
    http.deadline=GetTickCount()+http.timeout;
    http.timedOut=false;
    if(http.state==7 && !CompareMappingText(host,http.host) && port==http.port) http.state=3;
    else {
        CopyLobbyText(http.host,sizeof(http.host),host);
        http.port=port;
        http.lookup=NetworkSockets::LookupHost(http.host,30);
        http.address=0;
        http.state=1;
    }
    http.status=0;
    UpdateMappingHttp(http);
    return 0;
}

int GetMappingHttp(MappingHttpClient& http,const char* host,int port,const char* path,const char* session)
{
    char request[512];
    C99Format::Print(request,sizeof(request),"GET %s HTTP/1.1\r\nCookie: sessionID=%s\r\nAccept: */*\r\nContent-Length: 0\r\nUser-Agent: Custom/1.0\r\nHost: %s\r\n\r\n",path,session,host);
    return BeginMappingHttp(http,host,port,request);
}

int PostMappingHttp(MappingHttpClient& http,const char* host,int port,const char* path,const char* session,const char* body)
{
    char request[512];
    C99Format::Print(request,sizeof(request),"POST %s HTTP/1.1\r\nCookie: sessionID=%s\r\nContent-Type: application/x-www-form-urlencoded\r\nContent-Length: %d\r\nHost: %s\r\n\r\n%s\r\n",path,session,static_cast<int>(std::strlen(body)),host,body);
    return BeginMappingHttp(http,host,port,request);
}

int ReadProbeField(const char* text,const char* key,char* output,int capacity,bool numbered)
{
    int identifier=-1;
    const char* field=std::strstr(text,key);
    if(!field) return identifier;
    if(numbered) {
        if(const char* suffix=std::strchr(field,'-')) {
            identifier=static_cast<signed char>(suffix[1])-'0';
            if(identifier<0 || identifier>9) identifier=-1;
        }
    } else identifier=1;
    field=std::strchr(field,'=');
    if(field) {
        ++field;
        int length=0;
        while(length<capacity-1 && *field!='\r' && *field!='\n' && *field) output[length++]=*field++;
        output[length]=0;
    }
    return identifier;
}
}

struct PortMappingClient
{
    NetworkSockets::Socket* probeSocket;
    NetworkSockets::Socket* importedSocket;
    unsigned int localAddress;
    int localPort;
    unsigned int peerAddress;
    int peerPort;
    char session[64],feature[32],key[64],server[32];
    int serverPort,protocolStatus;
    MappingHttpClient http;
    unsigned int nextProbePort;
    int state;
};

namespace {
struct MappingProbe
{
    int ordinal,count;
    unsigned int targetAddress;
    int targetPort,sourcePort,identifier;
    char tag[64];
};

void BeginMappingQuery(PortMappingClient* client)
{
    char path[256];
    C99Format::Print(path,sizeof(path),"/getPeerAddress?myIP=%s&myPort=%d&version=1.0",SocketInAddrGetText(client->localAddress),client->localPort);
    GetMappingHttp(client->http,client->server,client->serverPort,path,client->session);
    client->state=1;
}

const char* ReadMappingProtocolStatus(const char* response,int& status)
{
    status=-1;
    char value[32]={};
    if(const char* field=std::strstr(response,"status")) {
        field=std::strchr(field,'=');
        if(field) {
            ++field;
            int length=0;
            while(length<31 && *field!='\r' && *field!='\n' && *field) value[length++]=*field++;
            value[length]=0;
            const char* values[]={"success","probe","failure"};
            for(int index=0;index<3;++index) if(!std::strncmp(value,values[index],std::strlen(values[index]))) { status=index; break; }
        }
    }
    const char* body=std::strstr(response,"\n");
    if(body) while(*body=='\n') ++body;
    return body;
}

bool ReadMappedPeer(PortMappingClient* client,const char* text)
{
    char value[32]={};
    int found=0;
    if(std::strstr(text,"peerIP")) {
        ReadProbeField(text,"peerIP",value,sizeof(value),false);
        client->peerAddress=SocketInTextGetAddr(value);
        if(client->peerAddress) found=1;
    }
    if(std::strstr(text,"peerPort")) {
        ReadProbeField(text,"peerPort",value,sizeof(value),false);
        client->peerPort=std::atoi(value);
        ++found;
    }
    return found==2;
}

bool ReadMappingProbe(const char* text,MappingProbe& probe)
{
    if(!text) return false;
    probe.sourcePort=probe.identifier=-1;
    probe.ordinal=0;
    char value[64]={};
    int found=0;
    probe.identifier=ReadProbeField(text,"targetIP",value,sizeof(value),true);
    if(probe.identifier>=0) {
        probe.targetAddress=SocketInTextGetAddr(value);
        if(probe.targetAddress) found=1;
    }
    if(ReadProbeField(text,"targetPort",value,sizeof(value),true)==probe.identifier) {
        probe.targetPort=std::atoi(value);
        if(probe.targetPort>0) ++found;
    }
    if(ReadProbeField(text,"tag",value,sizeof(value),true)==probe.identifier) {
        std::strncpy(probe.tag,value,63);
        probe.tag[63]=0;
        ++found;
    }
    if(ReadProbeField(text,"sendCount",value,sizeof(value),true)==probe.identifier) {
        const int count=std::atoi(value);
        if(count>1 && count<32) { probe.count=count; ++found; }
    }
    if(ReadProbeField(text,"sourcePort",value,sizeof(value),true)==probe.identifier) {
        const int port=std::atoi(value);
        if(port>0) probe.sourcePort=port;
    }
    return found==4;
}

int BindMappingProbe(PortMappingClient* client,const MappingProbe& probe)
{
    if(client->probeSocket && client->probeSocket!=client->importedSocket) {
        NetworkSockets::ShutdownSocket(client->probeSocket,2);
        NetworkSockets::Close(client->probeSocket);
        client->probeSocket=0;
    }
    sockaddr_in local={};
    if(client->importedSocket && probe.sourcePort==client->localPort) client->probeSocket=client->importedSocket;
    else {
        client->probeSocket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
        if(!client->probeSocket) return -1;
        local.sin_family=AF_INET;
        if(probe.sourcePort!=-1) local.sin_port=htons(static_cast<unsigned short>(probe.sourcePort));
        else {
            const unsigned int next=client->nextProbePort;
            const unsigned int port=(next&PROBE_PORT_PREFIX_MASK)|((next+1u)&PROBE_PORT_COUNTER_MASK);
            local.sin_port=htons(static_cast<unsigned short>(port));
            client->nextProbePort=next+2u;
        }
        NetworkSockets::Bind(client->probeSocket,reinterpret_cast<sockaddr*>(&local),sizeof(local));
    }
    NetworkSockets::Status(client->probeSocket,NET_TAG_BIND,&local,sizeof(local));
    return ntohs(local.sin_port);
}

void SendMappingProbe(PortMappingClient* client,const MappingProbe& probe,int sourcePort)
{
    sockaddr_in destination={};
    destination.sin_family=AF_INET;
    destination.sin_addr.s_addr=htonl(probe.targetAddress);
    destination.sin_port=htons(static_cast<unsigned short>(probe.targetPort));
    char packet[128];
    C99Format::Print(packet,sizeof(packet),"sourceIP=%s\r\nsourcePort=%d\r\ntag=%s\r\nsendCount=%d\r\n",SocketInAddrGetText(client->localAddress),sourcePort,probe.tag,probe.ordinal);
    NetworkSockets::Send(client->probeSocket,packet,static_cast<int>(std::strlen(packet))+1,0,
                         reinterpret_cast<sockaddr*>(&destination),sizeof(destination));
}

int ProcessMappingProbes(PortMappingClient* client,const char* text)
{
    MappingProbe probe={};
    while(ReadMappingProbe(text,probe)) {
        const int sourcePort=BindMappingProbe(client,probe);
        if(sourcePort<0) return -1;
        for(probe.ordinal=0;probe.ordinal<probe.count;++probe.ordinal) SendMappingProbe(client,probe,sourcePort);
        text=std::strstr(text,"\n\n");
        if(text) while(*text=='\n') ++text;
    }
    return 0;
}

void ReleaseMappingProbeSocket(PortMappingClient* client)
{
    if(!client->probeSocket) return;
    if(client->probeSocket==client->importedSocket) {
        NetworkSockets::Release(client->probeSocket);
        client->importedSocket=0;
    } else {
        NetworkSockets::ShutdownSocket(client->probeSocket,2);
        NetworkSockets::Close(client->probeSocket);
    }
    client->probeSocket=0;
}

void CopyMappingText(char* output,const char* input,int capacity)
{
    if(input) std::strncpy(output,input,capacity-1);
    output[input?capacity-1:0]=0;
}
}

PortMappingClient* CreatePortMappingClient(const char* server,int port,const char* feature,const char* key)
{
    PortMappingClient* client=::new(NetAlloc(sizeof(PortMappingClient))) PortMappingClient;
    std::memset(client,0,sizeof(*client));
    client->http.capacity=1024;
    client->http.buffer=static_cast<char*>(NetAlloc(client->http.capacity+1));
    if(!client->http.buffer) { client->~PortMappingClient(); NetFree(client); return 0; }
    client->http.timeout=60000;
    client->nextProbePort=GetTickCount()%8000u+2000u;
    CopyMappingText(client->server,server,sizeof(client->server));
    client->serverPort=port;
    CopyMappingText(client->feature,feature,sizeof(client->feature));
    CopyMappingText(client->key,key,sizeof(client->key));
    return client;
}

void DestroyPortMappingClient(PortMappingClient* client)
{
    ReleaseMappingProbeSocket(client);
    CloseMappingHttpSocket(client->http);
    NetFree(client->http.buffer);
    client->~PortMappingClient();
    NetFree(client);
}

void BeginPortMapping(PortMappingClient* client,int port,const char* session)
{
    client->localAddress=NetworkSockets::LocalAddress();
    client->localPort=port;
    CopyMappingText(client->session,session,sizeof(client->session));
    CloseMappingHttpSocket(client->http);
    BeginMappingQuery(client);
}

void BeginPortMappingOnSocket(PortMappingClient* client,NetworkSockets::Socket* socket,const char* session)
{
    client->importedSocket=NetworkSockets::Import(reinterpret_cast<SOCKET>(socket));
    if(!client->importedSocket) return;
    client->localAddress=NetworkSockets::LocalAddress();
    sockaddr_in local={};
    NetworkSockets::Status(client->importedSocket,NET_TAG_BIND,&local,sizeof(local));
    client->localPort=ntohs(local.sin_port);
    CopyMappingText(client->session,session,sizeof(client->session));
    CloseMappingHttpSocket(client->http);
    BeginMappingQuery(client);
}

void UpdatePortMappingClient(PortMappingClient* client)
{
    if(client->state==1) {
        if(const char* response=UpdateMappingHttp(client->http)) {
            const char* body=ReadMappingProtocolStatus(response,client->protocolStatus);
            if(!client->protocolStatus) client->state=ReadMappedPeer(client,body)?2:3;
            else if(client->protocolStatus==1 && ProcessMappingProbes(client,body)>=0) BeginMappingQuery(client);
            else client->state=3;
        }
        if(client->http.status==400 || client->http.state==8) client->state=3;
    }
    if(client->state==4 && UpdateMappingHttp(client->http)) client->state=client->http.status==200?2:3;
}

int CompletePortMapping(PortMappingClient* client,unsigned int* address,int* port)
{
    if(client->state==2) {
        ReleaseMappingProbeSocket(client);
        if(address && port) { *address=client->peerAddress; *port=client->peerPort; }
        client->state=0;
        return 1;
    }
    return client->state==1 || client->state==4?0:-1;
}

void ReportPortMapping(PortMappingClient* client,int failure,int latency)
{
    if(failure>1) return;
    const char* statuses[]={"connected","failed"};
    char body[160];
    C99Format::Print(body,sizeof(body),"myIP=%s&myPort=%d&version=1.0&status=%s&gameFeatureID=%s\n",SocketInAddrGetText(client->localAddress),client->peerPort,statuses[failure],client->feature);
    if(latency>=0) {
        const std::size_t used=std::strlen(body);
        C99Format::Print(body+used,sizeof(body)-used,"&latency=%d",latency);
    }
    PostMappingHttp(client->http,client->server,client->serverPort,"/connectionStatus",client->session,body);
    client->state=4;
}

__declspec(noinline) int ConfigurePortMappingClient(PortMappingClient* client,int selector,int value,int secondaryValue,void* data)
{
    if(selector!=NET_TAG_TIME) return -1;
    client->http.timeout=static_cast<unsigned int>(value);
    return 0;
}

int ReadPortMappingStatus(PortMappingClient* client,int selector,void* buffer,int bufferSize)
{
    if(selector==NET_TAG_IDLE) return client->state==0;
    if(selector==NET_TAG_TIME) return client->http.timedOut;
    return -1;
}

namespace {
struct StreamRecord
{
    unsigned int tick;
    char* wire;
};

struct StreamQueue
{
    StreamRecord* records;
    int count,wireCapacity,head,tail;
    void* allocation;
};

short StreamRecordLength(const StreamRecord& record)
{
    short length;
    std::memcpy(&length,record.wire,sizeof(length));
    return length;
}

void SetStreamRecordLength(StreamRecord& record,short length)
{
    std::memcpy(record.wire,&length,sizeof(length));
}

void AllocateStreamQueue(StreamQueue& queue,int count,int wireCapacity)
{
    queue.count=count;
    queue.wireCapacity=wireCapacity;
    queue.allocation=NetAlloc(count*(sizeof(StreamRecord)+wireCapacity));
    queue.records=static_cast<StreamRecord*>(queue.allocation);
    char* wire=reinterpret_cast<char*>(queue.records+count);
    for(int index=0;index<count;++index) {
        const StreamRecord entry={0,wire+index*wireCapacity};
        ::new(queue.records+index) StreamRecord(entry);
    }
}

struct StreamTransport : CommRef
{
    StreamQueue input,output;
    NetworkSockets::CriticalSection criticalSection;
    int state,receivePosition,sendPosition,callbackDepth;
    unsigned int lastSendTick,lastReceiveTick,pendingEvents;
    void (*eventCallback)(CommRef*,int);
    sockaddr_in peer;
};

void ResetStreamQueues(StreamTransport* stream)
{
    stream->output.head=stream->output.tail=0;
    stream->input.head=stream->input.tail=0;
    stream->receivePosition=0;
    stream->sendPosition=-1;
    stream->lastSendTick=GetTickCount()-5000u;
}

void UpdateStreamEndpoints(StreamTransport* stream)
{
    sockaddr_in address={};
    NetworkSockets::Status(stream->socket,NET_TAG_PEER,&address,sizeof(address));
    stream->peerAddress=ntohl(address.sin_addr.s_addr);
    stream->hostPort=ntohs(address.sin_port);
    NetworkSockets::Status(stream->socket,NET_TAG_BIND,&address,sizeof(address));
    stream->hostAddress=ntohl(address.sin_addr.s_addr);
    stream->hostPort=ntohs(address.sin_port);
}

int StreamSocketCallback(NetworkSockets::Socket* socket,int eventFlags,void* context);

int PumpStream(StreamTransport* stream)
{
    int receivedBytes=0;
    if(stream->state==2 && NetworkSockets::Status(stream->socket,NET_TAG_STATUS,0,0)>0) {
        stream->state=4;
        UpdateStreamEndpoints(stream);
    }
    if(stream->state==3) {
        sockaddr_in remote;
        int length=sizeof(remote);
        if(NetworkSockets::Socket* accepted=NetworkSockets::Accept(stream->socket,reinterpret_cast<sockaddr*>(&remote),&length)) {
            NetworkSockets::Close(stream->socket);
            stream->socket=accepted;
            NetworkSockets::SetCallback(accepted,2,100,stream,&StreamSocketCallback);
            stream->state=4;
            UpdateStreamEndpoints(stream);
        }
    }
    while(stream->state==4 && (stream->input.head+1)%stream->input.count!=stream->input.tail) {
        StreamRecord& record=stream->input.records[stream->input.head];
        const int position=stream->receivePosition;
        const int expected=position<2?2:StreamRecordLength(record)+2;
        const int result=NetworkSockets::Receive(stream->socket,record.wire+position,expected-position,0,0,0);
        if(!result) break;
        if(result<0) { stream->state=5; break; }
        const unsigned int tick=GetTickCount();
        stream->lastReceiveTick=tick;
        if(!position) record.tick=tick;
        receivedBytes+=result;
        stream->receivePosition+=result;
        if(stream->receivePosition>=2 && stream->receivePosition>=StreamRecordLength(record)+2) {
            stream->receivePosition=0;
            if(StreamRecordLength(record)) {
                ++stream->callbackDepth;
                stream->input.head=(stream->input.head+1)%stream->input.count;
                if(stream->RecvCallback) stream->RecvCallback(stream,record.wire+2,StreamRecordLength(record),record.tick);
                --stream->callbackDepth;
                stream->pendingEvents|=1;
            }
        }
    }
    if(stream->state==4) {
        if(stream->sendPosition<0 && stream->output.head==stream->output.tail && GetTickCount()>stream->lastSendTick+50u) {
            StreamRecord& record=stream->output.records[stream->output.head];
            record.tick=GetTickCount();
            SetStreamRecordLength(record,0);
            stream->output.head=(stream->output.head+1)%stream->output.count;
        }
        while(stream->state==4) {
            if(stream->sendPosition<0) {
                if(stream->output.head==stream->output.tail) break;
                stream->sendPosition=0;
                StreamRecord& record=stream->output.records[stream->output.tail];
                if(stream->SendCallback) stream->SendCallback(stream,record.wire+2,StreamRecordLength(record),0);
            }
            StreamRecord& record=stream->output.records[stream->output.tail];
            const int length=StreamRecordLength(record)+2;
            const int result=NetworkSockets::Send(stream->socket,record.wire+stream->sendPosition,length-stream->sendPosition,0,0,0);
            if(result<=0) break;
            stream->lastSendTick=GetTickCount();
            stream->sendPosition+=result;
            if(stream->sendPosition==length) {
                stream->sendPosition=-1;
                stream->output.tail=(stream->output.tail+1)%stream->output.count;
            }
        }
    }
    if(!stream->callbackDepth && stream->pendingEvents) {
        const unsigned int events=stream->pendingEvents;
        ++stream->callbackDepth;
        if(stream->eventCallback) stream->eventCallback(stream,events);
        --stream->callbackDepth;
        stream->pendingEvents=0;
    }
    return receivedBytes;
}

int StreamSocketCallback(NetworkSockets::Socket* socket,int eventFlags,void* context)
{
    StreamTransport* stream=static_cast<StreamTransport*>(context);
    if(NetworkSockets::TryEnterNetworkCriticalSection(&stream->criticalSection)) {
        PumpStream(stream);
        NetworkSockets::LeaveNetworkCriticalSection(&stream->criticalSection);
    }
    return 0;
}

void DestroyStreamTransport(CommRef* reference)
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    if(stream->state==4) stream->state=5;
    if(stream->socket) { NetworkSockets::Close(stream->socket); stream->socket=0; }
    NetworkSockets::DeleteNetworkCriticalSection(&stream->criticalSection);
    NetFree(stream->input.allocation);
    NetFree(stream->output.allocation);
    stream->~StreamTransport();
    NetFree(stream);
}

void SetStreamCallback(CommRef* reference,void (*callback)(CommRef*,int))
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    stream->eventCallback=callback;
    stream->pendingEvents|=2;
}

int DisconnectStreamTransport(CommRef* reference)
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    if(stream->state==3) stream->socket=0;
    if(stream->socket) { NetworkSockets::Close(stream->socket); stream->socket=0; }
    stream->state=1;
    return 0;
}

int StreamTransportStatus(CommRef* reference)
{
    const int state=static_cast<StreamTransport*>(reference)->state;
    if(state==2 || state==3) return 2;
    if(state==1 || state==5) return 1;
    return state==4?3:4;
}

unsigned int StreamTransportTick(CommRef* commRef) { return GetTickCount(); }

int QueueStreamPacket(CommRef* reference,const void* input,int length,unsigned int flags)
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    if(stream->state!=4) return -2;
    StreamQueue& queue=stream->output;
    const int next=(queue.head+1)%queue.count;
    if(next==queue.tail) return 0;
    if(length>queue.wireCapacity-4) return -6;
    if(!length) return (queue.count-queue.tail+queue.head)%queue.count+1;
    StreamRecord& record=queue.records[queue.head];
    SetStreamRecordLength(record,static_cast<short>(length));
    std::memcpy(record.wire+2,input,length);
    record.tick=GetTickCount();
    queue.head=next;
    StreamSocketCallback(stream->socket,0,stream);
    const int remaining=(queue.count-queue.tail+queue.head)%queue.count;
    return remaining>0?remaining:1;
}

int PeekStreamPacket(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    StreamQueue& queue=static_cast<StreamTransport*>(reference)->input;
    if(queue.tail==queue.head) return -7;
    const StreamRecord& record=queue.records[queue.tail];
    const int length=StreamRecordLength(record);
    std::memcpy(output,record.wire+2,length<capacity?length:capacity);
    if(tick) *tick=record.tick;
    return length;
}

int ReceiveStreamPacket(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    const int result=PeekStreamPacket(reference,output,capacity,tick);
    if(result>=0) {
        StreamQueue& queue=static_cast<StreamTransport*>(reference)->input;
        queue.tail=(queue.tail+1)%queue.count;
    }
    return result;
}

int ListenStreamTransport(CommRef* reference,const char* text)
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    if(stream->state!=1 || stream->socket) return -2;
    unsigned int address,port;
    if(!(ParseConnectionAddress(address,port,0,text)&2)) return -3;
    ResetStreamQueues(stream);
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_STREAM,0);
    if(!stream->socket) return -4;
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_addr.s_addr=htonl(address);
    local.sin_port=htons(static_cast<unsigned short>(port));
    if(NetworkSockets::Bind(stream->socket,reinterpret_cast<sockaddr*>(&local),sizeof(local))<0) {
        NetworkSockets::Close(stream->socket);
        stream->socket=0;
        return -5;
    }
    NetworkSockets::Listen(stream->socket,5);
    NetworkSockets::SetCallback(stream->socket,2,100,stream,&StreamSocketCallback);
    stream->state=3;
    return 0;
}

int ConnectStreamTransport(CommRef* reference,const char* text)
{
    StreamTransport* stream=static_cast<StreamTransport*>(reference);
    if(stream->state!=1 || stream->socket) return -2;
    unsigned int address,port;
    if(ParseConnectionAddress(address,port,0,text)!=3) return -3;
    ResetStreamQueues(stream);
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_STREAM,0);
    if(!stream->socket) return -4;
    stream->peer=sockaddr_in();
    stream->peer.sin_family=AF_INET;
    stream->peer.sin_addr.s_addr=htonl(address);
    stream->peer.sin_port=htons(static_cast<unsigned short>(port));
    NetworkSockets::Connect(stream->socket,reinterpret_cast<sockaddr*>(&stream->peer),sizeof(stream->peer));
    NetworkSockets::SetCallback(stream->socket,2,100,stream,&StreamSocketCallback);
    stream->state=2;
    return 0;
}
}

CommRef* CreateStreamTransport(int maximumWidth,int inputCount,int outputCount)
{
    void* memory=NetAlloc(sizeof(StreamTransport));
    if(!memory) return 0;
    StreamTransport* stream=::new(memory) StreamTransport();
    stream->Construct=&CreateStreamTransport;
    stream->Resolve=&ResolveUnsupportedNetworkName;
    stream->Unresolve=&FinishSynchronousAddressResolution;
    stream->Unlisten=&DisconnectStreamTransport;
    std::memcpy(stream->protocol,"TCP",sizeof("TCP"));
    stream->Destroy=&DestroyStreamTransport;
    stream->Listen=&ListenStreamTransport;
    stream->Connect=&ConnectStreamTransport;
    stream->Unconnect=&DisconnectStreamTransport;
    stream->Callback=&SetStreamCallback;
    stream->Status=&StreamTransportStatus;
    stream->Tick=&StreamTransportTick;
    stream->Send=&QueueStreamPacket;
    stream->Peek=&PeekStreamPacket;
    stream->Recv=&ReceiveStreamPacket;
    NetworkSockets::InitializeCriticalSection(&stream->criticalSection);
    const int stride=(maximumWidth+11)&NETWORK_VALUE_SEQUENCE_LIMIT;
    AllocateStreamQueue(stream->input,inputCount,stride-4);
    AllocateStreamQueue(stream->output,outputCount,stride-4);
    stream->state=1;
    stream->sendPosition=0;
    return stream;
}

namespace {
struct PacketStreamRecord
{
    unsigned int tick;
    int length;
    char* wire;
};

struct PacketStreamQueue
{
    PacketStreamRecord* records;
    void* allocation;
    int count,head,tail,wireCapacity;
};

void AllocatePacketStreamQueue(PacketStreamQueue& queue,int count,int wireCapacity)
{
    queue.count=count;
    queue.wireCapacity=wireCapacity;
    queue.allocation=NetAlloc(count*(sizeof(PacketStreamRecord)+wireCapacity));
    queue.records=static_cast<PacketStreamRecord*>(queue.allocation);
    char* wire=reinterpret_cast<char*>(queue.records+count);
    for(int index=0;index<count;++index) {
        const PacketStreamRecord entry={0,0,wire+index*wireCapacity};
        ::new(queue.records+index) PacketStreamRecord(entry);
    }
}

struct PacketStreamTransport : CommRef
{
    PacketStreamQueue input,output;
    NetworkSockets::CriticalSection criticalSection;
    sockaddr_in peer;
    int state,maximumWidth,unreliableReserve,callbackDepth;
    unsigned int lastSendTick,lastControlTick,pendingEvents;
    unsigned int nextUnreliable,lastUnreliable,nextReliable;
    int lastReliable;
    void (*eventCallback)(CommRef*,int);
};

void ResetPacketStreamQueues(PacketStreamTransport* stream)
{
    stream->input.head=stream->input.tail=0;
    stream->output.head=stream->output.tail=0;
    stream->lastSendTick=GetTickCount()-5000u;
    stream->lastReliable=-1;
}

void UpdatePacketStreamEndpoints(PacketStreamTransport* stream,const sockaddr_in& peer)
{
    stream->peerAddress=ntohl(peer.sin_addr.s_addr);
    stream->peerPort=ntohs(peer.sin_port);
    sockaddr_in local={};
    NetworkSockets::Status(stream->socket,NET_TAG_BIND,&local,sizeof(local));
    stream->hostAddress=NetworkSockets::LocalAddress();
    stream->hostPort=ntohs(local.sin_port);
}

int SendPacketStreamRecord(PacketStreamTransport* stream,const PacketStreamRecord& record)
{
    const int size=record.length+1;
    const int sent=NetworkSockets::Send(stream->socket,record.wire,size,0,reinterpret_cast<const sockaddr*>(&stream->peer),sizeof(stream->peer));
    if(sent!=size) return -1;
    stream->lastSendTick=GetTickCount();
    stream->bytesSent+=size;
    ++stream->packetsSent;
    return size;
}

void SendPacketStreamControl(PacketStreamTransport* stream,unsigned char code)
{
    const char message=static_cast<char>(code);
    if(NetworkSockets::Send(stream->socket,&message,1,0,reinterpret_cast<const sockaddr*>(&stream->peer),sizeof(stream->peer))==1) {
        stream->lastSendTick=GetTickCount();
        ++stream->bytesSent;
        ++stream->packetsSent;
    }
}

void UpdatePacketStreamHandshake(PacketStreamTransport* stream)
{
    if(!stream->peer.sin_addr.s_addr || !stream->peer.sin_port || GetTickCount()-stream->lastSendTick<1000) return;
    if(stream->state==1) SendPacketStreamControl(stream,PACKET_CONTROL_CONNECT);
    else if(stream->state==2) SendPacketStreamControl(stream,PACKET_CONTROL_LISTEN);
}

void HandlePacketStreamControl(PacketStreamTransport* stream,unsigned char code,const sockaddr_in& source)
{
    stream->lastControlTick=GetTickCount()-1000u;
    switch(code) {
    case PACKET_CONTROL_CONNECT:
        if(stream->state==2) {
            stream->peer=source;
            UpdatePacketStreamEndpoints(stream,source);
            stream->state=3;
        }
        SendPacketStreamControl(stream,PACKET_CONTROL_ACCEPT);
        break;
    case PACKET_CONTROL_LISTEN:
        if(stream->state==1) stream->peer=source;
        break;
    case PACKET_CONTROL_ACCEPT:
        if(stream->state==1) { UpdatePacketStreamEndpoints(stream,source); stream->state=3; }
        break;
    case PACKET_CONTROL_DISCONNECT:
        if(stream->state==3) stream->state=4;
        break;
    }
}

int StorePacketStreamRecord(PacketStreamTransport* stream,PacketStreamRecord& record)
{
    const unsigned int code=static_cast<unsigned char>(record.wire[0]);
    const int queued=(stream->input.count-stream->input.tail+stream->input.head)%stream->input.count;
    if(code>=PACKET_CONTROL_UNRELIABLE_BASE && code<PACKET_CONTROL_RELIABLE_BASE) {
        const int free=stream->input.count-queued;
        if(free<=stream->unreliableReserve) return -1;
        stream->lastUnreliable=code-PACKET_CONTROL_UNRELIABLE_BASE;
    } else {
        if((stream->input.head+1)%stream->input.count==stream->input.tail) return -1;
        const int sequence=static_cast<int>(code)-PACKET_CONTROL_RELIABLE_BASE;
        const int expected=(stream->lastReliable+1)&PACKET_CONTROL_SEQUENCE_MASK;
        if(sequence!=expected) return sequence==stream->lastReliable;
        stream->lastReliable=sequence;
    }
    ++stream->callbackDepth;
    stream->input.head=(stream->input.head+1)%stream->input.count;
    stream->pendingEvents|=1;
    if(stream->RecvCallback) stream->RecvCallback(stream,record.wire+1,record.length,record.tick);
    --stream->callbackDepth;
    return 1;
}

void ReceivePacketStreamRecords(PacketStreamTransport* stream)
{
    int accepted=0;
    while(stream->state>=1 && stream->state<=3 && accepted>=0) {
        PacketStreamRecord& record=stream->input.records[stream->input.head];
        sockaddr_in source={};
        int sourceSize=sizeof(source);
        const int result=NetworkSockets::Receive(stream->socket,record.wire,stream->input.wireCapacity,0,
                                                 reinterpret_cast<sockaddr*>(&source),&sourceSize);
        if(result<=0) { if(result<0) stream->state=4; break; }
        record.length=result;
        const unsigned char* time=reinterpret_cast<const unsigned char*>(source.sin_zero);
        record.tick=(unsigned(time[0])<<24)|(unsigned(time[1])<<16)|(unsigned(time[2])<<8)|time[3];
        const unsigned int code=static_cast<unsigned char>(record.wire[0]);
        if(code>=PACKET_CONTROL_CONNECT && code<=PACKET_CONTROL_LAST_CONTROL) HandlePacketStreamControl(stream,static_cast<unsigned char>(code),source);
        else if(code>=PACKET_CONTROL_ACK_BASE) {
            const unsigned int sequence=static_cast<unsigned char>(stream->output.records[stream->output.tail].wire[0])-PACKET_CONTROL_RELIABLE_BASE_UINT;
            if(code-PACKET_CONTROL_ACK_BASE==sequence) stream->output.tail=(stream->output.tail+1)%stream->output.count;
        } else {
            accepted=StorePacketStreamRecord(stream,record);
            if(accepted==1 && code>=PACKET_CONTROL_RELIABLE_BASE && code<PACKET_CONTROL_ACK_BASE) SendPacketStreamControl(stream,static_cast<unsigned char>(code+PACKET_CONTROL_ACK_OFFSET));
        }
    }
}

void PumpPacketStream(PacketStreamTransport* stream)
{
    if(stream->state==1 || stream->state==2) UpdatePacketStreamHandshake(stream);
    ReceivePacketStreamRecords(stream);
    if(stream->state==3) {
        if(stream->output.head==stream->output.tail && GetTickCount()>stream->lastSendTick+5000u) SendPacketStreamControl(stream,PACKET_CONTROL_KEEP_ALIVE);
        if(stream->state==3 && stream->output.head!=stream->output.tail) {
            PacketStreamRecord& record=stream->output.records[stream->output.tail];
            if(!record.tick || GetTickCount()-record.tick>=250u)
                if(SendPacketStreamRecord(stream,record)>=0) record.tick=GetTickCount();
        }
    }
    if(!stream->callbackDepth && stream->pendingEvents) {
        const unsigned int events=stream->pendingEvents;
        ++stream->callbackDepth;
        if(stream->eventCallback) stream->eventCallback(stream,events);
        --stream->callbackDepth;
        stream->pendingEvents=0;
    }
}

int PacketStreamSocketCallback(NetworkSockets::Socket* socket,int eventFlags,void* context)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(context);
    if(NetworkSockets::TryEnterNetworkCriticalSection(&stream->criticalSection)) {
        PumpPacketStream(stream);
        NetworkSockets::LeaveNetworkCriticalSection(&stream->criticalSection);
    }
    return 0;
}

void DestroyPacketStreamTransport(CommRef* reference)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    if(stream->state==3) { SendPacketStreamControl(stream,PACKET_CONTROL_DISCONNECT); stream->state=4; }
    if(stream->socket) { NetworkSockets::Close(stream->socket); stream->socket=0; }
    NetworkSockets::DeleteNetworkCriticalSection(&stream->criticalSection);
    NetFree(stream->input.allocation);
    NetFree(stream->output.allocation);
    stream->~PacketStreamTransport();
    NetFree(stream);
}

void SetPacketStreamCallback(CommRef* reference,void (*callback)(CommRef*,int))
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    stream->eventCallback=callback;
    stream->pendingEvents|=2;
}

int DisconnectPacketStreamTransport(CommRef* reference)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    if(stream->socket) { NetworkSockets::Close(stream->socket); stream->socket=0; }
    stream->state=0;
    return 0;
}

int PacketStreamTransportStatus(CommRef* reference)
{
    const int state=static_cast<PacketStreamTransport*>(reference)->state;
    if(state==1 || state==2) return 2;
    if(!state || state==4) return 1;
    return state==3?3:4;
}

int QueuePacketStreamRecord(CommRef* reference,const void* input,int length,unsigned int flags)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    if(stream->state!=3) return -2;
    PacketStreamQueue& queue=stream->output;
    if((queue.head+1)%queue.count==queue.tail) return 0;
    if(length>stream->maximumWidth) return -6;
    const int queued=(queue.count-queue.tail+queue.head)%queue.count;
    if(!length) return queued+1;
    PacketStreamRecord& record=queue.records[queue.head];
    record.length=length;
    std::memcpy(record.wire+1,input,length);
    if(flags&1) {
        record.wire[0]=static_cast<char>(stream->nextUnreliable+PACKET_CONTROL_UNRELIABLE_BASE);
        stream->nextUnreliable=(stream->nextUnreliable+1)&PACKET_CONTROL_SEQUENCE_MASK;
        SendPacketStreamRecord(stream,record);
        return 1;
    }
    record.wire[0]=static_cast<char>(stream->nextReliable+PACKET_CONTROL_RELIABLE_BASE);
    stream->nextReliable=(stream->nextReliable+1)&PACKET_CONTROL_SEQUENCE_MASK;
    record.tick=0;
    queue.head=(queue.head+1)%queue.count;
    PacketStreamSocketCallback(stream->socket,0,stream);
    const int remaining=(queue.count-queue.tail+queue.head)%queue.count;
    return remaining>0?remaining:1;
}

int PeekPacketStreamRecord(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    PacketStreamQueue& queue=static_cast<PacketStreamTransport*>(reference)->input;
    if(queue.tail==queue.head) return -7;
    const PacketStreamRecord& record=queue.records[queue.tail];
    const int length=record.length-1;
    std::memcpy(output,record.wire+1,length<capacity?length:capacity);
    if(tick) *tick=record.tick;
    return length;
}

int ReceivePacketStreamRecord(CommRef* reference,void* output,int capacity,unsigned int* tick)
{
    const int result=PeekPacketStreamRecord(reference,output,capacity,tick);
    if(result>=0) {
        PacketStreamQueue& queue=static_cast<PacketStreamTransport*>(reference)->input;
        queue.tail=(queue.tail+1)%queue.count;
    }
    return result;
}

int ListenPacketStreamTransport(CommRef* reference,const char* text)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    if(stream->state || stream->socket) return -2;
    unsigned int address,localPort,peerPort;
    if(!(ParseConnectionAddress(address,localPort,&peerPort,text)&2)) return -3;
    ResetPacketStreamQueues(stream);
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
    if(!stream->socket) return -4;
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(static_cast<unsigned short>(localPort));
    if(NetworkSockets::Bind(stream->socket,reinterpret_cast<sockaddr*>(&local),sizeof(local))<0) {
        NetworkSockets::Close(stream->socket); stream->socket=0; return -5;
    }
    NetworkSockets::SetCallback(stream->socket,2,100,stream,&PacketStreamSocketCallback);
    if(address) {
        stream->peer=sockaddr_in(); stream->peer.sin_family=AF_INET;
        stream->peer.sin_addr.s_addr=htonl(address);
        stream->peer.sin_port=htons(static_cast<unsigned short>(peerPort?peerPort:localPort+1));
    }
    stream->state=2;
    return 0;
}

int ConnectPacketStreamTransport(CommRef* reference,const char* text)
{
    PacketStreamTransport* stream=static_cast<PacketStreamTransport*>(reference);
    if(stream->state || stream->socket) return -2;
    unsigned int address,localPort,peerPort;
    if((ParseConnectionAddress(address,localPort,&peerPort,text)&3)!=3) return -3;
    if(!peerPort) { peerPort=localPort; ++localPort; }
    ResetPacketStreamQueues(stream);
    stream->socket=NetworkSockets::Open(AF_INET,SOCK_DGRAM,0);
    if(!stream->socket) return -4;
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(static_cast<unsigned short>(localPort));
    if(NetworkSockets::Bind(stream->socket,reinterpret_cast<sockaddr*>(&local),sizeof(local))<0) return -5;
    stream->peer=sockaddr_in(); stream->peer.sin_family=AF_INET;
    stream->peer.sin_addr.s_addr=htonl(address);
    stream->peer.sin_port=htons(static_cast<unsigned short>(peerPort));
    NetworkSockets::SetCallback(stream->socket,2,100,stream,&PacketStreamSocketCallback);
    stream->state=1;
    return 0;
}
}

CommRef* CreatePacketStreamTransport(int maximumWidth,int inputCount,int outputCount)
{
    void* memory=NetAlloc(sizeof(PacketStreamTransport));
    if(!memory) return 0;
    PacketStreamTransport* stream=::new(memory) PacketStreamTransport();
    stream->Construct=&CreatePacketStreamTransport;
    stream->Resolve=&ResolveUnsupportedNetworkName;
    stream->Unresolve=&FinishSynchronousAddressResolution;
    stream->Unlisten=&DisconnectPacketStreamTransport;
    std::memcpy(stream->protocol,"SRP",sizeof("SRP"));
    stream->Destroy=&DestroyPacketStreamTransport;
    stream->Listen=&ListenPacketStreamTransport;
    stream->Connect=&ConnectPacketStreamTransport;
    stream->Unconnect=&DisconnectPacketStreamTransport;
    stream->Callback=&SetPacketStreamCallback;
    stream->Status=&PacketStreamTransportStatus;
    stream->Tick=&StreamTransportTick;
    stream->Send=&QueuePacketStreamRecord;
    stream->Peek=&PeekPacketStreamRecord;
    stream->Recv=&ReceivePacketStreamRecord;
    NetworkSockets::InitializeCriticalSection(&stream->criticalSection);
    const int stride=(maximumWidth+14)&NETWORK_VALUE_SEQUENCE_LIMIT;
    stream->maximumWidth=stride-11;
    stream->unreliableReserve=inputCount/8;
    AllocatePacketStreamQueue(stream->input,inputCount,stride);
    AllocatePacketStreamQueue(stream->output,outputCount,stride-8);
    return stream;
}

typedef void (*LobbyCallback)(LobbyApiRefT*,LobbyApiMsgT*,void*);
typedef void (*LoginCallback)(LobbyLoginRefT*,LobbyLoginContextE,LobbyLoginStatusE,void*);
extern "C" int LobbyApiConnect(LobbyApiRefT* lobby,const char* endpoint,int port,LobbyCallback callback,void* context,unsigned int timeout);
void ComputeAuthenticationPatternDigest(const char* pattern,int length,char* output,int capacity);

struct LobbyLoginRefT
{
    LobbyApiRefT* lobby;
    const LobbyLoginAlertT* alerts;
    LobbyLoginAlertT customAlert;
    LobbyLoginContextE contexts[16];
    int contextIndex;
    LobbyLoginStatusE status;
    LobbyLoginContextE contextAfterAlert;
    int connectionCallback,idleCallback,requestID;
    LobbyLoginContextE callbackContext;
    LoginCallback callback;
    void* callbackData;
    LobbyLoginNameListT names,automaticNames;
    struct Response
    {
        int responseKind,responseCode;
        char response[512],gameTag[20];
    };
    enum { ResponseOffset = 0x188 };
    __forceinline Response& Reply()
    {
        return *reinterpret_cast<Response*>(reinterpret_cast<unsigned char*>(this)+ResponseOffset);
    }
    __forceinline const Response& Reply() const
    {
        return *reinterpret_cast<const Response*>(reinterpret_cast<const unsigned char*>(this)+ResponseOffset);
    }
    struct Request
    {
        char request[768],patternDigest[33];
        unsigned char automatic,multiplePersonas;
    };
    enum { RequestOffset = 0x5C8 };
    __forceinline Request& Pending()
    {
        return *reinterpret_cast<Request*>(reinterpret_cast<unsigned char*>(this)+RequestOffset);
    }
    __forceinline const Request& Pending() const
    {
        return *reinterpret_cast<const Request*>(reinterpret_cast<const unsigned char*>(this)+RequestOffset);
    }

};

extern "C" LobbyApiMsgT* LobbyLoginGetLastResponse(LobbyLoginRefT* login,LobbyApiMsgT* response)
{
    *response=LobbyApiMsgT();
    response->kind=login->Reply().responseKind;
    response->code=login->Reply().responseCode;
    response->pData=login->Reply().response;
    return response;
}

const char* GetNetworkMacText()
{
    static unsigned char address[16];
    static char text[14];
    if(!text[0] && NetConnStatus(NET_TAG_MAC_ADDRESS,address,sizeof(address))>0) {
        static const char digits[]="0123456789abcdef";
        text[0]='$';
        for(int index=0;index<6;++index) {
            text[index*2+1]=digits[address[index]>>4];
            text[index*2+2]=digits[address[index]&15];
        }
        text[13]=0;
    }
    return text;
}

namespace {
int ReadLobbyListElement(const char* value,char* output,int capacity,const char* fallback,int index,int delimiter)
{
    while(value && index>0) {
        const unsigned char terminator=*value=='"'?'"':static_cast<unsigned char>(delimiter);
        const unsigned char minimum=*value=='"'?' ': '!';
        if(*value=='"') ++value;
        while(static_cast<unsigned char>(*value)!=terminator && static_cast<unsigned char>(*value)>=minimum) ++value;
        if(*value=='"' && terminator=='"') ++value;
        if(static_cast<signed char>(*value)!=delimiter) { value=0; break; }
        ++value;
        --index;
    }
    if(!value) {
        if(!fallback) return -1;
        if(!output) return static_cast<int>(std::strlen(fallback));
        return CopyLobbyText(output,capacity,fallback);
    }
    const unsigned char terminator=*value=='"'?'"':static_cast<unsigned char>(delimiter);
    const unsigned char minimum=*value=='"'?' ': '!';
    if(*value=='"') ++value;
    if(!output) {
        int count=0;
        while(static_cast<unsigned char>(*value)!=terminator && static_cast<unsigned char>(*value)>=minimum) {
            if(*value=='%' && static_cast<unsigned char>(value[1])>=ASCII_SPACE_CODE && static_cast<unsigned char>(value[2])>=ASCII_SPACE_CODE) value+=2;
            ++value;
            ++count;
        }
        return count;
    }
    if(capacity<1) return -1;
    int count=0;
    while(static_cast<unsigned char>(*value)!=terminator && static_cast<unsigned char>(*value)>=minimum &&
          (!output || count<capacity-1)) {
        unsigned char character=static_cast<unsigned char>(*value++);
        if(character=='%' && *value=='%') ++value;
        else if(character=='%' && static_cast<unsigned char>(value[0])>=ASCII_SPACE_CODE && static_cast<unsigned char>(value[1])>=ASCII_SPACE_CODE) {
            struct Hex { static unsigned char Nibble(unsigned char hexDigit) {
                if(hexDigit>='0' && hexDigit<='9') return hexDigit-'0';
                if(hexDigit>='A' && hexDigit<='F') return hexDigit-'A'+10;
                if(hexDigit>='a' && hexDigit<='f') return hexDigit-'a'+10;
                return NETWORK_INVALID_HEX_DIGIT;
            } };
            character=static_cast<unsigned char>((Hex::Nibble(value[0])<<4)|Hex::Nibble(value[1]));
            value+=2;
        }
        if(output) output[count]=static_cast<char>(character);
        ++count;
    }
    if(output) output[count]=0;
    return count;
}

void ReadLoginNames(const char* record,LobbyLoginNameListT& names,const char* field)
{
    int count=0;
    while(count<4 && ReadLobbyListElement(TagFieldFind(record,field),names.strNames[count],32,"",count,',')>=1) ++count;
    names.iNumNames=count;
}

void ChangeLoginContext(LobbyLoginRefT* login,LobbyLoginContextE context,bool push)
{
    if(context>=LOBBYLOGIN_NUMCONTEXTS && context!=LOBBYLOGIN_CONTEXT_PREVIOUS) return;
    if(context==LOBBYLOGIN_CONTEXT_PREVIOUS) {
        if(login->contextIndex>0) --login->contextIndex;
    } else if(context==LOBBYLOGIN_CONTEXT_OFFLINE) {
        while(login->contexts[login->contextIndex]!=LOBBYLOGIN_CONTEXT_OFFLINE)
            ChangeLoginContext(login,LOBBYLOGIN_CONTEXT_PREVIOUS,true);
    } else if(login->contextIndex<15) {
        if(push) ++login->contextIndex;
        login->contexts[login->contextIndex]=context;
    }
}

void SetLoginResponse(LobbyLoginRefT* login,const LobbyApiMsgT* message)
{
    if(message->pData) CopyLobbyText(login->Reply().response,sizeof(login->Reply().response),message->pData);
    else login->Reply().response[0]=0;
    login->Reply().responseCode=message->code;
}

void LoginPersonaResponse(LobbyApiRefT* lobbyRef,LobbyApiMsgT* message,void* context)
{
    LobbyLoginRefT* login=static_cast<LobbyLoginRefT*>(context);
    SetLoginResponse(login,message);
    login->Pending().automatic=0;
    if(!message->code) {
        if(login->contextIndex<15) login->contexts[++login->contextIndex]=LOBBYLOGIN_CONTEXT_DONE;
        login->status=LOBBYLOGIN_STATUS_IDLE;
    } else {
        login->status=LOBBYLOGIN_STATUS_ALERT;
        login->contextAfterAlert=LOBBYLOGIN_CONTEXT_INVALID;
    }
}

void SubmitLoginRequest(LobbyLoginRefT* login,int kind,LobbyCallback response);

void LoginAuthenticationResponse(LobbyApiRefT* lobbyRef,LobbyApiMsgT* message,void* context)
{
    LobbyLoginRefT* login=static_cast<LobbyLoginRefT*>(context);
    SetLoginResponse(login,message);
    if(!message->code) {
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),login->Reply().gameTag,sizeof(login->Reply().gameTag),"");
        ReadLoginNames(message->pData,login->names,"PERSONAS");
        const char* pattern=TagFieldFind(message->pData,"CPAT");
        if(pattern) {
            char text[256];
            TagFieldGetString(pattern,text,sizeof(text),"");
            ComputeAuthenticationPatternDigest(text,-1,login->Pending().patternDigest,sizeof(login->Pending().patternDigest));
        }
        if(login->names.iNumNames>1 && !login->Pending().multiplePersonas) login->names.iNumNames=1;
        if(!login->names.iNumNames) {
            login->Pending().automatic=0;
            login->status=LOBBYLOGIN_STATUS_ALERT;
            login->contextAfterAlert=LOBBYLOGIN_CONTEXT_INVALID;
            message->code=login->Reply().responseCode=NET_TAG_DASH;
        } else if((login->names.iNumNames==1 && !login->Pending().multiplePersonas) || login->Pending().automatic==1) {
            char initialization[32];
            TagFieldGetString(TagFieldFind(login->Pending().request,"INIT"),initialization,sizeof(initialization),"");
            login->Pending().request[0]=0;
            if(initialization[0]) TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"INIT",initialization);
            TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"PERS",
                login->names.iNumNames==1?login->names.strNames[0]:login->automaticNames.strNames[2]);
            SubmitLoginRequest(login,NET_TAG_PERSONA,&LoginPersonaResponse);
        } else {
            if(login->contextIndex<15) login->contexts[login->contextIndex]=LOBBYLOGIN_CONTEXT_SELPERS;
            login->status=LOBBYLOGIN_STATUS_IDLE;
        }
    } else if(message->code==NET_TAG_TERMS_ACCEPTED || message->code==NET_TAG_SHARED) {
        if(login->contextIndex<15) login->contexts[login->contextIndex]=
            message->code==NET_TAG_TERMS_ACCEPTED?LOBBYLOGIN_CONTEXT_TOS:LOBBYLOGIN_CONTEXT_SHARE;
        login->status=LOBBYLOGIN_STATUS_IDLE;
        login->Pending().automatic=0;
    } else {
        login->Pending().automatic=0;
        login->status=LOBBYLOGIN_STATUS_ALERT;
        login->contextAfterAlert=LOBBYLOGIN_CONTEXT_INVALID;
    }
}

void SubmitLoginRequest(LobbyLoginRefT* login,int kind,LobbyCallback response)
{
    TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"MAC",GetNetworkMacText());
    if(kind==NET_TAG_PERSONA && std::strncmp(static_cast<const char*>(LobbyApiInfoPtr(login->lobby,NET_TAG_VERSION)),"FLM/",4))
        TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"CDEV",login->Pending().patternDigest);
    login->requestID=LobbyApiRequestCB(login->lobby,kind,login->Pending().request,response,login);
    login->status=LOBBYLOGIN_STATUS_NETWORK;
}

void LoginConnectionChanged(LobbyApiRefT* lobbyRef,LobbyApiMsgT* message,void* context)
{
    LobbyLoginRefT* login=static_cast<LobbyLoginRefT*>(context);
    SetLoginResponse(login,message);
    if(message->kind==NET_TAG_CONNECT) {
        if(login->Pending().automatic==1) {
            login->Pending().request[0]=0;
            TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"NAME",login->automaticNames.strNames[0]);
            std::strncpy(login->Reply().gameTag,login->automaticNames.strNames[0],sizeof(login->Reply().gameTag));
            login->Reply().gameTag[sizeof(login->Reply().gameTag)-1]=0;
            TagFieldSetString(login->Pending().request,sizeof(login->Pending().request),"PASS",login->automaticNames.strNames[1]);
            SubmitLoginRequest(login,NET_TAG_AUTHENTICATE,&LoginAuthenticationResponse);
        } else {
            if(login->contextIndex<15) login->contexts[++login->contextIndex]=LOBBYLOGIN_CONTEXT_LOGIN;
            login->status=LOBBYLOGIN_STATUS_IDLE;
        }
    }
    if(message->kind==NET_TAG_DISCONNECT) {
        login->status=LOBBYLOGIN_STATUS_ALERT;
        login->contextAfterAlert=LOBBYLOGIN_CONTEXT_OFFLINE;
        login->Pending().automatic=0;
        if(message->code!=NET_TAG_DOWN && message->code!=NET_TAG_TIME) login->Reply().responseCode=NET_TAG_DISCONNECT;
    }
}

void LoginIdleCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage,void* context)
{
    LobbyLoginRefT* login=static_cast<LobbyLoginRefT*>(context);
    LoginCallback callback=login->callback;
    if(!callback || login->callbackContext==LOBBYLOGIN_CONTEXT_INVALID || login->Pending().automatic) return;
    const LobbyLoginContextE contextAtSubmit=login->callbackContext;
    const LobbyLoginStatusE status=contextAtSubmit==login->contexts[login->contextIndex]?login->status:LOBBYLOGIN_STATUS_GOTO;
    if(status!=LOBBYLOGIN_STATUS_GOTO && status!=LOBBYLOGIN_STATUS_ALERT) return;
    if(status==LOBBYLOGIN_STATUS_GOTO || login->contextAfterAlert==LOBBYLOGIN_CONTEXT_INVALID) {
        login->callback=0;
        login->callbackContext=LOBBYLOGIN_CONTEXT_INVALID;
    }
    callback(login,contextAtSubmit,status,login->callbackData);
}
}

extern "C" LobbyLoginRefT* LobbyLoginCreate(const LobbyApiRefT* lobby,const LobbyLoginAlertT* alerts)
{
    enum { AllocationBytes=0x8EC };

    void* memory=NetAlloc(AllocationBytes);
    LobbyLoginRefT* login=0;
    if(memory) {
        std::memset(memory,0,AllocationBytes);
        login=::new(memory) LobbyLoginRefT;
        ::new(static_cast<unsigned char*>(memory)+LobbyLoginRefT::ResponseOffset) LobbyLoginRefT::Response;
        ::new(static_cast<unsigned char*>(memory)+LobbyLoginRefT::RequestOffset) LobbyLoginRefT::Request;
        login->lobby=const_cast<LobbyApiRefT*>(lobby);
        login->contexts[0]=LOBBYLOGIN_CONTEXT_OFFLINE;
        login->contextIndex=0;
        login->status=LOBBYLOGIN_STATUS_IDLE;
        login->alerts=alerts;
        login->connectionCallback=LobbyApiGlobalCallback(const_cast<LobbyApiRefT*>(lobby),LOBBYAPI_CBTYPE_CONN,&LoginConnectionChanged,login);
        login->idleCallback=LobbyApiGlobalCallback(const_cast<LobbyApiRefT*>(lobby),LOBBYAPI_CBTYPE_IDLE,&LoginIdleCallback,login);
    }
    return login;
}

extern "C" void LobbyLoginDestroy(LobbyLoginRefT* login)
{
    if(login->lobby) {
        LobbyApiClearCallback(login->lobby,login->connectionCallback);
        LobbyApiClearCallback(login->lobby,login->idleCallback);
    }
    login->~LobbyLoginRefT();
    NetFree(login);
}

extern "C" void LobbyLoginAutomaticCB(LobbyLoginRefT* login,LobbyLoginNameListT* names,int automatic,LoginCallback callback,void* context)
{
    login->Pending().automatic=static_cast<unsigned char>(automatic);
    if(login->Pending().automatic) {
        if(names) login->automaticNames=*names;
        login->callbackContext=LOBBYLOGIN_CONTEXT_OFFLINE;
        login->callback=callback;
        login->callbackData=context;
    }
}

extern "C" LobbyLoginContextE LobbyLoginGetContext(LobbyLoginRefT* login)
{
    return login->contexts[login->contextIndex];
}

extern "C" LobbyLoginStatusE LobbyLoginGetStatus(LobbyLoginRefT* login,LobbyLoginContextE context)
{
    return LobbyLoginGetContext(login)==context?login->status:LOBBYLOGIN_STATUS_GOTO;
}

extern "C" LobbyLoginNameListT* LobbyLoginGetNameList(LobbyLoginRefT* login,int type)
{
    LobbyLoginNameListT* names=0;
    if(type==0) names=&login->names;
    return names;
}

extern "C" int LobbyLoginAbort(LobbyLoginRefT* login,LobbyLoginContextE context)
{
    LobbyLoginContextE current=LobbyLoginGetContext(login);
    if(context!=current) return context;
    const int status=login->status;
    if(status!=LOBBYLOGIN_STATUS_NETWORK) return status;
    if(current==LOBBYLOGIN_CONTEXT_CONNECT) LobbyApiDisconnect(login->lobby,0);
    else LobbyApiCancelCB(login->lobby,login->requestID);
    login->status=LOBBYLOGIN_STATUS_IDLE;
    return login->status;
}

extern "C" void LobbyLoginSetContextCB(LobbyLoginRefT* login,LobbyLoginContextE context,LoginCallback callback,void* callbackData)
{
    const LobbyLoginContextE current=LobbyLoginGetContext(login);
    if(context!=LOBBYLOGIN_CONTEXT_PREVIOUS) {
        static const signed char nextContexts[7][3]={{1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1},{-1,-1,-1}};
        for(int testIndex=0;testIndex<3;++testIndex) {
            if(nextContexts[current][testIndex]==context) {
                if(current==LOBBYLOGIN_CONTEXT_TOS) { ChangeLoginContext(login,context,false); return; }
                ChangeLoginContext(login,context,true);
                return;
            }
        }
        return;
    }
    ChangeLoginContext(login,context,true);
}

extern "C" int LobbyLoginSubmitCB(LobbyLoginRefT* login,LobbyLoginContextE context,char* parameters,LoginCallback callback,void* callbackData)
{
    if(context!=LobbyLoginGetContext(login)) return -1;
    if(login->status!=LOBBYLOGIN_STATUS_IDLE) return -2;
    if(context==LOBBYLOGIN_CONTEXT_CONNECT) {
        char server[64];
        TagFieldGetString(TagFieldFind(parameters,"NAME"),server,sizeof(server),"");
        const int port=TagFieldGetNumber(TagFieldFind(parameters,"PORT"),0);
        const unsigned int timeout=static_cast<unsigned int>(TagFieldGetNumber(TagFieldFind(parameters,"TIME"),120000));
        if(LobbyApiConnect(login->lobby,server,port,0,0,timeout)<0) return -1;
        login->status=LOBBYLOGIN_STATUS_NETWORK;
    } else if(context==LOBBYLOGIN_CONTEXT_LOGIN) {
        CopyLobbyText(login->Pending().request,sizeof(login->Pending().request),parameters);
        TagFieldGetString(TagFieldFind(parameters,"GTAG"),login->Reply().gameTag,sizeof(login->Reply().gameTag),"");
        login->Pending().multiplePersonas=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(login->Pending().request,"MULTIPERS"),0));
        TagFieldDelete(login->Pending().request,"MULTIPERS");
        login->Pending().patternDigest[0]=0;
        SubmitLoginRequest(login,NET_TAG_AUTHENTICATE,&LoginAuthenticationResponse);
    } else if(context==LOBBYLOGIN_CONTEXT_TOS) {
        TagFieldSetRaw(login->Pending().request,sizeof(login->Pending().request),"TOS",TagFieldFind(parameters,"TOS"));
        if(login->Reply().responseCode==NET_TAG_TERMS_ACCEPTED) SubmitLoginRequest(login,NET_TAG_AUTHENTICATE,&LoginAuthenticationResponse);
        else if(login->contextIndex<15) login->contexts[login->contextIndex]=LOBBYLOGIN_CONTEXT_SHARE;
    } else if(context==LOBBYLOGIN_CONTEXT_SHARE) {
        TagFieldSetRaw(login->Pending().request,sizeof(login->Pending().request),"SPAM",TagFieldFind(parameters,"SPAM"));
        TagFieldSetNumber(login->Pending().request,sizeof(login->Pending().request),"SHARE",1);
        SubmitLoginRequest(login,NET_TAG_AUTHENTICATE,&LoginAuthenticationResponse);
    } else if(context==LOBBYLOGIN_CONTEXT_SELPERS) {
        CopyLobbyText(login->Pending().request,sizeof(login->Pending().request),parameters);
        SubmitLoginRequest(login,NET_TAG_PERSONA,&LoginPersonaResponse);
    }
    if(login->Pending().automatic==1 && !callback) return 0;
    if(login->status!=LOBBYLOGIN_STATUS_NETWORK && LobbyLoginGetContext(login)==context) {
        login->callbackContext=LOBBYLOGIN_CONTEXT_INVALID;
        return 0;
    }
    login->callback=callback;
    login->callbackContext=context;
    login->callbackData=callbackData;
    return 0;
}

extern "C" LobbyLoginAlertT* LobbyLoginAlert(LobbyLoginRefT* login,LobbyLoginContextE context)
{
    if(context!=LobbyLoginGetContext(login)) return 0;
    static const int codes[]={NET_TAG_NONE,NET_TAG_DATABASE_ERROR,NET_TAG_FILTER,NET_TAG_INVALID_STATE,NET_TAG_MISS,NET_TAG_LOGIN,NET_TAG_LOCK,NET_TAG_RESERVED,
        NET_TAG_TIME,NET_TAG_DOWN,NET_TAG_DISCONNECT,NET_TAG_CONNECTION_DEVICE,NET_TAG_DASH,NET_TAG_SET_PRESENCE,NET_TAG_PASSWORD,NET_TAG_INVALID_KEY,LOGIN_ALERT_RESPONSE_LIST_END};
    unsigned int index=0;
    while(login->Reply().responseCode!=codes[index] && index<16) ++index;
    login->status=LOBBYLOGIN_STATUS_IDLE;
    if(login->contextAfterAlert!=LOBBYLOGIN_CONTEXT_INVALID) {
        ChangeLoginContext(login,login->contextAfterAlert,true);
        login->contextAfterAlert=LOBBYLOGIN_CONTEXT_INVALID;
    }
    if(index>=16) index=0;
    if(login->Reply().responseCode==NET_TAG_DOWN) {
        login->customAlert=login->alerts[index];
        login->customAlert.pBody=login->Reply().response;
        login->customAlert.uFlags=-1;
        return &login->customAlert;
    }
    return const_cast<LobbyLoginAlertT*>(login->alerts+index);
}

extern "C" LobbyLoginAlertE LobbyLoginGetAlertEnum(LobbyLoginRefT* login,LobbyLoginAlertT* alert)
{
    return alert->uFlags==-1?LOBBYLOGIN_ALERT_SERVERDOWN:static_cast<LobbyLoginAlertE>(alert-login->alerts);
}

#include "../../../indep/src/Misc/MD5.hpp"

void ComputeAuthenticationPatternDigest(const char* pattern,int length,char* output,int capacity)
{
    MD5 digest;
    digest.Update(pattern,length);
    bool hasBytes=length<0?*pattern!=0:length>0;
    struct Address { static unsigned int Read(const char*& cursor) {
        unsigned int value=0;
        for(;;++cursor) {
            unsigned char character=static_cast<unsigned char>(*cursor);
            if(character>='0' && character<='9') character-='0';
            else if(character>='a' && character<='f') character=character-'a'+10;
            else if(character>='A' && character<='F') character=character-'A'+10;
            else break;
            value=(value<<4)|character;
        }
        return value;
    } };
    const char* cursor=pattern;
    while(cursor) {
        const unsigned int begin=Address::Read(cursor);
        if(*cursor!=':') break;
        ++cursor;
        const unsigned int end=Address::Read(cursor);
        if(*cursor==',') ++cursor;
        if(begin && end) {
            if(begin>=LOBBY_DIGEST_RANGE_MIN && end<LOBBY_DIGEST_RANGE_LIMIT && begin<end) {
                digest.Update(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(begin)),static_cast<int>(end-begin));
                hasBytes=true;
            }
        } else break;
    }
    digest.Update(pattern,length);
    static const char emptyDigest[]="d41d8cd98f00b204e9800998ecf8427e";
    if(capacity>=33) {
        std::memcpy(output,hasBytes?digest.GetString():emptyDigest,33);
    } else {
        static const unsigned char emptyBytes[]={0xD4,0x1D,0x8C,0xD9,0x8F,0x00,0xB2,0x04,0xE9,0x80,0x09,0x98,0xEC,0xF8,0x42,0x7E};
        if(capacity>0) std::memcpy(output,hasBytes?digest.GetRaw():emptyBytes,capacity<16?capacity:16);
    }
}

struct ProtoAriesRefT;
struct LobbyHashTable;
struct LobbyListState;
struct LobbyApiRoomCriteriaT
{
    unsigned int uFlags,uMask;
    int iNumVals;
    unsigned int uVals[6];
};
struct LobbyApiRoomT
{
    int ident,check,flags,limit,popul,gamepopul;
    char pop[4],pub[4],name[36],displayname[36],host[16],strDesc[132];
    unsigned int locality;
    LobbyApiRoomCriteriaT crit;
};
extern "C" __declspec(noinline) ProtoAriesRefT* ProtoAriesCreate(int bufferSize);
extern "C" __declspec(noinline) void ProtoAriesDestroy(ProtoAriesRefT* aries);
extern "C" int ProtoAriesStatus(ProtoAriesRefT* aries,int kind);
extern "C" __declspec(noinline) int ProtoAriesUnconnect(ProtoAriesRefT* aries);
extern "C" void ProtoAriesSecure(ProtoAriesRefT* aries,int secure);
extern "C" __declspec(noinline) void ProtoAriesSetKey(ProtoAriesRefT* aries,const void* key,int length);
extern "C" __declspec(noinline) int ProtoAriesSend(ProtoAriesRefT* aries,int kind,int code,const void* data,int length);
extern "C" __declspec(noinline) int ProtoAriesPeek(ProtoAriesRefT* aries,int* kind,int* code,const char** data);
extern "C" __declspec(noinline) int ProtoAriesRecv(ProtoAriesRefT* aries,int* kind,int* code,void* data,int capacity);
extern "C" __declspec(noinline) unsigned int ProtoAriesTick(ProtoAriesRefT* protoAriesRefT);
extern "C" __declspec(noinline) int ProtoAriesConnect(ProtoAriesRefT* aries,const char* host,unsigned int address,int port);
extern "C" LobbyPingManagerRefT* PingManagerCreate(int capacity);
extern "C" void PingManagerUpdate(LobbyPingManagerRefT* manager);
extern "C" int PingManagerPingServer(LobbyPingManagerRefT* manager,unsigned int address,void (*callback)(DirtyAddrT*,unsigned int,void*),void* context);
extern "C" void LobbyApiListCreate(LobbyApiRefT* lobby);
extern "C" __declspec(noinline) void LobbyApiListDestroy(LobbyApiRefT* lobby);
extern "C" void LobbyApiListFlush(LobbyApiRefT* lobby,int kind);
extern "C" LobbyHashTable* LobbyApiListGetHash(LobbyApiRefT* lobby,int kind);
extern "C" DispListRef* LobbyApiListGetDisp(LobbyApiRefT* lobby,int kind);
extern "C" void LobbyApiListUpdate(LobbyApiRefT* lobby);
extern "C" void LobbyApiAsyncProcess(LobbyApiRefT* lobby,const char* data,int kind,int code);
extern "C" void LobbyApiAsyncMoveRoom(LobbyApiRefT* lobby,const char* data);
extern "C" void LobbyApiExtractUserAddr(LobbyApiUserT* user,const char* record);
extern "C" int CryptSSC2StringEncrypt(char* output,int capacity,const char* input,const void* key,int keyLength,int iterations);
extern "C" int TagFieldMerge(char* record,int capacity,const char* source);
extern "C" unsigned int TagFieldGetEpoch(const char* value,unsigned int fallback);

struct LobbyCallbackSlot
{
    int type;
    LobbyCallback callback;
    void* context;
};

struct LobbyRequest
{
    int id,kind;
    unsigned int queuedTick;
    int sequence;
    LobbyCallback callback;
    void* context;
};

struct LobbyApiRefT
{
    ProtoAriesRefT* transport;
    LobbyPingManagerRefT* pingManager;
    int state,suspended,objectCallbackMode;
    unsigned int expiry,lastUpdateTick,nextPingTick;
    int pingTime,failedPings,pingUser;
    unsigned int connectTimeout,idleTimeout,requestTimeout;
    unsigned char passwordKey[16];
    char applicationParameters[256],authentication[512],personaResponse[512],partition[64],configuration[4100],account[20];
    LobbyApiUserT self;
    int roomId,roomFlags;
    char roomName[36];
    LobbyApiRoomCriteriaT roomCriteria;
    LobbyListState* lists;
    int serverPort;
    unsigned int serverAddress;
    int directorPort,passwordKeyId;
    char maskText[64];
    unsigned int externalAddress,localAddress;
    int moreRecords,snapshotCount,pendingSnapshots,slotCount;
    LobbyCallbackSlot callbacks[32];
    LobbyRequest requests[32];
    int requestCount,pendingPings;
    void (*print)(void*,const char*);
    void* printContext;
    int requestCounter,sendSequence,nextTemporaryRoomId;
    unsigned int serverEpoch,epochLastTick,epochRemainder;
    LobbyApiUserSetT userSets[4];
    LobbyApiServerStatT serverStats;
    char endpoint[64];
};

namespace {
__declspec(noinline) void DispatchLobbyCallbacks(LobbyApiRefT* lobby,int id,int type,int kind,int code,const char* data)
{
    if(type<0 || type>=LOBBYAPI_CBTYPE_TOTAL) return;
    LobbyApiMsgT message={id,type,kind,code,data,0};
    for(int slotIndex=0;slotIndex<32;++slotIndex) {
        LobbyCallbackSlot& slot=lobby->callbacks[slotIndex];
        if(slot.type==type) slot.callback(lobby,&message,slot.context);
    }
}

LobbyRequest* QueueLobbyRequest(LobbyApiRefT* lobby,int kind,LobbyCallback callback,void* context)
{
    if(lobby->requestCount>=32) return 0;
    LobbyRequest& request=lobby->requests[lobby->requestCount++];
    request=LobbyRequest();
    request.kind=kind;
    request.callback=callback;
    request.context=context;
    request.queuedTick=ProtoAriesTick(lobby->transport);
    request.id=lobby->requestCounter++;
    request.sequence=-1;
    return &request;
}

bool PopLobbyRequest(LobbyApiRefT* lobby,LobbyRequest& output,int kind)
{
    output=LobbyRequest();
    if(lobby->requestCount) {
        int selected=0,sequence=LOBBY_REQUEST_SEQUENCE_LIMIT;
        for(int index=0;index<lobby->requestCount;++index)
            if(lobby->requests[index].sequence!=-1 && lobby->requests[index].sequence<sequence) {
                sequence=lobby->requests[index].sequence;
                selected=index;
            }
        if(lobby->requests[selected].kind==kind || kind==NET_CMD_DEQUEUE) {
            output=lobby->requests[selected];
            for(int index=selected;index<lobby->requestCount-1;++index) lobby->requests[index]=lobby->requests[index+1];
            lobby->requests[--lobby->requestCount]=LobbyRequest();
        }
    }
    return lobby->requestCount!=0;
}

void ClearLobbyRequests(LobbyApiRefT* lobby)
{
    LobbyRequest discarded;
    while(PopLobbyRequest(lobby,discarded,NET_CMD_DEQUEUE)) {}
}

int SendLobbyRequest(LobbyApiRefT* lobby,int kind,const char* parameters,int id)
{
    int index=0;
    while(index<lobby->requestCount && lobby->requests[index].id!=id) ++index;
    lobby->requests[index].sequence=lobby->sendSequence++;
    return ProtoAriesSend(lobby->transport,kind,0,parameters,-1);
}

static void DisconnectLobby(LobbyApiRefT* lobby,int code,const char* data)
{
    if(lobby->state!=NET_TAG_OFFLINE) {
        lobby->state=NET_TAG_OFFLINE;
        DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_CONN,NET_TAG_DISCONNECT,code,data);
    }
    ProtoAriesUnconnect(lobby->transport);
    LobbyApiListFlush(lobby,-1);
    ClearLobbyRequests(lobby);
    lobby->nextPingTick=0;
    lobby->failedPings=0;
    lobby->pendingPings=0;
    lobby->requestCounter=1;
    lobby->pingTime=-1;
    lobby->self=LobbyApiUserT();
}

void LobbyServerPingCompleted(DirtyAddrT* dirtyAddrT,unsigned int ping,void* context)
{
    LobbyApiRefT* lobby=static_cast<LobbyApiRefT*>(context);
    if(!ping) {
        if(++lobby->failedPings!=3) { lobby->nextPingTick=GetTickCount(); return; }
    } else {
        lobby->pingTime=ping;
        lobby->nextPingTick=GetTickCount()+30000;
    }
    lobby->failedPings=0;
}

void UpdateLobbyTimeout(LobbyApiRefT* lobby,unsigned int tick)
{
    if(lobby->state==NET_TAG_OFFLINE) return;
    if(lobby->lastUpdateTick && static_cast<int>(tick-lobby->lastUpdateTick)>5000) lobby->expiry+=tick-lobby->lastUpdateTick;
    if(static_cast<int>(lobby->expiry-tick)<0) DisconnectLobby(lobby,NET_TAG_TIME,0);
    if(lobby->requestCount && static_cast<int>(tick-lobby->requests[0].queuedTick)>static_cast<int>(lobby->requestTimeout))
        DisconnectLobby(lobby,NET_TAG_TIME,0);
    lobby->lastUpdateTick=tick;
}

bool LobbyAcceptsRequests(const LobbyApiRefT* lobby)
{
    return lobby->state==NET_TAG_IDLE || lobby->state==NET_TAG_AUTHENTICATE || lobby->state==NET_TAG_ACCOUNT || lobby->state==NET_TAG_SESSION_KEY;
}

void LobbyConnectedNews(LobbyApiRefT* lobby,LobbyApiMsgT* message,void* context)
{
    if(message->code==NET_TAG_CONFIG_UPDATE) CopyLobbyText(lobby->configuration,sizeof(lobby->configuration),message->pData);
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_CONN,NET_TAG_CONNECT,0,0);
}

struct LobbyConnectNotice
{
    int callbackSlot,type;
    unsigned int startTick;
    int code;
    LobbyCallback callback;
    void* context;
};

__forceinline int ReleaseLobbyCallback(LobbyApiRefT* lobby,int id)
{
    const int index=id&~LOBBY_CALLBACK_ID_BIT;
    if(index>=0 && index<32 && lobby->callbacks[index].type!=-1) {
        lobby->callbacks[index].type=-1;
        return 1;
    }
    return 0;
}

void LobbyConnectNoticeCallback(LobbyApiRefT* lobby,LobbyApiMsgT* message,void* context)
{
    LobbyConnectNotice* notice=static_cast<LobbyConnectNotice*>(context);
    notice->callback(lobby,message,notice->context);
    ReleaseLobbyCallback(lobby,notice->callbackSlot);
    LobbyFree(notice);
}
}

extern "C" int LobbyApiGlobalCallback(LobbyApiRefT* lobby,int type,LobbyCallback callback,void* context)
{
    for(int index=0;index<32;++index) {
        if(lobby->callbacks[index].type==-1) {
            lobby->callbacks[index].type=type;
            lobby->callbacks[index].callback=callback;
            lobby->callbacks[index].context=context;
            return index|LOBBY_CALLBACK_ID_BIT;
        }
    }
    return -1;
}

extern "C" __declspec(noinline) int LobbyApiClearCallback(LobbyApiRefT* lobby,int id)
{
    return ReleaseLobbyCallback(lobby,id);
}

extern "C" __declspec(noinline) int LobbyApiCancelCB(LobbyApiRefT* lobby,int id)
{
    if(id&LOBBY_CALLBACK_ID_BIT) {
        const int index=id&~LOBBY_CALLBACK_ID_BIT;
        if(index<0 || index>=32) return 0;
        void* context=lobby->callbacks[index].context;
        LobbyApiClearCallback(lobby,id);
        LobbyFree(context);
        return 1;
    }
    if(id<=0) return 0;
    int found=0;
    for(int index=0;index<lobby->requestCount;++index)
        if(lobby->requests[index].id==id || id==-1) { lobby->requests[index].callback=0; found=1; }
    return found;
}

extern "C" __declspec(noinline) int LobbyApiDisconnect(LobbyApiRefT* lobby,int code)
{
    DisconnectLobby(lobby,code,0);
    return 0;
}

extern "C" void LobbyApiDebug(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage)
{
}

extern "C" int LobbyApiConnect(LobbyApiRefT* lobby,const char* endpoint,int port,LobbyCallback callback,void* context,unsigned int timeout)
{
    lobby->connectTimeout=timeout<5000?5000:timeout;
    lobby->serverAddress=0;
    lobby->serverPort=port;
    lobby->directorPort=port;
    ClearLobbyRequests(lobby);
    lobby->pendingSnapshots=0;
    lobby->nextPingTick=0;
    lobby->pingTime=-1;
    lobby->failedPings=0;
    int status=0;
    if(callback) {
        void* memory=LobbyAlloc(sizeof(LobbyConnectNotice));
        if(!memory) status=-1;
        else {
            LobbyConnectNotice* notice=::new(memory) LobbyConnectNotice;
            std::memset(notice,0,sizeof(*notice));
            notice->type=NET_TAG_ONCE;
            notice->callback=callback;
            notice->context=context;
            notice->startTick=ProtoAriesTick(lobby->transport);
            notice->callbackSlot=LobbyApiGlobalCallback(lobby,LOBBYAPI_CBTYPE_CONN,&LobbyConnectNoticeCallback,notice);
            status=notice->callbackSlot;
        }
    }
    if(status>=0) {
        std::strncpy(lobby->endpoint,endpoint,sizeof(lobby->endpoint));
        lobby->endpoint[sizeof(lobby->endpoint)-1]=0;
        lobby->state=NET_TAG_INITIALIZE;
    }
    return status;
}

extern "C" void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind)
{
    if(kind!=NET_TAG_ACCOUNT && kind!=NET_TAG_USER) {
        if(kind==NET_TAG_AUTHENTICATION_DATA) return lobby->authentication;
        if(kind==NET_TAG_LIST) return lobby->lists;
        if(kind==NET_TAG_CONFIGURATION) return lobby->configuration;
        if(kind==NET_TAG_PART) return lobby->partition;
        if(kind==NET_TAG_PERSONA_RESPONSE) return lobby->personaResponse;
        if(kind==NET_TAG_PERSONA) return lobby->self.name;
        if(kind==NET_TAG_ROOM) return lobby->roomName;
        if(kind==NET_TAG_SELF) return &lobby->self;
        if(kind==NET_TAG_SERVER) return &lobby->serverStats;
        if(kind==NET_TAG_VERSION) return const_cast<char*>(TagFieldFind(lobby->applicationParameters,"VERS"));
        if(kind==NET_TAG_APPLICATION_SERIAL) return const_cast<char*>(TagFieldFind(lobby->applicationParameters,"SLUS"));
        return 0;
    }
    return lobby->account;
}

extern "C" int LobbyApiInfo(LobbyApiRefT* lobby,int kind)
{
    if(kind==NET_TAG_EXTERNAL_ADDRESS) return lobby->externalAddress;
    if(kind==NET_TAG_HOST) return lobby->transport?ProtoAriesStatus(lobby->transport,NET_TAG_ADDRESS):0;
    if(kind==NET_TAG_BEHIND_NAT) return lobby->externalAddress && lobby->localAddress && lobby->externalAddress!=lobby->localAddress;
    if(kind==NET_TAG_LIST_COUNT) {
        if(lobby->serverStats.iEnabled) return lobby->serverStats.uUsersInLobby+lobby->serverStats.uUsersInRooms;
        else {
            DispListRef* rooms=LobbyApiListGetDisp(lobby,0);
            if(!rooms) return -1;
            int count=0;
            for(int index=0;index<DispListCount(rooms);++index) {
                const LobbyApiRoomT* room=static_cast<const LobbyApiRoomT*>(DispListIndex(rooms,index));
                count+=room->popul;
            }
            return count;
        }
    }
    if(kind==NET_TAG_LOCAL) return lobby->localAddress;
    if(kind==NET_TAG_LOGIN) return lobby->self.name[0]!=0;
    if(kind==NET_TAG_MORE) return lobby->moreRecords;
    if(kind==NET_TAG_ROOM_FLAGS) return lobby->roomFlags;
    if(kind==NET_TAG_ROOM) return lobby->roomId;
    if(kind==NET_TAG_SECURE) return lobby->transport?ProtoAriesStatus(lobby->transport,kind):0;
    if(kind==NET_TAG_SLOT) return lobby->slotCount;
    if(kind==NET_TAG_STATUS) return lobby->state;
    if(kind==NET_TAG_SERVER_TIME) return lobby->serverEpoch;
    if(kind==NET_TAG_SUSPEND) return lobby->suspended;
    if(kind==NET_TAG_TICK) return ProtoAriesTick(lobby->transport);
    return -1;
}

extern "C" int LobbyApiControl(LobbyApiRefT* lobby,int kind,int value)
{
    if(kind==NET_TAG_OBJECT_CALLBACK_MODE) { lobby->objectCallbackMode=value; return 0; }
    if(kind==NET_TAG_IDLE_TIMEOUT) { const unsigned int previous=lobby->idleTimeout; lobby->idleTimeout=value; return previous; }
    if(kind==NET_TAG_REQUEST_TIMEOUT) { const unsigned int previous=lobby->requestTimeout; lobby->requestTimeout=value; return previous; }
    return 0;
}

extern "C" int LobbyApiRequestCB(LobbyApiRefT* lobby,int kind,char* parameters,LobbyCallback callback,void* context)
{
    if(!LobbyAcceptsRequests(lobby)) return -1;
    if(kind==NET_TAG_MAIL_ADDRESS && callback && LobbyApiListGetHash(lobby,1)) {
        DispListRef* users=LobbyApiListGetDisp(lobby,1);
        char persona[16];
        TagFieldGetString(TagFieldFind(parameters,"PERS"),persona,sizeof(persona),"");
        for(int index=0,count=DispListCount(users);index<count;++index) {
            LobbyApiUserT* user=static_cast<LobbyApiUserT*>(DispListIndex(users,index));
            struct Key { static int Fold(unsigned char character) { return character>='A' && character<='Z'?character+('a'-'A'):character; } };
            const char* left=user->name;
            const char* right=persona;
            while(*left && Key::Fold(*left)==Key::Fold(*right)) { ++left; ++right; }
            if(Key::Fold(*left)!=Key::Fold(*right)) continue;
            char address[128];
            address[0]=0;
            TagFieldSetString(address,sizeof(address),"MADDR",user->MachineAddr.strMachineAddr);
            LobbyApiMsgT message={0,0,kind,0,address,0};
            callback(lobby,&message,context);
            return 0;
        }
    }
    LobbyRequest* request=QueueLobbyRequest(lobby,kind,callback,context);
    if(!request) return -2;
    char merged[768];
    if(kind==NET_TAG_AUTHENTICATE || kind==NET_TAG_ACCOUNT || kind==NET_TAG_PASSWORD) {
        CopyLobbyText(merged,sizeof(merged),lobby->applicationParameters);
        TagFieldMerge(merged,sizeof(merged),parameters);
        char password[32];
        TagFieldGetString(TagFieldFind(merged,"PASS"),password+1,sizeof(password)-1,"");
        if(!lobby->passwordKey[0]) {
            TagFieldSetString(merged,sizeof(merged),"PASS",password+1);
            TagFieldSetNumber(merged,sizeof(merged),"MASK",lobby->passwordKeyId);
        } else {
            password[0]='~';
            CryptSSC2StringEncrypt(password+1,sizeof(password)-1,password+1,lobby->passwordKey,sizeof(lobby->passwordKey),16);
            TagFieldSetString(merged,sizeof(merged),"PASS",password);
        }
        parameters=merged;
    }
    if(kind==NET_TAG_SNAPSHOT) {
        const int channel=TagFieldGetNumber(TagFieldFind(parameters,"CHAN"),0);
        if(channel>=5 && channel<=22) LobbyApiListFlush(lobby,channel);
        lobby->snapshotCount=0;
        ++lobby->pendingSnapshots;
    } else if(kind==NET_TAG_MOVE && LobbyApiListGetHash(lobby,0)) {
        char name[36];
        TagFieldGetString(TagFieldFind(parameters,"NAME"),name,sizeof(name),"");
        if(name[0]) {
            DispListRef* rooms=LobbyApiListGetDisp(lobby,0);
            void* handle=LobbyApiListFindByName(lobby,0,name);
            if(handle) {
                LobbyApiRoomT* room=static_cast<LobbyApiRoomT*>(DispListGet(rooms,handle));
                CopyLobbyText(merged,sizeof(merged),parameters);
                TagFieldSetNumber(merged,sizeof(merged),"IDENT",room->ident);
                parameters=merged;
            }
        }
    }
    SendLobbyRequest(lobby,kind,parameters,request->id);
    return request->id;
}

extern "C" void LobbyApiSuspend(LobbyApiRefT* lobby)
{
    if(lobby->suspended==1) return;
    char request[256];
    TagFieldPrintf(request,sizeof(request),
        "INGAME=%d MESGS=%d MESGTYPES=%f USERS=%d GAMES=%d MYGAME=%d ROOMS=%d ASYNC=%d USERSETS=%d STATS=%d",
        1,1,NETWORK_VALUE_CONNECTION_OPTIONS,0,0,0,0,0,0,0);
    for(int index=0;index<4;++index) TagFieldPrintf(request,sizeof(request),"~USERSET%d=",index);
    if(LobbyAcceptsRequests(lobby)) {
        LobbyRequest* queued=QueueLobbyRequest(lobby,NET_TAG_SELECT,0,0);
        if(queued) SendLobbyRequest(lobby,queued->kind,request,queued->id);
    }
    if(lobby->pingManager) { PingManagerDestroy(lobby->pingManager); lobby->pingManager=0; }
    if(lobby->lists) LobbyApiListDestroy(lobby);
    lobby->nextPingTick=0;
    lobby->pingTime=-1;
    lobby->failedPings=0;
    lobby->suspended=1;
}

extern "C" void LobbyApiResume(LobbyApiRefT* lobby)
{
    if(!lobby->suspended) return;
    LobbyApiListCreate(lobby);
    lobby->pingManager=PingManagerCreate(128);
    char request[32];
    request[0]=0;
    TagFieldSetNumber(request,sizeof(request),"INGAME",0);
    if(LobbyAcceptsRequests(lobby)) {
        LobbyRequest* queued=QueueLobbyRequest(lobby,NET_TAG_SELECT,0,0);
        if(queued) SendLobbyRequest(lobby,queued->kind,request,queued->id);
    }
    lobby->suspended=0;
}

extern "C" LobbyApiRefT* LobbyApiCreate(const char* application,void (*print)(void*,const char*),void* context)
{
    void* memory=NetAlloc(sizeof(LobbyApiRefT));
    if(!memory) return 0;
    LobbyApiRefT* lobby=::new(memory) LobbyApiRefT;
    std::memset(lobby,0,sizeof(*lobby));
    if(application) {
        if(std::strchr(application,'=')) CopyLobbyText(lobby->applicationParameters,sizeof(lobby->applicationParameters),application);
        else TagFieldSetString(lobby->applicationParameters,sizeof(lobby->applicationParameters),"VERS",application);
        TagFieldSetString(lobby->applicationParameters,sizeof(lobby->applicationParameters),"SDKVERS","3.9.3.0");
        TagFieldSetString(lobby->applicationParameters,sizeof(lobby->applicationParameters),"BUILDDATE","Oct 19 2005");
    }
    lobby->transport=ProtoAriesCreate(8192);
    if(!lobby->transport) { lobby->~LobbyApiRefT(); LobbyFree(lobby); return 0; }
    lobby->pingManager=PingManagerCreate(128);
    lobby->print=print;
    lobby->printContext=context;
    lobby->connectTimeout=120000;
    lobby->idleTimeout=60000;
    lobby->requestTimeout=30000;
    for(int slotIndex=0;slotIndex<32;++slotIndex) lobby->callbacks[slotIndex].type=-1;
    LobbyApiListCreate(lobby);
    DisconnectLobby(lobby,0,0);
    lobby->serverEpoch=TagFieldGetEpoch(0,0);
    return lobby;
}

extern "C" void LobbyApiDestroy(LobbyApiRefT* lobby)
{
    DisconnectLobby(lobby,NET_TAG_TERMINATE,0);

    for(int index=0;index<32;++index) {
        LobbyCallbackSlot& slot=lobby->callbacks[index];
        if(slot.type==LOBBYAPI_CBTYPE_CONN && slot.callback==&LoginConnectionChanged)
            static_cast<LobbyLoginRefT*>(slot.context)->lobby=0;
    }
    LobbyApiListDestroy(lobby);
    if(lobby->pingManager) PingManagerDestroy(lobby->pingManager);
    ProtoAriesDestroy(lobby->transport);
    lobby->~LobbyApiRefT();
    NetFree(lobby);
}

namespace {
void BeginLobbyConnection(LobbyApiRefT* lobby)
{
    const bool secure=lobby->endpoint[0]=='*';
    const char* endpoint=lobby->endpoint+(secure?1:0);
    ProtoAriesUnconnect(lobby->transport);
    if(secure && !ProtoAriesStatus(lobby->transport,NET_TAG_ENCRYPTION)) {
        ProtoAriesConnect(lobby->transport,endpoint,0,lobby->directorPort+1);
        ProtoAriesSecure(lobby->transport,1);
    } else ProtoAriesConnect(lobby->transport,endpoint,0,lobby->directorPort);
    lobby->state=NET_TAG_REDIRECT;
    lobby->expiry=ProtoAriesTick(lobby->transport)+lobby->connectTimeout;
    lobby->lastUpdateTick=0;
}

void UpdateLobbyUserPing(LobbyApiRefT* lobby)
{
    if(!lobby->pingManager) return;
    PingManagerUpdate(lobby->pingManager);
    if(!LobbyApiListGetHash(lobby,1)) return;
    DispListRef* users=LobbyApiListGetDisp(lobby,1);
    LobbyApiUserT* user=static_cast<LobbyApiUserT*>(DispListIndex(users,lobby->pingUser));
    if(!user) { lobby->pingUser=0; user=static_cast<LobbyApiUserT*>(DispListIndex(users,0)); }
    if(!user) return;
    const int ping=PingManagerPingAddress(lobby->pingManager,&user->MachineAddr,0,0);
    if(ping>0) {
        char text[32];
        C99Format::Print(text,sizeof(text),"%d",ping);
        if(std::strcmp(user->ping,text)) {
            CopyLobbyText(user->ping,sizeof(user->ping),text);
            DispListDirty(users,1);
        }
    }
    ++lobby->pingUser;
}

int ProcessLobbyRedirect(LobbyApiRefT* lobby,const char* data,int kind,int code,int length)
{
    if(kind==-1 && code==-1) {
        char request[256];
        CopyLobbyText(request,sizeof(request),lobby->applicationParameters);
        ProtoAriesSend(lobby->transport,NET_TAG_TICKET,0,"RC4+MD5-V2",-1);
        ProtoAriesSend(lobby->transport,NET_TAG_DIRECTORY,0,request,-1);
        return 0;
    }
    if(kind==NET_TAG_TICKET) { ProtoAriesSetKey(lobby->transport,data,length); return 0; }
    if(kind==NET_TAG_DIRECTORY) {
        lobby->localAddress=ProtoAriesStatus(lobby->transport,NET_TAG_LOCAL_ADDRESS);
        if(!TagFieldFind(data,"DIRECT")) {
            lobby->serverAddress=TagFieldGetAddress(TagFieldFind(data,"ADDR"),0);
            lobby->serverPort=TagFieldGetNumber(TagFieldFind(data,"PORT"),0);
        }
        lobby->passwordKeyId=TagFieldGetNumber(TagFieldFind(data,"SESS"),0);
        TagFieldGetString(TagFieldFind(data,"MASK"),lobby->maskText,sizeof(lobby->maskText),"");
        ProtoAriesUnconnect(lobby->transport);
        if(!lobby->serverAddress) {
            char text[256];
            TagFieldGetString(TagFieldFind(data,"DOWN"),text,sizeof(text),"");
            DisconnectLobby(lobby,NET_TAG_DOWN,text);
            return 0;
        }
        lobby->state=NET_TAG_CONNECT;
        if(lobby->pingManager) PingManagerPingServer(lobby->pingManager,lobby->serverAddress,&LobbyServerPingCompleted,lobby);
        ProtoAriesConnect(lobby->transport,0,lobby->serverAddress,lobby->serverPort);
        return -1;
    }
    if(code==static_cast<int>(NETWORK_VALUE_CONNECTION_NOTICE)) {
        if(ProtoAriesStatus(lobby->transport,NET_TAG_ENCRYPTION)) {
            ProtoAriesSetKey(lobby->transport,0,0);
            lobby->state=NET_TAG_INITIALIZE;
        } else DisconnectLobby(lobby,NET_TAG_REDIRECT,0);
        return -1;
    }
    return 0;
}
}

extern "C" void LobbyApiUpdate(LobbyApiRefT* lobby)
{
    if(!lobby->transport) return;
    if(lobby->state==NET_TAG_INITIALIZE) BeginLobbyConnection(lobby);
    const unsigned int tick=ProtoAriesTick(lobby->transport);
    UpdateLobbyTimeout(lobby,tick);
    if(!lobby->epochLastTick) lobby->epochLastTick=tick;
    const unsigned int elapsed=lobby->epochRemainder+tick-lobby->epochLastTick;
    lobby->epochLastTick=tick;
    lobby->serverEpoch+=elapsed/1000;
    lobby->epochRemainder=elapsed%1000;
    if(lobby->state==NET_TAG_TERMINATE || lobby->state==NET_TAG_OFFLINE) return;
    UpdateLobbyUserPing(lobby);
    int kind,code;
    const char* data;
    for(int length=ProtoAriesPeek(lobby->transport,&kind,&code,&data);length>=0;
        length=ProtoAriesPeek(lobby->transport,&kind,&code,&data)) {
        lobby->expiry=tick+lobby->idleTimeout;
        char reply[256];
        if(kind==NET_TAG_PING_REQUEST) {
            int sendLength=length;
            if(lobby->pingTime!=-1) {
                CopyLobbyText(reply,sizeof(reply),data);
                TagFieldSetNumber(reply,sizeof(reply),"TIME",lobby->pingTime);
                data=reply;
                sendLength=-1;
            }
            lobby->serverEpoch=TagFieldGetEpoch(TagFieldFind(data,"REF"),0);
            lobby->epochLastTick=lobby->epochRemainder=0;
            ProtoAriesSend(lobby->transport,kind,0,data,sendLength);
            code=0;
        } else {
            LobbyRequest request;
            PopLobbyRequest(lobby,request,kind);
            DispatchLobbyCallbacks(lobby,request.id,LOBBYAPI_CBTYPE_RESP,kind,code,data);
            if(request.callback) {
                LobbyApiMsgT message={request.id,0,kind,code,data,0};
                request.callback(lobby,&message,request.context);
            }
            if(lobby->state==NET_TAG_REDIRECT) {
                kind=ProcessLobbyRedirect(lobby,data,kind,code,length);
                if(kind<0) return;
            }
            if(kind==-1 && code==-1) {
                const int port=ProtoAriesStatus(lobby->transport,NET_TAG_LOCAL_PORT);
                reply[0]=0;
                TagFieldSetAddress(reply,sizeof(reply),"ADDR",lobby->localAddress);
                TagFieldSetNumber(reply,sizeof(reply),"PORT",port);
                ProtoAriesSend(lobby->transport,NET_TAG_ADDRESS,0,reply,-1);
                reply[0]=0;
                TagFieldSetBinary(reply,sizeof(reply),"SKEY","Public Key",10);
                ProtoAriesSend(lobby->transport,NET_TAG_SESSION_KEY,0,reply,-1);
                lobby->moreRecords=1;
                lobby->state=NET_TAG_SESSION_KEY;
                kind=NET_TAG_CONNECT;
                code=0;
                LobbyRequest* news=QueueLobbyRequest(lobby,NET_TAG_NEWS,&LobbyConnectedNews,0);
                if(news) SendLobbyRequest(lobby,news->kind,"NAME=7",news->id);
            }
            if(lobby->state==NET_TAG_SESSION_KEY && (kind==NET_TAG_SESSION_KEY || kind==NET_TAG_SELECT) && code==0) {
                if(kind==NET_TAG_SESSION_KEY) {
                    TagFieldGetBinary(TagFieldFind(data,"SKEY"),lobby->passwordKey,sizeof(lobby->passwordKey));
                    TagFieldGetString(TagFieldFind(data,"DP"),lobby->partition,sizeof(lobby->partition),"");
                }
                lobby->state=NET_TAG_IDLE;
                kind=NET_TAG_CONNECT;
                code=0;
                lobby->nextPingTick=tick;
            } else {
                if(kind==-1 && code==static_cast<int>(NETWORK_VALUE_CONNECTION_NOTICE) && lobby->state!=NET_TAG_CONNECT)
                    LobbyApiDisconnect(lobby,NET_TAG_SERVER);
                if(kind==NET_TAG_AUTHENTICATE && code==0) {
                    lobby->state=NET_TAG_AUTHENTICATE;
                    TagFieldGetString(TagFieldFind(data,"NAME"),lobby->account,sizeof(lobby->account),"");
                    lobby->externalAddress=TagFieldGetAddress(TagFieldFind(data,"ADDR"),0);
                }
                if(kind==NET_TAG_ACCOUNT && code==0) lobby->state=kind;
                else {
                    if(kind==NET_TAG_SNAPSHOT && --lobby->pendingSnapshots==0 && code==0)
                        lobby->snapshotCount=TagFieldGetNumber(TagFieldFind(data,"CHAN"),0);
                    if(kind==NET_TAG_AUTHENTICATE) CopyLobbyText(lobby->authentication,sizeof(lobby->authentication),data);
                    if(kind==NET_TAG_PERSONA) {
                        CopyLobbyText(lobby->personaResponse,sizeof(lobby->personaResponse),data);
                        if(code==0) {
                            lobby->self=LobbyApiUserT();
                            TagFieldGetString(TagFieldFind(data,"PERS"),lobby->self.name,sizeof(lobby->self.name),"");
                            LobbyApiExtractUserAddr(&lobby->self,data);
                            lobby->nextPingTick=tick;
                        }
                    }
                    if(kind==NET_TAG_SELECT && code==0) {
                        lobby->moreRecords=TagFieldGetNumber(TagFieldFind(data,"MORE"),0);
                        lobby->slotCount=TagFieldGetNumber(TagFieldFind(data,"SLOTS"),0);
                        const int stats=TagFieldGetNumber(TagFieldFind(data,"STATS"),0);
                        if(!stats) { lobby->serverStats.iEnabled=0; lobby->serverStats.iUpdate=0; }
                        else {
                            if(!lobby->serverStats.iEnabled) lobby->serverStats.iUpdate=0;
                            lobby->serverStats.iEnabled=1;
                        }
                    }
                }
            }
            if((static_cast<unsigned int>(kind)&LOBBY_MESSAGE_PREFIX_MASK)==NETWORK_VALUE_EVENT_PREFIX) LobbyApiAsyncProcess(lobby,data,kind,code);
            if((kind==NET_TAG_MOVE || kind==NET_TAG_ROOM) && code==0) LobbyApiAsyncMoveRoom(lobby,data);
            if((static_cast<unsigned int>(kind)&LOBBY_MESSAGE_PREFIX_MASK)==NETWORK_VALUE_DATA_PREFIX)
                DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,kind,code,data);
        }
        ProtoAriesRecv(lobby->transport,0,0,0,0);
    }
    LobbyApiListUpdate(lobby);
    if(lobby->nextPingTick && tick>=lobby->nextPingTick) {
        if(lobby->pingManager) PingManagerPingServer(lobby->pingManager,lobby->serverAddress,&LobbyServerPingCompleted,lobby);
        lobby->nextPingTick=tick+30000;
    }
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_IDLE,0,0,0);
}

union LobbyHashKey
{
    int number;
    const char* text;
};
struct LobbyHashNode
{
    LobbyHashNode* next;
    void* value;
    LobbyHashKey key;
};
struct LobbyHashBlock { LobbyHashBlock* next; };
struct LobbyHashTable
{
    int count,flushBucket,enumBucket;
    LobbyHashNode* enumNode;
    int bucketCount;
    LobbyHashNode** buckets;
    LobbyHashBlock* blocks;
    LobbyHashNode* available;
    int (*compare)(const char*,const char*);
};

namespace {
int CompareLobbyHashKeys(const char* first,const char* second)
{
    struct Key { static unsigned char Fold(unsigned char character) {
        if((character && character<=ASCII_SPACE_CODE) || character==ASCII_DELETE) return 1;
        return character>='a' && character<='z'?character-('a'-'A'):character;
    } };
    for(;;) {
        unsigned char left,right;
        do { left=Key::Fold(*first++); } while(left==1);
        do { right=Key::Fold(*second++); } while(right==1);
        if(left!=right) return static_cast<int>(left)-right;
        if(!left) return 0;
    }
}

int LobbyHashNumberBucket(LobbyHashTable* table,int number)
{
    const unsigned int magnitude=number<0?0u-static_cast<unsigned int>(number):static_cast<unsigned int>(number);
    return static_cast<int>(magnitude%table->bucketCount);
}

void ReleaseLobbyHashNode(LobbyHashTable* table,LobbyHashNode** link,LobbyHashNode* node)
{
    *link=node->next;
    if(table->enumNode==node) table->enumNode=node->next;
    node->next=table->available;
    table->available=node;
    --table->count;
}
}

extern "C" int HasherExpand(LobbyHashTable* table,int count)
{
    if(count<1) count=1;
    void* memory=LobbyAlloc(sizeof(LobbyHashBlock)+count*sizeof(LobbyHashNode));
    if(!memory) return -1;
    LobbyHashBlock* block=::new(memory) LobbyHashBlock;
    block->next=table->blocks;
    table->blocks=block;
    LobbyHashNode* nodes=reinterpret_cast<LobbyHashNode*>(block+1);
    for(int index=0;index<count;++index) {
        ::new(nodes+index) LobbyHashNode;
        nodes[index].next=table->available;
        table->available=nodes+index;
    }
    return count;
}

extern "C" LobbyHashTable* HasherCreate(int initial,int buckets)
{
    if(initial<1) initial=1;
    if(buckets<16) buckets=16;
    LobbyHashTable* table=::new(LobbyAlloc(sizeof(LobbyHashTable))) LobbyHashTable;
    std::memset(table,0,sizeof(*table));
    table->bucketCount=buckets;
    table->buckets=static_cast<LobbyHashNode**>(LobbyAlloc(buckets*sizeof(LobbyHashNode*)));
    for(int index=0;index<buckets;++index) table->buckets[index]=0;
    table->compare=&CompareLobbyHashKeys;
    HasherExpand(table,initial);
    return table;
}

extern "C" __declspec(noinline) void HasherDestroy(LobbyHashTable* table)
{
    while(table->blocks) {
        LobbyHashBlock* block=table->blocks;
        table->blocks=block->next;
        LobbyFree(block);
    }
    LobbyFree(table->buckets);
    LobbyFree(table);
}

extern "C" int HashStrHash(LobbyHashTable* table,const char* key)
{
    unsigned int hash=0;
    for(;*key;++key) {
        const signed char character=static_cast<signed char>(*key);
        if(character>ASCII_SPACE_CODE) hash=hash*131+(static_cast<unsigned char>(character)&ASCII_UPPERCASE_MASK);
    }
    return static_cast<int>((hash&0x7FFFFFFFu)%table->bucketCount);
}

extern "C" int HashStrAdd(LobbyHashTable* table,const char* key,void* value)
{
    const int bucket=HashStrHash(table,key);
    if(!table->available && HasherExpand(table,(table->count*3+10)/2)<=0) return -1;
    LobbyHashNode* node=table->available;
    table->available=node->next;
    node->key.text=key;
    node->value=value;
    node->next=table->buckets[bucket];
    table->buckets[bucket]=node;
    ++table->count;
    return 1;
}

extern "C" void* HashStrFind(LobbyHashTable* table,const char* key)
{
    for(LobbyHashNode* node=table->buckets[HashStrHash(table,key)];node;node=node->next)
        if(!table->compare(node->key.text,key)) return node->value;
    return 0;
}

extern "C" void* HashStrDel(LobbyHashTable* table,const char* key)
{
    LobbyHashNode** link=table->buckets+HashStrHash(table,key);
    for(LobbyHashNode* node=*link;node;node=*link) {
        if(!table->compare(node->key.text,key)) {
            ReleaseLobbyHashNode(table,link,node);
            return node->value;
        }
        link=&node->next;
    }
    return 0;
}

extern "C" int HashNumAdd(LobbyHashTable* table,int key,void* value)
{
    const int bucket=LobbyHashNumberBucket(table,key);
    if(!table->available && HasherExpand(table,(table->count*3+10)/2)<=0) return -1;
    LobbyHashNode* node=table->available;
    table->available=node->next;
    node->key.number=key;
    node->value=value;
    node->next=table->buckets[bucket];
    table->buckets[bucket]=node;
    ++table->count;
    return 1;
}

extern "C" void* HashNumFind(LobbyHashTable* table,int key)
{
    for(LobbyHashNode* node=table->buckets[LobbyHashNumberBucket(table,key)];node;node=node->next)
        if(node->key.number==key) return node->value;
    return 0;
}

extern "C" void* HashNumDel(LobbyHashTable* table,int key)
{
    LobbyHashNode** link=table->buckets+LobbyHashNumberBucket(table,key);
    for(LobbyHashNode* node=*link;node;node=*link) {
        if(node->key.number==key) {
            ReleaseLobbyHashNode(table,link,node);
            return node->value;
        }
        link=&node->next;
    }
    return 0;
}

extern "C" __declspec(noinline) void* HasherFlush(LobbyHashTable* table)
{
    if(!table->count) return 0;
    while(!table->buckets[table->flushBucket]) table->flushBucket=(table->flushBucket+1)%table->bucketCount;
    LobbyHashNode* node=table->buckets[table->flushBucket];
    table->buckets[table->flushBucket]=node->next;
    node->next=table->available;
    table->available=node;
    --table->count;
    return node->value;
}

extern "C" __declspec(noinline) void HasherEnumInit(LobbyHashTable* table)
{
    table->enumBucket=0;
    table->enumNode=0;
}

extern "C" void* HasherEnum(LobbyHashTable* table,LobbyHashKey* key)
{
    if(!table->enumNode) {
        while(table->enumBucket<table->bucketCount && !table->buckets[table->enumBucket]) ++table->enumBucket;
        if(table->enumBucket>=table->bucketCount) return 0;
        table->enumNode=table->buckets[table->enumBucket++];
    }
    LobbyHashNode* node=table->enumNode;
    table->enumNode=node->next;
    if(key) *key=node->key;
    return node->value;
}

struct LobbyListGroup
{
    LobbyHashTable* hash;
    DispListRef* display;
    LobbyCallback callback;
    void* context;
    int generation;
};
struct LobbyListState { LobbyListGroup groups[29]; };

namespace {
void FlushLobbyListGroup(LobbyListGroup& group)
{
    if(group.hash) {
        while(void* handle=HasherFlush(group.hash)) LobbyFree(DispListDel(group.display,handle));
    }
}
}

extern "C" void LobbyApiListCreate(LobbyApiRefT* lobby)
{
    void* memory=LobbyAlloc(sizeof(LobbyListState));
    if(memory) std::memset(memory,0,sizeof(LobbyListState));
    lobby->lists=memory?::new(memory) LobbyListState:0;
}

extern "C" void LobbyApiListFlush(LobbyApiRefT* lobby,int kind)
{
    if(!lobby->lists) return;
    if(kind==-1) {
        LobbyListGroup* groups=lobby->lists->groups;
        for(int groupIndex=0;groupIndex<29;++groupIndex) FlushLobbyListGroup(groups[groupIndex]);
    }
    else FlushLobbyListGroup(lobby->lists->groups[kind]);
}

extern "C" __declspec(noinline) void LobbyApiListDestroy(LobbyApiRefT* lobby)
{
    if(!lobby->lists) return;
    LobbyListGroup* groups=lobby->lists->groups;
    for(int groupIndex=0;groupIndex<29;++groupIndex) {
        LobbyListGroup& group=groups[groupIndex];
        if(group.hash) {
            FlushLobbyListGroup(group);
            HasherDestroy(group.hash);
            DispListDestroy(group.display);
        }
    }
    LobbyFree(lobby->lists);
    lobby->lists=0;
}

extern "C" __declspec(noinline) DispListRef* LobbyApiListGetDisp(LobbyApiRefT* lobby,int kind)
{
    return lobby->lists?lobby->lists->groups[kind].display:0;
}

extern "C" LobbyHashTable* LobbyApiListGetHash(LobbyApiRefT* lobby,int kind)
{
    return lobby->lists?lobby->lists->groups[kind].hash:0;
}

extern "C" DispListRef* LobbyApiListAlloc(LobbyApiRefT* lobby,int kind,LobbyCallback callback,void* context)
{
    DispListRef* result=0;
    LobbyListState* lists=lobby->lists;
    if(!lists) return result;
    if(kind>=0 && kind<29) {
        LobbyListGroup* group=&lists->groups[kind];
        group->callback=callback;
        group->context=context;
        group->hash=HasherCreate(1000,2000);
        group->display=DispListCreate(100,100,0);
        DispListDataSet(group->display,group->hash);
        result=group->display;
    }
    return result;
}

extern "C" void LobbyApiListFree(LobbyApiRefT* lobby,int kind,DispListRef* list)
{
    LobbyListState* lists=lobby->lists;
    if(!lists || kind<0 || kind>=29 || !list) return;
    LobbyHashTable* hash=static_cast<LobbyHashTable*>(DispListDataGet(list));
    while(void* handle=HasherFlush(hash)) LobbyFree(DispListDel(list,handle));
    HasherDestroy(hash);
    DispListDestroy(list);
    LobbyListGroup& group=lists->groups[kind];
    if(group.display==list) { group.hash=0; group.display=0; }
    group.callback=0;
    group.context=0;
}

int CompareLobbyNames(const char* left,const char* right);

extern "C" void* LobbyApiListFindByName(LobbyApiRefT* lobby,int kind,const char* name)
{
    LobbyListState* lists=lobby->lists;
    if(kind<0 || kind>=29) return 0;
    LobbyHashTable* hash;
    if(!lists || !(hash=lists->groups[kind].hash)) return 0;
    if(!kind) {
        HasherEnumInit(hash);
        while(void* handle=HasherEnum(hash,0)) {
            const LobbyApiRoomT* room=static_cast<const LobbyApiRoomT*>(DispListGet(lists->groups[0].display,handle));
            if(!CompareLobbyNames(room->name,name)) return handle;
        }
        return 0;
    }
    return HashStrFind(hash,name);
}

extern "C" void LobbyApiListObjectUpdate(LobbyApiRefT* lobby,int kind,void* object,int code)
{
    if(!lobby->lists || !lobby->objectCallbackMode) return;
    LobbyListGroup& group=lobby->lists->groups[kind];
    if(group.callback) {
        LobbyApiMsgT message={0,LOBBYAPI_CBTYPE_DISP,kind,code,reinterpret_cast<const char*>(group.display),object};
        group.callback(lobby,&message,group.context);
    }
}

extern "C" void LobbyApiListUpdate(LobbyApiRefT* lobby)
{
    if(!lobby->lists || lobby->objectCallbackMode==1) return;
    for(int kind=0;kind<29;++kind) {
        LobbyListGroup& group=lobby->lists->groups[kind];
        if(group.hash && group.callback && DispListOrder(group.display)>0) {
            LobbyApiMsgT message={0,LOBBYAPI_CBTYPE_DISP,kind,0,reinterpret_cast<const char*>(group.display),0};
            group.callback(lobby,&message,group.context);
        }
    }
}

void UpdateLobbyRoomPopulation(LobbyApiRefT* lobby,int ident,int population,int gamePopulation)
{
    if(!lobby->lists) return;
    LobbyListGroup& group=lobby->lists->groups[0];
    if(!group.hash) return;
    void* handle=HashNumFind(group.hash,ident);
    if(!handle) return;
    LobbyApiRoomT* room=static_cast<LobbyApiRoomT*>(DispListGet(group.display,handle));
    if(!room) return;
    if(gamePopulation==-1) gamePopulation=room->gamepopul;
    if(room->popul!=population || room->gamepopul!=gamePopulation) {
        room->popul=population;
        room->gamepopul=gamePopulation;
        C99Format::Print(room->pop,sizeof(room->pop),"%d",population);
        DispListSet(group.display,handle,room);
        LobbyApiListObjectUpdate(lobby,0,room,0);
    }
}

struct ProtoPingRefT;
struct NetworkPingReply
{
    DirtyAddrT address;
    unsigned int hostAddress;
    int pingMilliseconds;
    unsigned int sequence,protocol,serverPing;
    unsigned char additionalState[4];
};
extern "C" ProtoPingRefT* ProtoPingCreate();
extern "C" void ProtoPingDestroy(ProtoPingRefT* protocol);
extern "C" int ProtoPingRequest2(ProtoPingRefT* protocol,const DirtyAddrT* address,const void* data,int length);
extern "C" int ProtoPingRequestServer(ProtoPingRefT* protocol,unsigned int address,const void* data,int length);
extern "C" int ProtoPingResponse(ProtoPingRefT* protocol,void* data,int* capacity,NetworkPingReply* response);
typedef void (*PingManagerCallback)(DirtyAddrT*,unsigned int,void*);

struct LobbyCachedPing
{
    DirtyAddrT address;
    unsigned short flags;
    unsigned char requestSecond,touchSecond;
    PingManagerCallback callback;
    void* context;
};
struct LobbyPingManagerRefT
{
    unsigned int capacity,count;
    unsigned char clockSecond;
    unsigned int clockTick,sendTick;
    PingManagerCallback serverCallback;
    void* serverContext;
    ProtoPingRefT* protocol;
    LobbyCachedPing entries[1];
};

namespace {
LobbyPingManagerRefT* activePingManager=0;
int pingManagerReferences=0;

LobbyCachedPing* PingCache(LobbyPingManagerRefT* manager)
{
    return manager->entries;
}

static __declspec(noinline) unsigned int FindOldestCachedPing(LobbyPingManagerRefT* manager)
{
    unsigned int oldest=0,age=0;
    const LobbyCachedPing* entries=PingCache(manager);
    for(unsigned int index=0;index<manager->count;++index) {
        const unsigned int elapsed=static_cast<unsigned char>(manager->clockSecond-entries[index].touchSecond);
        if(age<elapsed) { oldest=index; age=elapsed; }
    }
    return oldest;
}
}

extern "C" LobbyPingManagerRefT* PingManagerCreate(int capacity)
{
    if(activePingManager) { ++pingManagerReferences; return activePingManager; }
    const unsigned int size=sizeof(LobbyPingManagerRefT)+(capacity-1)*sizeof(LobbyCachedPing);
    void* memory=LobbyAlloc(size);
    if(!memory) return 0;
    std::memset(memory,0,size);
    LobbyPingManagerRefT* manager=::new(memory) LobbyPingManagerRefT;
    for(int index=1;index<capacity;++index) ::new(manager->entries+index) LobbyCachedPing;
    manager->capacity=capacity;
    manager->sendTick=NetTick();
    manager->clockTick=manager->sendTick;
    manager->protocol=ProtoPingCreate();
    if(!manager->protocol) { LobbyFree(manager); return 0; }
    activePingManager=manager;
    pingManagerReferences=1;
    return manager;
}

extern "C" void PingManagerDestroy(LobbyPingManagerRefT* manager)
{
    if(--pingManagerReferences>0) return;
    ProtoPingDestroy(manager->protocol);
    LobbyFree(manager);
    activePingManager=0;
    pingManagerReferences=0;
}

extern "C" int PingManagerPingAddress(LobbyPingManagerRefT* manager,DirtyAddrT* address,PingManagerCallback callback,void* context)
{
    LobbyCachedPing* entries=PingCache(manager);
    unsigned int found=NETWORK_PING_CACHE_MISS;
    for(unsigned int index=0;index<manager->count;++index)
        if(!std::memcmp(&entries[index].address,address,sizeof(DirtyAddrT))) { found=index; break; }
    LobbyCachedPing* entry;
    if(found!=NETWORK_PING_CACHE_MISS) {
        entry=entries+found;
        entry->touchSecond=static_cast<unsigned char>(manager->clockSecond-1);
    }
    else {
        const unsigned int index=manager->count==manager->capacity?FindOldestCachedPing(manager):manager->count++;
        entry=entries+index;
        entry->address=*address;
        entry->callback=callback;
        entry->context=context;
        entry->flags=NETWORK_PING_QUEUED;
        entry->touchSecond=entry->requestSecond=static_cast<unsigned char>(manager->clockSecond-1);
    }
    if(entry->flags&NETWORK_PING_TIMED_OUT) return -2;
    const int ping=entry->flags&NETWORK_PING_LATENCY_MASK;
    return ping?ping:-1;
}

extern "C" int PingManagerPingServer(LobbyPingManagerRefT* manager,unsigned int address,PingManagerCallback callback,void* context)
{
    manager->serverCallback=callback;
    manager->serverContext=context;
    return ProtoPingRequestServer(manager->protocol,address,0,0);
}

extern "C" void PingManagerUpdate(LobbyPingManagerRefT* manager)
{
    const unsigned int tick=GetTickCount();
    const unsigned int seconds=(tick-manager->clockTick)/1000;
    if(seconds) {
        manager->clockSecond=static_cast<unsigned char>(manager->clockSecond+seconds);
        manager->clockTick+=seconds*1000;
    }
    const unsigned int budget=(tick-manager->sendTick)/100;
    unsigned int sent=0;
    LobbyCachedPing* entries=PingCache(manager);
    for(unsigned int index=0;index<manager->count;++index) {
        LobbyCachedPing& entry=entries[index];
        if(entry.requestSecond==manager->clockSecond) {
            if(static_cast<unsigned char>(manager->clockSecond-entry.touchSecond)>=60) entry=entries[--manager->count];
            else {
                entry.flags=NETWORK_PING_QUEUED;
                entry.touchSecond=entry.requestSecond=static_cast<unsigned char>(manager->clockSecond-1);
            }
        }
        if((entry.flags&NETWORK_PING_QUEUED) && sent<budget) {
            char packet[128];
            packet[0]=0;
            TagFieldSetNumber(packet,sizeof(packet),"ID",index);
            TagFieldSetString(packet,sizeof(packet),"ADDR",entry.address.strMachineAddr);
            ProtoPingRequest2(manager->protocol,&entry.address,packet,-1);
            entry.flags=static_cast<unsigned short>((entry.flags&NETWORK_PING_LATENCY_MASK)|NETWORK_PING_IN_FLIGHT);
            entry.touchSecond=entry.requestSecond=static_cast<unsigned char>(manager->clockSecond-1);
            ++sent;
            manager->sendTick=tick;
        }
        if((entry.flags&NETWORK_PING_IN_FLIGHT) && static_cast<unsigned char>(manager->clockSecond-entry.requestSecond-1)==4) {
            entry.flags=NETWORK_PING_TIMED_OUT;
            if(entry.callback) { entry.callback(&entry.address,0,entry.context); entry.callback=0; }
        }
    }
    char packet[128];
    NetworkPingReply reply;
    int length=sizeof(packet);
    while(ProtoPingResponse(manager->protocol,packet,&length,&reply)) {
        if(reply.serverPing==1 && manager->serverCallback) {
            manager->serverCallback(&reply.address,reply.pingMilliseconds,manager->serverContext);
        } else {
            LobbyCachedPing* entry=0;
            const int index=TagFieldGetNumber(TagFieldFind(packet,"ID"),0);
            if(index>=0 && static_cast<unsigned int>(index)<manager->count &&
               !std::memcmp(&entries[index].address,&reply.address,sizeof(DirtyAddrT))) entry=entries+index;
            else {
                for(unsigned int current=0;current<manager->count;++current)
                    if(!std::memcmp(&entries[current].address,&reply.address,sizeof(DirtyAddrT))) { entry=entries+current; break; }
            }
            if(entry) {
                if(reply.pingMilliseconds>NETWORK_PING_LATENCY_MASK) reply.pingMilliseconds=NETWORK_PING_LATENCY_MASK;
                entry->flags=static_cast<unsigned short>(reply.pingMilliseconds);
                if(entry->callback) { entry->callback(&reply.address,reply.pingMilliseconds,entry->context); entry->callback=0; }
            }
        }
    }
}

namespace {
struct PingNetworkWord
{
    unsigned char high,low;
    unsigned short Get() const { return static_cast<unsigned short>((high<<8)|low); }
    void Set(unsigned int value) { high=static_cast<unsigned char>(value>>8); low=static_cast<unsigned char>(value); }
};
struct PingIpv4Header
{
    unsigned char versionAndLength,service;
    PingNetworkWord totalLength,identification,fragment;
    unsigned char ttl,protocol;
    PingNetworkWord checksum;
    unsigned char source[4],destination[4];
};
struct PingEchoHeader
{
    unsigned char type,code;
    PingNetworkWord checksum,identifier,sequence;
};
struct PingWirePacket
{
    PingIpv4Header ip;
    PingEchoHeader echo;
    unsigned int signature,sentTick;
    unsigned char payload[1024];
};
struct QueuedPingReply
{
    QueuedPingReply* next;
    unsigned int sequence,hostAddress;
    int pingMilliseconds,payloadLength;
    unsigned char protocol,serverPing;
};

unsigned int ReadPingNetworkAddress(const unsigned char* bytes)
{
    return (static_cast<unsigned int>(bytes[0])<<24)|(static_cast<unsigned int>(bytes[1])<<16)|
           (static_cast<unsigned int>(bytes[2])<<8)|bytes[3];
}

void WritePingNetworkAddress(unsigned char* bytes,unsigned int address)
{
    bytes[0]=static_cast<unsigned char>(address>>24);
    bytes[1]=static_cast<unsigned char>(address>>16);
    bytes[2]=static_cast<unsigned char>(address>>8);
    bytes[3]=static_cast<unsigned char>(address);
}

unsigned char* PingReplyPayload(QueuedPingReply* reply)
{
    return reinterpret_cast<unsigned char*>(reply+1);
}

QueuedPingReply* DecodePingEcho(const PingWirePacket& packet,int length,const sockaddr_in& from)
{
    const int payloadLength=length-sizeof(PingIpv4Header)-sizeof(PingEchoHeader)-sizeof(packet.signature)-sizeof(packet.sentTick);
    if(payloadLength<0 || payloadLength>1024 || packet.signature!=NET_TAG_PACKET_SIGNATURE) return 0;
    void* memory=NetAlloc(sizeof(QueuedPingReply)+payloadLength);
    if(!memory) return 0;
    QueuedPingReply* reply=::new(memory) QueuedPingReply;
    reply->next=0;
    reply->hostAddress=ReadPingNetworkAddress(packet.ip.source);
    reply->pingMilliseconds=static_cast<int>(ReadPingNetworkAddress(reinterpret_cast<const unsigned char*>(from.sin_zero))-packet.sentTick);
    reply->sequence=packet.echo.sequence.Get();
    reply->serverPing=packet.echo.identifier.high;
    reply->protocol=0;
    reply->payloadLength=payloadLength;
    if(payloadLength) std::memcpy(PingReplyPayload(reply),packet.payload,payloadLength);
    if(!reply->pingMilliseconds) reply->pingMilliseconds=1;
    return reply;
}
}

struct ProtoPingRefT
{
    NetworkSockets::Socket* socket;
    unsigned int sequence;
    struct ReplyQueue
    {
        NetworkSockets::CriticalSection critical;
        QueuedPingReply* replies;
        int volatile availableReplies;
        unsigned int ttl;
    };
    enum { QueueOffset=12, AllocationBytes=60 };
    __forceinline ReplyQueue& Queue()
    {
        return *reinterpret_cast<ReplyQueue*>(reinterpret_cast<unsigned char*>(this)+QueueOffset);
    }
};

namespace {
int ReceivePingReplies(NetworkSockets::Socket* sourceSocket,int eventFlags,void* context)
{
    ProtoPingRefT* protocol=static_cast<ProtoPingRefT*>(context);
    PingWirePacket packet;
    sockaddr_in from;
    int fromLength=sizeof(from);
    for(int count=NetworkSockets::Receive(protocol->socket,reinterpret_cast<char*>(&packet),sizeof(packet),0,reinterpret_cast<sockaddr*>(&from),&fromLength);
        count>0;
        count=NetworkSockets::Receive(protocol->socket,reinterpret_cast<char*>(&packet),sizeof(packet),0,reinterpret_cast<sockaddr*>(&from),&fromLength)) {
        if(count<static_cast<int>(sizeof(PingIpv4Header)+sizeof(PingEchoHeader)) ||
           protocol->Queue().availableReplies<1) { fromLength=sizeof(from); continue; }
        QueuedPingReply* reply=0;
        if(packet.echo.type==0) reply=DecodePingEcho(packet,count,from);
        else if(packet.echo.type==11) {
            void* memory=NetAlloc(sizeof(QueuedPingReply)+count);
            if(memory) {
                reply=::new(memory) QueuedPingReply;
                reply->next=0;
                reply->hostAddress=ReadPingNetworkAddress(packet.ip.source);
                reply->pingMilliseconds=0;
                reply->sequence=packet.echo.sequence.Get();
                reply->payloadLength=0;
                reply->serverPing=packet.echo.identifier.high;
                reply->protocol=11;
            }
        }
        if(reply) {
            NetworkSockets::EnterNetworkCriticalSection(&protocol->Queue().critical);
            QueuedPingReply* tail=protocol->Queue().replies;
            if(!tail) protocol->Queue().replies=reply;
            else { while(tail->next) tail=tail->next; tail->next=reply; }
            protocol->Queue().availableReplies-=1;
            NetworkSockets::LeaveNetworkCriticalSection(&protocol->Queue().critical);
        }
        fromLength=sizeof(from);
    }
    return 0;
}

int SendPingRequest(ProtoPingRefT* protocol,unsigned int address,const void* payload,int length,unsigned char serverPing)
{
    if(!protocol) return -1;
    if(length<0) length=static_cast<int>(std::strlen(static_cast<const char*>(payload)))+1;
    PingWirePacket packet={};
    protocol->sequence+=1;
    packet.ip.versionAndLength=NETWORK_PACKET_IPV4_HEADER_NO_OPTIONS;
    packet.ip.ttl=static_cast<unsigned char>(protocol->Queue().ttl);
    packet.ip.protocol=IPPROTO_ICMP;
    WritePingNetworkAddress(packet.ip.destination,address);
    packet.echo.type=8;
    packet.echo.identifier.high=serverPing;
    packet.echo.identifier.low=0;
    packet.echo.sequence.Set(protocol->sequence);
    if(length>1024) length=1024;
    if(length>0) std::memcpy(packet.payload,payload,length);
    const int paddedLength=(length+3)&NETWORK_VALUE_SEQUENCE_LIMIT;
    const int packetLength=36+paddedLength;
    packet.signature=NET_TAG_PACKET_SIGNATURE;
    packet.sentTick=GetTickCount();
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&packet.echo);
    const int checksumLength=packetLength-sizeof(PingIpv4Header);
    unsigned int checksum=0;
    for(int index=0;index+1<checksumLength;index+=2) checksum+=(static_cast<unsigned int>(bytes[index])<<8)|bytes[index+1];
    if(checksumLength&1) checksum+=static_cast<unsigned int>(bytes[checksumLength-1])<<8;
    checksum=(checksum&0xFFFF)+(checksum>>16);
    checksum=(checksum&0xFFFF)+(checksum>>16);
    packet.echo.checksum.Set(~checksum);
    sockaddr_in to={};
    to.sin_family=AF_INET;
    to.sin_addr.s_addr=htonl(address);
    const int sent=NetworkSockets::Send(protocol->socket,reinterpret_cast<const char*>(&packet),packetLength,0,reinterpret_cast<const sockaddr*>(&to),sizeof(to));
    return sent<0?-1:static_cast<int>(protocol->sequence);
}
}

extern "C" ProtoPingRefT* ProtoPingCreate()
{
    NetworkSockets::Socket* socket=NetworkSockets::Open(AF_INET,SOCK_RAW,IPPROTO_ICMP);
    if(!socket) return 0;
    sockaddr_in local={};
    local.sin_family=AF_INET;
    local.sin_port=htons(1);
    NetworkSockets::Bind(socket,reinterpret_cast<const sockaddr*>(&local),sizeof(local));

    void* memory=NetAlloc(ProtoPingRefT::AllocationBytes);
    if(!memory) return 0;
    std::memset(memory,0,ProtoPingRefT::AllocationBytes);
    ProtoPingRefT* protocol=::new(memory) ProtoPingRefT;
    ::new(static_cast<unsigned char*>(memory)+ProtoPingRefT::QueueOffset) ProtoPingRefT::ReplyQueue;
    protocol->socket=socket;
    protocol->sequence=1;
    protocol->Queue().replies=0;
    protocol->Queue().availableReplies=8;
    protocol->Queue().ttl=64;
    NetworkSockets::InitializeCriticalSection(&protocol->Queue().critical);
    NetworkSockets::SetCallback(protocol->socket,2,5000,protocol,&ReceivePingReplies);
    return protocol;
}

extern "C" void ProtoPingDestroy(ProtoPingRefT* protocol)
{
    if(!protocol) return;
    NetworkSockets::Close(protocol->socket);
    while(protocol->Queue().replies) {
        QueuedPingReply* reply=protocol->Queue().replies;
        protocol->Queue().replies=reply->next;
        NetFree(reply);
    }
    NetworkSockets::DeleteNetworkCriticalSection(&protocol->Queue().critical);
    protocol->~ProtoPingRefT();
    NetFree(protocol);
}

extern "C" int ProtoPingRequest2(ProtoPingRefT* protocol,const DirtyAddrT* address,const void* data,int length)
{
    unsigned int hostAddress;
    DirtyAddrToHostAddr(&hostAddress,sizeof(hostAddress),address);
    return SendPingRequest(protocol,hostAddress,data,length,0);
}

extern "C" int ProtoPingRequestServer(ProtoPingRefT* protocol,unsigned int address,const void* data,int length)
{
    return SendPingRequest(protocol,address,data,length,1);
}

extern "C" int ProtoPingResponse(ProtoPingRefT* protocol,void* data,int* capacity,NetworkPingReply* response)
{
    if(!protocol || !protocol->Queue().replies) return 0;
    NetworkSockets::EnterNetworkCriticalSection(&protocol->Queue().critical);
    QueuedPingReply* reply=protocol->Queue().replies;
    const int ping=reply->pingMilliseconds;
    if(response) {
        *response=NetworkPingReply();
        DirtyAddrFromHostAddr(&response->address,&reply->hostAddress);
        response->hostAddress=reply->hostAddress;
        response->pingMilliseconds=reply->pingMilliseconds;
        response->protocol=reply->protocol;
        response->sequence=reply->sequence?reply->sequence:1;
        response->serverPing=reply->serverPing;
    }
    if(capacity) {
        if(*capacity>reply->payloadLength) *capacity=reply->payloadLength;
        if(data && *capacity>0) std::memcpy(data,PingReplyPayload(reply),*capacity);
    }
    protocol->Queue().replies=reply->next;
    NetFree(reply);
    protocol->Queue().availableReplies+=1;
    NetworkSockets::LeaveNetworkCriticalSection(&protocol->Queue().critical);
    return ping;
}

extern "C" void LobbyApiExtractUserAddr(LobbyApiUserT* user,const char* record)
{
    user->addr=TagFieldGetAddress(TagFieldFind(record,"A"),0);
    user->uLocalAddr=TagFieldGetAddress(TagFieldFind(record,"LA"),0);
    TagFieldGetString(TagFieldFind(record,"MA"),user->MachineAddr.strMachineAddr,sizeof(user->MachineAddr.strMachineAddr),"");
    if(!user->MachineAddr.strMachineAddr[0] && user->addr) DirtyAddrFromHostAddr(&user->MachineAddr,&user->addr);
}

extern "C" void LobbyApiColor(LobbyApiColorT* color,int packed)
{
    if(!packed) packed=LOBBY_DEFAULT_PLAYER_COLOR;
    struct Color { static unsigned char Channel(unsigned int value) { value&=7; return static_cast<unsigned char>((value*36)|(value>>1)); } };
    color->uRed=Color::Channel(static_cast<unsigned int>(packed)>>6);
    color->uGreen=Color::Channel(static_cast<unsigned int>(packed)>>3);
    color->uBlue=Color::Channel(packed);
    color->uAlpha=255;
}

extern "C" void LobbyApiExtractUserRecord(LobbyApiUserT* user,const char* record)
{
    *user=LobbyApiUserT();
    user->ident=TagFieldGetNumber(TagFieldFind(record,"I"),0);
    TagFieldGetString(TagFieldFind(record,"N"),user->name,sizeof(user->name),"");
    user->flags=static_cast<int>(TagFieldGetFlags(TagFieldFind(record,"F"),0));
    TagFieldGetString(TagFieldFind(record,"P"),user->ping,sizeof(user->ping),"");
    TagFieldGetString(TagFieldFind(record,"S"),user->stat,sizeof(user->stat),"");
    TagFieldGetString(TagFieldFind(record,"X"),user->aux,sizeof(user->aux),"");
    user->game=TagFieldGetNumber(TagFieldFind(record,"G"),0);
    user->attr=TagFieldGetFlags(TagFieldFind(record,"AT"),0);
    LobbyApiColor(&user->Color,TagFieldGetNumber(TagFieldFind(record,"CL"),0));
    user->uLevel=TagFieldGetNumber(TagFieldFind(record,"LV"),0);
    user->uMedals=TagFieldGetNumber(TagFieldFind(record,"MD"),0);
    user->rank=TagFieldGetNumber(TagFieldFind(record,"R"),0);
    for(int index=0;index<4;++index) {
        ReadLobbyListElement(TagFieldFind(record,"US"),user->aUserSets[index],sizeof(user->aUserSets[index]),"",index,',');
        if(!user->aUserSets[index][0]) break;
    }
    user->uHwFlags=TagFieldGetNumber(TagFieldFind(record,"HW"),0);
    user->iReputation=TagFieldGetNumber(TagFieldFind(record,"RP"),0);
    C99Format::Print(user->strReputation,sizeof(user->strReputation),"%03d",user->iReputation);
    user->uLocality=TagFieldGetToken(TagFieldFind(record,"LO"),0);
    TagFieldGetString(TagFieldFind(record,"CI"),user->strClubID,sizeof(user->strClubID),"");
    TagFieldGetString(TagFieldFind(record,"CT"),user->strClubTag,sizeof(user->strClubTag),"");
    LobbyApiExtractUserAddr(user,record);
}

#include "../../../indep/src/online/LobbyRanks.hpp"
extern "C" int TagFieldGetRaw(const char* value,char* output,int capacity,const char* fallback);

extern "C" void LobbyApiExtractRankRecord(LobbyApiRankT* rank,const char* record,const char* self)
{
    *rank=LobbyApiRankT();
    rank->rank=TagFieldGetNumber(TagFieldFind(record,"R"),0);
    rank->pts=TagFieldGetNumber(TagFieldFind(record,"P"),0);
    if(TagFieldGetNumber(TagFieldFind(record,"O"),0)) rank->uFlags|=4;
    TagFieldGetString(TagFieldFind(record,"N"),rank->name,sizeof(rank->name),"");
    TagFieldGetRaw(TagFieldFind(record,"S"),rank->stat,sizeof(rank->stat),"");
    if(!CompareLobbyHashKeys(rank->name,self)) rank->uFlags|=1;
}

extern "C" void LobbyApiExtractRoomRecord(LobbyApiRoomT* room,const char* record)
{
    *room=LobbyApiRoomT();
    room->ident=TagFieldGetNumber(TagFieldFind(record,"I"),-1);
    TagFieldGetString(TagFieldFind(record,"N"),room->name,sizeof(room->name),"");
    TagFieldGetString(TagFieldFind(record,"DN"),room->displayname,sizeof(room->displayname),"");
    TagFieldGetString(TagFieldFind(record,"H"),room->host,sizeof(room->host),"");
    TagFieldGetString(TagFieldFind(record,"D"),room->strDesc,sizeof(room->strDesc),"");
    room->flags=static_cast<int>(TagFieldGetFlags(TagFieldFind(record,"F"),LOBBY_ROOM_DEFAULT_FLAGS));
    room->popul=TagFieldGetNumber(TagFieldFind(record,"T"),0);
    room->gamepopul=TagFieldGetNumber(TagFieldFind(record,"GT"),0);
    room->limit=TagFieldGetNumber(TagFieldFind(record,"L"),0);
    room->locality=TagFieldGetToken(TagFieldFind(record,"LO"),0);
    C99Format::Print(room->pop,sizeof(room->pop),"%d",room->popul);
    CopyLobbyText(room->pub,sizeof(room->pub),(room->flags&LOBBY_ROOM_PRIVATE)?"No":"Yes");
    TagFieldGetStructure(TagFieldFind(record,"C"),&room->crit,sizeof(room->crit),"l*");
}

extern "C" void LobbyApiExtractUserSetMember(LobbyApiUserSetMemberT* member,const char* record)
{
    *member=LobbyApiUserSetMemberT();
    member->iIdent=TagFieldGetNumber(TagFieldFind(record,"I"),0);
    TagFieldGetString(TagFieldFind(record,"N"),member->strPers,sizeof(member->strPers),"");
    member->uFlags=TagFieldGetFlags(TagFieldFind(record,"F"),0);
    member->iGame=TagFieldGetNumber(TagFieldFind(record,"G"),0);
    TagFieldGetString(TagFieldFind(record,"X"),member->strAux,sizeof(member->strAux),"");
}

#include "../../../indep/src/online/LobbyGames.hpp"

extern "C" void LobbyApiExtractUserSet(LobbyApiUserSetT* set,const char* record)
{
    set->iIdent=TagFieldGetNumber(TagFieldFind(record,"I"),0);
    set->iType=TagFieldGetNumber(TagFieldFind(record,"T"),0);
    set->uSysFlags=TagFieldGetFlags(TagFieldFind(record,"SF"),0);
    set->uCustFlags=TagFieldGetFlags(TagFieldFind(record,"CF"),0);
    TagFieldGetString(TagFieldFind(record,"O"),set->strOwner,sizeof(set->strOwner),"");
    set->iSize=TagFieldGetNumber(TagFieldFind(record,"S"),0);
    set->iCount=TagFieldGetNumber(TagFieldFind(record,"C"),0);
    TagFieldGetString(TagFieldFind(record,"N"),set->strName,sizeof(set->strName),"");
    TagFieldGetString(TagFieldFind(record,"D"),set->strDesc,sizeof(set->strDesc),"");
    TagFieldGetString(TagFieldFind(record,"P"),set->strParams,sizeof(set->strParams),"");
}

extern "C" void LobbyApiExtractPlayRecord(LobbyApiPlayT* game,const char* record)
{
    *game=LobbyApiPlayT();
    game->iIdent=TagFieldGetNumber(TagFieldFind(record,"IDENT"),-1);
    TagFieldGetString(TagFieldFind(record,"NAME"),game->strName,sizeof(game->strName),"");
    TagFieldGetString(TagFieldFind(record,"SELF"),game->strSelf,sizeof(game->strSelf),"");
    TagFieldGetString(TagFieldFind(record,"HOST"),game->strHost,sizeof(game->strHost),"");
    TagFieldGetString(TagFieldFind(record,"PARAMS"),game->strParams,sizeof(game->strParams),"");
    TagFieldGetString(TagFieldFind(record,"PLATPARAMS"),game->strPlatParams,sizeof(game->strPlatParams),"");
    game->iRoom=TagFieldGetNumber(TagFieldFind(record,"ROOM"),0);
    game->uCustflags=TagFieldGetNumber(TagFieldFind(record,"CUSTFLAGS"),0);
    game->uSysflags=TagFieldGetNumber(TagFieldFind(record,"SYSFLAGS"),0);
    game->iCount=TagFieldGetNumber(TagFieldFind(record,"COUNT"),0);
    game->iPrivSlots=TagFieldGetNumber(TagFieldFind(record,"PRIV"),0);
    game->iMinsize=TagFieldGetNumber(TagFieldFind(record,"MINSIZE"),0);
    game->iMaxsize=TagFieldGetNumber(TagFieldFind(record,"MAXSIZE"),0);
    game->iNumPartitions=TagFieldGetNumber(TagFieldFind(record,"NUMPART"),0);
    game->uSeed=TagFieldGetNumber(TagFieldFind(record,"SEED"),0);
    game->uWhen=TagFieldGetEpoch(TagFieldFind(record,"WHEN"),0);
    TagFieldGetString(TagFieldFind(record,"AUTH"),game->strAuth,sizeof(game->strAuth),"");
    char field[32];
    for(int index=0;index<game->iCount && index<8;++index) {
        LobbyApiPlayerT& player=game->aOpponents[index];
        C99Format::Print(field,sizeof(field),"OPID%d",index);
        player.iIdent=TagFieldGetNumber(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"OPPO%d",index);
        TagFieldGetString(TagFieldFind(record,field),player.strPers,sizeof(player.strPers),"");
        C99Format::Print(field,sizeof(field),"ADDR%d",index);
        player.uAddr=TagFieldGetAddress(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"LADDR%d",index);
        player.uLocalAddr=TagFieldGetAddress(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"MADDR%d",index);
        TagFieldGetString(TagFieldFind(record,field),player.strMachineAddr,sizeof(player.strMachineAddr),"");
        if(!player.strMachineAddr[0] && player.uAddr) {
            DirtyAddrT machine={};
            DirtyAddrFromHostAddr(&machine,&player.uAddr);
            std::memcpy(player.strMachineAddr,machine.strMachineAddr,sizeof(player.strMachineAddr));
        }
        C99Format::Print(field,sizeof(field),"OPPART%d",index);
        player.iPartition=TagFieldGetNumber(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"OPPARAM%d",index);
        TagFieldGetString(TagFieldFind(record,field),player.strParams,sizeof(player.strParams),"");
        C99Format::Print(field,sizeof(field),"OPFLAG%d",index);
        player.uFlags=TagFieldGetNumber(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"PRES%d",index);
        player.iPresence=TagFieldGetNumber(TagFieldFind(record,field),0);
    }
    for(int index=0;index<game->iNumPartitions && index<2;++index) {
        LobbyApiPartitionT& partition=game->aPartitions[index];
        C99Format::Print(field,sizeof(field),"PARTSIZE%d",index);
        partition.iSize=TagFieldGetNumber(TagFieldFind(record,field),0);
        C99Format::Print(field,sizeof(field),"PARTPARAMS%d",index);
        TagFieldGetString(TagFieldFind(record,field),partition.strParams,sizeof(partition.strParams),0);
    }
    if(const char* session=TagFieldFind(record,"SESS"))
        TagFieldGetString(session,game->strSess,sizeof(game->strSess),"");
    else
        C99Format::Print(game->strSess,sizeof(game->strSess),"%s-%s-%08x",game->aOpponents[0].strPers,game->aOpponents[1].strPers,game->uWhen);
}

namespace {
template<class Record>
void StoreNumericLobbyRecord(LobbyApiRefT* lobby,int kind,Record* record,int ident)
{
    LobbyListGroup& group=lobby->lists->groups[kind];
    void* handle=HashNumFind(group.hash,ident);
    int change=1;
    if(handle) {
        Record* current=static_cast<Record*>(DispListGet(group.display,handle));
        *current=*record;
        DispListSet(group.display,handle,current);
        LobbyFree(record);
        record=current;
        change=0;
    } else {
        handle=DispListAdd(group.display,record);
        HashNumAdd(group.hash,ident,handle);
    }
    LobbyApiListObjectUpdate(lobby,kind,record,change);
}

void RemoveNumericLobbyRecord(LobbyApiRefT* lobby,int kind,int ident)
{
    LobbyListGroup& group=lobby->lists->groups[kind];
    if(void* handle=HashNumFind(group.hash,ident)) {
        HashNumDel(group.hash,ident);
        void* record=DispListDel(group.display,handle);
        LobbyApiListObjectUpdate(lobby,kind,record,-1);
        LobbyFree(record);
    }
}

template<class Record>
void StoreNamedLobbyRecord(LobbyApiRefT* lobby,int kind,Record* record,const char* name)
{
    LobbyListGroup& group=lobby->lists->groups[kind];
    void* handle=HashStrFind(group.hash,name);
    int change=1;
    if(handle) {
        Record* current=static_cast<Record*>(DispListGet(group.display,handle));
        *current=*record;
        DispListSet(group.display,handle,current);
        LobbyFree(record);
        record=current;
        change=0;
    } else {
        handle=DispListAdd(group.display,record);
        HashStrAdd(group.hash,name,handle);
    }
    LobbyApiListObjectUpdate(lobby,kind,record,change);
}

void _LobbyApiAsyncProcessRoomChange(LobbyApiRefT* lobby,int ident,int population,int gamePopulation,const char* name,int flags)
{
    lobby->roomId=ident;
    UpdateLobbyRoomPopulation(lobby,ident,population,gamePopulation);
    std::strncpy(lobby->roomName,name,sizeof(lobby->roomName));
    lobby->roomFlags=flags;
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_MOVE,0,lobby->roomName);
    LobbyApiListFlush(lobby,1);
    LobbyApiListFlush(lobby,4);
}

void _LobbyApiAsyncProcess_agm(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    if(!LobbyApiListGetHash(lobby,4)) return;
    const int ident=TagFieldGetNumber(TagFieldFind(data,"IDENT"),-1);
    if(ident<0) return;
    if(TagFieldFind(data,"NAME")) {
        LobbyApiPlayT* game=static_cast<LobbyApiPlayT*>(LobbyAlloc(sizeof(LobbyApiPlayT)));
        LobbyApiExtractPlayRecord(game,data);
        StoreNumericLobbyRecord(lobby,4,game,ident);
    } else RemoveNumericLobbyRecord(lobby,4,ident);
}

void _LobbyApiAsyncProcess_gam(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    if(!LobbyApiListGetHash(lobby,3)) return;
    if(TagFieldFind(data,"NAME")) {
        LobbyApiPlayT* game=static_cast<LobbyApiPlayT*>(LobbyAlloc(sizeof(LobbyApiPlayT)));
        LobbyApiExtractPlayRecord(game,data);
        StoreNumericLobbyRecord(lobby,3,game,game->iIdent);
    } else RemoveNumericLobbyRecord(lobby,3,TagFieldGetNumber(TagFieldFind(data,"IDENT"),-1));
}

void _LobbyApiAsyncProcess_rom(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    LobbyHashTable* hash=LobbyApiListGetHash(lobby,0);
    if(!hash) return;
    DispListRef* display=LobbyApiListGetDisp(lobby,0);
    if(TagFieldFind(data,"N")) {
        LobbyApiRoomT* room=static_cast<LobbyApiRoomT*>(LobbyAlloc(sizeof(LobbyApiRoomT)));
        LobbyApiExtractRoomRecord(room,data);
        void* handle=LobbyApiListFindByName(lobby,0,room->name);
        int change=1;
        if(handle) {
            LobbyApiRoomT* current=static_cast<LobbyApiRoomT*>(DispListGet(display,handle));
            if(!room->ident && current->ident) { LobbyFree(room); return; }
            HashNumDel(hash,current->ident);
            LobbyFree(current);
            DispListSet(display,handle,room);
            HashNumAdd(hash,room->ident,handle);
            change=0;
        } else {
            if(!room->ident) room->ident=--lobby->nextTemporaryRoomId;
            handle=DispListAdd(display,room);
            HashNumAdd(hash,room->ident,handle);
        }
        LobbyApiListObjectUpdate(lobby,0,room,change);
    } else {
        const int ident=TagFieldGetNumber(TagFieldFind(data,"I"),-1);
        if(!ident) return;
        void* handle=HashNumFind(hash,ident);
        if(!handle) return;
        LobbyApiRoomT* room=static_cast<LobbyApiRoomT*>(DispListGet(display,handle));
        if(room->flags&2) {
            HashNumDel(hash,ident);
            room->ident=--lobby->nextTemporaryRoomId;
            HashNumAdd(hash,room->ident,handle);
        } else RemoveNumericLobbyRecord(lobby,0,ident);
    }
}

void _LobbyApiAsyncProcess_usr(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    if(!LobbyApiListGetHash(lobby,1)) return;
    const int ident=TagFieldGetNumber(TagFieldFind(data,"I"),-1);
    if(ident<0) return;
    if(TagFieldFind(data,"N")) {
        LobbyApiUserT* user=static_cast<LobbyApiUserT*>(LobbyAlloc(sizeof(LobbyApiUserT)));
        LobbyApiExtractUserRecord(user,data);
        LobbyListGroup& group=lobby->lists->groups[1];
        void* handle=HashNumFind(group.hash,user->ident);
        int change=1;
        if(handle) {
            LobbyApiUserT* current=static_cast<LobbyApiUserT*>(DispListGet(group.display,handle));
            *current=*user;
            DispListSet(group.display,handle,current);
            LobbyFree(user);
            user=current;
            change=0;
        } else {
            handle=DispListAdd(group.display,user);
            HashNumAdd(group.hash,user->ident,handle);
        }
        if(user->flags&LOBBY_USER_SELF) lobby->self=*user;
        LobbyApiListObjectUpdate(lobby,1,user,change);
    } else RemoveNumericLobbyRecord(lobby,1,ident);
    UpdateLobbyRoomPopulation(lobby,lobby->roomId,
        TagFieldGetNumber(TagFieldFind(data,"T"),0),TagFieldGetNumber(TagFieldFind(data,"RG"),-1));
}

void _LobbyApiAsyncProcess_usm(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    const int set=TagFieldGetNumber(TagFieldFind(data,"S"),-1);
    if(set<0 || set>4) return;
    const int kind=set+24;
    if(!LobbyApiListGetHash(lobby,kind)) return;
    if(TagFieldFind(data,"N")) {
        LobbyApiUserSetMemberT* member=static_cast<LobbyApiUserSetMemberT*>(LobbyAlloc(sizeof(LobbyApiUserSetMemberT)));
        LobbyApiExtractUserSetMember(member,data);
        StoreNumericLobbyRecord(lobby,kind,member,member->iIdent);
    } else RemoveNumericLobbyRecord(lobby,kind,TagFieldGetNumber(TagFieldFind(data,"I"),0));
}

void _LobbyApiAsyncProcess_snp(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    const int kind=lobby->snapshotCount;
    if(kind<5 || kind>22 || !LobbyApiListGetHash(lobby,kind)) return;
    LobbyApiRankT* rank=static_cast<LobbyApiRankT*>(LobbyAlloc(sizeof(LobbyApiRankT)));
    LobbyApiExtractRankRecord(rank,data,lobby->self.name);
    StoreNamedLobbyRecord(lobby,kind,rank,rank->name);
}

void _LobbyApiAsyncProcess_uss(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    if(!LobbyApiListGetHash(lobby,23)) return;
    LobbyApiUserSetT* set=static_cast<LobbyApiUserSetT*>(LobbyAlloc(sizeof(LobbyApiUserSetT)));
    LobbyApiExtractUserSet(set,data);
    StoreNamedLobbyRecord(lobby,23,set,set->strName);
}

void _LobbyApiAsyncProcess_ust(LobbyApiRefT* lobby,const char* data,int code)
{
    const int ident=TagFieldGetNumber(TagFieldFind(data,"I"),0);
    if(TagFieldFind(data,"N")) {
        int selected=-1;
        for(int index=0;index<4;++index) {
            if(!lobby->userSets[index].iIdent) selected=index;
            if(lobby->userSets[index].iIdent==ident) { selected=index; break; }
        }
        if(selected>=0) LobbyApiExtractUserSet(&lobby->userSets[selected],data);
    } else {
        for(int setIndex=0;setIndex<4;++setIndex)
            if(lobby->userSets[setIndex].iIdent==ident) { lobby->userSets[setIndex]=LobbyApiUserSetT(); break; }
    }
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_SET_SESSION,code,data);
}

void _LobbyApiAsyncProcess_sst(LobbyApiRefT* lobby,const char* data,int code)
{
    LobbyApiServerStatT& stats=lobby->serverStats;
    stats.iUpdate=1;
    stats.uUsersInLobby=TagFieldGetNumber(TagFieldFind(data,"UIL"),stats.uUsersInLobby);
    stats.uUsersInRooms=TagFieldGetNumber(TagFieldFind(data,"UIR"),stats.uUsersInRooms);
    stats.uUsersInGames=TagFieldGetNumber(TagFieldFind(data,"UIG"),stats.uUsersInGames);
    stats.uGamesInProgress=TagFieldGetNumber(TagFieldFind(data,"GIP"),stats.uGamesInProgress);
    stats.uGamesCreated=TagFieldGetNumber(TagFieldFind(data,"GCR"),stats.uGamesCreated);
    stats.uGamesCompleted=TagFieldGetNumber(TagFieldFind(data,"GCM"),stats.uGamesCompleted);
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_STATUS,code,data);
}

void _LobbyApiAsyncProcess_pop(LobbyApiRefT* lobby,const char* data,int dataLength)
{
    if(!LobbyApiListGetHash(lobby,0)) return;
    char populations[768],games[384];
    TagFieldGetString(TagFieldFind(data,"Z"),populations,sizeof(populations),"");
    TagFieldGetString(TagFieldFind(data,"G"),games,sizeof(games),"");
    const char* cursor=populations;
    const char* gameCursor=games;
    while(*cursor) {
        unsigned int ident=0,population=0,gamePopulation=0;
        while(*cursor>='0' && *cursor<='9') ident=ident*10+(*cursor++&15);
        if(!ident) break;
        if(*cursor) ++cursor;
        while(*cursor>='0' && *cursor<='9') population=population*10+(*cursor++&15);
        if(*cursor) ++cursor;
        while(*gameCursor) {
            if(*gameCursor<'0' || *cursor>'9') { ++gameCursor; break; }
            gamePopulation=gamePopulation*10+(*gameCursor++&15);
        }
        UpdateLobbyRoomPopulation(lobby,ident,population,gamePopulation);
    }
}

void _LobbyApiAsyncProcess_who(LobbyApiRefT* lobby,const char* data,int code)
{
    LobbyApiExtractUserRecord(&lobby->self,data);
    TagFieldGetStructure(TagFieldFind(data,"C"),&lobby->roomCriteria,sizeof(lobby->roomCriteria),"l*");
    const int ident=TagFieldGetNumber(TagFieldFind(data,"RI"),0);
    const int population=TagFieldGetNumber(TagFieldFind(data,"RT"),0);
    const int gamePopulation=TagFieldGetNumber(TagFieldFind(data,"RG"),-1);
    for(int setIndex=0;setIndex<4;++setIndex) {
        LobbyApiUserSetT& set=lobby->userSets[setIndex];
        bool present=false;
        for(int nameIndex=0;nameIndex<4;++nameIndex)
            if(!std::strcmp(set.strName,lobby->self.aUserSets[nameIndex])) { present=true; break; }
        if(!present) set=LobbyApiUserSetT();
    }
    DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_USER,code,data);
    if(ident!=lobby->roomId) {
        char name[36];
        TagFieldGetString(TagFieldFind(data,"RM"),name,sizeof(name),"");
        const int flags=TagFieldGetFlags(TagFieldFind(data,"RF"),0);
        _LobbyApiAsyncProcessRoomChange(lobby,ident,population,gamePopulation,name,flags);
    }
}
}

extern "C" void LobbyApiAsyncMoveRoom(LobbyApiRefT* lobby,const char* data)
{
    const int previous=TagFieldGetNumber(TagFieldFind(data,"LIDENT"),-1);
    if(previous>=0) UpdateLobbyRoomPopulation(lobby,previous,
        TagFieldGetNumber(TagFieldFind(data,"LCOUNT"),0),TagFieldGetNumber(TagFieldFind(data,"LGCOUNT"),-1));
    const int ident=TagFieldGetNumber(TagFieldFind(data,"IDENT"),0);
    const int population=TagFieldGetNumber(TagFieldFind(data,"COUNT"),0);
    const int games=TagFieldGetNumber(TagFieldFind(data,"GCOUNT"),-1);
    if(ident!=lobby->roomId) {
        char name[36];
        TagFieldGetString(TagFieldFind(data,"NAME"),name,sizeof(name),"");
        const int flags=TagFieldGetFlags(TagFieldFind(data,"FLAGS"),0);
        _LobbyApiAsyncProcessRoomChange(lobby,ident,population,games,name,flags);
    }
}

extern "C" void LobbyApiAsyncProcess(LobbyApiRefT* lobby,const char* data,int kind,int code)
{
    switch(kind) {
    case NET_TAG_NOTIFY_SESSION:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_PLAY,code,data);break;
    case NET_TAG_NOTIFY_MGM:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_GAME,code,data);break;
    case NET_TAG_NOTIFY_MESSAGE:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_CHAT,NET_TAG_CHAT,TagFieldGetFlags(TagFieldFind(data,"F"),0),data);break;
    case NET_TAG_NOTIFY_WHO:_LobbyApiAsyncProcess_who(lobby,data,code);break;
    case NET_TAG_NOTIFY_ROOM:_LobbyApiAsyncProcess_rom(lobby,data,code);break;
    case NET_TAG_NOTIFY_POPULATION:_LobbyApiAsyncProcess_pop(lobby,data,code);break;
    case NET_TAG_NOTIFY_USER:_LobbyApiAsyncProcess_usr(lobby,data,code);break;
    case NET_TAG_NOTIFY_USS:_LobbyApiAsyncProcess_uss(lobby,data,code);break;
    case NET_TAG_NOTIFY_UST:_LobbyApiAsyncProcess_ust(lobby,data,code);break;
    case NET_TAG_NOTIFY_USM:_LobbyApiAsyncProcess_usm(lobby,data,code);break;
    case NET_TAG_NOTIFY_SNAPSHOT:_LobbyApiAsyncProcess_snp(lobby,data,code);break;
    case NET_TAG_NOTIFY_AGM:_LobbyApiAsyncProcess_agm(lobby,data,code);break;
    case NET_TAG_NOTIFY_GAME:_LobbyApiAsyncProcess_gam(lobby,data,code);break;
    case NET_TAG_NOTIFY_SST:_LobbyApiAsyncProcess_sst(lobby,data,code);break;
    case NET_TAG_NOTIFY_BUDDY:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_BUDDY,code,data);break;
    case NET_TAG_NOTIFY_MLG:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_MESSAGE_LOG,code,data);break;
    case NET_TAG_NOTIFY_KOH:DispatchLobbyCallbacks(lobby,0,LOBBYAPI_CBTYPE_EVNT,NET_TAG_KING_OF_THE_HILL,code,data);break;
    }
}

struct CryptSSC2State
{
    unsigned char permutation[256];
    unsigned char index;
    unsigned int crc;
};

namespace {
unsigned int SSC2CrcByte(unsigned int value)
{
    for(int bit=0;bit<8;++bit) value=(value>>1)^((value&1)?CRC32_REFLECTED_POLYNOMIAL:0u);
    return value;
}

void InitializeSSC2Permutation(CryptSSC2State& state,const void* key,int keyLength,int iterations)
{
    if(iterations>=0) {
        for(unsigned int index=0;index<256;++index) state.permutation[index]=static_cast<unsigned char>(index);
        state.index=0;
        state.crc=0;
    }
    if(keyLength<0) keyLength=static_cast<int>(std::strlen(static_cast<const char*>(key)));
    if(keyLength<=0) return;
    const unsigned char* bytes=static_cast<const unsigned char*>(key);
    const unsigned int rounds=iterations<0?0u-static_cast<unsigned int>(iterations):static_cast<unsigned int>(iterations);
    const unsigned int count=rounds*256u;
    unsigned int crc=0;
    for(unsigned int position=0;position<count;++position) {
        crc=SSC2CrcByte(bytes[position%keyLength]^(crc&255u))^(crc>>8);
        const unsigned int index=position&255u;
        crc=SSC2CrcByte(state.permutation[index]^(crc&255u))^(crc>>8);
        std::swap(state.permutation[index],state.permutation[crc&255u]);
    }
}

CryptSSC2State& SSC2RandomState()
{
    struct RandomState {
        CryptSSC2State state;
        RandomState() { InitializeSSC2Permutation(state,"hello world",-1,10); }
    };
    static RandomState random;
    return random.state;
}
}

extern "C" void CryptSSC2Init(CryptSSC2State* state,const void* key,int keyLength,int iterations)
{
    SSC2RandomState();
    InitializeSSC2Permutation(*state,key,keyLength,iterations);
}

extern "C" void CryptSSC2Apply(CryptSSC2State* state,void* data,int length)
{
    unsigned char* bytes=static_cast<unsigned char*>(data);
    unsigned char index=state->index;
    unsigned int crc=state->crc;
    for(int position=0;position<length;++position) {
        crc=SSC2CrcByte(state->permutation[index]^(crc&255u))^(crc>>8);
        ++index;
        const unsigned char left=state->permutation[index];
        const unsigned char right=state->permutation[crc&255u];
        std::swap(state->permutation[index],state->permutation[crc&255u]);
        bytes[position]^=state->permutation[static_cast<unsigned char>(left-right)];
    }
    state->index=index;
    state->crc=crc;
}

extern "C" int CryptSSC2StringEncrypt(char* output,int capacity,const char* input,const void* key,int keyLength,int iterations)
{
    CryptSSC2State state;
    CryptSSC2Init(&state,key,keyLength,iterations);
    CryptSSC2State& random=SSC2RandomState();
    CryptSSC2Init(&random,key,keyLength,-iterations);
    CryptSSC2Init(&random,"ru paranoid?",-1,-1);
    unsigned char randomByte=0,keyByte=0;
    for(int remaining=capacity;remaining>1;--remaining) {
        unsigned char character;
        if(input) {
            character=static_cast<unsigned char>(*input++);
            if(!character) input=0;
        } else {
            CryptSSC2Apply(&random,&randomByte,1);
            character=static_cast<unsigned char>((randomByte&63)+32);
        }
        if(character<32 || character>=127) character=127;
        CryptSSC2Apply(&state,&keyByte,1);
        *output++=static_cast<char>((keyByte%96+character+64)%96+32);
    }
    if(capacity>0) *output=0;
    return 0;
}

namespace NetworkSecureStreams {
struct Stream;
Stream* Create();
void Destroy(Stream* stream);
Stream* Accept(Stream* listener,int secure,sockaddr* remote,int* size);
int Bind(Stream* stream,const sockaddr* address,int size);
int Listen(Stream* stream,int backlog);
int Connect(Stream* stream,int secure,const char* text,unsigned int address,int port);
void Update(Stream* stream);
int Status(Stream* stream,int selector,void* data,int size);
int Send(Stream* stream,const void* data,int length);
int Receive(Stream* stream,void* data,int size);
}

struct AriesMessageHeader
{
    unsigned char kind[4],code[4],length[4];
};
struct AriesSessionKey
{
    unsigned char secret[32],ticket[52];
};
struct AriesArc4State
{
    unsigned char permutation[256],walk,swap;
};
struct AriesPacketCipher
{
    bool enabled,decrypted;
    AriesArc4State incoming,outgoing;
};
struct ProtoAriesRefT
{
    NetworkSecureStreams::Stream* stream;
    sockaddr_in remote;
    unsigned int localAddress;
    int localPort;
    char host[64];
    int state;
    unsigned int retryTick;
    int outputLength,outputSent,outputCapacity;
    unsigned char* output;
    int inputLength,inputReceived;
    unsigned char* input;
    AriesMessageHeader inputHeader;
    short secure,keyValid;
    AriesSessionKey sessionKey;
    AriesPacketCipher cipher;
};

namespace {
unsigned int ReadAriesInteger(const unsigned char* bytes)
{
    return (static_cast<unsigned int>(bytes[0])<<24)|(static_cast<unsigned int>(bytes[1])<<16)|
           (static_cast<unsigned int>(bytes[2])<<8)|bytes[3];
}

void WriteAriesInteger(unsigned char* bytes,unsigned int value)
{
    bytes[0]=static_cast<unsigned char>(value>>24);
    bytes[1]=static_cast<unsigned char>(value>>16);
    bytes[2]=static_cast<unsigned char>(value>>8);
    bytes[3]=static_cast<unsigned char>(value);
}

void InitializeAriesArc4(AriesArc4State& state,const unsigned char* key,int length,int iterations)
{
    state.walk=state.swap=0;
    for(unsigned int index=0;index<256;++index) state.permutation[index]=static_cast<unsigned char>(index);
    if(length<=0) return;
    unsigned char swap=0;
    if(iterations<1) iterations=1;
    for(int round=0;round<iterations;++round)
        for(unsigned int index=0;index<256;++index) {
            swap=static_cast<unsigned char>(swap+state.permutation[index]+key[index%length]);
            std::swap(state.permutation[index],state.permutation[swap]);
        }
}

void ApplyAriesArc4(AriesArc4State& state,void* data,int length)
{
    unsigned char* bytes=static_cast<unsigned char*>(data);
    for(int index=0;index<length;++index) {
        ++state.walk;
        state.swap=static_cast<unsigned char>(state.swap+state.permutation[state.walk]);
        const unsigned char left=state.permutation[state.walk],right=state.permutation[state.swap];
        std::swap(state.permutation[state.walk],state.permutation[state.swap]);
        bytes[index]^=state.permutation[static_cast<unsigned char>(left+right)];
    }
}

void InitializeAriesCipher(AriesPacketCipher& cipher,const unsigned char* key)
{
    cipher.enabled=key!=0;
    if(key) {
        cipher.decrypted=false;
        InitializeAriesArc4(cipher.outgoing,key,16,-1);
        InitializeAriesArc4(cipher.incoming,key+16,16,-1);
    }
}

void DecryptAriesPacket(AriesPacketCipher& cipher,void* data,int length)
{
    if(cipher.enabled) { ApplyAriesArc4(cipher.incoming,data,length); cipher.decrypted=true; }
}

bool ValidateAriesPacket(const AriesPacketCipher& cipher,const unsigned char* data,int length)
{
    if(!cipher.enabled || !cipher.decrypted) return true;
    if(length<8) return false;
    MD5 digest;
    digest.Update(data,length-8);
    return std::memcmp(data+length-8,digest.GetRaw(),8)==0;
}

void SignAriesPacket(const AriesPacketCipher& cipher,unsigned char* data,int length)
{
    if(!cipher.enabled) return;
    MD5 digest;
    digest.Update(data,length-8);
    std::memcpy(data+length-8,digest.GetRaw(),8);
}

int ReserveAriesOutput(ProtoAriesRefT* aries,int required,int growth)
{
    if(!aries->output) {
        aries->outputLength=aries->outputSent=0;
        aries->outputCapacity=required;
        aries->output=static_cast<unsigned char*>(NetAlloc(required));
        return aries->outputCapacity-aries->outputLength;
    }
    int consumed=0;
    while(consumed<aries->outputSent) {
        AriesMessageHeader header;
        if(aries->outputLength-consumed<static_cast<int>(sizeof(header))) break;
        std::memcpy(&header,aries->output+consumed,sizeof(header));
        const unsigned int size=ReadAriesInteger(header.length);
        if(size<sizeof(header) || size>static_cast<unsigned int>(aries->outputSent-consumed)) break;
        consumed+=size;
    }
    if(consumed>0) {
        std::memmove(aries->output,aries->output+consumed,aries->outputLength-consumed);
        aries->outputLength-=consumed;
        aries->outputSent-=consumed;
    }
    if(required>aries->outputCapacity-aries->outputLength) {
        const int capacity=aries->outputLength+required+growth;
        unsigned char* replacement=static_cast<unsigned char*>(NetAlloc(capacity));
        if(!replacement) return 0;
        std::memcpy(replacement,aries->output,aries->outputLength);
        NetFree(aries->output);
        aries->output=replacement;
        aries->outputCapacity=capacity;
    }
    return aries->outputCapacity-aries->outputLength;
}

void CreateAriesConnectionNotice(ProtoAriesRefT* aries,unsigned int code)
{
    if(aries->input) NetFree(aries->input);
    aries->inputLength=aries->inputReceived=sizeof(AriesMessageHeader);
    aries->input=static_cast<unsigned char*>(NetAlloc(sizeof(AriesMessageHeader)+1));
    AriesMessageHeader header;
    WriteAriesInteger(header.kind,NETWORK_ARIES_CONNECTION_NOTICE);
    WriteAriesInteger(header.code,code);
    WriteAriesInteger(header.length,sizeof(header));
    std::memcpy(aries->input,&header,sizeof(header));
}

void CloseAriesStream(ProtoAriesRefT* aries)
{
    NetworkSecureStreams::Destroy(aries->stream);
    aries->stream=0;
}
}

extern "C" __declspec(noinline) unsigned int ProtoAriesTick(ProtoAriesRefT* protoAriesRefT) { return GetTickCount(); }

extern "C" __declspec(noinline) ProtoAriesRefT* ProtoAriesCreate(int bufferSize)
{
    void* memory=NetAlloc(sizeof(ProtoAriesRefT));
    if(memory) std::memset(memory,0,sizeof(ProtoAriesRefT));
    return memory?::new(memory) ProtoAriesRefT:0;
}

extern "C" __declspec(noinline) void ProtoAriesDestroy(ProtoAriesRefT* aries)
{
    if(aries->stream) NetworkSecureStreams::Destroy(aries->stream);
    if(aries->input) NetFree(aries->input);
    if(aries->output) NetFree(aries->output);
    aries->~ProtoAriesRefT();
    NetFree(aries);
}

extern "C" __declspec(noinline) int ProtoAriesUnconnect(ProtoAriesRefT* aries)
{
    if(aries->stream) CloseAriesStream(aries);
    if(aries->output) { NetFree(aries->output); aries->output=0; }
    aries->state=4;
    return 0;
}

extern "C" void ProtoAriesSecure(ProtoAriesRefT* aries,int secure)
{
    aries->secure=secure==1;
}

extern "C" __declspec(noinline) void ProtoAriesSetKey(ProtoAriesRefT* aries,const void* key,int length)
{
    if(key && length==sizeof(AriesSessionKey)) {
        aries->keyValid=1;
        std::memcpy(&aries->sessionKey,key,sizeof(aries->sessionKey));
    } else {
        aries->keyValid=0;
        InitializeAriesCipher(aries->cipher,0);
    }
}

extern "C" __declspec(noinline) int ProtoAriesStatus(ProtoAriesRefT* aries,int kind)
{
    switch(kind) {
    case NET_TAG_PORT:return ntohs(aries->remote.sin_port);
    case NET_TAG_ADDRESS:return ntohl(aries->remote.sin_addr.s_addr);
    case NET_TAG_LOCAL_ADDRESS:return aries->localAddress;
    case NET_TAG_LOCAL_PORT:return aries->localPort;
    case NET_TAG_OUTPUT_BUFFER:return aries->outputLength-aries->outputSent;
    case NET_TAG_INPUT_BUFFER:return aries->input?aries->inputLength-aries->inputReceived:0;
    case NET_TAG_STATUS:return aries->state;
    case NET_TAG_SECURE:return aries->secure;
    case NET_TAG_ENCRYPTION:return aries->cipher.enabled;
    default:return 0;
    }
}

extern "C" void ProtoAriesUpdate(ProtoAriesRefT* aries)
{
    if(aries->state==3 && !aries->stream) {
        CreateAriesConnectionNotice(aries,NETWORK_VALUE_CONNECTION_NOTICE);
        aries->state=4;
    }
    if(aries->state==4 && aries->output) { aries->state=2; aries->retryTick=0; }
    if(aries->state==1) {
        sockaddr_in remote;
        int remoteLength=sizeof(remote);
        NetworkSecureStreams::Stream* accepted=NetworkSecureStreams::Accept(aries->stream,0,reinterpret_cast<sockaddr*>(&remote),&remoteLength);
        if(!accepted) return;
        NetworkSecureStreams::Destroy(aries->stream);
        aries->stream=accepted;
        aries->state=3;
        aries->outputSent=0;
        CreateAriesConnectionNotice(aries,NETWORK_ARIES_CONNECTED);
    }
    if(aries->state==2) {
        if(GetTickCount()>aries->retryTick) {
            if(aries->stream) NetworkSecureStreams::Destroy(aries->stream);
            aries->stream=NetworkSecureStreams::Create();
            if(!aries->stream) return;
            if(NetworkSecureStreams::Connect(aries->stream,aries->secure!=0,aries->host,
                ntohl(aries->remote.sin_addr.s_addr),ntohs(aries->remote.sin_port))<0) return;
            aries->retryTick=GetTickCount()+30000;
            InitializeAriesCipher(aries->cipher,0);
        }
        if(!aries->stream) return;
        NetworkSecureStreams::Update(aries->stream);
        if(NetworkSecureStreams::Status(aries->stream,NET_TAG_STATUS,0,0)<=0) return;
        if(!aries->remote.sin_addr.s_addr)
            NetworkSecureStreams::Status(aries->stream,NET_TAG_PEER,&aries->remote,sizeof(aries->remote));
        sockaddr_in bound;
        if(NetworkSecureStreams::Status(aries->stream,NET_TAG_BIND,&bound,sizeof(bound))==0) {
            aries->localAddress=ntohl(bound.sin_addr.s_addr);
            aries->localPort=ntohs(bound.sin_port);
        }
        aries->state=3;
        aries->outputSent=0;
        CreateAriesConnectionNotice(aries,NETWORK_ARIES_CONNECTED);
    }
    if(!aries->stream) return;
    NetworkSecureStreams::Update(aries->stream);
    if(aries->output && aries->outputSent!=aries->outputLength) {
        const int sent=NetworkSecureStreams::Send(aries->stream,aries->output+aries->outputSent,aries->outputLength-aries->outputSent);
        if(sent<0) { CloseAriesStream(aries); return; }
        if(sent>0) aries->outputSent+=sent;
        if(aries->outputSent==aries->outputLength) { NetFree(aries->output); aries->output=0; }
    }
    if(!aries->input) {
        if(aries->inputLength==aries->inputReceived) { aries->inputLength=sizeof(AriesMessageHeader); aries->inputReceived=0; }
        unsigned char* header=reinterpret_cast<unsigned char*>(&aries->inputHeader);
        const int received=NetworkSecureStreams::Receive(aries->stream,header+aries->inputReceived,aries->inputLength-aries->inputReceived);
        if(received<0) { CloseAriesStream(aries); return; }
        if(received>0) aries->inputReceived+=received;
        if(aries->inputReceived==aries->inputLength) {
            DecryptAriesPacket(aries->cipher,&aries->inputHeader,sizeof(aries->inputHeader));
            const unsigned int length=ReadAriesInteger(aries->inputHeader.length);
            aries->inputLength=static_cast<int>(length);
            if(length<sizeof(AriesMessageHeader) || length>32768) { CloseAriesStream(aries); return; }
            aries->input=static_cast<unsigned char*>(NetAlloc(length+1));
            if(!aries->input) { CloseAriesStream(aries); return; }
            std::memcpy(aries->input,&aries->inputHeader,aries->inputReceived);
            if(aries->inputReceived==aries->inputLength && aries->output && aries->outputSent==aries->outputLength) {
                NetFree(aries->output);
                aries->output=0;
            }
        }
    }
    if(!aries->input || aries->inputReceived>=aries->inputLength) return;
    const int received=NetworkSecureStreams::Receive(aries->stream,aries->input+aries->inputReceived,aries->inputLength-aries->inputReceived);
    if(received<0) { CloseAriesStream(aries); return; }
    if(received>0) aries->inputReceived+=received;
    if(aries->inputReceived==aries->inputLength) {
        DecryptAriesPacket(aries->cipher,aries->input+sizeof(AriesMessageHeader),aries->inputLength-sizeof(AriesMessageHeader));
        if(!ValidateAriesPacket(aries->cipher,aries->input,aries->inputLength)) { CloseAriesStream(aries); return; }
        if(aries->cipher.enabled && aries->cipher.decrypted && aries->inputLength>=8) aries->inputLength-=8;
        aries->inputReceived=aries->inputLength;
    }
    if(aries->inputReceived==aries->inputLength && aries->output && aries->outputSent==aries->outputLength) {
        NetFree(aries->output);
        aries->output=0;
    }
}

extern "C" __declspec(noinline) int ProtoAriesSend(ProtoAriesRefT* aries,int kind,int code,const void* data,int length)
{
    ProtoAriesUpdate(aries);
    if(length<0) length=static_cast<int>(std::strlen(static_cast<const char*>(data)))+1;
    const int total=length+sizeof(AriesMessageHeader)+(aries->cipher.enabled?8:0);
    if(ReserveAriesOutput(aries,total,32768)<total) return -1;
    unsigned char* packet=aries->output+aries->outputLength;
    if(length>0) std::memcpy(packet+sizeof(AriesMessageHeader),data,length);
    aries->outputLength+=total;
    AriesMessageHeader header;
    WriteAriesInteger(header.kind,kind);
    WriteAriesInteger(header.code,code);
    WriteAriesInteger(header.length,total);
    std::memcpy(packet,&header,sizeof(header));
    SignAriesPacket(aries->cipher,packet,total);
    if(aries->cipher.enabled) ApplyAriesArc4(aries->cipher.outgoing,packet,total);
    if(kind==NET_TAG_TICKET) aries->keyValid=0;
    ProtoAriesUpdate(aries);
    return 0;
}

extern "C" __declspec(noinline) int ProtoAriesConnect(ProtoAriesRefT* aries,const char* host,unsigned int address,int port)
{
    if(aries->stream) return -1;
    if(aries->input) { NetFree(aries->input); aries->input=0; }
    aries->remote=sockaddr_in();
    aries->remote.sin_family=AF_INET;
    aries->remote.sin_addr.s_addr=htonl(address);
    aries->remote.sin_port=htons(static_cast<unsigned short>(port));
    if(host) CopyLobbyText(aries->host,sizeof(aries->host),host);
    else std::memset(aries->host,0,sizeof(aries->host));
    aries->state=2;
    aries->retryTick=0;
    aries->secure=0;
    if(aries->keyValid) {
        unsigned char secret[32],ticket[52];
        std::memcpy(secret,aries->sessionKey.secret,sizeof(secret));
        std::memcpy(ticket,aries->sessionKey.ticket,sizeof(ticket));
        ProtoAriesSend(aries,NET_TAG_TICKET_REQUEST,0,ticket,sizeof(ticket));
        InitializeAriesCipher(aries->cipher,secret);
    }
    return 0;
}

extern "C" __declspec(noinline) int ProtoAriesPeek(ProtoAriesRefT* aries,int* kind,int* code,const char** data)
{
    if(!aries->input || aries->inputReceived!=aries->inputLength) {
        if(!kind && !code && !data) return -1;
        ProtoAriesUpdate(aries);
        if(!aries->input || aries->inputReceived!=aries->inputLength) return -1;
    }
    const int length=aries->inputLength-sizeof(AriesMessageHeader);
    const char* text="";
    if(length>=1) {
        aries->input[aries->inputLength]=0;
        text=reinterpret_cast<const char*>(aries->input+sizeof(AriesMessageHeader));
    }
    AriesMessageHeader header;
    std::memcpy(&header,aries->input,sizeof(header));
    if(kind) *kind=static_cast<int>(ReadAriesInteger(header.kind));
    if(code) *code=static_cast<int>(ReadAriesInteger(header.code));
    if(data) *data=text;
    return length;
}

extern "C" __declspec(noinline) int ProtoAriesRecv(ProtoAriesRefT* aries,int* kind,int* code,void* data,int capacity)
{
    const int length=ProtoAriesPeek(aries,kind,code,0);
    if(length<0) return length;
    if(data && capacity>0) std::memcpy(data,aries->input+sizeof(AriesMessageHeader),capacity<length?capacity:length);
    NetFree(aries->input);
    aries->input=0;
    return length;
}

struct BuddyApiMsgT
{
    int iType,iKind,iCode;
    unsigned int uTimeStamp,uUserFlags;
    const char* pData;
};
struct BuddyRosterT
{
    char strUser[33],strProd[20],strPres[80],strTitle[41],strPresExtra[64];
    unsigned int uPresExFlags;
    char strLang[3];
    signed char iShow;
    unsigned int uFlags;
    int iPend;
    void* pUserRef;
    unsigned int uBudUserVal;
    char strSEID[17];
};

struct BuddyApiRefT;
typedef void (*HLBOperationCallback)(HLBApiRefT*,int,int,void*);
typedef void (*HLBBuddyCallback)(HLBApiRefT*,HLBBudT*,int,void*);

struct HLBBudT
{
    BuddyRosterT* roster;
    unsigned short newMessage,inGroup;
    unsigned short buddyFlags,temporaryFlags;
    unsigned short GetTemporaryFlags() const { return temporaryFlags; }
    void SetTemporaryFlags(unsigned short flags) { temporaryFlags=flags; }
    DispListRef* volatile messages;
    HLBApiRefT* owner;
};

struct HLBRecentBuddy
{
    char name[33];
    unsigned int flags;
};
struct HLBApiRefT
{
    void* (*allocate)(int);
    void (*release)(void*);
    BuddyApiRefT* buddyApi;
    int mode,lastOperation,presence;
    void* messageContext;
    void (*messageCallback)(HLBApiRefT*,BuddyApiMsgT*,void*);
    void* rosterContext;
    HLBOperationCallback rosterCallback;
    void* operationContext;
    HLBOperationCallback operationCallback;
    void* connectContext;
    HLBOperationCallback connectCallback;
    int connectionState,rosterChanged;
    int (*sort)(void*,int,void*,void*);
    void (*debug)(void*,const char*);
    struct Messages
    {
        int messageCount;
        unsigned int clock,nextBuddySerial;
        HLBBuddyCallback inviteCallback;
        void* inviteContext;
        HLBBuddyCallback presenceCallback;
        void* presenceContext;
        unsigned int inviteExpiry;
        char inviteName[32];
        unsigned int gameInviteTimeout;
        int maxBuddies,maxTemporaryBuddies,maxIgnoredBuddies,maxMessages,maxMessagesPerBuddy;
    };
    enum { MessagesOffset = 0x4C };
    __forceinline Messages& Mail()
    {
        return *reinterpret_cast<Messages*>(reinterpret_cast<unsigned char*>(this)+MessagesOffset);
    }
    __forceinline const Messages& Mail() const
    {
        return *reinterpret_cast<const Messages*>(reinterpret_cast<const unsigned char*>(this)+MessagesOffset);
    }
    struct Settings
    {
        int maxMessageLength;
        int connectTimeout,operationTimeout,inviteExpirySeconds,manualPresence,groupSendPending;
        const Utf8TransTblT* presenceTranslation;
        int deferredOperation,deferredCode;
        DispListRef* recentBuddies;
    };
    enum { SettingsOffset = 0xA8 };
    __forceinline Settings& Options()
    {
        return *reinterpret_cast<Settings*>(reinterpret_cast<unsigned char*>(this)+SettingsOffset);
    }
    __forceinline const Settings& Options() const
    {
        return *reinterpret_cast<const Settings*>(reinterpret_cast<const unsigned char*>(this)+SettingsOffset);
    }

};

extern "C" DispListRef* BuddyApiRosterList(BuddyApiRefT* api);
extern "C" BuddyRosterT* BuddyApiFind(BuddyApiRefT* api,const char* name);
extern "C" BuddyApiUserT* BuddyApiUserFound(BuddyApiRefT* api,int index);
extern "C" __declspec(noinline) void BuddyApiRefreshTitle(BuddyApiRefT* buddyApi,BuddyRosterT* buddyRosterT);
extern "C" __declspec(noinline) void BuddyApiFlush(BuddyApiRefT* api);
extern "C" int BuddyApiFindUsers(BuddyApiRefT* api,const char* name,BuddyResponseCallback callback,void* context,int timeout);
extern "C" int BuddyApiRespondBuddy(BuddyApiRefT* api,BuddyRosterT* record,int action,BuddyResponseCallback callback,void* context,int timeout);
extern "C" int BuddyApiRespondGame(BuddyApiRefT* api,BuddyRosterT* record,int action,BuddyResponseCallback callback,void* context,int timeout,unsigned int session);
extern "C" __declspec(noinline) void BuddyApiPresSame(BuddyApiRefT* api,const char* text);
extern "C" __declspec(noinline) void BuddyApiPresExFlags(BuddyApiRefT* api,int flags);
extern "C" __declspec(noinline) int BuddyApiPresSend(BuddyApiRefT* api,const char* resource,int show,int delay,int suppressReload);
extern "C" void BuddyApiPresInit(BuddyApiRefT* api);
extern "C" void BuddyApiPresNoText(BuddyApiRefT* api);
extern "C" __declspec(noinline) void BuddyApiSuspendXDK(BuddyApiRefT* buddyApi);
extern "C" __declspec(noinline) void BuddyApiResumeXDK(BuddyApiRefT* buddyApi);
extern "C" __declspec(noinline) int BuddyApiDisconnect(BuddyApiRefT* api);
extern "C" void BuddyApiDestroy(BuddyApiRefT* api);
extern "C" unsigned int BuddyApiUpdate(BuddyApiRefT* api);
extern "C" void BuddyApiRoster(BuddyApiRefT* api,BuddyResponseCallback callback,void* context);
extern "C" void HLBMsgListDelete(HLBBudT* buddy,int index);
extern "C" void HLBMsgListDeleteAll(HLBBudT* buddy,int readOnly);

namespace {
__forceinline HLBBudT* LookupBuddy(HLBApiRefT* api,const char* name)
{
    HLBBudT* buddy=0;
    if(BuddyApiRosterList(api->buddyApi)) {
        BuddyRosterT* record=BuddyApiFind(api->buddyApi,name);
        if(record && record->pUserRef) buddy=static_cast<HLBBudT*>(record->pUserRef);
    }
    return buddy;
}

__forceinline HLBBudT* LookupBuddy(HLBApiRefT* api,int index)
{
    HLBBudT* buddy=0;
    if(BuddyApiRosterList(api->buddyApi)) {
        BuddyRosterT* record=static_cast<BuddyRosterT*>(DispListIndex(BuddyApiRosterList(api->buddyApi),index));
        if(record && record->pUserRef) buddy=static_cast<HLBBudT*>(record->pUserRef);
    }
    return buddy;
}

void _signalBuddyListChanged(HLBApiRefT* api)
{
    api->rosterChanged=1;
    if(api->rosterCallback) api->rosterCallback(api,5,0,api->rosterContext);
}

int _msgTypeToOp(int type)
{
    switch(type) {
    case NET_TAG_SEND:case NET_TAG_BROADCAST:return 7;
    case NET_TAG_ADD_USER:return 2;
    case NET_TAG_DELETE_USER:return 3;
    case 1:return 1;
    case NET_TAG_USER:return 6;
    case NET_TAG_SET_ENDPOINT:return 8;
    case NET_TAG_INVITE:case NET_TAG_GAME_INVITE:return 9;
    default:return 10;
    }
}

void _setLastOpState(HLBApiRefT* api,int result)
{
    if(!result) api->lastOperation=-1;
    else api->lastOperation=result;
}

void _HLBOpCallback(BuddyApiRefT* buddyApi,BuddyApiMsgT* message,void* context)
{
    HLBApiRefT* api=static_cast<HLBApiRefT*>(context);
    const int type=message->iType;
    const bool direct=type==NET_TAG_ADD_USER || type==NET_TAG_DELETE_USER || type==NET_TAG_SET_ENDPOINT || type==NET_TAG_GAME_INVITE || type==NET_TAG_INVITE || type==NET_TAG_USER;
    const bool send=type==NET_TAG_SEND || type==NET_TAG_BROADCAST;
    if(direct || send) {
        if(message->iCode==NET_TAG_FULL) message->iCode=-5;
        if(direct || api->Options().groupSendPending) api->lastOperation=message->iCode==-1?-999:message->iCode;
    }
    if(api && api->operationCallback) {
        api->operationCallback(api,_msgTypeToOp(type),message->iCode,api->operationContext);
        api->operationCallback=0;
    }
}

HLBBudT* _HLBDestroyBuddy(HLBBudT* buddy)
{
    HLBApiRefT* owner=buddy->owner;
    HLBMsgListDeleteAll(buddy,0);
    DispListDestroy(buddy->messages);
    buddy->messages=0;
    if(buddy->roster) buddy->roster->pUserRef=0;
    owner->release(buddy);
    return 0;
}

HLBBudT* _constructHLBud(HLBApiRefT* api,BuddyRosterT* record)
{
    if(!record) return 0;
    if(record->pUserRef) return static_cast<HLBBudT*>(record->pUserRef);
    HLBBudT* buddy=::new(api->allocate(sizeof(HLBBudT))) HLBBudT;
    std::memset(buddy,0,sizeof(*buddy));
    buddy->messages=DispListCreate(5,5,0);
    DispListChange(buddy->messages,1);
    buddy->owner=api;
    buddy->roster=record;
    record->pUserRef=buddy;
    record->uBudUserVal=++api->Mail().nextBuddySerial;
    return buddy;
}

__declspec(noinline) void _HLBRosterDestroy(HLBApiRefT* api)
{
    if(!api) return;
    for (int index=HLBListGetBuddyCount(api)-1; index>=0; --index) {
        HLBBudT* buddy=LookupBuddy(api,index);
        if (!buddy) continue;
        HLBMsgListDeleteAll(buddy,0);
        DispListDestroy(buddy->messages);
        buddy->messages=0;
        if (buddy->roster) buddy->roster->pUserRef=0;
        buddy->owner->release(buddy);
    }
    BuddyApiFlush(api->buddyApi);
    api->Mail().messageCount=0;
}

int CountHLBBuddies(HLBApiRefT* api,unsigned int flags)
{
    int count=0;
    int index=0;
    if(BuddyApiRosterList(api->buddyApi)) {
        const int limit=DispListCount(BuddyApiRosterList(api->buddyApi));
        for(;index<limit;++index) {
            HLBBudT* buddy=LookupBuddy(api,index);
            if(buddy && buddy->roster && (buddy->roster->uFlags&flags)>0u) ++count;
        }
    }
    return count;
}

BuddyRosterT* _setUpOp(HLBApiRefT* api,const char* name,HLBOperationCallback callback,void* context)
{
    api->operationCallback=callback;
    api->operationContext=context;
    HLBBudT* buddy=LookupBuddy(api,name);
    return buddy?buddy->roster:0;
}

int OldestHLBMessage(HLBBudT* buddy,int readOnly,unsigned int& timestamp)
{
    int selected=-1;
    if(!buddy || !buddy->messages) return selected;
    unsigned int oldest=~0u;
    for(int index=0,count=DispListCount(buddy->messages);index<count;++index) {
        const BuddyApiMsgT* message=static_cast<const BuddyApiMsgT*>(DispListIndex(buddy->messages,index));
        if(message && (!readOnly || (message->uUserFlags&1)) && message->uTimeStamp<oldest) {
            oldest=message->uTimeStamp;
            selected=index;
        }
    }
    if(selected>=0) timestamp=oldest;
    return selected;
}

int _HLBMsgListDeleteOldestMsgForBud(HLBBudT* buddy)
{
    unsigned int timestamp=0;
    int index=OldestHLBMessage(buddy,1,timestamp);
    if(index<0) index=OldestHLBMessage(buddy,0,timestamp);
    if(index<0) return -1;
    HLBMsgListDelete(buddy,index);
    return 0;
}

int _HLBMsgListDeleteOldestMsg(HLBApiRefT* api,int temporaryOnly,int readOnly)
{
    HLBBudT* selected=0;
    int selectedIndex=-1;
    unsigned int oldest=~0u;
    for(int index=0,count=HLBListGetBuddyCount(api);index<count;++index) {
        HLBBudT* buddy=HLBListGetBuddyByIndex(api,index);
        if(!buddy || (temporaryOnly && !HLBBudIsTemporary(buddy))) continue;
        unsigned int timestamp;
        const int message=OldestHLBMessage(buddy,readOnly,timestamp);
        if(message>=0 && timestamp<=oldest) { oldest=timestamp; selected=buddy; selectedIndex=message; }
    }
    if(!selected) return -1;
    HLBMsgListDelete(selected,selectedIndex);
    return 0;
}

int _HLBMsgListJettisonOldMsg(HLBApiRefT* api)
{
    int result=_HLBMsgListDeleteOldestMsg(api,1,1);
    if(result) result=_HLBMsgListDeleteOldestMsg(api,1,0);
    if(result) result=_HLBMsgListDeleteOldestMsg(api,0,1);
    if(result) result=_HLBMsgListDeleteOldestMsg(api,0,0);
    return result;
}
}

extern "C" int HLBApiRegisterBuddyChangeCallback(HLBApiRefT* api,HLBOperationCallback callback,void* context)
{
    if(api->rosterCallback && callback) return -5;
    api->rosterCallback=callback;
    api->rosterContext=context;
    return 0;
}

extern "C" int HLBApiRegisterConnectCallback(HLBApiRefT* api,HLBOperationCallback callback,void* context)
{
    if(!api) return -3;
    api->connectCallback=callback;
    api->connectContext=context;
    return 0;
}

extern "C" int HLBApiRegisterGameInviteCallback(HLBApiRefT* api,HLBBuddyCallback callback,void* context)
{
    if(api->Mail().inviteCallback && callback) return -5;
    api->Mail().inviteCallback=callback;
    api->Mail().inviteContext=context;
    return 0;
}

extern "C" int HLBApiRegisterNewMsgCallback(HLBApiRefT* api,void (*callback)(HLBApiRefT*,BuddyApiMsgT*,void*),void* context)
{
    if(api->messageCallback && callback) return -5;
    api->messageCallback=callback;
    api->messageContext=context;
    return 0;
}

extern "C" void HLBApiCancelOp(HLBApiRefT* api)
{
    if(api->operationCallback) {
        api->operationCallback(api,10,-108,api->operationContext);
        api->operationCallback=0;
    }
    api->lastOperation=-108;
}

extern "C" BuddyApiUserT* HLBApiUserFound(HLBApiRefT* api,int index) { return BuddyApiUserFound(api->buddyApi,index); }
extern "C" const char* HLBBudGetName(HLBBudT* buddy) { return buddy->roster->strUser; }
extern "C" int HLBBudIsBlocked(HLBBudT* buddy) { return (buddy->roster->uFlags>>9)&1; }
extern "C" int HLBBudIsWannaBeMyBuddy(HLBBudT* buddy) { return (buddy->roster->uFlags>>18)&1; }
extern "C" int HLBBudIsIWannaBeHisBuddy(HLBBudT* buddy) { return (buddy->roster->uFlags>>19)&1; }
extern "C" int HLBBudTempBuddyIs(HLBBudT* buddy,int flags) { int result=0;
    if(buddy && (buddy->GetTemporaryFlags()&flags)) result=1;
    return result; }
extern "C" int HLBBudIsRealBuddy(HLBBudT* buddy) { return buddy?((buddy->roster->uFlags>>2)&1):0; }
extern "C" int HLBBudIsInGroup(HLBBudT* buddy) { return buddy->inGroup==1; }
extern "C" int HLBBudGetState(HLBBudT* buddy) { return buddy?buddy->roster->iShow:0; }
extern "C" int HLBBudIsPassive(HLBBudT* buddy) { return buddy->roster->iShow==5; }
extern "C" int HLBBudIsAvailableForChat(HLBBudT* buddy) { return buddy->roster->iShow==1; }
extern "C" int HLBBudIsSameProduct(HLBBudT* buddy) { return !buddy || (buddy->roster->uFlags&ROSTER_FLAG_SAME_PRODUCT)?1:0; }
extern "C" int HLBBudIsJoinable(HLBBudT* buddy) { return (buddy->roster->uFlags>>12)&1; }
extern "C" int HLBBudIsNoReplyBud(HLBBudT* buddy) { return (buddy->roster->uFlags>>25)&1; }
extern "C" int HLBBudGetVOIPState(HLBBudT* buddy) { return buddy->roster->uPresExFlags; }
extern "C" int HLBBudCanVoiceChat(HLBBudT* buddy) { return buddy->roster->uPresExFlags==1 && (buddy->roster->uFlags&ROSTER_FLAG_SAME_PRODUCT)?1:0; }
extern "C" void HLBBudGetPresence(HLBBudT* buddy,char* destination)
{
    if (buddy && buddy->owner && buddy->owner->Options().presenceTranslation)
        Utf8TranslateTo8Bit(destination,100,buddy->roster->strPres,'*',buddy->owner->Options().presenceTranslation);
    else
        std::strncpy(destination,buddy->roster->strPres,100);
}

extern "C" int HLBBudGetPresenceExtra(HLBBudT* buddy,char* destination,int capacity)
{
    return CopyLobbyText(destination,capacity,buddy->roster->strPresExtra);
}

extern "C" char* HLBBudGetTitle(HLBBudT* buddy)
{
    BuddyApiRefreshTitle(buddy->owner->buddyApi,buddy->roster);
    return buddy->roster->strTitle;
}

extern "C" int HLBBudIsTemporary(HLBBudT* buddy)
{
    int temporary=1;
    const unsigned int flags=buddy->roster->uFlags;
    const int invited=((flags&ROSTER_FLAG_FRIEND_REQUEST_RECEIVED_UINT)||(flags&ROSTER_FLAG_FRIEND_REQUEST_SENT_UINT))?1:0;
    const int real=HLBBudIsRealBuddy(buddy);
    const int listed=(real || HLBBudIsBlocked(buddy))?1:0;
    if(listed|invited) temporary=0;
    return temporary;
}

extern "C" unsigned int HLBBudGetGameInviteFlags(HLBBudT* buddy)
{
    const unsigned int flags=buddy->roster->uFlags&ROSTER_FLAG_PENDING_GAME_FLAGS;
    if((flags&BUDDY_NOTICE_TIMED_OUT_UINT)>0u) buddy->roster->uFlags&=~ROSTER_FLAG_PENDING_GAME_FLAGS;
    return flags;
}

extern "C" __declspec(noinline) HLBBudT* HLBListGetBuddyByName(HLBApiRefT* api,const char* name)
{
    return LookupBuddy(api,name);
}

extern "C" __declspec(noinline) HLBBudT* HLBListGetBuddyByIndex(HLBApiRefT* api,int index)
{
    return LookupBuddy(api,index);
}

extern "C" int HLBListGetBuddyCount(HLBApiRefT* api) { return CountHLBBuddies(api,~0u); }
extern "C" int HLBMsgListGetTotalCount(HLBBudT* buddy) { DispListRef* messages=buddy->messages; return DispListCount(messages); }

extern "C" BuddyApiMsgT* HLBMsgListGetFirstUnreadMsg(HLBBudT* buddy,int start,int markRead)
{
    for(int index=start,count=DispListCount(buddy->messages);index<count;++index) {
        DispListRef* messages=buddy->messages;
        BuddyApiMsgT* message=static_cast<BuddyApiMsgT*>(DispListIndex(messages,index));
        if(message && !(message->uUserFlags&1)) {
            if(markRead) message->uUserFlags|=1;
            return message;
        }
    }
    return 0;
}

extern "C" int HLBMsgListGetUnreadCount(HLBBudT* buddy)
{
    int unread=0;
    for(int index=0,count=DispListCount(buddy->messages);index<count;++index) {
        DispListRef* messages=buddy->messages;
        const BuddyApiMsgT* message=static_cast<const BuddyApiMsgT*>(DispListIndex(messages,index));
        if(message && !(message->uUserFlags&1)) ++unread;
    }
    return unread;
}

extern "C" void HLBMsgListDelete(HLBBudT* buddy,int index)
{
    if(DispListIndex(buddy->messages,index) && buddy->owner) --buddy->owner->Mail().messageCount;
    if(index<0) return;
    BuddyApiMsgT* message=static_cast<BuddyApiMsgT*>(DispListDelByIndex(buddy->messages,index));
    if(message) {
        buddy->owner->release(const_cast<char*>(message->pData));
        buddy->owner->release(message);
    }
}

extern "C" void HLBMsgListDeleteAll(HLBBudT* buddy,int readOnly)
{
    if(!buddy) return;
    DispListRef* messages=buddy->messages;
    if(!messages) return;
    for(int index=DispListCount(messages)-1;index>=0;--index) {
        messages=buddy->messages;
        BuddyApiMsgT* message=static_cast<BuddyApiMsgT*>(DispListIndex(messages,index));
        if(message && (!readOnly || (message->uUserFlags&1))) {
            messages=buddy->messages;
            HLBApiRefT* owner=buddy->owner;
            if(index>=0 && (message=static_cast<BuddyApiMsgT*>(DispListDelByIndex(messages,index)))!=0) {
                owner->release(const_cast<char*>(message->pData));
                owner->release(message);
            }
            --buddy->owner->Mail().messageCount;
        }
    }
}

extern "C" int HLBListAddToGroup(HLBApiRefT* api,const char* name)
{
    int result=-8;
    if(HLBBudT* buddy=LookupBuddy(api,name)) {
        buddy->inGroup=1;
        result=0;
    }
    return result;
}

extern "C" int HLBListRemoveFromGroup(HLBApiRefT* api,const char* name)
{
    int result=-8;
    if(HLBBudT* buddy=LookupBuddy(api,name)) {
        buddy->inGroup=0;
        result=0;
    }
    return result;
}

extern "C" int HLBListClearGroup(HLBApiRefT* api)
{
    for(int index=0,count=HLBListGetBuddyCount(api);index<count;++index)
        if(HLBBudT* buddy=LookupBuddy(api,index)) buddy->inGroup=0;
    return 0;
}

extern "C" int HLBListUnFlagTempBuddy(HLBApiRefT* api,const char* name,int flags)
{
    if(api->mode==5) return -110;
    if(HLBBudT* buddy=LookupBuddy(api,name)) {
        const unsigned short previous=buddy->GetTemporaryFlags();
        buddy->SetTemporaryFlags(static_cast<unsigned short>(previous&~flags));
        if(previous&flags) _signalBuddyListChanged(api);
    }
    return 0;
}

extern "C" int HLBListSort(HLBApiRefT* api)
{
    if(BuddyApiRosterList(api->buddyApi)) {
        DispListRef* list=BuddyApiRosterList(api->buddyApi);
        DispListSort(list,api,0,api->sort);
        DispListChange(BuddyApiRosterList(api->buddyApi),1);
        DispListOrder(BuddyApiRosterList(api->buddyApi));
    }
    return 0;
}

extern "C" int HLBApiFindUsers(HLBApiRefT* api,const char* name,HLBOperationCallback callback,void* context)
{
    _setUpOp(api,name,callback,context);
    const int result=BuddyApiFindUsers(api->buddyApi,name,_HLBOpCallback,api,api->Options().operationTimeout);
    _setLastOpState(api,result);
    return result;
}

extern "C" int HLBApiPresenceSend(HLBApiRefT* api,HLBStatE presence,int extra,const char* text,int flags)
{
    if(!api) return -4;
    if(api->connectionState!=2) return -4;
    BuddyApiPresSame(api->buddyApi,text);
    if(extra!=-1) BuddyApiPresExFlags(api->buddyApi,extra);
    api->presence=presence;
    if(!api->Options().manualPresence) BuddyApiPresSend(api->buddyApi,0,presence,flags,0);
    return 0;
}

extern "C" int BuddyApiAdd(BuddyApiRefT* api,const BuddyRosterT* source,BuddyResponseCallback callback,void* context,int timeout);
extern "C" int BuddyApiDel(BuddyApiRefT* api,const BuddyRosterT* record,BuddyResponseCallback callback,void* context,int timeout);
extern "C" int BuddyApiBuddyInvite(BuddyApiRefT* api,BuddyRosterT* record,BuddyResponseCallback callback,void* context,int timeout);

namespace {
__declspec(noinline) void _preConnTempBudListDestroy(HLBApiRefT* api)
{
    if(!api || !api->Options().recentBuddies) return;
    for(int index=DispListCount(api->Options().recentBuddies)-1;index>=0;--index)
        if(void* buddy=DispListDelByIndex(api->Options().recentBuddies,index)) api->release(buddy);
    DispListDestroy(api->Options().recentBuddies);
    api->Options().recentBuddies=0;
}

void _preConnTempBudAdd(HLBApiRefT* api,const char* name,unsigned int flags)
{
    if(!api) return;
    if(!api->Options().recentBuddies) {
        api->Options().recentBuddies=DispListCreate(5,5,0);
        DispListChange(api->Options().recentBuddies,1);
    }
    HLBRecentBuddy* buddy=0;
    for(int index=0,count=DispListCount(api->Options().recentBuddies);index<count;++index) {
        HLBRecentBuddy* current=static_cast<HLBRecentBuddy*>(DispListIndex(api->Options().recentBuddies,index));
        if(!std::strcmp(current->name,name)) {
            buddy=static_cast<HLBRecentBuddy*>(DispListDelByIndex(api->Options().recentBuddies,index));
            break;
        }
    }
    if(!buddy) {
        buddy=::new(api->allocate(sizeof(HLBRecentBuddy))) HLBRecentBuddy;
        std::memset(buddy,0,sizeof(*buddy));
        std::strncpy(buddy->name,name,sizeof(buddy->name));
    }
    buddy->flags|=flags;
    if(api->Options().recentBuddies) DispListAdd(api->Options().recentBuddies,buddy);
    while(DispListCount(api->Options().recentBuddies)>=10) api->release(DispListDelByIndex(api->Options().recentBuddies,0));
}

bool _canAddBuddy(HLBApiRefT* api,unsigned int flags);

HLBBudT* _addChangeLLBud(HLBApiRefT* api,const BuddyRosterT& before,BuddyRosterT after)
{
    BuddyRosterT* current=BuddyApiFind(api->buddyApi,after.strUser);
    if(current) {
        if(before.uFlags==after.uFlags) return _constructHLBud(api,current);
        if((before.uFlags&ROSTER_FLAG_TEMPORARY) && (after.uFlags&ROSTER_FLAG_FRIEND_OR_IGNORED)) after.uFlags&=~ROSTER_FLAG_TEMPORARY_UINT;
    }
    const int result=BuddyApiAdd(api->buddyApi,&after,_HLBOpCallback,api,api->Options().operationTimeout);
    _setLastOpState(api,result);
    if(result) return 0;
    if(current) return 0;
    return _constructHLBud(api,BuddyApiFind(api->buddyApi,after.strUser));
}

}

int _HLBListRemoveBuddy(HLBApiRefT* api,const char* name,unsigned int flags,HLBOperationCallback callback,void* context)
{
    if(api->mode==5) return -110;
    if(api->connectionState!=2) return -4;
    HLBBudT* buddy=LookupBuddy(api,name);
    if(!buddy || !(buddy->roster->uFlags&flags)) return 0;
    if(api->lastOperation==-1) return -1;
    if(callback) { api->operationCallback=callback; api->operationContext=context; }
    BuddyRosterT record={};
    std::strncpy(record.strUser,name,sizeof(record.strUser));
    record.uFlags=flags;
    if(flags==ROSTER_FLAG_TEMPORARY) record.uFlags|=ROSTER_FLAG_TRACK_PRESENCE;
    const int result=BuddyApiDel(api->buddyApi,&record,_HLBOpCallback,api,api->Options().operationTimeout);
    _setLastOpState(api,result);
    if(!result) {
        if(flags==ROSTER_FLAG_TEMPORARY) {
            BuddyApiMsgT message={};
            message.iType=NET_TAG_DELETE_USER;
            _HLBOpCallback(api->buddyApi,&message,api);
        }
        _signalBuddyListChanged(api);
    }
    return result;
}

namespace {
int _evictOldestTemporaryBuddy(HLBApiRefT* api)
{
    HLBBudT* selected=0;
    unsigned int serial=~0u;
    for(int index=0,count=HLBListGetBuddyCount(api);index<count;++index) {
        HLBBudT* buddy=HLBListGetBuddyByIndex(api,index);
        if(buddy && HLBBudIsTemporary(buddy) && !(buddy->GetTemporaryFlags()&BUDDY_NOTICE_TEMPORARY) && buddy->roster->uBudUserVal<=serial) {
            selected=buddy;
            serial=buddy->roster->uBudUserVal;
        }
    }
    if(!selected) return -5;
    _HLBListRemoveBuddy(api,selected->roster->strUser,ROSTER_FLAG_TEMPORARY,0,0);
    return 0;
}

bool _canAddBuddy(HLBApiRefT* api,unsigned int flags)
{
    if(flags==ROSTER_FLAG_TEMPORARY) {
        int count=0;
        if(!BuddyApiRosterList(api->buddyApi)) return true;
        const int limit=DispListCount(BuddyApiRosterList(api->buddyApi));
        for(int index=0;index<limit;++index) {
            HLBBudT* buddy=HLBListGetBuddyByIndex(api,index);
            if(buddy && buddy->roster && (buddy->roster->uFlags&ROSTER_FLAG_TEMPORARY) && !(buddy->roster->uFlags&ROSTER_FLAG_FRIEND_OR_BLOCKED) && !(buddy->GetTemporaryFlags()&BUDDY_NOTICE_TEMPORARY)) ++count;
            if(count>=api->Mail().maxTemporaryBuddies) return _evictOldestTemporaryBuddy(api)==0;
        }
    } else if(flags==ROSTER_FLAG_IGNORED) return CountHLBBuddies(api,ROSTER_FLAG_IGNORED)<api->Mail().maxIgnoredBuddies;
    else if(flags==4) return CountHLBBuddies(api,ROSTER_FLAG_FRIEND_LIST)<api->Mail().maxBuddies;
    return true;
}

__declspec(noinline) int _HLBListAddChangeBuddy(HLBApiRefT* api,const char* name,unsigned int flags,int temporaryFlags,HLBOperationCallback callback,void* context)
{
    if(api->mode==5) return -110;
    if(api->connectionState!=2) {
        if(flags!=ROSTER_FLAG_TEMPORARY) return -4;
        _preConnTempBudAdd(api,name,temporaryFlags);
    }
    HLBBudT* buddy=LookupBuddy(api,name);
    if(buddy) {
        if(flags==ROSTER_FLAG_TEMPORARY) {
            const unsigned int previous=buddy->GetTemporaryFlags();
            buddy->SetTemporaryFlags(static_cast<unsigned short>(previous|temporaryFlags));
            if(!(buddy->roster->uFlags&flags)) {
                BuddyRosterT record=*buddy->roster;
                record.uFlags=ROSTER_FLAG_TEMPORARY_WITH_PRESENCE;
                BuddyApiAdd(api->buddyApi,&record,0,0,api->Options().operationTimeout);
                _signalBuddyListChanged(api);
                return 0;
            }
            if(!(previous&temporaryFlags)) _signalBuddyListChanged(api);
            return 0;
        }
        if(buddy->roster->uFlags&flags) return 0;
    }
    if((flags==ROSTER_FLAG_IGNORED || (!buddy && temporaryFlags!=BUDDY_NOTICE_TEMPORARY)) && !_canAddBuddy(api,flags)) return -5;
    if(api->lastOperation==-1) {
        if(flags!=ROSTER_FLAG_TEMPORARY || callback) return -1;
    } else if(callback) {
        api->operationCallback=callback;
        api->operationContext=context;
    }
    BuddyRosterT before={};
    if(buddy) before=*buddy->roster;
    BuddyRosterT after=before;
    std::strncpy(after.strUser,name,sizeof(after.strUser));
    after.uFlags=flags==ROSTER_FLAG_TEMPORARY?ROSTER_FLAG_TEMPORARY_WITH_PRESENCE:flags;
    HLBBudT* changed=_addChangeLLBud(api,before,after);
    if(changed && flags==ROSTER_FLAG_TEMPORARY) {
        changed->SetTemporaryFlags(static_cast<unsigned short>(changed->GetTemporaryFlags()|temporaryFlags));
        BuddyApiMsgT message={};
        message.iType=NET_TAG_ADD_USER;
        _HLBOpCallback(api->buddyApi,&message,api);
        _signalBuddyListChanged(api);
    }
    return 0;
}

void _preConnTempBudListLoad(HLBApiRefT* api)
{
    if(!api || !api->Options().recentBuddies) return;
    for(int index=DispListCount(api->Options().recentBuddies)-1;index>=0;--index) {
        HLBRecentBuddy* buddy=static_cast<HLBRecentBuddy*>(DispListIndex(api->Options().recentBuddies,index));
        if(!buddy) continue;
        for(unsigned int buddyFlag=1;buddyFlag<128;buddyFlag<<=1)
            if((buddy->flags&buddyFlag) && api->mode!=5) _HLBListAddChangeBuddy(api,buddy->name,ROSTER_FLAG_TEMPORARY,buddyFlag,0,0);
        DispListDelByIndex(api->Options().recentBuddies,index);
        api->release(buddy);
    }
    _preConnTempBudListDestroy(api);
}

void _HLBRosterCallback(BuddyApiRefT* sourceApi,BuddyApiMsgT* message,void* context)
{
    HLBApiRefT* api=static_cast<HLBApiRefT*>(context);
    if(DispListRef* roster=BuddyApiRosterList(api->buddyApi))
        for(int index=0,count=DispListCount(roster);index<count;++index) {
            BuddyRosterT* record=static_cast<BuddyRosterT*>(DispListIndex(roster,index));
            if(!record) continue;
            HLBBudT* buddy=record->pUserRef?static_cast<HLBBudT*>(record->pUserRef):_constructHLBud(api,record);
            if((record->uFlags&ROSTER_FLAG_INVITE_READY) && api->Mail().inviteCallback) api->Mail().inviteCallback(api,buddy,1,api->Mail().inviteContext);
        }
    _signalBuddyListChanged(api);
}

void _HLBBuddyDelMemCallback(BuddyApiRefT* buddyApi,BuddyRosterT* record,void* context)
{
    if(record && record->pUserRef) _HLBDestroyBuddy(static_cast<HLBBudT*>(record->pUserRef));
}
}

extern "C" int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags)
{
    if(api->mode==5) return -110;
    return _HLBListAddChangeBuddy(api,name,ROSTER_FLAG_TEMPORARY,flags,0,0);
}

extern "C" int HLBListInviteBuddy(HLBApiRefT* api,const char* name,HLBOperationCallback callback,void* context)
{
    if(api->mode==5) return -110;
    HLBBudT* buddy=LookupBuddy(api,name);
    if(buddy && HLBBudIsNoReplyBud(buddy)) return -2;
    if(!buddy || HLBBudIsTemporary(buddy) || HLBBudIsBlocked(buddy))
        if(CountHLBBuddies(api,ROSTER_FLAG_FRIEND_LIST)>=api->Mail().maxBuddies) return -5;
    BuddyRosterT record={};
    _setUpOp(api,name,callback,context);
    std::strncpy(record.strUser,name,sizeof(record.strUser));
    const int result=BuddyApiBuddyInvite(api->buddyApi,&record,_HLBOpCallback,api,api->Options().operationTimeout);
    _setLastOpState(api,result);
    return result;
}

extern "C" int HLBListAnswerInvite(HLBApiRefT* api,const char* name,int response,HLBOperationCallback callback,void* context)
{
    if(response==3 && CountHLBBuddies(api,ROSTER_FLAG_IGNORED)>=api->Mail().maxIgnoredBuddies) return -5;
    BuddyRosterT* buddy=_setUpOp(api,name,callback,context);
    if(!buddy) return -8;
    const int result=BuddyApiRespondBuddy(api->buddyApi,buddy,response,_HLBOpCallback,api,api->Options().operationTimeout);
    _setLastOpState(api,result);
    return result;
}

extern "C" int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response,HLBOperationCallback callback,void* context)
{
    if(response==2) { api->Mail().inviteExpiry=0; api->Mail().inviteName[0]=0; }
    BuddyRosterT* buddy=_setUpOp(api,name,callback,context);
    if(!buddy) return -8;
    const int result=BuddyApiRespondGame(api->buddyApi,buddy,response,_HLBOpCallback,api,api->Options().operationTimeout,api->Mail().gameInviteTimeout);
    _setLastOpState(api,result);
    _signalBuddyListChanged(api);
    return result;
}

extern "C" int HLBListCancelGameInvite(HLBApiRefT* api,HLBOperationCallback callback,void* context)
{
    int result=0;
    for(int index=0,count=HLBListGetBuddyCount(api);index<count;++index) {
        HLBBudT* buddy=HLBListGetBuddyByIndex(api,index);
        if(buddy && (buddy->roster->uFlags&ROSTER_FLAG_GAME_INVITE_SENT_INT)) result=HLBListAnswerGameInvite(api,buddy->roster->strUser,2,callback,context);
    }
    return result;
}

extern "C" int HLBApiResume(HLBApiRefT* api)
{
    api->lastOperation=0;
    api->presence=1;
    BuddyApiRoster(api->buddyApi,_HLBRosterCallback,api);
    if(!api->Options().manualPresence) BuddyApiPresSend(api->buddyApi,0,api->presence,0,1);
    BuddyApiResumeXDK(api->buddyApi);
    api->mode=1;
    return reinterpret_cast<std::intptr_t>(BuddyApiRosterList(api->buddyApi));
}

extern "C" int HLBApiSuspend(HLBApiRefT* api)
{
    api->presence=5;
    api->Mail().inviteExpiry=0;
    if(!api->Options().manualPresence) BuddyApiPresSend(api->buddyApi,"",5,0,0);
    BuddyApiSuspendXDK(api->buddyApi);
    _HLBRosterDestroy(api);
    _preConnTempBudListDestroy(api);
    api->mode=5;
    return 0;
}

extern "C" void HLBApiDisconnect(HLBApiRefT* api)
{
    if(!api) return;
    _HLBRosterDestroy(api);
    if(api->buddyApi) {
        BuddyApiDisconnect(api->buddyApi);
        api->connectionState=0;
        api->mode=0;
    }
}

extern "C" void HLBApiDestroy(HLBApiRefT* api)
{
    if(!api) return;
    if(api->buddyApi) _HLBRosterDestroy(api);
    if(api->buddyApi) BuddyApiDestroy(api->buddyApi);
    _preConnTempBudListDestroy(api);
    api->~HLBApiRefT();
    NetFree(api);
}

extern "C" BuddyApiRefT* BuddyApiCreate2(void* (*allocate)(int),void (*release)(void*),const char* product,const char* version);
extern "C" int BuddyApiConfig(BuddyApiRefT* api,const char* productName,unsigned int productId,const char* languages,int allowDots,int reconnect);
extern "C" void BuddyApiRecv(BuddyApiRefT* api,BuddyResponseCallback callback,void* context);
extern "C" void BuddyApiRegisterBuddyChangeCallback(BuddyApiRefT* api,void (*callback)(BuddyApiRefT*,BuddyRosterT*,int,int,void*),void* context);
extern "C" void BuddyApiRegisterBuddyDelCallback(BuddyApiRefT* api,void (*callback)(BuddyApiRefT*,BuddyRosterT*,void*),void* context);
extern "C" void BuddyApiSetDebugFunction(BuddyApiRefT* api,void* context,void (*print)(void*,const char*));
extern "C" int BuddyApiConnect(BuddyApiRefT* api,const char* server,int port,int timeout,const char* authentication,const char* resource,BuddyResponseCallback callback,void* context);
extern "C" const char* BuddyApiResource(BuddyApiRefT* api);
extern "C" int BuddyApiSend(BuddyApiRefT* api,const char* record,BuddyResponseCallback callback,void* context,int timeout);
extern "C" int BuddyApiBroadcast(BuddyApiRefT* api,const char* record,BuddyResponseCallback callback,void* context,int timeout);

namespace {
void _HLBMsgListAddMsg(HLBApiRefT* api,const char* name,BuddyApiMsgT* message,int noReply)
{
    if(api->mode!=5) _HLBListAddChangeBuddy(api,name,ROSTER_FLAG_TEMPORARY,1,0,0);
    HLBBudT* buddy=LookupBuddy(api,name);
    if(!buddy || !buddy->messages) return;
    if((HLBBudIsTemporary(buddy) || HLBBudIsWannaBeMyBuddy(buddy)) && !noReply) HLBMsgListDelete(buddy,0);
    if(DispListCount(buddy->messages)>=api->Mail().maxMessagesPerBuddy && _HLBMsgListDeleteOldestMsgForBud(buddy)<0) return;
    if(api->Mail().messageCount>=api->Mail().maxMessages && _HLBMsgListJettisonOldMsg(api)!=0) return;
    ++api->Mail().messageCount;
    BuddyApiMsgT* saved=::new(api->allocate(sizeof(BuddyApiMsgT))) BuddyApiMsgT(*message);
    const std::size_t length=std::strlen(message->pData);
    char* text=static_cast<char*>(api->allocate(static_cast<int>(length+1)));
    std::memcpy(text,message->pData,length);
    text[length]=0;
    saved->pData=text;
    if(buddy->messages) DispListAdd(buddy->messages,saved);
    buddy->newMessage=1;
    if(noReply==1) {
        buddy->roster->uFlags|=ROSTER_FLAG_MESSAGE_RECEIVED;
        _signalBuddyListChanged(api);
    }
    if(api->messageCallback) api->messageCallback(api,message,api->messageContext);
}

void _HLBMsgCallback(BuddyApiRefT* buddyApi,BuddyApiMsgT* message,void* context)
{
    char name[16];
    TagFieldGetString(TagFieldFind(message->pData,"USER"),name,sizeof(name),"Not Present");
    if(message->iType!=NET_TAG_CHAT) return;
    const int noReply=TagFieldGetNumber(TagFieldFind(message->pData,"NOREPLY"),0);
    message->iKind=NET_TAG_CHAT;
    if(std::strstr(message->pData,"Congratulations, you are a recruit for a club")) message->iKind=NET_TAG_CLUB;
    else if(noReply) message->iKind=NET_TAG_ADMIN;
    _HLBMsgListAddMsg(static_cast<HLBApiRefT*>(context),name,message,noReply);
}

void _HLBBuddyChangeCallback(BuddyApiRefT* sourceApi,BuddyRosterT* record,int kind,int action,void* context)
{
    HLBBudT* buddy=static_cast<HLBBudT*>(record->pUserRef);
    if(!buddy) return;
    HLBApiRefT* api=static_cast<HLBApiRefT*>(context);
    if(kind==NET_TAG_GET_PRESENCE) {
        if(api->Mail().presenceCallback) api->Mail().presenceCallback(api,buddy,action,api->Mail().presenceContext);
        return;
    }
    if(kind!=NET_TAG_GAME_INVITE) return;
    if(action==BUDDY_NOTICE_TIMED_OUT) record->uFlags|=BUDDY_NOTICE_TIMED_OUT;
    else if(action==8) {
        if(HLBBudIsSameProduct(buddy)) {
            action=ROSTER_FLAG_INVITE_READY;
            record->uFlags|=action;
        } else {
            if(api->Options().inviteExpirySeconds>0) api->Mail().inviteExpiry=api->Mail().clock+api->Options().inviteExpirySeconds*1000u;
            std::strncpy(api->Mail().inviteName,record->strUser,sizeof(api->Mail().inviteName));
        }
    }
    if(action==ROSTER_FLAG_INVITE_READY || action==BUDDY_NOTICE_WITHDRAWN || action==BUDDY_NOTICE_DECLINED) {
        api->Mail().inviteExpiry=0;
        if(action==BUDDY_NOTICE_DECLINED) BuddyApiRespondGame(api->buddyApi,record,2,0,0,0,api->Mail().gameInviteTimeout);
    } else if(action==BUDDY_NOTICE_RECEIVED_INT && HLBBudIsBlocked(buddy))
        BuddyApiRespondGame(api->buddyApi,record,1,0,0,0,api->Mail().gameInviteTimeout);
    if(api->Mail().inviteCallback) {
        api->Mail().inviteCallback(api,buddy,action,api->Mail().inviteContext);
        if(action==BUDDY_NOTICE_TIMED_OUT) HLBListAnswerGameInvite(api,record->strUser,2,0,0);
    }
    _signalBuddyListChanged(api);
}

void _HLBConnectCallback(BuddyApiRefT* sourceApi,BuddyApiMsgT* message,void* context)
{
    HLBApiRefT* api=static_cast<HLBApiRefT*>(context);
    if(message->iType==NET_TAG_CONNECT) {
        switch(message->iKind) {
        case 0:case 5:break;
        case 1:api->connectionState=1;break;
        case 2:case 4:api->connectionState=5;break;
        case 3:api->connectionState=7;break;
        case 6:if(api->connectionState==2) api->connectionState=0;break;
        default:api->connectionState=6;break;
        }
    } else if(message->iType==NET_TAG_AUTHENTICATE) {
        switch(message->iCode) {
        case 0:if(api->connectionState==1) api->connectionState=2;break;
        case NET_TAG_AUTHENTICATE:api->connectionState=3;break;
        case NET_TAG_USER:api->connectionState=4;break;
        case NET_TAG_NETWORK:api->connectionState=5;break;
        default:api->connectionState=6;break;
        }
    }
    if(api->connectionState==1) return;
    if(api->connectionState==2) {
        api->lastOperation=0;
        api->presence=1;
        if(api->mode!=5) {
            api->mode=1;
            BuddyApiRoster(api->buddyApi,_HLBRosterCallback,api);
            _preConnTempBudListLoad(api);
        }
    } else _HLBRosterDestroy(api);
    if(api->connectCallback) api->connectCallback(api,1,api->connectionState,api->connectContext);
}

int CompareHLBBuddyNames(const char* left,const char* right)
{
    struct Key { static int Fold(unsigned char value) { return value>='A' && value<='Z'?value+('a'-'A'):value; } };
    while(*left && Key::Fold(*left)==Key::Fold(*right)) { ++left; ++right; }
    return Key::Fold(*left)-Key::Fold(*right);
}

int _HLBRosterSort(void* sortContext,int sortFlags,void* first,void* second)
{
    BuddyRosterT* left=static_cast<BuddyRosterT*>(first);
    BuddyRosterT* right=static_cast<BuddyRosterT*>(second);
    const int leftState=left->pUserRef?HLBBudGetState(static_cast<HLBBudT*>(left->pUserRef)):0;
    const int rightState=right->pUserRef?HLBBudGetState(static_cast<HLBBudT*>(right->pUserRef)):0;
    if(leftState==rightState) return CompareHLBBuddyNames(left->strUser,right->strUser);
    if(leftState==1 || rightState==1) return leftState==1?-1:1;
    return leftState<=rightState?1:-1;
}

HLBApiRefT* _HLBApiInit(HLBApiRefT* api,const char* product,const char* version)
{
    if(!api) return 0;
    api->sort=_HLBRosterSort;
    api->buddyApi=BuddyApiCreate2(api->allocate,api->release,product,version);
    api->lastOperation=-109;
    if(!api->buddyApi) { NetFree(api); return 0; }
    api->Options().recentBuddies=DispListCreate(5,5,0);
    DispListDirty(api->Options().recentBuddies,1);
    BuddyApiRecv(api->buddyApi,_HLBMsgCallback,api);
    BuddyApiRegisterBuddyChangeCallback(api->buddyApi,_HLBBuddyChangeCallback,api);
    BuddyApiRegisterBuddyDelCallback(api->buddyApi,_HLBBuddyDelMemCallback,api);
    api->Options().connectTimeout=60;
    api->Options().operationTimeout=90;
    api->Mail().maxBuddies=100;
    api->Mail().maxTemporaryBuddies=10;
    api->Mail().maxMessages=100;
    api->Options().maxMessageLength=200;
    api->Options().inviteExpirySeconds=600;
    api->Mail().maxMessagesPerBuddy=100;
    api->Mail().maxIgnoredBuddies=50;
    BuddyApiConfig(api->buddyApi,"unknown",~0u,"en",1,1);
    BuddyApiPresInit(api->buddyApi);
    return api;
}
}

extern "C" HLBApiRefT* HLBApiCreate2(void* (*allocate)(int),void (*release)(void*),const char* product,const char* version)
{
    if(!allocate || !release) return 0;
    const int allocationBytes=212;

    void* memory=NetAlloc(allocationBytes);
    if(!memory) return 0;
    std::memset(memory,0,allocationBytes);
    HLBApiRefT* api=::new(memory) HLBApiRefT;
    ::new(static_cast<unsigned char*>(memory)+HLBApiRefT::MessagesOffset) HLBApiRefT::Messages;
    ::new(static_cast<unsigned char*>(memory)+HLBApiRefT::SettingsOffset) HLBApiRefT::Settings;
    api->allocate=allocate;
    api->release=release;
    return _HLBApiInit(api,product,version);
}

extern "C" void HLBApiSetDebugFunction(HLBApiRefT* api,void* context,void (*print)(void*,const char*))
{
    if(api && print) {
        api->debug=print;
        BuddyApiSetDebugFunction(api->buddyApi,context,print);
    }
}

extern "C" int HLBApiInitialize(HLBApiRefT* api,const char* resource,unsigned int product,const char* language)
{
    if(!api) return -8;
    return BuddyApiConfig(api->buddyApi,resource,product,language,1,1);
}

extern "C" int HLBApiConnect(HLBApiRefT* api,const char* server,int port,const char* persona,const char* authentication)
{
    if(!api || !api->buddyApi) return -3;
    _HLBRosterDestroy(api);
    api->mode=0;
    api->connectionState=1;
    api->Mail().messageCount=0;
    return BuddyApiConnect(api->buddyApi,server,port,api->Options().connectTimeout,persona,authentication,_HLBConnectCallback,api);
}

extern "C" void HLBApiUpdate(HLBApiRefT* api)
{
    if(!api) return;
    api->Mail().clock=BuddyApiUpdate(api->buddyApi);
    if(api->Mail().inviteExpiry && api->Mail().clock>api->Mail().inviteExpiry) {
        HLBBudT* buddy=HLBListGetBuddyByName(api,api->Mail().inviteName);
        api->Mail().inviteName[0]=0;
        api->Mail().inviteExpiry=0;
        if(buddy) {
            HLBBudT* invited=static_cast<HLBBudT*>(buddy->roster->pUserRef);
            if(invited) {
                invited->roster->uFlags|=BUDDY_NOTICE_TIMED_OUT;
                if(api->Mail().inviteCallback) {
                    api->Mail().inviteCallback(api,invited,BUDDY_NOTICE_TIMED_OUT,api->Mail().inviteContext);
                    HLBListAnswerGameInvite(api,invited->roster->strUser,2,0,0);
                }
                api->rosterChanged=1;
                if(api->rosterCallback) api->rosterCallback(api,5,0,api->rosterContext);
            }
            _signalBuddyListChanged(api);
        }
    }
    if(api->Options().deferredOperation) {
        api->lastOperation=0;
        if(api->operationCallback) {
            api->operationCallback(api,api->Options().deferredOperation,api->Options().deferredCode,api->operationContext);
            api->operationCallback=0;
        }
        api->Options().deferredOperation=0;
    }
}

extern "C" int HLBListSendChatMsg(HLBApiRefT* api,const char* name,const char* text,HLBOperationCallback callback,void* context)
{
    HLBBudT* buddy=LookupBuddy(api,name);
    if(buddy && HLBBudIsNoReplyBud(buddy)) return -2;
    if(api->connectionState!=2) return -4;
    char command[956],resource[100],address[200],body[201];
    command[0]=0;
    TagFieldSetString(command,sizeof(command),"TYPE","C");
    if(std::strchr(name,'/')) TagFieldSetString(command,sizeof(command),"USER",name);
    else {
        const char* fullResource=BuddyApiResource(api->buddyApi);
        CopyLobbyText(resource,sizeof(resource),fullResource+(*fullResource=='/'));
        if(char* separator=std::strchr(resource,'/')) *separator=0;
        C99Format::Print(address,sizeof(address),"%s/%s",name,resource);
        TagFieldSetString(command,sizeof(command),"USER",address);
    }
    const int length=api->Options().maxMessageLength;
    if(length>=0 && length<static_cast<int>(sizeof(body))) {
        std::strncpy(body,text,length);
        body[length]=0;
    } else CopyLobbyText(body,sizeof(body),text);
    TagFieldSetString(command,sizeof(command),"BODY",body);
    TagFieldSetNumber(command,sizeof(command),"SECS",259200);
    _setUpOp(api,name,callback,context);
    const int result=std::strchr(name,',')?
        BuddyApiBroadcast(api->buddyApi,command,_HLBOpCallback,api,api->Options().operationTimeout):
        BuddyApiSend(api->buddyApi,command,_HLBOpCallback,api,api->Options().operationTimeout);
    if(callback) api->Options().groupSendPending=1;
    if(api->Options().groupSendPending) _setLastOpState(api,result);
    return result;
}

extern "C" int HLBListSendMsgToGroup(HLBApiRefT* api,int messageType,const char* text,int clearGroup,HLBOperationCallback callback,void* context)
{
    if(!api) return -4;
    if(api->connectionState!=2) return -4;
    char resource[100],names[500];
    CopyLobbyText(resource,sizeof(resource),BuddyApiResource(api->buddyApi));
    if(char* separator=std::strchr(resource+1,'/')) *separator=0;
    char* cursor=names;
    names[0]=0;
    int capacity=500,result=-8;
    for(int index=0,count=HLBListGetBuddyCount(api);index<count;++index) {
        HLBBudT* buddy=HLBListGetBuddyByIndex(api,index);
        if(!buddy || buddy->inGroup!=1) continue;
        const char* name=buddy->roster->strUser;
        const bool qualified=std::strchr(name,'/')!=0;
        const int length=static_cast<int>(std::strlen(name)+(qualified?0:std::strlen(resource)));
        capacity-=length;
        if(capacity<=1) {
            if(cursor>names) cursor[-1]=0;
            result=HLBListSendChatMsg(api,names,text,callback,context);
            cursor=names;
            capacity=500-length;
        }
        std::memcpy(cursor,name,std::strlen(name));
        cursor+=std::strlen(name);
        if(!qualified) { std::memcpy(cursor,resource,std::strlen(resource)); cursor+=std::strlen(resource); }
        *cursor++=',';
        --capacity;
        if(clearGroup) buddy->inGroup=0;
    }
    if(cursor>names) {
        cursor[-1]=0;
        result=HLBListSendChatMsg(api,names,text,callback,context);
    }
    (void)messageType;
    return result;
}

namespace {
enum ChallengeMessage { Challenge,Decline,Block,Accept,Cancel,Busy };
const char* const  _LobbyChal_strTokens[]={"[CHAL]","[DECL]","[BLCK]","[ACPT]","[CNCL]","[BUSY]"};

int _LobbyChalClassifyMesg(const char* record)
{
    char token[16];
    TagFieldGetString(TagFieldFind(record,"MESG"),token,sizeof(token),"");
    for (int kind=0;kind<6;++kind)
        if (!std::strcmp(token,_LobbyChal_strTokens[kind])) return kind;
    return -1;
}

void _LobbyChalReset(LobbyChalRefT* challenge)
{
    challenge->state=LobbyChalRefT::Idle;
    challenge->peer[0]=0;
}

void _LobbyChalSetTimeout(LobbyChalRefT* challenge)
{
    challenge->deadline=GetTickCount()+challenge->timeout;
    if (!challenge->deadline) challenge->deadline=1;
}

void NotifyChallenge(LobbyChalRefT* challenge,int kind,int code,const char* data)
{
    LobbyApiMsgT message={0,challenge->type,kind,code,data,0};
    challenge->callback(challenge,&message,challenge->context);
}

void _LobbyChalMesgCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* response,void* context)
{
    if (response->code==0) return;
    LobbyChalRefT* challenge=static_cast<LobbyChalRefT*>(context);
    NotifyChallenge(challenge,response->kind,response->code,response->pData);
    _LobbyChalReset(challenge);
}

void _LobbyChalMesg(LobbyChalRefT* challenge,const char* player,const char* token,const char* parameters=0)
{
    char text[640],request[768];
    text[0]=0;
    TagFieldSetNumber(text,sizeof(text),"TYPE",challenge->type);
    TagFieldSetString(text,sizeof(text),"MESG",token);
    if (parameters) TagFieldSetString(text,sizeof(text),"PARM",parameters);
    request[0]=0;
    TagFieldSetFlags(request,sizeof(request),"ATTR",NETWORK_VALUE_BUDDY_MESSAGE_ATTRIBUTES);
    TagFieldSetString(request,sizeof(request),"PRIV",player);
    TagFieldSetString(request,sizeof(request),"TEXT",text);
    LobbyApiRequestCB(challenge->lobby,NET_TAG_MESSAGE,request,_LobbyChalMesgCallback,challenge);
}

void _LobbyChalChalCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* response,void* context)
{
    LobbyChalRefT* challenge=static_cast<LobbyChalRefT*>(context);
    challenge->request=-1;
    if (!response->code) {
        char mode[5];
        TagFieldGetString(TagFieldFind(response->pData,"MODE"),mode,sizeof(mode),"");
        if (!std::strcmp(mode,"chal") || !std::strcmp(mode,"play")) {
            challenge->state=LobbyChalRefT::Matched;
            return;
        }
    } else NotifyChallenge(challenge,response->kind,response->code,response->pData);
    _LobbyChalReset(challenge);
}

void _LobbyChalSendChal(LobbyChalRefT* challenge,int host)
{
    char request[256];
    CopyLobbyText(request,sizeof(request),challenge->options);
    TagFieldSetString(request,sizeof(request),"PERS",challenge->peer);
    TagFieldSetNumber(request,sizeof(request),"HOST",host);
    challenge->request=LobbyApiRequestCB(challenge->lobby,NET_TAG_CHALLENGE,request,_LobbyChalChalCallback,challenge);
    _LobbyChalSetTimeout(challenge);
}

void _LobbyChalSendCancel(LobbyChalRefT* challenge)
{
    if (challenge->state!=LobbyChalRefT::Matched && challenge->state!=LobbyChalRefT::Playing) return;
    char request[128];
    request[0]=0;
    TagFieldSetString(request,sizeof(request),"PERS","*");
    LobbyApiRequestCB(challenge->lobby,NET_TAG_CHALLENGE,request,_LobbyChalChalCallback,challenge);
}

void _LobbyChalChatCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* message,void* context)
{
    if (!(TagFieldGetFlags(TagFieldFind(message->pData,"F"),0)&LOBBY_CHAT_FLAG_CHALLENGE)) return;
    LobbyChalRefT* challenge=static_cast<LobbyChalRefT*>(context);
    char name[16],text[640],reply[640];
    TagFieldGetString(TagFieldFind(message->pData,"N"),name,sizeof(name),"");
    if (challenge->peer[0] && CompareLobbyHashKeys(name,challenge->peer)) {
        _LobbyChalMesg(challenge,name,_LobbyChal_strTokens[Busy]);
        return;
    }
    TagFieldGetString(TagFieldFind(message->pData,"T"),text,sizeof(text),"");
    const int kind=_LobbyChalClassifyMesg(text);
    if (kind<0) return;
    if (kind==Challenge && challenge->state==LobbyChalRefT::Sent) {
        _LobbyChalMesg(challenge,name,_LobbyChal_strTokens[Busy]);
        return;
    }
    if (kind==Challenge && challenge->state==LobbyChalRefT::Idle) {
        std::strncpy(challenge->peer,name,15);
        challenge->peer[15]=0;
        challenge->state=LobbyChalRefT::Received;
        challenge->type=TagFieldGetNumber(TagFieldFind(text,"TYPE"),0);
        _LobbyChalSetTimeout(challenge);
        reply[0]=0;
        TagFieldSetString(reply,sizeof(reply),"NAME",name);
        TagFieldSetRaw(reply,sizeof(reply),"PARM",TagFieldFind(text,"PARM"));
        NotifyChallenge(challenge,NET_TAG_CHALLENGE,0,reply);
        return;
    }
    if (challenge->state!=LobbyChalRefT::Idle && kind==Cancel) {
        NotifyChallenge(challenge,NET_TAG_CANCEL,0,name);
        if (challenge->request!=-1) {
            LobbyApiCancelCB(challenge->lobby,challenge->request);
            challenge->request=-1;
        }
        _LobbyChalSendCancel(challenge);
        _LobbyChalReset(challenge);
    } else if (challenge->state==LobbyChalRefT::Sent) {
        switch (kind) {
        case Accept:
            NotifyChallenge(challenge,NET_TAG_ACCEPT,0,name);
            if (challenge->type==NET_TAG_GAME) {
                _LobbyChalSendChal(challenge,1);
                return;
            }
            break;
        case Block: NotifyChallenge(challenge,NET_TAG_BLOCK,0,name); break;
        case Busy: NotifyChallenge(challenge,NET_TAG_BUSY,0,name); break;
        case Decline: NotifyChallenge(challenge,NET_TAG_DECLINE,0,name); break;
        default: return;
        }
        _LobbyChalReset(challenge);
    }
}

void _LobbyChalEvntCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* message,void* context)
{
    LobbyChalRefT* challenge=static_cast<LobbyChalRefT*>(context);
    if (message->kind==NET_TAG_PLAY && challenge->state==LobbyChalRefT::Matched) {
        NotifyChallenge(challenge,message->kind,0,message->pData);
        challenge->state=LobbyChalRefT::Playing;
    }
}

void _LobbyChalIdleCallback(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage,void* context)
{
    LobbyChalRefT* challenge=static_cast<LobbyChalRefT*>(context);
    if (challenge->state==LobbyChalRefT::Idle || challenge->state==LobbyChalRefT::Playing)
        challenge->deadline=0;
    if (!challenge->deadline || static_cast<int>(challenge->deadline-GetTickCount())>=0) return;
    NotifyChallenge(challenge,NET_TAG_TIME,0,0);
    if (challenge->state!=LobbyChalRefT::Idle) {
        challenge->deadline=0;
        _LobbyChalSendCancel(challenge);
        _LobbyChalMesg(challenge,challenge->peer,_LobbyChal_strTokens[Cancel]);
        _LobbyChalReset(challenge);
    }
}
}

extern "C" LobbyChalRefT* LobbyChalCreate(LobbyApiRefT* lobby,const char* persona,LobbyChalCallbackT callback,
                                           void* context,unsigned int timeout)
{
    void* storage=NetAlloc(sizeof(LobbyChalRefT));
    if (!storage) return 0;
    LobbyChalRefT* challenge=::new(storage) LobbyChalRefT;
    std::memset(challenge,0,sizeof(*challenge));
    challenge->lobby=lobby;
    challenge->callback=callback;
    challenge->context=context;
    challenge->timeout=timeout;
    challenge->state=LobbyChalRefT::Idle;
    char* localPersona=challenge->persona;
    std::strncpy(localPersona,persona,sizeof(challenge->persona)-1);
    localPersona[sizeof(challenge->persona)-1]=0;
    challenge->chatSlot=LobbyApiGlobalCallback(lobby,LOBBYAPI_CBTYPE_CHAT,_LobbyChalChatCallback,challenge);
    challenge->eventSlot=LobbyApiGlobalCallback(lobby,LOBBYAPI_CBTYPE_EVNT,_LobbyChalEvntCallback,challenge);
    challenge->idleSlot=LobbyApiGlobalCallback(lobby,LOBBYAPI_CBTYPE_IDLE,_LobbyChalIdleCallback,challenge);
    challenge->request=-1;
    return challenge;
}

extern "C" int LobbyChalInitiateChallenge(LobbyChalRefT* challenge,const char* name,int type,const char* parameters,const char* options)
{
    if (challenge->state!=LobbyChalRefT::Idle) return -1;
    if (std::strlen(parameters)>512) return -2;
    if (options && std::strlen(options)>128) return -3;
    challenge->state=LobbyChalRefT::Sent;
    std::memset(challenge->options,0,sizeof(challenge->options));
    if (options) std::strncpy(challenge->options,options,127);
    _LobbyChalSetTimeout(challenge);
    std::strncpy(challenge->peer,name,15);
    challenge->peer[15]=0;
    challenge->type=type;
    _LobbyChalMesg(challenge,name,_LobbyChal_strTokens[Challenge],parameters);
    return 0;
}

extern "C" void LobbyChalAcceptChallenge(LobbyChalRefT* challenge)
{
    if (challenge->state!=LobbyChalRefT::Received) return;
    if (challenge->type==NET_TAG_GAME) _LobbyChalSendChal(challenge,0);
    _LobbyChalMesg(challenge,challenge->peer,_LobbyChal_strTokens[Accept]);
    if (challenge->type!=NET_TAG_GAME) _LobbyChalReset(challenge);
}

extern "C" void LobbyChalCancelChallenge(LobbyChalRefT* challenge,int notify)
{
    if (challenge->state==LobbyChalRefT::Idle) return;
    challenge->deadline=0;
    _LobbyChalSendCancel(challenge);
    if (notify) _LobbyChalMesg(challenge,challenge->peer,_LobbyChal_strTokens[Cancel]);
    _LobbyChalReset(challenge);
}

extern "C" void LobbyChalBlockChallenge(LobbyChalRefT* challenge)
{
    if (challenge->state!=LobbyChalRefT::Received) return;
    _LobbyChalMesg(challenge,challenge->peer,_LobbyChal_strTokens[Block]);
    _LobbyChalReset(challenge);
}

extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT* challenge,int reason)
{
    if (challenge->state!=LobbyChalRefT::Received) return;
    _LobbyChalMesg(challenge,challenge->peer,reason==1?_LobbyChal_strTokens[Busy]:_LobbyChal_strTokens[Decline]);
    _LobbyChalReset(challenge);
}

namespace {
const int BuddyAllocationBytes=3968;

const char* const  _BuddyApi_Status[]={"DISC","CHAT","AWAY","XA","DND","PASS","GAME"};
const char* const  BuddyAnswers[]={"Y","N","","B","R"};

void _BuddyApiStatus(BuddyApiRefT* api,int status)
{
    if (api->status==status) return;
    api->status=status;
    if (api->Roster().connectCallback && status!=7) {

        BuddyApiMsgT message;
        message.iType=NET_TAG_CONNECT;
        message.iKind=status;
        message.iCode=0;
        message.pData=0;
        api->Roster().connectCallback(api,&message,api->Roster().connectContext);
    }
}

void SendBuddyCommand(BuddyApiRefT* api,int command,const char* data)
{
    ProtoAriesSend(api->transport,command,0,data,-1);
}

void EnsureBuddyRoster(BuddyApiRefT* api)
{
    if (!api->Roster().hash) api->Roster().hash=HasherCreate(1000,2000);
    if (!api->Roster().roster) api->Roster().roster=DispListCreate(100,100,0);
}

int _BuddyApiSetCallback(BuddyApiRefT* api,int slot,BuddyResponseCallback callback,void* context,int timeout)
{
    BuddyTransaction& transaction=api->Roster().operations[slot];
    transaction.deadline=timeout>0?ProtoAriesTick(api->transport)+1000u*timeout:0;
    const int types[]={NET_TAG_ADD_USER,NET_TAG_DELETE_USER,NET_TAG_SEND,NET_TAG_USER};

    transaction.type=slot<4 ? types[slot] :
        static_cast<int>(reinterpret_cast<std::intptr_t>(_BuddyApi_Status[slot-4]));
    transaction.id=static_cast<int>(++api->serial);
    transaction.context=context;
    transaction.callback=callback;
    return transaction.id;
}

void _BuddyApiTransact(BuddyApiRefT* api,BuddyApiMsgT message,int slot)
{
    BuddyTransaction& transaction=api->Roster().operations[slot];
    if (transaction.callback && TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0)==transaction.id) {
        transaction.callback(api,&message,transaction.context);
        transaction.callback=0;
        transaction.deadline=0;
    }
}

bool _BuddyApiValidateName(const BuddyApiRefT* api,const char* name)
{
    return name && *name && !std::strchr(name,'/') && !std::strchr(name,'@') &&
           (api->allowDots || !std::strchr(name,'.'));
}

BuddyRosterT* _BuddyApiAddOrSetFlags(BuddyApiRefT* api,const BuddyRosterT* source)
{
    if (!api->Roster().roster) return 0;
    void* handle=HashStrFind(api->Roster().hash,source->strUser);
    BuddyRosterT* record;
    if (!handle) {
        record=::new(api->allocate(sizeof(BuddyRosterT))) BuddyRosterT(*source);
        HashStrAdd(api->Roster().hash,record->strUser,DispListAdd(api->Roster().roster,record));
    } else record=static_cast<BuddyRosterT*>(DispListGet(api->Roster().roster,handle));
    record->uFlags|=source->uFlags;
    return record;
}

void ReleaseBuddyRecord(BuddyApiRefT* api,void* handle)
{
    BuddyRosterT* record=static_cast<BuddyRosterT*>(DispListDel(api->Roster().roster,handle));
    if (api->Roster().deleted) api->Roster().deleted(api,record,api->Roster().deleteContext);
    api->release(record);
}

unsigned int _BuddyApiDeleteIfNeeded(BuddyApiRefT* api,const char* name,unsigned int flags)
{
    void* handle=HashStrFind(api->Roster().hash,name);
    if (!handle) return 0;
    BuddyRosterT* record=static_cast<BuddyRosterT*>(DispListGet(api->Roster().roster,handle));
    const unsigned int removed=flags&record->uFlags;
    record->uFlags^=removed;
    if (!(record->uFlags&ROSTER_FLAG_ROSTER_MEMBERSHIP)) {
        HashStrDel(api->Roster().hash,name);
        ReleaseBuddyRecord(api,handle);
    }
    return removed;
}

void _BuddyApiPresSend(BuddyApiRefT* api)
{
    TagFieldSetNumber(api->Roster().otherPresence,256,"EX",api->Roster().extraFlags);
    if (api->productToken) TagFieldSetToken(api->Roster().otherPresence,256,"P",api->productToken);
    char packet[512],comparison[512],status[256];
    CopyLobbyText(packet,sizeof(packet),api->Roster().presence);
    if (api->Roster().otherPresence[0]) TagFieldSetString(packet,sizeof(packet),"STAT",api->Roster().otherPresence);
    TagFieldSetString(packet,sizeof(packet),"PROD",api->Roster().samePresence[0]?api->Roster().samePresence:" ");
    if (api->Roster().extraPresence[0]) TagFieldSetString(packet,sizeof(packet),"EXTR",api->Roster().extraPresence);
    if (api->Roster().noText==1) TagFieldSetString(packet,sizeof(packet),"ATTR","D");
    if (api->Roster().joinable) TagFieldSetString(packet,sizeof(packet),"ATTR","J");
    CopyLobbyText(comparison,sizeof(comparison),packet);
    TagFieldGetString(TagFieldFind(packet,"STAT"),status,sizeof(status),"");
    TagFieldDelete(status,"EX");
    TagFieldDelete(comparison,"STAT");
    TagFieldSetString(comparison,sizeof(comparison),"STAT",status);
    if (std::strcmp(comparison,api->Roster().lastPresence)==0) TagFieldSetNumber(packet,sizeof(packet),"NXBL",1);
    CopyLobbyText(api->Roster().lastPresence,sizeof(api->Roster().lastPresence),comparison);
    SendBuddyCommand(api,NET_CMD_SET_PRESENCE,packet);
    api->Roster().sendPresenceAt=0;
}

int _BuddyApiSendMsg(BuddyApiRefT* api,int kind,const char* record,BuddyResponseCallback callback,void* context,int timeout)
{
    if (TagFieldGetString(TagFieldFind(record,"BODY"),0,0,"")>255 ||
        TagFieldGetString(TagFieldFind(record,"SUBJ"),0,0,"")>0) return -3;
    if(kind==NET_CMD_SEND) _BuddyApiSetCallback(api,2,callback,context,timeout);
    else if(kind==NET_CMD_BROADCAST) _BuddyApiSetCallback(api,4,callback,context,timeout);
    SendBuddyCommand(api,kind,record);
    return 0;
}

int _BuddyApiSendResponse(BuddyApiRefT* api,BuddyRosterT* record,int kind,const char* answer,bool presence,int id)
{
    char packet[250];
    packet[0]=0;
    TagFieldSetString(packet,sizeof(packet),"LRSC",api->Roster().localResource);
    if (kind==NET_CMD_GAME_RESPONSE) TagFieldSetString(packet,sizeof(packet),"RSRC",api->resource);
    TagFieldSetNumber(packet,sizeof(packet),"ID",id);
    TagFieldSetString(packet,sizeof(packet),"USER",record->strUser);
    if (*answer) TagFieldSetString(packet,sizeof(packet),"ANSW",answer);
    if (presence) TagFieldSetString(packet,sizeof(packet),"PRES","Y");
    SendBuddyCommand(api,kind,packet);
    return 0;
}
}

extern "C" BuddyApiRefT* BuddyApiCreate2(void* (*allocate)(int),void (*release)(void*),const char* product,const char* version)
{
    if (!allocate || !release) { allocate=NetAlloc; release=NetFree; }
    void* memory=NetAlloc(BuddyAllocationBytes);
    if (!memory) return 0;
    std::memset(memory,0,BuddyAllocationBytes);
    BuddyApiRefT* api=::new(memory) BuddyApiRefT;
    ::new(static_cast<unsigned char*>(memory)+BuddyApiRefT::RosterStateOffset) BuddyApiRefT::RosterState;
    api->allocate=allocate;
    api->release=release;
    CopyLobbyText(api->Roster().product,sizeof(api->Roster().product),product);
    CopyLobbyText(api->Roster().version,sizeof(api->Roster().version),version);
    api->transport=ProtoAriesCreate(32768);
    if (api->transport) ProtoAriesSecure(api->transport,0);
    api->serial=100;
    api->Roster().forwarding|=BUDDY_FORWARDING_PENDING;
    return api;
}

extern "C" const char* BuddyApiResource(BuddyApiRefT* api) { return api->resource; }

extern "C" void BuddyApiSetDebugFunction(BuddyApiRefT* api,void* context,void (*print)(void*,const char*))
{
    api->Roster().debugContext=context;
    api->Roster().debug=print;
}

extern "C" int BuddyApiConfig(BuddyApiRefT* api,const char* productName,unsigned int productId,const char* languages,int allowDots,int reconnect)
{
    CopyLobbyText(api->Roster().productName,sizeof(api->Roster().productName),productName);
    int count=0;
    api->productToken=0;
    for (; count<4; ++count) {
        if (languages[2*count]<'a' || languages[2*count+1]<'a') break;
        unsigned short& language=api->Roster().languages[count];
        language=0;
        language=static_cast<unsigned short>(languages[2*count]<<8);
        language=static_cast<unsigned short>(language|languages[2*count+1]);
    }
    api->Roster().languageCount=count;
    api->reconnect=reconnect;
    api->allowDots=allowDots;
    return 0;
}

extern "C" __declspec(noinline) void BuddyApiFlush(BuddyApiRefT* api)
{
    if (!api->Roster().roster) return;
    while (void* handle=HasherFlush(api->Roster().hash)) ReleaseBuddyRecord(api,handle);
    if (api->Roster().rosterCallback) {
        BuddyApiMsgT message={NET_TAG_ROSTER,0,0,0,0,reinterpret_cast<const char*>(api->Roster().roster)};
        api->Roster().rosterCallback(api,&message,api->Roster().rosterContext);
    }
    HasherDestroy(api->Roster().hash);
    api->Roster().hash=0;
    DispListDestroy(api->Roster().roster);
    api->Roster().roster=0;
    api->Roster().rosterCallback=0;
    api->Roster().rosterContext=0;
}

extern "C" void BuddyApiRoster(BuddyApiRefT* api,BuddyResponseCallback callback,void* context)
{
    api->Roster().rosterCallback=callback;
    api->Roster().rosterContext=context;
    EnsureBuddyRoster(api);
    char request[256];
    request[0]=0;
    TagFieldSetString(request,sizeof(request),"LRSC",api->Roster().localResource);
    TagFieldSetNumber(request,sizeof(request),"ID",4);
    SendBuddyCommand(api,NET_CMD_GET_ENDPOINT,request);
    api->Roster().rosterReady=0;
    for (int id=1;id<=2;++id) {
        request[0]=0;
        TagFieldSetString(request,sizeof(request),"LRSC",api->Roster().localResource);
        TagFieldSetString(request,sizeof(request),"LIST",id==1?"B":"I");
        TagFieldSetString(request,sizeof(request),"PRES","Y");
        TagFieldSetString(request,sizeof(request),"PEND","Y");
        TagFieldSetNumber(request,sizeof(request),"ID",id);
        SendBuddyCommand(api,NET_CMD_GET_ROSTER,request);
    }
    DispListChange(api->Roster().roster,1);
}

extern "C" __declspec(noinline) BuddyRosterT* BuddyApiFind(BuddyApiRefT* api,const char* name)
{
    BuddyRosterT* buddy=0;
    if(api->Roster().hash && name) {
        void* handle=HashStrFind(api->Roster().hash,name);
        if(handle) buddy=static_cast<BuddyRosterT*>(DispListGet(api->Roster().roster,handle));
    }
    return buddy;
}

extern "C" int BuddyApiAdd(BuddyApiRefT* api,const BuddyRosterT* source,BuddyResponseCallback callback,void* context,int timeout)
{
    if (!source || !source->uFlags || !_BuddyApiValidateName(api,source->strUser)) return -3;
    const int id=(source->uFlags&ROSTER_FLAG_TEMPORARY)?0:_BuddyApiSetCallback(api,0,callback,context,timeout);
    BuddyRosterT* record=_BuddyApiAddOrSetFlags(api,source);
    if (!record) return 0;
    char request[256];
    request[0]=0;
    TagFieldSetString(request,sizeof(request),"LRSC",api->Roster().localResource);
    TagFieldSetString(request,sizeof(request),"USER",source->strUser);
    if (source->uFlags&ROSTER_FLAG_ROSTER_RELATIONSHIP) {
        TagFieldSetNumber(request,sizeof(request),"ID",id);
        record->uFlags|=ROSTER_FLAG_PENDING_CHANGE;
        record->iPend=id;
    }
    if (source->uFlags&4) {
        TagFieldSetString(request,sizeof(request),"LIST","B");
        TagFieldSetString(request,sizeof(request),"PRES","Y");
        SendBuddyCommand(api,NET_CMD_ROSTER_ADD,request);
    }
    if (source->uFlags&ROSTER_FLAG_IGNORED) {
        TagFieldSetString(request,sizeof(request),"LIST","I");
        SendBuddyCommand(api,NET_CMD_ROSTER_ADD,request);
    }
    if (source->uFlags&ROSTER_FLAG_FRIEND_REQUEST_SENT) {
        TagFieldSetString(request,sizeof(request),"PRES","Y");
        SendBuddyCommand(api,NET_CMD_ROSTER_ADMIN,request);
    }
    if (source->uFlags&ROSTER_FLAG_TRACK_PRESENCE) SendBuddyCommand(api,NET_CMD_ADD_PRESENCE,request);
    return 0;
}

extern "C" int BuddyApiBuddyInvite(BuddyApiRefT* api,BuddyRosterT* record,BuddyResponseCallback callback,void* context,int timeout)
{
    record->uFlags|=ROSTER_FLAG_FRIEND_REQUEST_SENT;
    return BuddyApiAdd(api,record,callback,context,timeout);
}

extern "C" int BuddyApiDel(BuddyApiRefT* api,const BuddyRosterT* record,BuddyResponseCallback callback,void* context,int timeout)
{
    if (!record || !api->Roster().roster) return -2;
    if (!_BuddyApiValidateName(api,record->strUser)) return -3;
    const int id=_BuddyApiSetCallback(api,1,callback,context,timeout);
    char user[sizeof(record->strUser)];
    std::memcpy(user,record->strUser,sizeof(user));
    const unsigned int removed=_BuddyApiDeleteIfNeeded(api,user,record->uFlags);
    if (!removed) return -2;
    char request[256];
    const unsigned int flags[]={4u,ROSTER_FLAG_IGNORED_UINT};
    for (int flagIndex=0;flagIndex<2;++flagIndex) {
        const unsigned int buddyFlag=flags[flagIndex];
        if (!(removed&buddyFlag)) continue;
        request[0]=0;
        TagFieldSetNumber(request,sizeof(request),"ID",id);
        TagFieldSetString(request,sizeof(request),"LRSC",api->Roster().localResource);
        TagFieldSetString(request,sizeof(request),"LIST",buddyFlag==4?"B":"I");
        if (buddyFlag==4) TagFieldSetString(request,sizeof(request),"PRES","Y");
        TagFieldSetString(request,sizeof(request),"USER",user);
        if (buddyFlag==4) {
            SendBuddyCommand(api,NET_CMD_ROSTER_DEMOTE,request);
            TagFieldSetNumber(request,sizeof(request),"ID",-1);
        }
        SendBuddyCommand(api,NET_CMD_ROSTER_DELETE,request);
    }
    if (removed&ROSTER_FLAG_TRACK_PRESENCE) {
        request[0]=0;
        TagFieldSetString(request,sizeof(request),"LRSC",api->Roster().localResource);
        TagFieldSetString(request,sizeof(request),"USER",user);
        SendBuddyCommand(api,NET_CMD_DELETE_PRESENCE,request);
    }
    return 0;
}

extern "C" int BuddyApiFindUsers(BuddyApiRefT* api,const char* name,BuddyResponseCallback callback,void* context,int timeout)
{
    if (!*name) return -3;
    std::memset(api->Roster().users,0,sizeof(api->Roster().users));
    _BuddyApiSetCallback(api,3,callback,context,timeout);
    char request[255];
    request[0]=0;
    TagFieldSetNumber(request,sizeof(request),"ID",3);
    TagFieldSetString(request,sizeof(request),"RSRC",api->Roster().localResource);
    TagFieldSetString(request,sizeof(request),"USER",name);
    TagFieldSetNumber(request,sizeof(request),"MAXR",20);
    api->Roster().searchRemaining=9999;
    SendBuddyCommand(api,NET_CMD_USER_SEARCH,request);
    return 0;
}

extern "C" __declspec(noinline) BuddyApiUserT* BuddyApiUserFound(BuddyApiRefT* api,int index)
{
    if (index<0 || index>=20 || !api->Roster().users[index].name[0]) return 0;
    return &api->Roster().users[index];
}

extern "C" int BuddyApiSend(BuddyApiRefT* api,const char* record,BuddyResponseCallback callback,void* context,int timeout)
{
    return _BuddyApiSendMsg(api,NET_CMD_SEND,record,callback,context,timeout);
}

extern "C" int BuddyApiBroadcast(BuddyApiRefT* api,const char* record,BuddyResponseCallback callback,void* context,int timeout)
{
    return _BuddyApiSendMsg(api,NET_CMD_BROADCAST,record,callback,context,timeout);
}

extern "C" void BuddyApiRecv(BuddyApiRefT* api,BuddyResponseCallback callback,void* context)
{
    api->Roster().messageCallback=callback;
    api->Roster().messageContext=context;
}

extern "C" void BuddyApiRegisterBuddyChangeCallback(BuddyApiRefT* api,
    void (*callback)(BuddyApiRefT*,BuddyRosterT*,int,int,void*),void* context)
{
    api->Roster().changed=callback;
    api->Roster().changeContext=context;
}

extern "C" void BuddyApiRegisterBuddyDelCallback(BuddyApiRefT* api,
    void (*callback)(BuddyApiRefT*,BuddyRosterT*,void*),void* context)
{
    api->Roster().deleted=callback;
    api->Roster().deleteContext=context;
}

extern "C" int BuddyApiRespondBuddy(BuddyApiRefT* api,BuddyRosterT* record,int action,BuddyResponseCallback callback,void* context,int timeout)
{
    const int id=_BuddyApiSetCallback(api,action==2?1:6,callback,context,timeout);
    if (static_cast<unsigned int>(action)>3) return -3;
    const int result=_BuddyApiSendResponse(api,record,action==2?NET_CMD_ROSTER_DEMOTE:NET_CMD_ROSTER_RESPONSE,BuddyAnswers[action],action==0,id);
    if (result) return result;
    switch (action) {
    case 0:
        if (record->uFlags&ROSTER_FLAG_FRIEND_REQUEST_RECEIVED) record->uFlags=(record->uFlags&~ROSTER_FLAG_FRIEND_REQUEST_MASK)|4;
        break;
    case 1: _BuddyApiDeleteIfNeeded(api,record->strUser,ROSTER_FLAG_FRIEND_REQUEST_RECEIVED); break;
    case 2: _BuddyApiDeleteIfNeeded(api,record->strUser,ROSTER_FLAG_FRIEND_REQUEST_SENT); break;
    case 3:
        if (record->uFlags&ROSTER_FLAG_FRIEND_REQUEST_RECEIVED) record->uFlags=(record->uFlags&~ROSTER_FLAG_FRIEND_REQUEST_RECEIVED_UINT)|ROSTER_FLAG_IGNORED;
        break;
    }
    return result;
}

extern "C" int BuddyApiRespondGame(BuddyApiRefT* api,BuddyRosterT* record,int action,BuddyResponseCallback callback,
                                    void* context,int timeout,unsigned int session)
{
    switch (action) {
    case 0: record->uFlags|=8; break;
    case 1: record->uFlags&=ROSTER_FLAG_CLEAR_INVITE_SENT; break;
    case 2: if (record) record->uFlags&=ROSTER_FLAG_CLEAR_INVITE_RECEIVED; break;
    case 4: record->uFlags&=ROSTER_FLAG_CLEAR_ALL_INVITES; break;
    default: return -3;
    }
    const int id=_BuddyApiSetCallback(api,7,callback,context,timeout);
    if (action!=2) return _BuddyApiSendResponse(api,record,NET_CMD_GAME_RESPONSE,BuddyAnswers[action],false,id);
    char request[250];
    request[0]=0;
    if (record) TagFieldSetString(request,sizeof(request),"USER",record->strUser);
    TagFieldSetString(request,sizeof(request),"RSRC",api->resource);
    TagFieldSetNumber(request,sizeof(request),"ID",id);
    TagFieldSetString(request,sizeof(request),"TITL",api->Roster().title);
    TagFieldSetNumber(request,sizeof(request),"SESS",static_cast<int>(session));
    SendBuddyCommand(api,NET_CMD_REVOKE_GAME_INVITE,request);
    return 0;
}

extern "C" void BuddyApiPresInit(BuddyApiRefT* api)
{
    api->Roster().samePresence[0]=0;
    api->Roster().otherPresence[0]=0;
    api->Roster().extraFlags=0;
}

extern "C" __declspec(noinline) void BuddyApiPresSame(BuddyApiRefT* api,const char* text)
{
    if (api->Roster().productName[0]) CopyLobbyText(api->Roster().samePresence,sizeof(api->Roster().samePresence),text);
}

extern "C" __declspec(noinline) void BuddyApiPresDiff(BuddyApiRefT* api,const char* text,const char* language)
{
    if (language[0] && language[1] && !language[2] && text[0])
        TagFieldSetString(api->Roster().otherPresence,sizeof(api->Roster().otherPresence),language,text);
}

extern "C" void HLBApiPresenceDiff(HLBApiRefT* api,const char* text,const char* language)
{
    BuddyApiPresDiff(api->buddyApi,text,language);
}

extern "C" __declspec(noinline) void BuddyApiPresExFlags(BuddyApiRefT* api,int flags) { api->Roster().extraFlags=flags; }
extern "C" void BuddyApiPresNoText(BuddyApiRefT* api) { api->Roster().noText=1; }

extern "C" __declspec(noinline) int BuddyApiPresSend(BuddyApiRefT* api,const char* resource,int show,int delay,int suppressReload)
{
    const unsigned int tick=ProtoAriesTick(api->transport);
    api->Roster().presence[0]=0;
    TagFieldSetString(api->Roster().presence,sizeof(api->Roster().presence),"RSRC",resource);
    TagFieldSetString(api->Roster().presence,sizeof(api->Roster().presence),"SHOW",_BuddyApi_Status[show>=0 && show<7?show:0]);
    if (!api->Roster().sendPresenceAt) api->Roster().sendPresenceAt=tick+delay;
    if (api->Roster().show!=show) {
        if ((api->Roster().show==5 || api->Roster().show==6) && show==1 && !suppressReload)
            BuddyApiRoster(api,api->Roster().rosterCallback,api->Roster().rosterContext);
        api->Roster().show=show;
        api->Roster().sendPresenceAt=tick;
    }
    if (tick>=api->Roster().sendPresenceAt) _BuddyApiPresSend(api);
    return 0;
}

extern "C" __declspec(noinline) int BuddyApiDisconnect(BuddyApiRefT* api)
{
    if (api->lookup) {
        api->lookup->Free(api->lookup);
        api->lookup=0;
    }
    SendBuddyCommand(api,NET_CMD_DISCONNECT,"");
    ProtoAriesUnconnect(api->transport);
    if (api->status==5) _BuddyApiStatus(api,6);
    _BuddyApiStatus(api,0);
    BuddyApiFlush(api);
    if (!api->reconnect) api->Roster().connectCallback=0;
    return 0;
}

extern "C" void BuddyApiDestroy(BuddyApiRefT* api)
{
    if (api->lookup) {
        api->lookup->Free(api->lookup);
        api->lookup=0;
    }
    BuddyApiFlush(api);
    BuddyApiDisconnect(api);
    BuddyApiFlush(api);
    ProtoAriesDestroy(api->transport);
    NetFree(api);
}

namespace {
unsigned short _BuddyApiExtractRandomSeed(BuddyApiRefT* api)
{
    const char* key=api->authentication;
    if (!key[0] || !key[15]) return static_cast<unsigned short>(ProtoAriesTick(api->transport));
    const char text[]={'$',key[12],key[13],key[14],key[15],0};
    unsigned char bytes[17]={};
    TagFieldGetBinary(text,bytes,sizeof(bytes));
    return static_cast<unsigned short>(bytes[0]|(bytes[1]<<8));
}
}

extern "C" int BuddyApiConnect(BuddyApiRefT* api,const char* server,int port,int timeout,const char* authentication,
                                const char* resource,BuddyResponseCallback callback,void* context)
{
    BuddyApiDisconnect(api);
    api->Roster().connectCallback=callback;
    api->Roster().connectContext=context;
    api->port=port;
    api->timeout=timeout;
    if (server!=api->server) std::strncpy(api->server,server,sizeof(api->server));
    if (authentication!=api->authentication) std::strncpy(api->authentication,authentication,sizeof(api->authentication));
    if (resource!=api->resource) std::strncpy(api->resource,resource,sizeof(api->resource));
    if (!api->randomSeed) api->randomSeed=_BuddyApiExtractRandomSeed(api);
    api->Roster().login[0]=0;
    TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"PROD",api->Roster().product);
    TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"VERS",api->Roster().version);
    TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"PRES",api->Roster().productName);
    if (!std::strchr(authentication,':')) {
        TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"USER",resource);
        TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"LKEY",authentication);
    } else {
        char credentials[256],user[256];
        CopyLobbyText(credentials,sizeof(credentials),authentication);
        if (char* password=std::strchr(credentials,':')) {
            *password++=0;
            CopyLobbyText(user,sizeof(user),credentials);
            const std::size_t used=std::strlen(user);
            if (used+std::strlen(resource)<sizeof(user)) CopyLobbyText(user+used,static_cast<int>(sizeof(user)-used),resource);
            TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"USER",user);
            if (*password=='$') TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"LKEY",password+1);
            else TagFieldSetString(api->Roster().login,sizeof(api->Roster().login),"PASS",password);
        }
    }
    CopyLobbyText(api->Roster().localResource,sizeof(api->Roster().localResource),resource);
    if (api->Roster().localResource[0]=='/')
        std::memmove(api->Roster().localResource,api->Roster().localResource+1,std::strlen(api->Roster().localResource));
    if (char* slash=std::strchr(api->Roster().localResource,'/')) *slash=0;
    const unsigned int duration=1000u*timeout;
    api->lookup=NetworkSockets::LookupHost(server+(*server=='*'),static_cast<int>(duration));
    _BuddyApiStatus(api,1);
    api->deadline=timeout>0?ProtoAriesTick(api->transport)+duration:0;
    api->Roster().show=-1;
    return 0;
}

namespace {
void _BuddyApiReconnect(BuddyApiRefT* api,bool now)
{
    if (!api->reconnect) return;
    const unsigned int delay=15+(api->randomSeed&BUDDY_RECONNECT_JITTER_MASK)%85;
    api->randomSeed=api->randomSeed*1664525u+1013904223u;
    if (now) {
        BuddyApiConnect(api,api->server,api->port,api->timeout/2+static_cast<int>(delay),
            api->authentication,api->resource,api->Roster().connectCallback,api->Roster().connectContext);
    } else {
        api->deadline=ProtoAriesTick(api->transport)+1000u*delay;
        _BuddyApiStatus(api,7);
    }
}
}

namespace {
int CompareBuddyText(const char* left,const char* right)
{
    for (;;) {
        int leftChar=*left++,rightChar=*right++;
        if (leftChar>='A' && leftChar<='Z') leftChar+=32;
        if (rightChar>='A' && rightChar<='Z') rightChar+=32;
        if (!leftChar || leftChar!=rightChar) return leftChar-rightChar;
    }
}

void _BuddyApiTruncUsername(char* user)
{
    if (char* delimiter=std::strpbrk(user,"@/.")) *delimiter=0;
}

unsigned int _BuddyApiFlagsFromAttr(BuddyApiMsgT message)
{
    const unsigned int flags=TagFieldGetFlags(TagFieldFind(message.pData,"ATTR"),0);
    return (flags&ROSTER_FLAG_FRIEND_REQUEST_MASK)|((flags&ROSTER_FLAG_TEMPORARY_UINT)<<4);
}

void _BuddyApiRecv(BuddyApiRefT* api,BuddyApiMsgT& message)
{
    char packet[2048],user[256];
    CopyLobbyText(packet,sizeof(packet),message.pData);
    TagFieldGetString(TagFieldFind(packet,"USER"),user,sizeof(user),"");
    TagFieldDelete(packet,"USER");
    if (char* domain=std::strchr(user,'@')) {
        *domain++=0;
        if (char* dot=std::strchr(user,'.')) *dot=0;
        TagFieldSetString(packet,sizeof(packet),"USER",user);
        char* resource=std::strchr(domain,'/');
        if (resource) *resource++=0;
        TagFieldSetString(packet,sizeof(packet),"DOMN",domain);
        if (resource) TagFieldSetString(packet,sizeof(packet),"RSRC",resource);
    } else TagFieldSetString(packet,sizeof(packet),"USER",user);
    const char* original=message.pData;
    message.pData=packet;
    message.uTimeStamp=TagFieldGetNumber(TagFieldFind(packet,"TIME"),0);
    message.iType=NET_TAG_CHAT;
    api->Roster().messageCallback(api,&message,api->Roster().messageContext);
    message.pData=original;
}

void _BuddyApiParseResource(char* resource,BuddyApiUserT& user)
{
    char* slash=std::strchr(resource,'/');
    if (slash) *slash=0;
    std::strncpy(user.domain,resource,4);
    if (slash) std::strncpy(user.product,slash,16);
    else user.product[0]=0;
}

int _BuddyApiHandleSearchedUserMsg(BuddyApiRefT* api,BuddyApiMsgT message)
{
    if (TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0)!=3) return -1;
    char field[100];
    TagFieldGetString(TagFieldFind(message.pData,"USER"),field,sizeof(field),"");
    _BuddyApiTruncUsername(field);
    for (int index=0;index<20;++index) {
        BuddyApiUserT& user=api->Roster().users[index];
        if (user.name[0]) continue;
        std::strncpy(user.name,field,sizeof(user.name));
        TagFieldGetString(TagFieldFind(message.pData,"RSRC"),field,sizeof(field),"");
        _BuddyApiParseResource(field,user);
        break;
    }
    return 0;
}

int _BuddyApiHandleROSTMsg(BuddyApiRefT* api,BuddyApiMsgT message)
{
    EnsureBuddyRoster(api);
    const int id=TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0);
    BuddyRosterT source={};
    TagFieldGetString(TagFieldFind(message.pData,"USER"),source.strUser,32,"");
    _BuddyApiTruncUsername(source.strUser);
    if (!_BuddyApiValidateName(api,source.strUser)) return id;
    source.uFlags=id==1?4:id==2?ROSTER_FLAG_IGNORED:0;
    if (BuddyRosterT* record=_BuddyApiAddOrSetFlags(api,&source)) {
        record->uFlags|=_BuddyApiFlagsFromAttr(message);
        if (record->uFlags&ROSTER_FLAG_FRIEND_REQUEST_MASK_INT) record->uFlags&=~4u;
    }
    return id;
}

int _BuddyApiHandleRNOTMsg(BuddyApiRefT* api,BuddyApiMsgT message)
{
    BuddyRosterT source={};
    char field[255];
    TagFieldGetString(TagFieldFind(message.pData,"USER"),field,sizeof(field),"");
    _BuddyApiTruncUsername(field);
    CopyLobbyText(source.strUser,sizeof(source.strUser),field);
    TagFieldGetString(TagFieldFind(message.pData,"CHNG"),field,sizeof(field),"Z");
    if (*field=='D') {
        BuddyRosterT* record=BuddyApiFind(api,source.strUser);
        if (!record || (record->uFlags&ROSTER_FLAG_PENDING_FRIEND_REQUEST_SENT)!=ROSTER_FLAG_PENDING_FRIEND_REQUEST_SENT)
            _BuddyApiDeleteIfNeeded(api,source.strUser,ROSTER_FLAG_FRIEND_LIST);
        return 0;
    }
    source.uFlags=_BuddyApiFlagsFromAttr(message);
    if (*field=='X' || *field=='A') {
        BuddyRosterT* record=BuddyApiFind(api,source.strUser);
        if (record && (record->uFlags&~source.uFlags&ROSTER_FLAG_FRIEND_REQUEST_MASK_INT)) {
            source.uFlags|=4;
            record->uFlags&=~ROSTER_FLAG_FRIEND_REQUEST_MASK;
        }
    }
    return _BuddyApiAddOrSetFlags(api,&source)?0:-2;
}

int _BuddyApiHandleGNOTMsg(BuddyApiRefT* api,BuddyApiMsgT message)
{
    char type[31],user[65],game[17];
    TagFieldGetString(TagFieldFind(message.pData,"TYPE"),type,sizeof(type),"");
    if (*type=='I' || *type=='R') {
        TagFieldGetString(TagFieldFind(message.pData,"HOST"),user,sizeof(user),"");
        TagFieldGetString(TagFieldFind(message.pData,"GSTR"),game,sizeof(game),"");
    } else if (*type=='A' || *type=='D')
        TagFieldGetString(TagFieldFind(message.pData,"USER"),user,sizeof(user),"");
    else return -2;
    _BuddyApiTruncUsername(user);
    BuddyRosterT* record=BuddyApiFind(api,user);
    if (!record) return -2;
    int event;
    switch (*type) {
    case 'I':
        event=BUDDY_NOTICE_RECEIVED_INT;
        record->uFlags|=event;
        std::strncpy(record->strSEID,game,sizeof(record->strSEID));
        break;
    case 'A':
        event=8;
        record->uFlags|=event;
        break;
    case 'D':
        event=BUDDY_NOTICE_DECLINED;
        record->uFlags&=~ROSTER_FLAG_GAME_INVITE_SENT;
        break;
    default:
        event=BUDDY_NOTICE_WITHDRAWN;
        record->uFlags&=~BUDDY_NOTICE_RECEIVED;
        record->strSEID[0]=0;
        break;
    }
    if (api->Roster().changed) api->Roster().changed(api,record,NET_TAG_GAME_INVITE,event,api->Roster().changeContext);
    return 0;
}

struct BuddyProduct
{
    unsigned int token;
    unsigned short language;
    const char* text;
};
BuddyProduct _BuddyApi_Products[1];

unsigned short _BuddyApiProd(unsigned int token,const unsigned short* languages,int count,char* text,int length)
{
    for (unsigned int productIndex=0;productIndex<sizeof(_BuddyApi_Products)/sizeof(_BuddyApi_Products[0]);++productIndex) {
        const BuddyProduct& product=_BuddyApi_Products[productIndex];
        if (!product.token) break;
        if (product.token!=token) continue;
        for (int language=0;language<count;++language) {
            if (languages[language]!=product.language) continue;
            CopyLobbyText(text,length,product.text);
            return product.language;
        }
    }
    return 0;
}

void SetBuddyLanguage(char* output,unsigned short language)
{
    output[0]=static_cast<char>(language>>8);
    output[1]=static_cast<char>(language);
    output[2]=0;
}

int _BuddyApiPresRecv(BuddyApiRefT* api,const BuddyApiMsgT& message,BuddyRosterT* record)
{
    record->strPres[0]=record->strLang[0]=record->strProd[0]=0;
    record->iShow=0;
    char show[64],status[256];
    TagFieldGetString(TagFieldFind(message.pData,"SHOW"),show,sizeof(show),"");
    for (int index=0;index<7;++index) {
        if (!std::strcmp(show,_BuddyApi_Status[index])) {
            record->iShow=static_cast<signed char>(index);
            break;
        }
    }
    const int initial=!TagFieldGetNumber(TagFieldFind(message.pData,"CHNG"),0);
    TagFieldGetString(TagFieldFind(message.pData,"TITL"),record->strTitle,sizeof(record->strTitle),"");
    const char* product=TagFieldFind(message.pData,"PROD");
    if (product) {
        record->uFlags|=ROSTER_FLAG_SAME_PRODUCT;
        TagFieldGetString(TagFieldFind(message.pData,"EXTR"),record->strPresExtra,sizeof(record->strPresExtra),"");
    } else {
        record->uFlags&=~ROSTER_FLAG_SAME_PRODUCT_UINT;
        record->strPresExtra[0]=0;
    }
    TagFieldGetString(TagFieldFind(message.pData,"STAT"),status,sizeof(status),"");
    record->uPresExFlags=TagFieldGetNumber(TagFieldFind(status,"EX"),0);
    record->uFlags=(record->uFlags&~ROSTER_FLAG_PRESENCE_ATTRIBUTE)|((TagFieldGetFlags(TagFieldFind(message.pData,"ATTR"),0)&BUDDY_PRESENCE_ATTRIBUTE_FLAG)<<2);
    TagFieldGetString(product,record->strPres,sizeof(record->strPres),"");
    if (*record->strPres) {
        _BuddyApiProd(api->productToken,api->Roster().languages,1,record->strProd,sizeof(record->strProd));
        SetBuddyLanguage(record->strLang,api->Roster().languages[0]);
        TagFieldGetString(product,record->strPres,sizeof(record->strPres),"");
        return initial;
    }
    const unsigned int token=TagFieldGetToken(TagFieldFind(status,"P"),0);
    for (int i=0;i<api->Roster().languageCount;++i) {
        char language[3];
        SetBuddyLanguage(language,api->Roster().languages[i]);
        if (const char* text=TagFieldFind(status,language)) {
            TagFieldGetString(text,record->strPres,sizeof(record->strPres),"");
            SetBuddyLanguage(record->strLang,api->Roster().languages[i]);
            _BuddyApiProd(token,&api->Roster().languages[i],1,record->strProd,sizeof(record->strProd));
            break;
        }
    }
    if (!record->strLang[0]) SetBuddyLanguage(record->strLang,
        _BuddyApiProd(token,api->Roster().languages,api->Roster().languageCount,record->strProd,sizeof(record->strProd)));
    return initial;
}

void _BuddyApiHandlePGETMsg(BuddyApiRefT* api,BuddyApiMsgT message)
{
    char user[32];
    TagFieldGetString(TagFieldFind(message.pData,"USER"),user,sizeof(user),"");
    _BuddyApiTruncUsername(user);
    BuddyRosterT* record=BuddyApiFind(api,user);
    if (!record) return;
    BuddyRosterT previous;
    std::memcpy(&previous,record,sizeof(previous));
    const int show=_BuddyApiPresRecv(api,message,record)?-1:previous.iShow;
    if (std::memcmp(&previous,record,sizeof(previous))) {
        DispListChange(api->Roster().roster,1);
        if (api->Roster().changed) api->Roster().changed(api,record,NET_TAG_GET_PRESENCE,show,api->Roster().changeContext);
    }
    if (*api->Roster().pendingInvite && !std::strcmp(api->Roster().pendingInvite,user)) {
        record->uFlags|=ROSTER_FLAG_INVITE_READY;
        if (api->Roster().changed) api->Roster().changed(api,record,NET_TAG_GAME_INVITE,ROSTER_FLAG_INVITE_READY,api->Roster().changeContext);
        api->Roster().pendingInvite[0]=0;
    }
}
}

namespace {
void HandleAddReply(BuddyApiRefT* api,BuddyApiMsgT& message)
{
    BuddyTransaction& addition=api->Roster().operations[0];
    message.iType=NET_TAG_ADD_USER;
    const int id=TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0);
    addition.deadline=0;
    for (int index=0;;++index) {
        BuddyRosterT* buddy=static_cast<BuddyRosterT*>(DispListIndex(api->Roster().roster,index));
        if (!buddy) break;
        if (!(buddy->uFlags&ROSTER_FLAG_PENDING_CHANGE) || buddy->iPend!=id) continue;
        buddy->uFlags&=~ROSTER_FLAG_PENDING_CHANGE_UINT;
        if (message.iCode) {
            message.iCode=message.iCode==NET_TAG_BLOCK?0:message.iCode==NET_TAG_FULL?-5:-2;
            bool remove=true;
            if (message.iKind==NET_CMD_ROSTER_ADD && (buddy->uFlags&ROSTER_FLAG_ADDED_ROSTER_MEMBER)) {
                buddy->uFlags&=~ROSTER_FLAG_IGNORED_UINT;
                remove=false;
            }
            if (message.iKind==NET_CMD_ROSTER_ADMIN && (buddy->uFlags&ROSTER_FLAG_ADMIN_ROSTER_MEMBER)) {
                buddy->uFlags&=~ROSTER_FLAG_FRIEND_REQUEST_SENT_UINT;
                remove=false;
            }
            if (addition.callback) {
                message.pData=reinterpret_cast<const char*>(buddy);
                addition.callback(api,&message,addition.context);
            }
            if (remove) ReleaseBuddyRecord(api,HashStrDel(api->Roster().hash,buddy->strUser));
        } else {
            char user[32];
            TagFieldGetString(TagFieldFind(message.pData,"FUSR"),user,sizeof(user),"");
            _BuddyApiTruncUsername(user);
            if (*user && std::strlen(user)<sizeof(buddy->strUser)) {
                void* handle=HashStrDel(api->Roster().hash,buddy->strUser);
                CopyLobbyText(buddy->strUser,sizeof(buddy->strUser),user);
                HashStrAdd(api->Roster().hash,buddy->strUser,handle);
            }
            if (addition.callback) {
                message.pData=reinterpret_cast<const char*>(buddy);
                addition.callback(api,&message,addition.context);
            }
            buddy->uFlags&=~ROSTER_FLAG_PENDING_CHANGE_UINT;
            buddy->iPend=0;
        }
        break;
    }
    DispListChange(api->Roster().roster,1);
}

void DispatchBuddyMessage(BuddyApiRefT* api,BuddyApiMsgT& message)
{
    switch (message.iKind) {
    case NET_CMD_RECEIVE:
        if (api->Roster().messageCallback) _BuddyApiRecv(api,message);
        break;
    case NET_CMD_SEND:
    case NET_CMD_BROADCAST: {
        const bool sent=message.iKind==NET_CMD_SEND;
        BuddyTransaction& send=api->Roster().operations[sent?2:4];
        if (send.callback) {
            message.iType=sent?NET_TAG_SEND:NET_TAG_BROADCAST;
            send.callback(api,&message,send.context);
            send.callback=0;
        }
        break;
    }
    case -1:
        if (message.iCode==-1) _BuddyApiStatus(api,5);
        else if (static_cast<unsigned int>(message.iCode)==NETWORK_VALUE_CONNECTION_NOTICE) {
            const int previous=api->status;
            _BuddyApiStatus(api,6);
            if (previous==5) _BuddyApiReconnect(api,false);
        }
        break;
    case NET_CMD_PING:
        ProtoAriesSend(api->transport,NET_CMD_PING,message.iCode,message.pData,-1);
        break;
    case NET_CMD_AUTHENTICATE:
        api->deadline=0;
        if (!message.iCode) TagFieldGetString(TagFieldFind(message.pData,"TITL"),api->Roster().title,sizeof(api->Roster().title),"");
        message.iType=NET_TAG_AUTHENTICATE;
        if (api->Roster().connectCallback) api->Roster().connectCallback(api,&message,api->Roster().connectContext);
        if (message.iCode==NET_TAG_NETWORK || message.iCode==NET_TAG_CONNECTION_FAILURE) {
            BuddyApiDisconnect(api);
            _BuddyApiReconnect(api,false);
        }
        break;
    case NET_CMD_ADMIN: {
        char type[31];
        TagFieldGetString(TagFieldFind(message.pData,"TYPE"),type,sizeof(type),"");
        if (!CompareBuddyText(type,"DUPL")) _BuddyApiStatus(api,6);
        if (api->Roster().messageCallback) {
            message.iType=NET_TAG_ADMIN;
            api->Roster().messageCallback(api,&message,api->Roster().messageContext);
        }
        break;
    }
    case NET_CMD_GET_ROSTER:
        if (TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0)==2) {
            api->Roster().remaining=TagFieldGetNumber(TagFieldFind(message.pData,"SIZE"),0);
            if (!api->Roster().remaining) api->Roster().rosterReady=1;
        }
        break;
    case NET_CMD_ROSTER:
        if (api->Roster().roster && _BuddyApiHandleROSTMsg(api,message)==2 && !--api->Roster().remaining) api->Roster().rosterReady=1;
        break;
    case NET_CMD_ROSTER_NOTIFICATION:
        if (api->Roster().roster && !_BuddyApiHandleRNOTMsg(api,message)) DispListChange(api->Roster().roster,1);
        break;
    case NET_CMD_GET_PRESENCE:
        if (api->Roster().roster) _BuddyApiHandlePGETMsg(api,message);
        break;
    case NET_CMD_ROSTER_ADD:
    case NET_CMD_ROSTER_ADMIN:
        if (api->Roster().roster) HandleAddReply(api,message);
        break;
    case NET_CMD_ADD_PRESENCE:
    case NET_CMD_DELETE_PRESENCE: {
        BuddyTransaction& item=api->Roster().operations[message.iKind==NET_CMD_ADD_PRESENCE?0:1];
        if (item.callback && (!message.pData || !*message.pData)) item.deadline=0;
        break;
    }
    case NET_CMD_ROSTER_DELETE:
    case NET_CMD_ROSTER_DEMOTE: message.iType=NET_TAG_DELETE_USER; _BuddyApiTransact(api,message,1); break;
    case NET_CMD_ROSTER_RESPONSE: message.iType=NET_TAG_INVITE; _BuddyApiTransact(api,message,6); break;
    case NET_CMD_GAME_RESPONSE:
    case NET_CMD_REVOKE_GAME_INVITE: message.iType=NET_TAG_GAME_INVITE; _BuddyApiTransact(api,message,7); break;
    case NET_CMD_GAME_INVITE: message.iType=NET_TAG_GAME_INVITE; _BuddyApiTransact(api,message,8); break;
    case NET_CMD_GAME_NOTIFICATION:
        if (!_BuddyApiHandleGNOTMsg(api,message) && api->Roster().roster) DispListChange(api->Roster().roster,1);
        break;
    case NET_CMD_SET_ENDPOINT: message.iType=NET_TAG_SET_ENDPOINT; _BuddyApiTransact(api,message,5); break;
    case NET_CMD_GET_ENDPOINT:
        if (TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0)==4 && !message.iCode) {
            api->Roster().forwarding&=~BUDDY_FORWARDING_PENDING_UINT;
            TagFieldGetString(TagFieldFind(message.pData,"ADDR"),api->Roster().forwardAddress,255,"");
            char enabled[100];
            TagFieldGetString(TagFieldFind(message.pData,"ENAB"),enabled,sizeof(enabled),"");
            if (!CompareBuddyText(enabled,"T")) api->Roster().forwarding|=1;
        }
        break;
    case NET_CMD_USER_SEARCH:
        if (TagFieldGetNumber(TagFieldFind(message.pData,"ID"),0)==3) {
            if (!message.iCode) api->Roster().searchRemaining=TagFieldGetNumber(TagFieldFind(message.pData,"SIZE"),0);
            else if (message.iCode==NET_TAG_SEARCH_USER) api->Roster().searchRemaining=0;
            else {
                message.iType=NET_TAG_USER;
                BuddyTransaction& search=api->Roster().operations[3];
                if (search.callback) search.callback(api,&message,search.context);
                search.callback=0;
            }
        }
        break;
    case NET_CMD_USER:
        if (!_BuddyApiHandleSearchedUserMsg(api,message)) --api->Roster().searchRemaining;
        break;
    }
}
}

extern "C" unsigned int BuddyApiUpdate(BuddyApiRefT* api)
{
    const bool ready=api->Roster().rosterReady!=0;
    const unsigned int tick=ProtoAriesTick(api->transport);
    ProtoAriesUpdate(api->transport);
    BuddyApiMsgT message={};
    if (api->Roster().connectCallback && api->lookup) {
        const int done=api->lookup->Done(api->lookup);
        if (done>0) {
            const bool secure=api->server[0]=='*';
            ProtoAriesConnect(api->transport,api->server+secure,api->lookup->addr,api->port);
            if (secure) ProtoAriesSecure(api->transport,1);
            SendBuddyCommand(api,NET_CMD_AUTHENTICATE,api->Roster().login);
        } else if (done<0) {
            _BuddyApiStatus(api,2);
            if (!api->reconnect) api->Roster().connectCallback=0;
        }
        if (done) {
            api->lookup->Free(api->lookup);
            api->lookup=0;
        }
    }
    if (api->deadline && tick>api->deadline) {
        if (api->status==7) _BuddyApiReconnect(api,true);
        else {
            _BuddyApiStatus(api,3);
            if (!api->reconnect) api->Roster().connectCallback=0;
        }
    }
    if (api->status==5 && api->Roster().sendPresenceAt && tick>=api->Roster().sendPresenceAt) _BuddyApiPresSend(api);
    if (api->status==5) {
        for (int operation=0;operation<9;++operation) {
            BuddyTransaction& item=api->Roster().operations[operation];
            if (!item.callback || !item.deadline || tick<=item.deadline) continue;
            item.deadline=0;
            ProtoAriesUnconnect(api->transport);
            _BuddyApiStatus(api,3);
            break;
        }
    }
    if (api->status==6 || api->status==3) {
        for (int operation=0;operation<9;++operation) {
            BuddyTransaction& item=api->Roster().operations[operation];
            if (!item.callback) continue;
            message.iType=item.type;
            message.iCode=-4;
            item.callback(api,&message,item.context);
            item.callback=0;
        }
        if (api->status==3) _BuddyApiReconnect(api,true);
    }
    while (ProtoAriesPeek(api->transport,&message.iKind,&message.iCode,&message.pData)>=0) {
        DispatchBuddyMessage(api,message);
        BuddyTransaction& search=api->Roster().operations[3];
        if (!api->Roster().searchRemaining && search.callback) {
            message.iType=NET_TAG_USER;
            message.iKind=message.iCode=0;
            message.pData=0;
            search.callback(api,&message,search.context);
            search.callback=0;
        }
        ProtoAriesRecv(api->transport,0,0,0,0);
    }
    if (api->Roster().rosterReady && !ready && api->Roster().roster) DispListChange(api->Roster().roster,1);
    if (api->Roster().rosterCallback && DispListOrder(api->Roster().roster)>0) {
        message.iType=NET_TAG_ROSTER;
        message.iCode=message.iKind=0;
        message.pData=reinterpret_cast<const char*>(api->Roster().roster);
        api->Roster().rosterCallback(api,&message,api->Roster().rosterContext);
    }
    return tick;
}

extern "C" int HLBListBlockBuddy(HLBApiRefT* api,const char* name,HLBOperationCallback callback,void* context)
{
    if(BuddyApiRosterList(api->buddyApi)) {
        BuddyRosterT* record=BuddyApiFind(static_cast<volatile HLBApiRefT*>(api)->buddyApi,name);
        if(record && record->pUserRef) {
            HLBBudT* buddy=static_cast<HLBBudT*>(record->pUserRef);
            if(HLBBudIsNoReplyBud(buddy)) return -2;
        }
    }
    return _HLBListAddChangeBuddy(api,name,ROSTER_FLAG_IGNORED,0,callback,context);
}

extern "C" int HLBListUnBlockBuddy(HLBApiRefT* api,const char* name,HLBOperationCallback callback,void* context)
{
    return _HLBListRemoveBuddy(api,name,ROSTER_FLAG_IGNORED,callback,context);
}
#include "NetworkSecureStreams.inl"
#include "NetworkVoice.inl"
