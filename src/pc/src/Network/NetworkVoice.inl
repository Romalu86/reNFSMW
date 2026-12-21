#include <C99Format.h>
#include <windows.h>
#include <mmsystem.h>
#ifndef TAPI_CURRENT_VERSION
#define TAPI_CURRENT_VERSION 0x00010004
#endif
#include <tapi.h>
#if defined(__MINGW32__) && TAPI_CURRENT_VERSION < 0x00020000
// These two TAPI 1.x entry points are also mapped to TAPI 2.x names by the MinGW headers.
#undef lineOpen
#undef lineGetDevCaps
#endif
#include <climits>

namespace ModemNetwork {
struct Lock
{
    CRITICAL_SECTION& section;
    explicit Lock(CRITICAL_SECTION& critical) : section(critical) { EnterCriticalSection(&section); }
    ~Lock() { LeaveCriticalSection(&section); }
private:
    Lock(const Lock&);
    Lock& operator=(const Lock&);
};

struct Record
{
    int length;
    unsigned int tick,sequence,acknowledgement;
    unsigned char* Data() { return reinterpret_cast<unsigned char*>(this+1); }
};

struct InputQueue
{
    int stride,capacity;
    int volatile write,read;
    unsigned char* storage;
    unsigned int sequence;
    int Advance(int pos) const { return (pos+stride)%capacity; }
    Record& At(int pos) const { return *reinterpret_cast<Record*>(storage+pos); }
};

struct OutputQueue
{
    int stride,capacity,write,read,next;
    unsigned char* storage;
    unsigned int sequence;
    int Advance(int pos) const { return (pos+stride)%capacity; }
    Record& At(int pos) const { return *reinterpret_cast<Record*>(storage+pos); }
    int Count() const { return ((capacity-read+write)%capacity)/stride; }
};

enum SerialState { Idle=1, Connecting, Listening, Online, Suspended, Closing, Closed, Resetting, Stopping };
enum SerialPacket { Request=1, Confirm, Bye, Resend };
struct Serial : CommRef
{
    HANDLE worker;
    HANDLE volatile port;
    OVERLAPPED reading,waiting,writing;
    DWORD bytesRead,events,bytesWritten,owner;
    int volatile state;
    unsigned int token;
    InputQueue input;
    OutputQueue output;
    unsigned char incoming[2048];
    int available;
    unsigned char outgoing[2][2048];
    int limit;
    int volatile pending;
    int page;
    unsigned int lastWrite,lastRead;
    CRITICAL_SECTION lock;
    int volatile callbackDepth;
    int notifications;
    void (*notify)(CommRef*,int);
};

static_assert(sizeof(Record)==16 && sizeof(Serial)==6472,"Serial transport layout");

unsigned short Checksum(const unsigned char* data,int length)
{
    unsigned int value=0;
    for(int i=0;i<length;++i) value=value*13+data[i];
    return static_cast<unsigned short>(value);
}

void ResetQueues(Serial& serial)
{
    serial.output.read=serial.output.write=serial.output.next=0;
    serial.input.read=serial.input.write=0;
    serial.input.sequence=serial.output.sequence=101;
    serial.lastWrite=GetTickCount()-5000;
}

void Flush(Serial& serial)
{
    if(serial.pending && WaitForSingleObject(serial.writing.hEvent,0)!=WAIT_TIMEOUT) {
        WriteFile(serial.port,serial.outgoing[serial.page],serial.pending,&serial.bytesWritten,&serial.writing);
        serial.page^=1;
        serial.pending=0;
    }
}

int WritePacket(Serial& serial,const Record& packet,const unsigned char* payload=0)
{
    const int size=packet.length+16;
    if(serial.limit-serial.pending<size) return -1;
    unsigned char* frame=serial.outgoing[serial.page]+serial.pending;
    frame[0]='G';
    frame[1]='S';
    frame[2]=static_cast<unsigned char>(packet.length);
    frame[3]=static_cast<unsigned char>(~packet.length);
    std::memcpy(frame+4,&packet.sequence,4);
    std::memcpy(frame+8,&packet.acknowledgement,4);
    if(packet.length) std::memcpy(frame+12,payload,packet.length);
    const unsigned short checksum=Checksum(frame+4,packet.length+8);
    std::memcpy(frame+size-4,&checksum,sizeof(checksum));
    frame[size-2]='\r';
    frame[size-1]='\n';
    if(!serial.pending) SetCommMask(serial.port,EV_RXFLAG);
    serial.pending+=size;
    serial.lastWrite=GetTickCount();
    Flush(serial);
    return 0;
}

struct IncomingPacket
{
    Record record;
    unsigned char data[2048];
};

bool ExtractPacket(Serial& serial,IncomingPacket& destination)
{
    int consumed=0;
    while(serial.available-consumed>=8) {
        unsigned char* frame=serial.incoming+consumed;
        if(frame[0]=='G' && frame[1]=='S' && (frame[2]^frame[3])==255) {
            const int length=frame[2],size=length+16;
            if(serial.available-consumed<size) break;
            unsigned short checksum;
            std::memcpy(&checksum,frame+size-4,2);
            if(frame[size-2]=='\r' && frame[size-1]=='\n' && Checksum(frame+4,length+8)==checksum) {
                destination.record.length=length;
                destination.record.tick=GetTickCount();
                std::memcpy(&destination.record.sequence,frame+4,4);
                std::memcpy(&destination.record.acknowledgement,frame+8,4);
                std::memcpy(destination.data,frame+12,length);
                consumed+=size;
                serial.available-=consumed;
                std::memmove(serial.incoming,serial.incoming+consumed,serial.available);
                return true;
            }
        }
        do {
            ++consumed;
        } while(consumed<serial.available && (serial.incoming[consumed]!='G' ||
                (serial.available-consumed>1 && serial.incoming[consumed+1]!='S') ||
                (serial.available-consumed>3 && (serial.incoming[consumed+2]^serial.incoming[consumed+3])!=255)));
    }
    if(consumed) {
        serial.available-=consumed;
        std::memmove(serial.incoming,serial.incoming+consumed,serial.available);
    }
    return false;
}

bool ReadPacket(Serial& serial,IncomingPacket& packet)
{
    while(!ExtractPacket(serial,packet)) {
        serial.reading.Internal=serial.reading.InternalHigh=0;
        serial.reading.Offset=serial.reading.OffsetHigh=0;
        serial.bytesRead=0;
        if(!ReadFile(serial.port,serial.incoming+serial.available,sizeof(serial.incoming)-serial.available,
                     &serial.bytesRead,&serial.reading) && GetLastError()==ERROR_IO_PENDING)
            GetOverlappedResult(serial.port,&serial.reading,&serial.bytesRead,TRUE);
        if(serial.bytesRead) {
            serial.available+=serial.bytesRead;
            continue;
        }
        if(WaitForSingleObject(serial.waiting.hEvent,0)==WAIT_TIMEOUT) return false;
        if(!WaitCommEvent(serial.port,&serial.events,&serial.waiting)) return false;
    }
    return true;
}

void Pump(Serial& serial)
{
    OutputQueue& output=serial.output;
    int window=2048;
    for(int cursor=output.read;cursor!=output.next;cursor=output.Advance(cursor))
        window-=output.At(cursor).length;
    while(output.next!=output.write) {
        Record& packet=output.At(output.next);
        if(output.next!=output.read && packet.length>window) break;
        window-=packet.length;
        packet.acknowledgement=serial.input.sequence-1;
        if(serial.SendCallback) serial.SendCallback(&serial,packet.Data(),packet.length,0);
        if(WritePacket(serial,packet,packet.Data())<0) break;
        output.next=output.Advance(output.next);
    }
}

void Acknowledge(Serial& serial,const Record& packet)
{
    OutputQueue& output=serial.output;
    const bool resend=packet.sequence==Resend;
    const unsigned int last=packet.acknowledgement-(resend?1:0);
    while(output.read!=output.write && last>=output.At(output.read).sequence) {
        if(output.next==output.read) output.next=output.Advance(output.next);
        output.read=output.Advance(output.read);
    }
    if(resend) {
        output.next=output.read;
        Pump(serial);
    }
}

void AcceptData(Serial& serial,const IncomingPacket& packet)
{
    InputQueue& input=serial.input;
    const Record& item=packet.record;
    if(input.Advance(input.write)==input.read || item.sequence<input.sequence) return;
    if(item.sequence>input.sequence) {
        { const Record control={0,0,Resend,input.sequence}; WritePacket(serial,control); }
        return;
    }
    if(!item.length || item.length>input.stride-static_cast<int>(sizeof(Record))) return;
    Record& destination=input.At(input.write);
    destination=item;
    std::memcpy(destination.Data(),packet.data,item.length);
    ++serial.callbackDepth;
    input.write=input.Advance(input.write);
    ++input.sequence;
    if(serial.RecvCallback) serial.RecvCallback(&serial,destination.Data(),item.length,item.tick);
    --serial.callbackDepth;
    serial.notifications|=1;
}

void AcceptPacket(Serial& serial,const IncomingPacket& packet)
{
    const Record& record=packet.record;
    if(serial.state==Listening) {
        if(record.length || !record.acknowledgement || record.sequence!=Request) return;
        serial.token=record.acknowledgement;
        serial.state=Online;
        { const Record control={0,0,Confirm,serial.token}; WritePacket(serial,control); }
    } else if(serial.state==Connecting || serial.state==Online) {
        if(record.sequence>=Request && record.sequence<=Bye) {
            if(!record.length && record.acknowledgement==serial.token) {
                if(record.sequence==Request) { const Record control={0,0,Confirm,serial.token}; WritePacket(serial,control); }
                if(record.sequence==Confirm && serial.state==Connecting) serial.state=Online;
                if(record.sequence==Bye && serial.state==Online) serial.state=Closed;
            }
        } else {
            Acknowledge(serial,record);
            if(record.sequence!=Resend) AcceptData(serial,packet);
        }
    } else return;
    serial.lastRead=GetTickCount();
}

DWORD WINAPI SerialWorker(void* context)
{
    Serial& serial=*static_cast<Serial*>(context);
    IncomingPacket packet;
    while(serial.state!=Stopping) {
        const int state=serial.state;
        if(state==Resetting) serial.state=Idle;
        if(!state || state==Idle || state==Resetting || state==Suspended) { Sleep(50); continue; }
        if(state==Closed) {
            if(serial.pending) {
                Lock guard(serial.lock);
                Flush(serial);
            }
            Sleep(25);
            continue;
        }
        HANDLE events[]={serial.waiting.hEvent,serial.writing.hEvent};
        if(WaitForSingleObject(events[0],0)==WAIT_TIMEOUT) {
            const bool busy=serial.pending>0 && WaitForSingleObject(events[1],0)==WAIT_TIMEOUT;
            WaitForMultipleObjects(busy?2:1,events,FALSE,100);
        }
        const bool received=ReadPacket(serial,packet);
        const DWORD tick=GetTickCount();
        {
            Lock guard(serial.lock);
            Flush(serial);
            if(serial.state==Online && tick-serial.lastRead>45000) serial.state=Closing;
            if(serial.state==Closing) {
                { const Record control={0,0,Bye,serial.token}; WritePacket(serial,control); }
                serial.token=0;
                serial.state=Closed;
            }
            if(serial.state==Online && serial.output.next!=serial.output.write) Pump(serial);
            if(serial.state==Connecting && GetTickCount()-serial.lastWrite>1000) {
                while(!serial.token) serial.token=GetTickCount()^reinterpret_cast<std::uintptr_t>(&serial);
                { const Record control={0,0,Request,serial.token}; WritePacket(serial,control); }
            }
            if(serial.state==Online && serial.output.next==serial.output.write && GetTickCount()-serial.lastWrite>1000)
                { const Record control={0,0,serial.output.sequence,serial.input.sequence-1}; WritePacket(serial,control); }
            if(received) AcceptPacket(serial,packet);
        }
        if(serial.notifications && serial.notify) serial.notify(&serial,serial.notifications);
        serial.notifications=0;
    }
    serial.state=Idle;
    return 0;
}

void ClosePort(Serial& serial)
{
    if(serial.port!=INVALID_HANDLE_VALUE) {
        SetCommMask(serial.port,EV_RXFLAG);
        PurgeComm(serial.port,PURGE_TXABORT|PURGE_RXABORT|PURGE_TXCLEAR|PURGE_RXCLEAR);
        CloseHandle(serial.port);
        serial.port=INVALID_HANDLE_VALUE;
    }
}

void StopSerial(Serial& serial,bool destroy)
{
    if(serial.state==Online) {
        serial.state=Closing;
        while(serial.state==Closing) Sleep(0);
    }
    serial.state=destroy?Stopping:Resetting;
    while(serial.state!=Idle) Sleep(0);
    ClosePort(serial);
}

void FreeSerial(Serial& serial)
{
    if(serial.worker) CloseHandle(serial.worker);
    if(serial.reading.hEvent) CloseHandle(serial.reading.hEvent);
    if(serial.waiting.hEvent) CloseHandle(serial.waiting.hEvent);
    if(serial.writing.hEvent) CloseHandle(serial.writing.hEvent);
    if(serial.input.storage) NetFree(serial.input.storage);
    if(serial.output.storage) NetFree(serial.output.storage);
    DeleteCriticalSection(&serial.lock);
    serial.~Serial();
    NetFree(&serial);
}

void DestroySerial(CommRef* reference)
{
    Serial& serial=*static_cast<Serial*>(reference);
    StopSerial(serial,true);
    FreeSerial(serial);
}

int DisconnectSerial(CommRef* reference)
{
    Serial& serial=*static_cast<Serial*>(reference);
    if(serial.state!=Idle) StopSerial(serial,false);
    return 0;
}

int SerialStatus(CommRef* reference)
{
    switch(static_cast<Serial*>(reference)->state) {
    case Connecting: case Listening: return 2;
    case Idle: case Closed: return 1;
    case Online: case Suspended: return 3;
    default: return 4;
    }
}

int SendSerial(CommRef* reference,const void* data,int length,unsigned int)
{
    Serial& serial=*static_cast<Serial*>(reference);
    Lock guard(serial.lock);
    if(serial.state!=Online && serial.state!=Suspended) return -2;
    OutputQueue& queue=serial.output;
    if(queue.Advance(queue.write)==queue.read) return 0;
    if(!length) return queue.Count()+1;
    if(length<0 || length>queue.stride-static_cast<int>(sizeof(Record))) return -6;
    Record& packet=queue.At(queue.write);
    std::memcpy(packet.Data(),data,length);
    packet.length=length;
    packet.tick=GetTickCount();
    packet.sequence=queue.sequence++;
    packet.acknowledgement=serial.input.sequence-1;
    queue.write=queue.Advance(queue.write);
    Pump(serial);
    const int count=queue.Count();
    return count>0?count:1;
}

int PeekSerial(CommRef* reference,void* data,int capacity,unsigned int* tick)
{
    Serial& serial=*static_cast<Serial*>(reference);
    InputQueue& queue=serial.input;
    if(queue.read==queue.write) return -7;
    while(serial.callbackDepth) Sleep(0);
    Record& packet=queue.At(queue.read);
    const int size=packet.length<capacity?packet.length:capacity;
    if(size>0) std::memcpy(data,packet.Data(),size);
    if(tick) *tick=packet.tick;
    return packet.length;
}

int ReceiveSerial(CommRef* reference,void* data,int capacity,unsigned int* tick)
{
    InputQueue& input=static_cast<Serial*>(reference)->input;
    const int length=PeekSerial(reference,data,capacity,tick);
    if(length>=0) input.read=input.Advance(input.read);
    return length;
}

int StartResolution(const char* name,char* output,int capacity)
{
    if(!output || capacity<3) return -6;
    output[0]='*';
    output[1]=output[2]=0;
    if(!name || !*name) return -1;
    if(capacity<64 || std::strlen(name)+2>static_cast<std::size_t>(capacity)) return -6;
    return 1;
}

HANDLE OpenPort(const char* name)
{
    return CreateFileA(name,GENERIC_READ|GENERIC_WRITE,0,0,OPEN_EXISTING,
                       FILE_FLAG_OVERLAPPED|FILE_ATTRIBUTE_NORMAL,0);
}

int ResolveSerial(CommRef*,const char* name,char* output,int capacity,char separator)
{
    const int result=StartResolution(name,output,capacity);
    if(result<0) return result;
    if(std::strcmp(name,"localhost")) {
        C99Format::Print(output,capacity,"%s%c",name,0);
        return 1;
    }
    char* cursor=output;
    static const char* const ports[]={"COM1","COM2","COM3","COM4"};
    for(int i=0;i<4;++i) {
        const char* port=ports[i];
        HANDLE handle=OpenPort(port);
        if(handle==INVALID_HANDLE_VALUE) continue;
        CloseHandle(handle);
        if(cursor!=output) *cursor++=separator;
        cursor+=CopyLobbyText(cursor,capacity-static_cast<int>(cursor-output),port);
    }
    cursor[0]=cursor[1]=0;
    return 1;
}

DWORD DeviceNumber(const char*& text)
{
    DWORD value=0;
    while(*text>='0' && *text<='9') value=value*10+(*text++-'0');
    return value;
}

void ConfigurePort(DCB& settings)
{
    settings.fBinary=TRUE;
    settings.fOutX=FALSE;
    settings.fInX=FALSE;
    settings.fNull=FALSE;
    settings.fAbortOnError=FALSE;
    settings.EvtChar='\n';
}

void ConfigureDirectPort(HANDLE handle,const char* options)
{
    DCB settings={};
    settings.DCBlength=sizeof(settings);
    GetCommState(handle,&settings);
    ConfigurePort(settings);
    settings.fParity=TRUE;
    settings.fOutxDsrFlow=FALSE;
    settings.fDtrControl=DTR_CONTROL_ENABLE;
    settings.fDsrSensitivity=FALSE;
    settings.ByteSize=8;
    settings.StopBits=ONESTOPBIT;
    while(options && *options) {
        if(*options==',') ++options;
        if(!std::strncmp(options,"+RTS",4)) settings.fRtsControl=RTS_CONTROL_HANDSHAKE;
        if(!std::strncmp(options,"-RTS",4)) settings.fRtsControl=RTS_CONTROL_ENABLE;
        if(!std::strncmp(options,"+CTS",4)) settings.fOutxCtsFlow=TRUE;
        if(!std::strncmp(options,"-CTS",4)) settings.fOutxCtsFlow=FALSE;
        if(*options>='0' && *options<='9') settings.BaudRate=DeviceNumber(options);
        while(*options && *options!=',') ++options;
    }
    SetCommState(handle,&settings);
}

int ResumeSerial(Serial& serial,const char* text)
{
    if(!text && serial.state==Online) {
        serial.state=Suspended;
        ClosePort(serial);
        return 0;
    }
    if(!text || (serial.state!=Idle && serial.state!=Suspended)) return -8;
    if(serial.state==Idle) ResetQueues(serial);
    char port[32];
    CopyLobbyText(port,sizeof(port),text);
    if(char* delimiter=std::strchr(port,':')) *delimiter=0;
    const char* options=std::strchr(text,':');
    if(options) ++options;
    const bool managed=std::strncmp(port,"TAPI",4)==0;
    if(managed) {
        const char* digits=port+4;
        serial.port=reinterpret_cast<HANDLE>(DeviceNumber(digits));
    } else {
        serial.port=OpenPort(port);
        if(serial.port==INVALID_HANDLE_VALUE) return -4;
    }
    SetupComm(serial.port,8192,4096);
    COMMTIMEOUTS timeouts={};
    timeouts.ReadIntervalTimeout=MAXDWORD;
    SetCommTimeouts(serial.port,&timeouts);
    SetCommMask(serial.port,EV_RXFLAG);
    if(managed && serial.port) {
        struct DeviceConfig { COMMCONFIG config; char provider[4096-sizeof(COMMCONFIG)]; } buffer={};
        DWORD size=sizeof(buffer);
        GetCommConfig(serial.port,&buffer.config,&size);
        ConfigurePort(buffer.config.dcb);
        SetCommConfig(serial.port,&buffer.config,size);
    } else ConfigureDirectPort(serial.port,options);
    PurgeComm(serial.port,PURGE_TXCLEAR|PURGE_RXCLEAR);
    SetEvent(serial.reading.hEvent);
    SetEvent(serial.waiting.hEvent);
    SetEvent(serial.writing.hEvent);
    serial.state=serial.state==Suspended?Online:Suspended;
    return 0;
}

int StartSerial(Serial& serial,const char* address,SerialState mode)
{
    if(!address || serial.state!=Idle) return -2;
    Lock guard(serial.lock);
    const int result=ResumeSerial(serial,address);
    if(serial.state==Suspended) serial.state=mode;
    return result;
}

int ListenSerial(CommRef* reference,const char* address)
{
    return StartSerial(*static_cast<Serial*>(reference),address,Listening);
}

int ConnectSerial(CommRef* reference,const char* address)
{
    return StartSerial(*static_cast<Serial*>(reference),address,Connecting);
}

void PollingTransportCallback(CommRef*,void (*)(CommRef*,int))
{
    // Serial and telephony expose the common callback slot but do not install event handlers.
    return;
}

template<class Queue>
bool AllocateQueue(Queue& queue,int width,int count)
{
    queue.stride=width+static_cast<int>(sizeof(Record));
    if(count<=0 || count>INT_MAX/queue.stride) return false;
    queue.capacity=queue.stride*count;
    queue.storage=static_cast<unsigned char*>(NetAlloc(queue.capacity));
    if(!queue.storage) return false;
    for(int offset=0;offset<queue.capacity;offset+=queue.stride) ::new(queue.storage+offset) Record;
    return true;
}

CommRef* CreateSerial(int width,int inputCount,int outputCount)
{
    if(width<=0 || width>INT_MAX-static_cast<int>(sizeof(Record))) return 0;
    void* memory=NetAlloc(sizeof(Serial));
    if(!memory) return 0;
    Serial& serial=*::new(memory) Serial();
    serial.Construct=&CreateSerial;
    serial.Destroy=&DestroySerial;
    serial.Resolve=&ResolveSerial;
    serial.Unresolve=&FinishSynchronousAddressResolution;
    serial.Listen=&ListenSerial;
    serial.Unlisten=&DisconnectSerial;
    serial.Connect=&ConnectSerial;
    serial.Unconnect=&DisconnectSerial;
    serial.Callback=&PollingTransportCallback;
    serial.Status=&SerialStatus;
    serial.Tick=&DatagramTransportTick;
    serial.Send=&SendSerial;
    serial.Peek=&PeekSerial;
    serial.Recv=&ReceiveSerial;
    std::memcpy(serial.protocol,"SERIAL",sizeof("SERIAL"));
    InitializeCriticalSection(&serial.lock);
    if(!AllocateQueue(serial.input,width,inputCount) || !AllocateQueue(serial.output,width,outputCount)) {
        FreeSerial(serial);
        return 0;
    }
    serial.limit=sizeof(serial.outgoing[0]);
    serial.state=Idle;
    serial.owner=GetCurrentThreadId();
    serial.port=INVALID_HANDLE_VALUE;
    serial.reading.hEvent=CreateEventA(0,TRUE,TRUE,0);
    serial.waiting.hEvent=CreateEventA(0,TRUE,TRUE,0);
    serial.writing.hEvent=CreateEventA(0,TRUE,TRUE,0);
    if(serial.reading.hEvent && serial.waiting.hEvent && serial.writing.hEvent)
        serial.worker=CreateThread(0,0,&SerialWorker,&serial,0,0);
    if(!serial.worker) {
        FreeSerial(serial);
        return 0;
    }
    SetThreadPriority(serial.worker,THREAD_PRIORITY_HIGHEST);
    return &serial;
}

enum LineState { Initializing, Exited, Ready, Dialing, Answering, Attached, Redialing, Reanswering, Failed, Quitting };
struct Telephone : CommRef
{
    Serial* serial;
    DWORD device,count;
    HLINEAPP application;
    HLINE line;
    HCALL call;
    int volatile state;
    LONG request;
    char number[256];
    DWORD threadId;
};
static_assert(sizeof(Telephone)==416,"Telephony transport layout");

LONG Negotiate(Telephone& phone,DWORD id,DWORD& version)
{
    LINEEXTENSIONID extension={};
    return lineNegotiateAPIVersion(phone.application,id,0x10004,0x20002,&version,&extension);
}

LONG OpenLine(Telephone& phone,bool answer)
{
    DWORD version=0;
    const LONG error=Negotiate(phone,phone.device,version);
    if(error) return error;
    return lineOpen(phone.application,phone.device,&phone.line,version,0,reinterpret_cast<DWORD_PTR>(&phone),
                     answer?LINECALLPRIVILEGE_OWNER:LINECALLPRIVILEGE_NONE,LINEMEDIAMODE_DATAMODEM,0);
}

HANDLE ModemHandle(HLINE line)
{
    struct ModemId { VARSTRING information; HANDLE handle; char device[256]; } id={};
    id.information.dwTotalSize=sizeof(id);
    if(lineGetID(line,0,0,LINECALLSELECT_LINE,&id.information,"comm/datamodem")) return INVALID_HANDLE_VALUE;
    return id.handle;
}

LONG Dial(Telephone& phone)
{
    // The displayable destination follows the original TAPI 1.x fixed fields.
    const DWORD prefix=offsetof(LINECALLPARAMS,dwDevSpecificOffset)+sizeof(DWORD);
    struct CallBuffer { LINECALLPARAMS params; char variable[prefix+1024-sizeof(LINECALLPARAMS)]; } call={};
    LINECALLPARAMS& params=call.params;
    params.dwTotalSize=sizeof(call);
    params.dwBearerMode=LINEBEARERMODE_VOICE;
    params.dwMediaMode=LINEMEDIAMODE_DATAMODEM;
    params.dwCallParamFlags=LINECALLPARAMFLAGS_IDLE;
    params.dwAddressMode=LINEADDRESSMODE_ADDRESSID;
    params.dwDisplayableAddressOffset=prefix;
    params.dwDisplayableAddressSize=static_cast<DWORD>(std::strlen(phone.number));
    char* destination=reinterpret_cast<char*>(&call)+params.dwDisplayableAddressOffset;
    std::memcpy(destination,phone.number,params.dwDisplayableAddressSize+1);
    return lineMakeCall(phone.line,&phone.call,destination,0,&params);
}

void CloseFailedCall(Telephone& phone)
{
    if(phone.line!=MAXDWORD) lineClose(phone.line);
    phone.line=MAXDWORD;
    phone.state=Failed;
}

void CALLBACK LineEvent(DWORD device,DWORD message,DWORD_PTR instance,DWORD_PTR callState,DWORD_PTR,DWORD_PTR)
{
    if(message!=LINE_CALLSTATE || !instance) return;
    Telephone& phone=*reinterpret_cast<Telephone*>(instance);
    const int state=phone.state;
    if(callState==LINECALLSTATE_DISCONNECTED) {
        if(state==Attached && SerialStatus(phone.serial)==3) {
            phone.state=phone.number[0]?Redialing:Reanswering;
            ResumeSerial(*phone.serial,0);
        } else if(state!=Answering && state!=Dialing) return;
        lineClose(phone.line);
        phone.line=MAXDWORD;
        const bool answer=phone.state==Answering || phone.state==Reanswering;
        if(OpenLine(phone,answer)) {
            if(state!=Answering) phone.state=Failed;
        } else if(!answer) {
            phone.request=Dial(phone);
            if(phone.request<=0) CloseFailedCall(phone);
        }
    } else if(callState==LINECALLSTATE_OFFERING && (state==Answering || state==Reanswering)) {
        phone.call=device;
        phone.request=lineAnswer(phone.call,0,0);
        if(phone.request<=0) CloseFailedCall(phone);
    } else if(callState==LINECALLSTATE_CONNECTED &&
              (state==Dialing || state==Answering || state==Redialing || state==Reanswering)) {
        HANDLE port=ModemHandle(phone.line);
        if(port==INVALID_HANDLE_VALUE) {
            CloseFailedCall(phone);
            return;
        }
        char address[256];
        C99Format::Print(address,sizeof(address),"TAPI%d:",reinterpret_cast<int>(port));
        if(state==Dialing) ConnectSerial(phone.serial,address);
        else if(state==Answering) ListenSerial(phone.serial,address);
        else ResumeSerial(*phone.serial,address);
        phone.state=Attached;
    }
}

DWORD WINAPI TelephoneWorker(void* context)
{
    Telephone& phone=*static_cast<Telephone*>(context);
    MSG message;
    PeekMessageA(&message,0,0,0,PM_NOREMOVE);
    const LONG result=lineInitialize(&phone.application,GetModuleHandleA(0),&LineEvent,0,&phone.count);
    if(phone.count) {
        phone.state=Ready;
        while(GetMessageA(&message,0,0,0)>0) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    } else if(!result) lineShutdown(phone.application);
    phone.state=Exited;
    return 0;
}

void DestroyTelephone(CommRef* reference)
{
    Telephone* phone=static_cast<Telephone*>(reference);
    if(phone->state!=Exited) {
        lineShutdown(phone->application);
        phone->state=Quitting;
        PostThreadMessageA(phone->threadId,WM_QUIT,0,0);
        while(phone->state==Quitting) Sleep(0);
    }
    if(phone->serial) DestroySerial(phone->serial);
    phone->~Telephone();
    HeapFree(GetProcessHeap(),0,phone);
}

int ResolveTelephone(CommRef* reference,const char* name,char* output,int capacity,char separator)
{
    const int result=StartResolution(name,output,capacity);
    if(result<0) return result;
    Telephone& phone=*static_cast<Telephone*>(reference);
    char* cursor=output;
    for(DWORD id=0;id<phone.count;++id) {
        DWORD version=0;
        if(Negotiate(phone,id,version)) continue;
        struct DeviceInfo { LINEDEVCAPS caps; char details[1024-sizeof(LINEDEVCAPS)]; } info={};
        info.caps.dwTotalSize=sizeof(info);
        lineGetDevCaps(phone.application,id,version,0,&info.caps);
        if(!info.caps.dwMediaModes || info.caps.dwLineNameOffset>=sizeof(info)) continue;
        const char* label=reinterpret_cast<const char*>(&info)+info.caps.dwLineNameOffset;
        if(std::strcmp(name,"localhost")==0) {
            const int length=static_cast<int>(std::strlen(label));
            if(length+2+(cursor==output?0:1)>capacity) return -6;
            if(cursor!=output) { *cursor++=separator; --capacity; }
            std::memcpy(cursor,label,length);
            cursor+=length;
            capacity-=length;
        } else if(!_stricmp(name,label)) {
            C99Format::Print(output,capacity,"%d%c",static_cast<int>(id),0);
            return 1;
        }
    }
    cursor[0]=cursor[1]=0;
    return 1;
}

int ListenTelephone(CommRef* reference,const char* name)
{
    Telephone& phone=*static_cast<Telephone*>(reference);
    if(phone.state!=Ready) return -2;
    char resolved[64];
    if(*name<'0' || *name>'9') {
        ResolveTelephone(reference,name,resolved,sizeof(resolved),0);
        name=resolved;
    }
    phone.device=DeviceNumber(name);
    phone.number[0]=0;
    phone.state=Answering;
    LineEvent(phone.device,LINE_CALLSTATE,reinterpret_cast<DWORD_PTR>(&phone),LINECALLSTATE_DISCONNECTED,0,0);
    return 0;
}

int ConnectTelephone(CommRef* reference,const char* name)
{
    Telephone& phone=*static_cast<Telephone*>(reference);
    if(phone.state!=Ready) return -2;
    phone.device=DeviceNumber(name);
    const char* number=std::strchr(name,':');
    if(!number) return -3;
    CopyLobbyText(phone.number,sizeof(phone.number),number+1);
    phone.state=Dialing;
    LineEvent(phone.device,LINE_CALLSTATE,reinterpret_cast<DWORD_PTR>(&phone),LINECALLSTATE_DISCONNECTED,0,0);
    return 0;
}

int UnlistenTelephone(CommRef* reference)
{
    return DisconnectSerial(static_cast<Telephone*>(reference)->serial);
}

int DisconnectTelephone(CommRef* reference)
{
    Telephone& phone=*static_cast<Telephone*>(reference);
    if(phone.state==Attached || phone.state==Failed) DisconnectSerial(phone.serial);
    if(phone.state==Dialing || phone.state==Attached || phone.state==Failed) lineClose(phone.line);
    return 0;
}

int TelephoneStatus(CommRef* reference)
{
    Telephone& phone=*static_cast<Telephone*>(reference);
    switch(phone.state) {
    case Ready: case Failed: return 1;
    case Dialing: case Answering: return 2;
    case Redialing: case Reanswering: return 3;
    case Attached: return SerialStatus(phone.serial);
    default: return 4;
    }
}

int SendTelephone(CommRef* reference,const void* data,int length,unsigned int flags)
{
    return SendSerial(static_cast<Telephone*>(reference)->serial,data,length,flags);
}

int PeekTelephone(CommRef* reference,void* data,int capacity,unsigned int* tick)
{
    return PeekSerial(static_cast<Telephone*>(reference)->serial,data,capacity,tick);
}

int ReceiveTelephone(CommRef* reference,void* data,int capacity,unsigned int* tick)
{
    return ReceiveSerial(static_cast<Telephone*>(reference)->serial,data,capacity,tick);
}
}

