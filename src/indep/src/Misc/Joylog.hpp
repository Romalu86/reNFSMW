#pragma once
#include <cstdlib>

// PC channel values: the executable contains QUEUEDFILENAME at index 7.
// The corresponding PS2 enum has no such entry; raw aliases remain in evidence.
enum JoylogChannel
{
    JOYLOG_CHANNEL_NONE = 0,
    JOYLOG_CHANNEL_CONFIG = 1,
    JOYLOG_CHANNEL_JOYEVENTS = 2,
    JOYLOG_CHANNEL_TIMESTEP = 3,
    JOYLOG_CHANNEL_CHECKSUM = 4,
    JOYLOG_CHANNEL_LOOP_COUNTER = 5,
    JOYLOG_CHANNEL_QUEUEDFILE_STATUS = 6,
    JOYLOG_CHANNEL_QUEUEDFILENAME = 7,
    JOYLOG_CHANNEL_MOVIE_PLAYER_STATUS = 8,
    JOYLOG_CHANNEL_MEMORY_CARD = 9,
    JOYLOG_CHANNEL_RANDOM = 10,
    JOYLOG_CHANNEL_PRINTF = 11,
    JOYLOG_CHANNEL_SOUND_LOADING = 12,
    JOYLOG_CHANNEL_PATHFINDER_TIMEOUT = 13,
    JOYLOG_NUM_CHANNELS = 14
};

struct JoylogBufferEntry
{
    int ChannelNumber;
    int DataSize;
    unsigned long Data;
};

class JoylogBuffer
{
    long CurrentPosition;
    long NumBytesInBuffer;
    long CurrentLoadPosition;
    long BufferStartPosition;
    long TopPosition;
    char Filename[260];
    unsigned char Buffer[16384];
    int AddEntry(JoylogBufferEntry* entry, int position);
    int GetEntry(JoylogBufferEntry* entry, int position);
public:
    static void* operator new(std::size_t size) throw() { return std::malloc(size); }
    static void operator delete(void* storage) throw() { std::free(storage); }
    static void* operator new(std::size_t size, const char*, int) throw() { return std::malloc(size); }
    static void operator delete(void* storage, const char*, int) throw() { std::free(storage); }
    JoylogBuffer(const char* filename, int size);
    char* GetFilename() { return Filename; }
    void AddData(int data, int bits, int channel);
    unsigned long GetData(int bits, int channel);
    int GetTotalSize() { return TopPosition; }
    void SaveBuffer();
    void LoadBuffer(int position);
    int IsMoreData() { return CurrentPosition < TopPosition; }
    void PrintNearbyJoylogEntries(int position);
    int GetPosition() { return CurrentPosition; }
    void SetPosition(int position);
    static int GetEntry(JoylogBufferEntry* entry, unsigned char* buffer);
};

class Joylog
{
    static int ReplayingFlag;
    static int CapturingFlag;
    static JoylogBuffer* pReplayingBuffer;
    static JoylogBuffer* pCapturingBuffer;
    static long ReadAheadBufferSize;
    static long ReadAheadBufferPos;
    static unsigned char* ReadAheadBuffer;
    static int JuiceReplayFlag;
public:
    static int IsReplaying();
    static bool ReplayActive() { return ReplayingFlag != 0; }
    static void Capture(int data, int bits, JoylogChannel channel)
    {
        if (CapturingFlag)
            pCapturingBuffer->AddData(data, bits, channel);
    }
    static unsigned long IsCapturing();
    static unsigned long GetData(int bits, JoylogChannel channel);
    static long GetSignedData(int bits, JoylogChannel channel);
    static float GetData(JoylogChannel channel)
    {
        unsigned long data = GetData(32, channel);
        return *reinterpret_cast<float*>(&data);
    }
    static void GetData(void* destination, int bytes, JoylogChannel channel);
    static void AddData(int data, int bits, JoylogChannel channel);
    static void AddData(float data, JoylogChannel channel)
    {
        AddData(*reinterpret_cast<int*>(&data), 32, channel);
    }
    static void AddData(const void* data, int bytes, JoylogChannel channel);
    static unsigned long AddOrGetData(unsigned int data, int bits, JoylogChannel channel);
    static long AddOrGetSignedData(int data, int bits, JoylogChannel channel);
    static float AddOrGetData(float data, JoylogChannel channel);
    static void AddOrGetData(char* text, JoylogChannel channel);
    static void AddOrGetData(unsigned short* text, JoylogChannel channel);
    static void VerifyData(int data, int bits, JoylogChannel channel);
    static void Init();
    static void Save();
    static void StopReplaying();
    static void SetChecksumError();
    static void PrintNearbyJoylogEntries(int position);
    static void Suspend();
    static void Resume();
    static int GetPosition();
    static void SetPosition(int position);
    static void LoadReadAheadBuffer();
    static void FreeReadAheadBuffer();
    static int ReadAheadFromChannel(void* destination, int bytes, int channel);
    static void RewindReadAheadBuffer();
    static unsigned long IsJuiceReplay();
    static void SetJuiceReplay(int value);
};

extern int EnableJoylog;
extern int SaveJoylog;
char* GetJoylogChannelName(int channel);
int GetJoylogChannelRepeatCount(int channel);
bool JoylogPutStringFunction(int terminal_channel, const char* text);
void DumpJoylogPrint();
void WriteJoylogFileHeader();
void InitJoylog();
void ServiceJoylog();
void EmergencySaveJoylog();