CommRef* CreateTelephonyTransport(int width,int inputCount,int outputCount)
{
    using namespace ModemNetwork;
    void* memory=HeapAlloc(GetProcessHeap(),0,sizeof(Telephone));
    if(!memory) return 0;
    Telephone* phone=::new(memory) Telephone();
    phone->Construct=&CreateTelephonyTransport;
    phone->Destroy=&DestroyTelephone;
    phone->Resolve=&ResolveTelephone;
    phone->Unresolve=&FinishSynchronousAddressResolution;
    phone->Listen=&ListenTelephone;
    phone->Unlisten=&UnlistenTelephone;
    phone->Connect=&ConnectTelephone;
    phone->Unconnect=&DisconnectTelephone;
    phone->Callback=&PollingTransportCallback;
    phone->Status=&TelephoneStatus;
    phone->Tick=&DatagramTransportTick;
    phone->Send=&SendTelephone;
    phone->Peek=&PeekTelephone;
    phone->Recv=&ReceiveTelephone;
    std::memcpy(phone->protocol,"TAPI",sizeof("TAPI"));
    phone->state=Initializing;
    HANDLE worker=CreateThread(0,0,&TelephoneWorker,phone,0,&phone->threadId);
    if(worker) CloseHandle(worker);
    else phone->state=Exited;
    while(phone->state==Initializing) Sleep(0);
    if(phone->state!=Exited)
        phone->serial=static_cast<Serial*>(CreateSerial(width,inputCount,outputCount));
    if(!phone->serial) {
        DestroyTelephone(phone);
        return 0;
    }
    phone->line=phone->call=MAXDWORD;
    phone->state=Ready;
    return phone;
}

namespace VoiceNetwork {
const int samplesPerFrame=1120;
const int maxChannels=30;
const int maxPayload=1024;
struct Endpoint
{
    unsigned int address,port;
};

struct DatagramSocket
{
    SOCKET handle;
    sockaddr_in bound;
};

struct MicrophoneFrame
{
    char tag[4];
    unsigned char sequence;
    unsigned char data[maxPayload];
    unsigned char count;
};

struct Packet
{
    int length;
    MicrophoneFrame frame;
};

struct Peer
{
    Endpoint remote,source;
    char name[20];
    unsigned int status;
    int state;
    Packet outgoing;
    DWORD lastVoice,lastSend,lastReceive;
    unsigned int packetsReceived,bytesReceived;
    int microphone;
};

struct WaveBuffer
{
    WAVEHDR header;
    short samples[samplesPerFrame];
};

template<class Handle,class Capabilities>
struct Device
{
    Handle handle;
    int device,requested,volume,targetVolume;
    WaveBuffer buffers[2];
    int next;
    Capabilities capabilities[8];
    int count;
    DWORD position;
    int active;
};

typedef Device<HWAVEIN,WAVEINCAPSA> Input;
typedef Device<HWAVEOUT,WAVEOUTCAPSA> Output;
static_assert(sizeof(Input)==4964 && sizeof(Output)==4996,"Wave device layout");

struct Predictor
{
    short sample,step;
};

struct VoiceCodec
{
    int channels;
    Predictor predictor;
    short steps[64];
    int stepCount;
    void (*control)(VoiceCodec*,int,int);

    void Initialize(int maximum)
    {
        channels=maximum;
        predictor=Predictor();
        stepCount=0;
        int previous=0;
        for(int scale=300;scale<819100;scale=scale*120/100) {
            const int value=scale/100;
            if(value!=previous) steps[stepCount++]=static_cast<short>(value);
            previous=value;
        }
    }

    static int Clamp(int sample)
    {
        return sample<-8191?-8191:sample>8191?8191:sample;
    }

    void Advance(Predictor& state,unsigned int code) const
    {
        static const int change[]={-2,-1,2,5};
        const int step=steps[state.step];
        const int delta=((code&2)?step:0)+((code&1)?step/2:0)+step/4;
        state.sample=static_cast<short>(Clamp(state.sample+((code&4)?-delta:delta)));
        const int index=state.step+change[code&3];
        state.step=static_cast<short>(index<0?0:index>=stepCount?stepCount-1:index);
    }

    int Encode(unsigned char* output,const short* samples,int count)
    {
        std::memcpy(output,&predictor,sizeof(predictor));
        int size=sizeof(predictor);
        unsigned int bits=0;
        for(int i=0;i<count;++i) {
            int delta=Clamp(samples[i]/4-predictor.sample);
            const int step=steps[predictor.step];
            unsigned int code=0;
            if(delta<0) { code=4; delta=-delta; }
            if(delta>=step) { code|=2; delta-=step; }
            if(delta>=step/2) code|=1;
            Advance(predictor,code);
            bits|=code<<((i&7)*3);
            if((i&7)==7) {
                output[size++]=static_cast<unsigned char>(bits);
                output[size++]=static_cast<unsigned char>(bits>>8);
                output[size++]=static_cast<unsigned char>(bits>>16);
                bits=0;
            }
        }
        return size;
    }

    int Decode(int* output,const unsigned char* input,int size,int capacity) const
    {
        if(size<static_cast<int>(sizeof(Predictor))) return 0;
        Predictor state;
        std::memcpy(&state,input,sizeof(state));
        if(state.step<0 || state.step>=stepCount) return 0;
        const int samples=(size-4)*8/3;
        if(samples>capacity) return 0;
        unsigned int bits=0;
        int remaining=0;
        input+=sizeof(state);
        for(int i=0;i<samples;++i) {
            if(remaining<3) {
                bits|=static_cast<unsigned int>(*input++)<<remaining;
                remaining+=8;
            }
            Advance(state,bits&7);
            output[i]+=state.sample*4;
            bits>>=3;
            remaining-=3;
        }
        return samples;
    }
};

struct Mixer
{
    int current,samples;
    int* data[2];
    int count[2];
    unsigned int channels[2];

    int Add(const VoiceCodec& codec,const Packet& packet,int index,unsigned int mask)
    {
        if(channels[index]&mask) return -1;
        codec.Decode(data[index],packet.frame.data,packet.length,samples);
        ++count[index];
        channels[index]|=mask;
        return index^1;
    }

    int Mix(short* result)
    {
        if(!count[current]) return 0;
        int* values=data[current];
        int peak=0;
        for(int i=0;i<samples;++i) {
            const int magnitude=std::abs(values[i]);
            if(peak<magnitude) peak=magnitude;
        }
        if(peak<32767) {
            for(int i=0;i<samples;++i) result[i]=static_cast<short>(values[i]);
        } else {
            const int scale=(INT_MAX/peak)*32767;
            for(int i=0;i<samples;++i)
                result[i]=static_cast<short>((static_cast<long long>(values[i])*2*scale)>>32);
        }
        std::memset(values,0,sizeof(*values)*samples);
        count[current]=0;
        channels[current]=0;
        current^=1;
        return samples*2;
    }
};

struct Talker
{
    char name[20];
    int sequence,next;
};

struct TalkerList
{
    Mixer* mixer;
    int count;
    Talker* Entries() { return reinterpret_cast<Talker*>(this+1); }
};

struct Headset
{
    Input input;
    Output output;
    int channels;
    unsigned char microphone,sequence,loopback;
    int lastFrame;
    void (*transmit)(const unsigned char*,int,VoipRefT*,int);
    VoipRefT* owner;
    short samples[samplesPerFrame];
    Packet capture;
    TalkerList* talkers;
    Mixer* mixer;
};

static_assert(sizeof(Packet)==1036 && sizeof(Talker)==28 && sizeof(Mixer)==32,"Voice audio layout");
static_assert(sizeof(DatagramSocket)==20 && sizeof(Predictor)==4,"Voice data layout");
VoiceCodec codec={};
}

struct VoipRefT
{
    VoiceNetwork::DatagramSocket* socket;
    void (*onVoice)(const char*,const VoiceNetwork::Packet*,VoiceNetwork::Headset*);
    void (*onSpeaker)(const char*,VoiceNetwork::Headset*,int);
    VoiceNetwork::Headset* context;
    int maximum;
    VoiceNetwork::Peer* peers;
    unsigned int microphone,speaker,receiving,localStatus;
    char name[20];
    int port,timeout,active;
    VoiceNetwork::Headset* headset;
    DWORD threadId;
    CRITICAL_SECTION lock;
    int volatile run;
    HANDLE volatile worker;
};

namespace VoiceNetwork {
VoipRefT* currentVoice=0;

void Enumerate(Headset& headset)
{
    Input& input=headset.input;
    input.count=0;
    const UINT inputs=waveInGetNumDevs();
    for(UINT index=0;index<inputs && input.count<8;++index) {
        WAVEINCAPSA& caps=input.capabilities[input.count];
        waveInGetDevCapsA(index,&caps,sizeof(caps));
        if(caps.dwFormats&WAVE_FORMAT_1M16) ++input.count;
    }
    Output& output=headset.output;
    output.count=0;
    const UINT outputs=waveOutGetNumDevs();
    for(UINT index=0;index<outputs && output.count<8;++index) {
        WAVEOUTCAPSA& caps=output.capabilities[output.count];
        waveOutGetDevCapsA(index,&caps,sizeof(caps));
        if(caps.dwFormats&WAVE_FORMAT_1M16) ++output.count;
    }
}

void Close(Input& input)
{
    if(!input.handle) return;
    waveInReset(input.handle);
    for(int idx=0;idx<2;++idx) { WaveBuffer& buffer=input.buffers[idx]; waveInUnprepareHeader(input.handle,&buffer.header,sizeof(WAVEHDR)); }
    waveInClose(input.handle);
    input.handle=0;
}

void Close(Output& output)
{
    if(!output.handle) return;
    waveOutReset(output.handle);
    for(int idx=0;idx<2;++idx) { WaveBuffer& buffer=output.buffers[idx]; waveOutUnprepareHeader(output.handle,&buffer.header,sizeof(WAVEHDR)); }
    waveOutClose(output.handle);
    output.handle=0;
}

template<class DeviceType,class OpenFunction,class PrepareFunction>
int Open(DeviceType& device,int id,OpenFunction open,PrepareFunction prepare)
{
    WAVEFORMATEX format={WAVE_FORMAT_PCM,1,11025,22050,2,16,0};
    if(open(&device.handle,id,&format,0,0,0)!=MMSYSERR_NOERROR) return -1;
    for(int idx=0;idx<2;++idx) {
        WaveBuffer& buffer=device.buffers[idx];
        buffer.header.lpData=reinterpret_cast<char*>(buffer.samples);
        buffer.header.dwBufferLength=sizeof(buffer.samples);
        buffer.header.dwFlags=0;
        buffer.header.dwLoops=0;
        if(prepare(device.handle,&buffer.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR) {
            Close(device);
            return -2;
        }
    }
    device.volume=-1;
    device.device=id;
    return 0;
}

template<class DeviceType>
int QueryDevice(DeviceType& device,int index)
{
    if(index==-1) return device.count;
    if(index<0 || index>=device.count) return -1;
    return reinterpret_cast<int>(device.capabilities[index].szPname);
}

void ReceiveVoice(const char* name,const Packet* packet,Headset* headset)
{
    TalkerList& list=*headset->talkers;
    for(int i=0;i<list.count;++i) {
        Talker& talker=list.Entries()[i];
        if(std::strncmp(talker.name,name,sizeof(talker.name))) continue;
        talker.sequence=packet->frame.sequence;
        const int next=list.mixer->Add(codec,*packet,talker.next,1u<<i);
        if(next>=0) talker.next=next;
        return;
    }
}

void SetTalker(const char* name,Headset* headset,int enabled)
{
    TalkerList& list=*headset->talkers;
    for(int i=0;i<list.count;++i) {
        Talker& talker=list.Entries()[i];
        if(enabled) {
            if(!talker.name[0] && !talker.name[1] && !talker.name[2] && !talker.name[3]) {
                CopyLobbyText(talker.name,sizeof(talker.name),name);
                return;
            }
        } else if(!std::memcmp(talker.name,name,sizeof(talker.name))) {
            std::memset(talker.name,0,sizeof(talker.name));
            return;
        }
    }
}

void SubmitVoice(const char* name,const Packet* packet,Headset* headset)
{
    if(headset->output.active) ReceiveVoice(name,packet,headset);
}

void Play(Headset& headset)
{
    Output& output=headset.output;
    if(!output.handle || output.active!=1) return;
    if(output.volume!=output.targetVolume) {
        const DWORD value=static_cast<DWORD>(output.targetVolume*65535/100);
        if(!waveOutSetVolume(output.handle,(value<<16)|value)) output.volume=output.targetVolume;
    }
    MMTIME position={};
    position.wType=TIME_BYTES;
    if(!waveOutGetPosition(output.handle,&position,sizeof(position)) &&
       static_cast<int>(position.u.cb-output.position)>0) return;
    if(headset.mixer->Mix(headset.samples)!=static_cast<int>(sizeof(headset.samples))) {
        std::memset(headset.samples,0,sizeof(headset.samples)/4);
        return;
    }
    WaveBuffer& buffer=output.buffers[output.next];
    std::memcpy(buffer.samples,headset.samples,sizeof(headset.samples));
    if(!waveOutWrite(output.handle,&buffer.header,sizeof(buffer.header))) {
        output.position+=sizeof(buffer.samples);
        output.next^=1;
    }
}

void Capture(Headset& headset,int frame)
{
    Input& input=headset.input;
    if(!input.handle) return;
    if(input.active==1) {
        if(!headset.microphone) {
            waveInStop(input.handle);
            input.active=0;
        }
        MMTIME position={};
        position.wType=TIME_BYTES;
        waveInGetPosition(input.handle,&position,sizeof(position));
        WaveBuffer& buffer=input.buffers[input.next];
        std::memcpy(headset.samples,buffer.samples,sizeof(headset.samples));
        if(waveInAddBuffer(input.handle,&buffer.header,sizeof(buffer.header))) return;
        input.next^=1;
        input.position+=sizeof(buffer.samples);
        Packet& packet=headset.capture;
        const int length=codec.Encode(packet.frame.data,headset.samples,samplesPerFrame);
        if(!headset.loopback) {
            headset.transmit(packet.frame.data,length,headset.owner,headset.sequence++);
            headset.lastFrame=frame;
        } else {
            packet.length=length;
            ++packet.frame.sequence;
            ReceiveVoice("",&packet,&headset);
        }
    } else if(headset.microphone==1) {
        if(!waveInStart(input.handle)) input.active=1;
        for(int idx=0;idx<2;++idx) { WaveBuffer& buffer=input.buffers[idx]; waveInAddBuffer(input.handle,&buffer.header,sizeof(WAVEHDR)); }
        input.next=0;
        input.position=0;
        codec.predictor=Predictor();
    }
}

DatagramSocket* CreateSocket(int port)
{
    void* memory=NetAlloc(sizeof(DatagramSocket));
    if(!memory) return 0;
    DatagramSocket* result=::new(memory) DatagramSocket;
    std::memset(result,0,sizeof(*result));
    result->handle=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    result->bound.sin_family=AF_INET;
    result->bound.sin_port=htons(static_cast<unsigned short>(port));
    if(result->handle==INVALID_SOCKET ||
       bind(result->handle,reinterpret_cast<sockaddr*>(&result->bound),sizeof(result->bound))==SOCKET_ERROR) {
        if(result->handle!=INVALID_SOCKET) closesocket(result->handle);
        NetFree(result);
        return 0;
    }
    u_long enabled=1;
    ioctlsocket(result->handle,FIONBIO,&enabled);
    return result;
}

void CloseSocket(VoipRefT& voice)
{
    if(!voice.socket) return;
    closesocket(voice.socket->handle);
    NetFree(voice.socket);
    voice.socket=0;
}

void Send(DatagramSocket* socket,const Endpoint& target,const void* data,int length)
{
    if(!socket || !target.address) return;
    sockaddr_in address={};
    address.sin_family=AF_INET;
    address.sin_addr.s_addr=target.address;
    address.sin_port=static_cast<unsigned short>(target.port);
    sendto(socket->handle,static_cast<const char*>(data),length,0,
           reinterpret_cast<const sockaddr*>(&address),sizeof(address));
}

void Speakers(VoipRefT& voice,unsigned int mask)
{
    if(voice.speaker==mask) return;
    for(int index=0;index<voice.maximum;++index) {
        const unsigned int bit=1u<<index;
        if(!((voice.speaker^mask)&bit)) continue;
        Peer& peer=voice.peers[index];
        const bool enabled=(mask&bit)!=0;
        if(!peer.state && enabled) mask&=~bit;
        else voice.onSpeaker(peer.name,voice.context,enabled?1:0);
    }
    voice.speaker=mask;
}

void Disconnect(VoipRefT& voice,int slot)
{
    int remaining=0;
    for(int i=0;i<voice.maximum;++i) {
        Peer& peer=voice.peers[i];
        if(!peer.state) continue;
        if(i!=slot && slot!=-2) { ++remaining; continue; }
        Send(voice.socket,peer.remote,"DSC",4);
        voice.microphone&=~(1u<<i);
        Speakers(voice,voice.speaker&~(1u<<i));
        peer=Peer();
        peer.status=128;
        voice.localStatus&=~256u;
    }
    if(!remaining) CloseSocket(voice);
}

int SelectPeer(VoipRefT& voice,int slot,const char* name)
{
    int freeSlot=-1;
    for(int i=0;i<voice.maximum;++i) {
        Peer& peer=voice.peers[i];
        if(peer.state && !std::strncmp(peer.name,name,sizeof(peer.name))) return -1;
        if(!peer.state && freeSlot<0) freeSlot=i;
    }
    if(slot==-1) return freeSlot;
    if(slot<0 || slot>=voice.maximum) return -1;
    if(voice.peers[slot].state) Disconnect(voice,slot);
    return slot;
}

void Activate(VoipRefT& voice,int index)
{
    Peer& peer=voice.peers[index];
    peer.status=1;
    peer.state=2;
    const unsigned int bit=1u<<index;
    voice.microphone|=bit;
    Speakers(voice,voice.speaker|bit);
}

void FlushVoice(VoipRefT& voice,Peer& peer,int sequence,DWORD now)
{
    Packet& packet=peer.outgoing;
    if(packet.frame.count!=1 && (!packet.frame.count || static_cast<int>(now-peer.lastSend)<100)) return;
    if(peer.microphone) {
        packet.frame.sequence=static_cast<unsigned char>(sequence);
        Send(voice.socket,peer.remote,&packet.frame,packet.length+6);
        peer.lastVoice=peer.lastSend=now;
        voice.localStatus|=256;
    }
    packet.frame.count=0;
    packet.length=0;
}

void Transmit(const unsigned char* samples,int length,VoipRefT* voice,int sequence)
{
    if(voice->active!=1) return;
    for(int i=0;i<voice->maximum;++i) {
        Peer& peer=voice->peers[i];
        if(peer.state!=2 || !(voice->microphone&(1u<<i))) continue;
        Packet& packet=peer.outgoing;
        if(length<0 || length>maxPayload-packet.length) continue;
        std::memcpy(packet.frame.data+packet.length,samples,length);
        packet.length+=length;
        if(++packet.frame.count==1) FlushVoice(*voice,peer,sequence,GetTickCount());
    }
}

void UpdatePeer(VoipRefT& voice,int index,DWORD now)
{
    Peer& peer=voice.peers[index];
    if(!peer.state) return;
    if(now-peer.lastSend>500) {
        if(peer.state==1) {
            struct Greeting { char tag[4],name[20]; unsigned char received; } greeting={};
            std::memcpy(greeting.tag,"COb",4);
            greeting.tag[3]=static_cast<char>(voice.active);
            std::memcpy(greeting.name,voice.name,sizeof(greeting.name));
            greeting.received=peer.packetsReceived>0?1:0;
            Send(voice.socket,peer.remote,&greeting,sizeof(greeting));
        } else {
            char ping[]="PNG";
            ping[3]=static_cast<char>(voice.active);
            Send(voice.socket,peer.remote,ping,sizeof(ping));
            voice.localStatus&=~256u;
        }
        peer.lastSend=now;
    }
    FlushVoice(voice,peer,0,now);
    const int timeout=peer.state==2?voice.timeout:10000;
    if(static_cast<int>(now-peer.lastReceive)>timeout) Disconnect(voice,index);
    if(peer.status&2) voice.receiving|=1u<<index;
}

void ProcessDatagram(VoipRefT& voice,int index,const Endpoint& source,const Packet& packet,int length)
{
    Peer& peer=voice.peers[index];
    const DWORD now=GetTickCount();
    ++peer.packetsReceived;
    peer.bytesReceived+=length;
    if(peer.remote.port!=source.port) {
        peer.remote.port=source.port;
        peer.packetsReceived=0;
    }
    const char* tag=packet.frame.tag;
    if(!std::memcmp(tag,"COb",3) && length>=25) {
        const char* name=reinterpret_cast<const char*>(&packet.frame)+sizeof(packet.frame.tag);
        std::memcpy(peer.name,name,sizeof(peer.name));
        peer.microphone=static_cast<unsigned char>(tag[3]);
        if(name[sizeof(peer.name)] && peer.state==1) Activate(voice,index);
    } else if(!std::memcmp(tag,"PNG",3)) {
        if(peer.state==1) {
            Activate(voice,index);
            peer.microphone=static_cast<unsigned char>(tag[3]);
        }
        peer.status&=~10u;
        if(peer.microphone && voice.active) peer.status|=4;
        peer.lastReceive=now;
    } else if(!std::memcmp(tag,"MIC",3) && length>=6) {
        if(peer.state==1) Activate(voice,index);
        peer.status|=14;
        peer.lastReceive=now;
        if(voice.speaker&(1u<<index)) voice.onVoice(peer.name,&packet,voice.context);
    } else if(!std::memcmp(tag,"DSC",3)) Disconnect(voice,index);
}

int Receive(VoipRefT& voice)
{
    if(!voice.socket) return 0;
    Packet packet={};
    sockaddr_in address={};
    int addressSize=sizeof(address);
    const int length=recvfrom(voice.socket->handle,reinterpret_cast<char*>(&packet.frame),maxPayload+4,0,
                              reinterpret_cast<sockaddr*>(&address),&addressSize);
    if(length<4) return length;
    packet.length=length-6;
    const Endpoint source={address.sin_addr.s_addr,address.sin_port};
    for(int i=0;i<voice.maximum;++i) {
        const Endpoint& other=voice.peers[i].source;
        if(other.address==source.address && other.port==source.port) {
            ProcessDatagram(voice,i,source,packet,length);
            return length;
        }
    }
    if(!std::memcmp(packet.frame.tag,"COb",3) && length>=25) {
        const char* name=reinterpret_cast<const char*>(&packet.frame)+sizeof(packet.frame.tag);
        for(int i=0;i<voice.maximum;++i) {
            Peer& peer=voice.peers[i];
            if(std::strncmp(peer.name,name,sizeof(peer.name))) continue;
            peer.source=source;
            ProcessDatagram(voice,i,source,packet,length);
            break;
        }
    } else if(std::memcmp(packet.frame.tag,"DSC",3)) Send(voice.socket,source,"DSC",4);
    return length;
}

DWORD WINAPI Worker(void* context)
{
    VoipRefT& voice=*static_cast<VoipRefT*>(context);
    int frame=0;
    while(voice.run==0) Sleep(20);
    while(voice.run==1) {
        {
            ModemNetwork::Lock guard(voice.lock);
            while(Receive(voice)>0) {}
            const DWORD now=GetTickCount();
            for(int i=0;i<voice.maximum;++i) UpdatePeer(voice,i,now);
            Play(*voice.headset);
            Capture(*voice.headset,frame++);
        }
        Sleep(20);
    }
    voice.worker=0;
    return 0;
}

void DestroyHeadset(Headset* headset)
{
    Close(headset->output);
    Close(headset->input);
    if(headset->talkers) NetFree(headset->talkers);
    if(headset->mixer) {
        if(headset->mixer->data[0]) NetFree(headset->mixer->data[0]);
        NetFree(headset->mixer);
    }
    NetFree(headset);
}

Headset* CreateHeadset(VoipRefT* voice,int maximum)
{
    void* storage=NetAlloc(sizeof(Headset));
    if(!storage) return 0;
    Headset* headset=::new(storage) Headset;
    std::memset(headset,0,sizeof(*headset));
    void* mix=NetAlloc(sizeof(Mixer));
    if(!mix) { DestroyHeadset(headset); return 0; }
    headset->mixer=::new(mix) Mixer;
    std::memset(headset->mixer,0,sizeof(*headset->mixer));
    headset->mixer->samples=samplesPerFrame;
    int* data=static_cast<int*>(NetAlloc(2*samplesPerFrame*sizeof(int)));
    if(!data) { DestroyHeadset(headset); return 0; }
    std::memset(data,0,2*samplesPerFrame*sizeof(int));
    headset->mixer->data[0]=data;
    headset->mixer->data[1]=data+samplesPerFrame;
    void* talkers=NetAlloc(static_cast<int>(sizeof(TalkerList)+maximum*sizeof(Talker)));
    if(!talkers) { DestroyHeadset(headset); return 0; }
    headset->talkers=::new(talkers) TalkerList;
    headset->talkers->mixer=headset->mixer;
    headset->talkers->count=maximum;
    for(int i=0;i<maximum;++i) {
        Talker* entry=::new(headset->talkers->Entries()+i) Talker;
        std::memset(entry,0,sizeof(*entry));
    }
    headset->owner=voice;
    headset->transmit=&Transmit;
    headset->channels=maximum;
    headset->input.device=headset->input.requested=-1;
    headset->output.device=headset->output.requested=-1;
    headset->output.targetVolume=90;
    Enumerate(*headset);
    return headset;
}

void Destroy(VoipRefT* voice)
{
    if(voice->headset) DestroyHeadset(voice->headset);
    if(voice->peers) NetFree(voice->peers);
    CloseSocket(*voice);
    DeleteCriticalSection(&voice->lock);
    voice->~VoipRefT();
    NetFree(voice);
}
}

extern "C" VoipRefT* VoipStartup(int maximum)
{
    using namespace VoiceNetwork;
    if(currentVoice || maximum<0 || maximum>maxChannels) return 0;
    void* storage=NetAlloc(sizeof(VoipRefT));
    if(!storage) return 0;
    VoipRefT* voice=::new(storage) VoipRefT;
    std::memset(voice,0,sizeof(*voice));
    InitializeCriticalSection(&voice->lock);
    voice->peers=static_cast<Peer*>(NetAlloc(static_cast<int>(maximum*sizeof(Peer))));
    if(!voice->peers) { Destroy(voice); return 0; }
    for(int i=0;i<maximum;++i) {
        Peer* entry=::new(voice->peers+i) Peer;
        std::memset(entry,0,sizeof(*entry));
    }
    voice->maximum=maximum;
    voice->timeout=15000;
    voice->headset=CreateHeadset(voice,maximum);
    if(!voice->headset) { Destroy(voice); return 0; }
    codec.Initialize(maximum);
    voice->onVoice=&SubmitVoice;
    voice->onSpeaker=&SetTalker;
    voice->context=voice->headset;
    voice->run=0;
    HANDLE worker=CreateThread(0,0,&Worker,voice,0,&voice->threadId);
    if(!worker) { Destroy(voice); return 0; }
    voice->worker=worker;
    SetThreadPriority(worker,THREAD_PRIORITY_HIGHEST);
    voice->run=1;
    currentVoice=voice;
    return voice;
}

extern "C" VoipRefT* VoipGetRef()
{
    return VoiceNetwork::currentVoice;
}

extern "C" void VoipSetLocalUser(VoipRefT* voice,const char* name)
{
    ModemNetwork::Lock guard(voice->lock);
    std::memset(voice->name,0,sizeof(voice->name));
    CopyLobbyText(voice->name,sizeof(voice->name),name);
}

void ReleaseVoiceTransport(VoipRefT* voice)
{
    if(!VoiceNetwork::currentVoice || !voice) return;
    HANDLE worker=voice->worker;
    voice->run=-1;
    while(voice->worker) Sleep(20);
    if(worker) CloseHandle(worker);
    VoiceNetwork::Destroy(voice);
    VoiceNetwork::currentVoice=0;
}

int ConnectVoiceTransportPeer(VoipRefT* voice,int slot,const char* name,unsigned int address,int remotePort,int localPort)
{
    if(!voice) return -1;
    ModemNetwork::Lock guard(voice->lock);
    voice->localStatus=32;
    voice->active=1;
    if(!name) name="";
    if(!voice->socket) {
        voice->socket=VoiceNetwork::CreateSocket(localPort);
        if(!voice->socket) return -1;
        voice->port=localPort;
    }
    if(voice->port!=localPort) return -2;
    const int index=VoiceNetwork::SelectPeer(*voice,slot,name);
    if(index<0) return -3;
    VoiceNetwork::Peer& peer=voice->peers[index];
    peer=VoiceNetwork::Peer();
    peer.remote.address=htonl(address);
    peer.remote.port=htons(static_cast<unsigned short>(remotePort));
    peer.state=1;
    peer.lastReceive=GetTickCount();
    CopyFixedNetworkField(peer.name,name,sizeof(peer.name));
    std::memcpy(peer.outgoing.frame.tag,"MIC",4);
    return index;
}

void DisconnectVoiceTransportPeer(VoipRefT* voice,int index)
{
    if(!voice) return;
    ModemNetwork::Lock guard(voice->lock);
    VoiceNetwork::Disconnect(*voice,index);
}

int GetVoiceTransportPeerState(VoipRefT* voice,int index)
{
    if(!voice || !voice->peers) return INT_MIN;
    ModemNetwork::Lock guard(voice->lock);
    if(index==-2) {
        unsigned int status=0;
        for(int i=0;i<voice->maximum;++i) status|=voice->peers[i].status;
        return static_cast<int>(status);
    }
    return index>=0 && index<voice->maximum?static_cast<int>(voice->peers[index].status):INT_MIN;
}

int ReadVoiceTransportStatus(VoipRefT* voice,int selector,int index)
{
    if(!voice) return -1;
    ModemNetwork::Lock guard(voice->lock);
    switch(selector) {
    case 0x6D696372: return static_cast<int>(voice->microphone);
    case 0x736F636B: return voice->socket?static_cast<int>(voice->socket->handle):0;
    case 0x69646576: return VoiceNetwork::QueryDevice(voice->headset->input,index);
    case 0x6F646576: return VoiceNetwork::QueryDevice(voice->headset->output,index);
    default: return -1;
    }
}

void ConfigureVoiceTransport(VoipRefT* voice,int selector,int value)
{
    if(!voice) return;
    ModemNetwork::Lock guard(voice->lock);
    VoiceNetwork::Headset& headset=*voice->headset;
    switch(selector) {
    case 0x74696D65: voice->timeout=value; break;
    case 0x6D696372: headset.microphone=static_cast<unsigned char>(value); break;
    case 0x6C6F6F70: headset.loopback=static_cast<unsigned char>(value); break;
    case 0x7175616C:
        if(VoiceNetwork::codec.control) VoiceNetwork::codec.control(&VoiceNetwork::codec,selector,value);
        break;
    case 0x69646576:
        if(headset.output.requested!=value) {
            VoiceNetwork::Close(headset.input);
            if(!VoiceNetwork::Open(headset.input,value,&waveInOpen,&waveInPrepareHeader)) headset.input.requested=value;
        }
        break;
    case 0x6F646576:
        if(headset.output.requested!=value) {
            headset.output.requested=value;
            VoiceNetwork::Close(headset.output);
            if(!VoiceNetwork::Open(headset.output,value,&waveOutOpen,&waveOutPrepareHeader)) headset.output.active=1;
        }
        break;
    }
}
