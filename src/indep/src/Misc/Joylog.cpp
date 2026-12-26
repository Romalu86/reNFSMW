#include "../Identifiers/CommonValues.hpp"
#include "Joylog.hpp"
#include "JoylogInline.hpp"
#include "bFileInternal.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include <cstdlib>

struct JoylogChannelInfo
{
    JoylogChannel ChannelNumber;
    char* Name;
    signed char YieldRepeatCount;
    signed char ReadAheadOnly;
};

JoylogChannelInfo NFSJoylogChannelInfoTable[JOYLOG_NUM_CHANNELS] =
{
    {JOYLOG_CHANNEL_NONE, const_cast<char*>("JOYLOG_CHANNEL_NONE"), 0, 0},
    {JOYLOG_CHANNEL_CONFIG, const_cast<char*>("JOYLOG_CHANNEL_CONFIG"), 0, 0},
    {JOYLOG_CHANNEL_JOYEVENTS, const_cast<char*>("JOYLOG_CHANNEL_JOYEVENTS"), 0, 0},
    {JOYLOG_CHANNEL_TIMESTEP, const_cast<char*>("JOYLOG_CHANNEL_TIMESTEP"), 16, 0},
    {JOYLOG_CHANNEL_CHECKSUM, const_cast<char*>("JOYLOG_CHANNEL_CHECKSUM"), 0, 0},
    {JOYLOG_CHANNEL_LOOP_COUNTER, const_cast<char*>("JOYLOG_CHANNEL_LOOP_COUNTER"), 0, 0},
    {JOYLOG_CHANNEL_QUEUEDFILE_STATUS, const_cast<char*>("JOYLOG_CHANNEL_QUEUEDFILE_STATUS"), 16, 0},
    {JOYLOG_CHANNEL_QUEUEDFILENAME, const_cast<char*>("JOYLOG_CHANNEL_QUEUEDFILENAME"), 0, 0},
    {JOYLOG_CHANNEL_MOVIE_PLAYER_STATUS, const_cast<char*>("JOYLOG_CHANNEL_MOVIE_PLAYER_STATUS"), 0, 0},
    {JOYLOG_CHANNEL_MEMORY_CARD, const_cast<char*>("JOYLOG_CHANNEL_MEMORY_CARD"), 0, 0},
    {JOYLOG_CHANNEL_RANDOM, const_cast<char*>("JOYLOG_CHANNEL_RANDOM"), 0, 0},
    {JOYLOG_CHANNEL_PRINTF, const_cast<char*>("JOYLOG_CHANNEL_PRINTF"), 0, 1},
    {JOYLOG_CHANNEL_SOUND_LOADING, const_cast<char*>("JOYLOG_CHANNEL_SOUND_LOADING"), 0, 0},
    {JOYLOG_CHANNEL_PATHFINDER_TIMEOUT, const_cast<char*>("JOYLOG_CHANNEL_PATHFINDER_TIMEOUT"), 0, 0}
};

#pragma bss_seg(push, ".bss$W51")
int EnableJoylog;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$317")
int SaveJoylog;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(push, ".bss$J01")
int CurrentJoylogThrottleBuffer;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$J02")
int JoylogThrottleCounter[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$J03")
int JoylogThrottleTicks[2];
#pragma bss_seg(pop)
#pragma bss_seg(".bss$319")
int Joylog::ReplayingFlag;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$320")
int Joylog::CapturingFlag;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$321")
JoylogBuffer* Joylog::pReplayingBuffer;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$322")
JoylogBuffer* Joylog::pCapturingBuffer;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$323")
long Joylog::ReadAheadBufferSize;
#pragma bss_seg(MW_ZERO_SECTION)
long Joylog::ReadAheadBufferPos = 0;
#pragma bss_seg(".bss$325")
unsigned char* Joylog::ReadAheadBuffer;
#pragma bss_seg(MW_ZERO_SECTION)

static char changelistText[] = "193669 193671 193675 193772...";
#pragma data_seg(".data$072")
char* BuildVersionChangelistName = changelistText;
#pragma data_seg()
void LoadConfigItems();
void SaveConfigItems();
void bRefreshTweaker();

char* GetJoylogChannelName(int channel_number)
{
    return NFSJoylogChannelInfoTable[channel_number].Name;
}

int GetJoylogChannelRepeatCount(int channel_number)
{
    return NFSJoylogChannelInfoTable[channel_number].YieldRepeatCount;
}

JoylogBuffer::JoylogBuffer(const char* filename, int top_position)
{
    TopPosition = top_position;
    bStrCpy(Filename, filename);
    CurrentPosition = 0;
    NumBytesInBuffer = 0;
    CurrentLoadPosition = 0;
    BufferStartPosition = 0;
    std::memset(Buffer, 0, sizeof(Buffer));
}

void JoylogBuffer::SaveBuffer()
{
    int bytes = CurrentPosition - BufferStartPosition;
    if (bytes > 0)
    {
        bAppendToFile(Filename, Buffer, bytes);
        BufferStartPosition = CurrentPosition;
        NumBytesInBuffer = 0;
    }
}

void JoylogBuffer::LoadBuffer(int position)
{
    int bytes = TopPosition - position;
    CurrentPosition = position;
    if (bytes > 16384)
        bytes = 16384;
    if (bytes <= 0)
        return;
    bFile* file = bOpen(Filename, BOPEN_MODE_READONLY, 1);
    bSeek(file, CurrentPosition, 0);
    bReadAsync(file, Buffer, bytes, 0, 0);
    bWaitUntilAsyncDone(file);
    bClose(file);
    BufferStartPosition = CurrentPosition;
    CurrentLoadPosition = CurrentPosition + bytes;
}

void THREAD_yield(int ticks);

void JoylogBuffer::AddData(int data, int data_size, int channel_number)
{
    JoylogBufferEntry entry;
    entry.Data = data;
    entry.DataSize = (data_size + 7) >> 3;
    entry.ChannelNumber = channel_number;
    JoylogThrottleCounter[CurrentJoylogThrottleBuffer] += entry.DataSize;
    if (JoylogThrottleCounter[CurrentJoylogThrottleBuffer] > 2048)
    {
        if (bGetTickerDifference(JoylogThrottleTicks[CurrentJoylogThrottleBuffer]) < 30.0f)
        {
            while (bGetTickerDifference(JoylogThrottleTicks[CurrentJoylogThrottleBuffer]) < 30.0f)
                THREAD_yield(1);
        }
        CurrentJoylogThrottleBuffer ^= 1;
        JoylogThrottleCounter[CurrentJoylogThrottleBuffer] = 0;
        JoylogThrottleTicks[CurrentJoylogThrottleBuffer] = bGetTicker();
    }
    CurrentPosition = AddEntry(&entry, CurrentPosition);
    NumBytesInBuffer = CurrentPosition - BufferStartPosition;
    TopPosition = CurrentPosition;
    if (BufferStartPosition - CurrentPosition + 16384 < 256)
        SaveBuffer();
}

unsigned long JoylogBuffer::GetData(int data_size, int channel_number)
{
    int original_position = CurrentPosition;
    JoylogBufferEntry entry;
    do
    {
        if (CurrentLoadPosition - CurrentPosition < 256 && CurrentLoadPosition != TopPosition)
            LoadBuffer(CurrentPosition);
        CurrentPosition = GetEntry(&entry, CurrentPosition);
    } while (NFSJoylogChannelInfoTable[entry.ChannelNumber].ReadAheadOnly);

    int next_position = CurrentPosition;
    while (next_position < TopPosition)
    {
        if (CurrentLoadPosition - CurrentPosition < 256 && CurrentLoadPosition != TopPosition)
            LoadBuffer(CurrentPosition);
        JoylogBufferEntry next;
        next_position = GetEntry(&next, next_position);
        if (!NFSJoylogChannelInfoTable[next.ChannelNumber].ReadAheadOnly)
            break;
        CurrentPosition = next_position;
    }
    if (entry.ChannelNumber != channel_number)
    {
        PrintNearbyJoylogEntries(original_position);
        bBreak();
        CurrentPosition = TopPosition;
    }
    return entry.Data;
}

int JoylogBuffer::AddEntry(JoylogBufferEntry* entry, int position)
{
    unsigned char* destination = Buffer + position - BufferStartPosition;
    *destination++ = static_cast<unsigned char>((entry->DataSize << 4) + entry->ChannelNumber);
    unsigned long data = entry->Data;
    for (int i = 0; i < entry->DataSize; ++i)
    {
        destination[i] = static_cast<unsigned char>(data);
        data >>= 8;
    }
    return position + entry->DataSize + 1;
}

int JoylogBuffer::GetEntry(JoylogBufferEntry* entry, int position)
{
    const int offset = position - BufferStartPosition;
    unsigned char* data = Buffer + offset;
    return GetEntry(entry, data) + position;
}

int JoylogBuffer::GetEntry(JoylogBufferEntry* entry, unsigned char* buffer)
{
    entry->DataSize = *buffer >> 4;
    entry->ChannelNumber = *buffer++ & 15;
    unsigned long data = 0;
    for (int i = entry->DataSize - 1; i >= 0; --i)
        data = (data << 8) | buffer[i];
    entry->Data = data;
    return entry->DataSize + 1;
}

void JoylogBuffer::PrintNearbyJoylogEntries(int error_pos)
{
    int position = BufferStartPosition;
    while (position < TopPosition && position < CurrentPosition + 40 &&
           (!CurrentLoadPosition || position < CurrentLoadPosition))
    {
        const unsigned char header = Buffer[position - BufferStartPosition];
        position += (header >> 4) + 1;
    }
}

void Joylog::StopReplaying()
{
    if (ReplayingFlag)
    {
        pReplayingBuffer = 0;
        ReplayingFlag = 0;
    }
}

void Joylog::PrintNearbyJoylogEntries(int error_pos)
{
    if (pReplayingBuffer)
        pReplayingBuffer->PrintNearbyJoylogEntries(error_pos);
    if (pCapturingBuffer)
        pCapturingBuffer->PrintNearbyJoylogEntries(error_pos);
}

int Joylog::GetPosition()
{
    return CapturingFlag ? pCapturingBuffer->GetPosition() : 0;
}

void Joylog::LoadReadAheadBuffer()
{
    ReadAheadBuffer = static_cast<unsigned char*>(bGetFile(pReplayingBuffer->GetFilename(),
        reinterpret_cast<int*>(&ReadAheadBufferSize), 64));
}

int Joylog::ReadAheadFromChannel(void* destination, int size, int channel_number)
{
    int count = 0;
    while (count < size && ReadAheadBufferPos < ReadAheadBufferSize)
    {
        JoylogBufferEntry entry;
        ReadAheadBufferPos += JoylogBuffer::GetEntry(&entry, ReadAheadBuffer + ReadAheadBufferPos);
        if (entry.ChannelNumber == channel_number)
        {
            for (int i = 0; i < entry.DataSize; ++i)
                static_cast<unsigned char*>(destination)[count++] =
                    static_cast<unsigned char>(entry.Data >> ((i * 8) & 31));
        }
    }
    return count;
}

void Joylog::FreeReadAheadBuffer()
{
    bFree(ReadAheadBuffer);
    ReadAheadBuffer = 0;
    ReadAheadBufferSize = 0;
}

unsigned long Joylog::GetData(int data_size, JoylogChannel channel_number)
{
    if (!ReplayingFlag)
        return 0;
    unsigned long data = pReplayingBuffer->GetData(data_size, channel_number);
    if (!pReplayingBuffer->IsMoreData())
        StopReplaying();
    return data;
}

long Joylog::GetSignedData(int data_size, JoylogChannel channel_number)
{
    unsigned int shift = 32 - data_size;
    return static_cast<long>(GetData(data_size, channel_number) << shift) >> shift;
}

void Joylog::GetData(void* destination, int data_size_bytes, JoylogChannel channel_number)
{
    for (int i = 0; i < data_size_bytes; ++i)
        static_cast<unsigned char*>(destination)[i] = static_cast<unsigned char>(GetData(8, channel_number));
}

void Joylog::AddData(const void* data, int bytes, JoylogChannel channel)
{
    for (int i = 0; i < bytes; ++i)
        AddData(static_cast<const signed char*>(data)[i], 8, channel);
}

unsigned long Joylog::AddOrGetData(unsigned int data, int data_size, JoylogChannel channel_number)
{
    if (ReplayingFlag)
        data = GetData(data_size, channel_number);
    AddData(data, data_size, channel_number);
    return data;
}

long Joylog::AddOrGetSignedData(int data, int data_size, JoylogChannel channel_number)
{
    if (ReplayingFlag)
        data = GetSignedData(data_size, channel_number);
    AddData(data, data_size, channel_number);
    return data;
}

float Joylog::AddOrGetData(float data, JoylogChannel channel)
{
    if (ReplayingFlag)
        data = GetData(channel);
    if (CapturingFlag)
    {
        union { float value; int bits; } sample;
        sample.value = data;
        pCapturingBuffer->AddData(sample.bits, 32, channel);
    }
    return data;
}

void Joylog::AddOrGetData(char* text, JoylogChannel channel)
{
    if (ReplayingFlag)
    {
        int length = GetData(16, channel);
        int i = 0;
        for (; i < length; ++i)
            text[i] = static_cast<char>(GetData(8, channel));
        text[i] = 0;
    }
    if (CapturingFlag)
    {
        int length = bStrLen(text);
        AddData(length, 16, channel);
        for (int i = 0; i < length; ++i)
            AddData(text[i], 8, channel);
    }
}

void Joylog::AddOrGetData(unsigned short* text, JoylogChannel channel)
{
    if (ReplayingFlag)
    {
        int length = GetData(16, channel);
        int i = 0;
        for (; i < length; ++i)
            text[i] = static_cast<unsigned short>(GetData(16, channel));
        text[i] = 0;
    }
    if (CapturingFlag)
    {
        int length = bStrLen(text);
        AddData(length, 16, channel);
        for (int i = 0; i < length; ++i)
            AddData(text[i], 16, channel);
    }
}

void Joylog::VerifyData(int data, int data_size, JoylogChannel channel_number)
{
    if (CapturingFlag)
        AddData(data, data_size, channel_number);
    else if (ReplayingFlag && GetData(32, channel_number) != static_cast<unsigned long>(data))
        bBreak();
}

void Joylog::Init()
{
    if (!EnableJoylog)
        return;
    char replay_filename[260];
    bStrCpy(replay_filename, "ReplayJoylog.jlg");
    if (replay_filename[0] && bFileExists(replay_filename))
    {

        bOpen(replay_filename, BOPEN_MODE_READONLY, 1);
        int size = bFileSize(replay_filename);
        pReplayingBuffer = new ("JoylogBuffer (Replaying)", 0) JoylogBuffer(replay_filename, size);
        ReplayingFlag = 1;
    }
    else
    {
        pCapturingBuffer = new ("JoylogBuffer", 0) JoylogBuffer("CaptureJoylog.jlg", 0);
        CapturingFlag = 1;
        bFile* file = bOpen("CaptureJoylog.jlg", BOPEN_MODE_WRITE, 1);
        if (file)
            bClose(file);
        else
            CapturingFlag = 0;
    }
}

void Joylog::Save()
{
    if (pCapturingBuffer)
        pCapturingBuffer->SaveBuffer();
}

void Joylog::Suspend() { ReplayingFlag = 0; }
void Joylog::Resume() { ReplayingFlag = 1; }

struct THREAD;
bool THREAD_iscurrent(THREAD* thread);

bool JoylogPutStringFunction(int terminal_channel, const char* text)
{
    if (!THREAD_iscurrent(0))
        goto done;
    {
        const int length = bStrLen(text);
        static int total_captured = 0;
        total_captured += length;
        if (length < JOYLOG_PRINTF_LENGTH_LIMIT)
            Joylog::AddData(text, length + 1, JOYLOG_CHANNEL_PRINTF);
    }
done:
    return false;
}

void DumpJoylogPrint()
{
    Joylog::LoadReadAheadBuffer();
    char string[512];
    int length = 0;
    while (Joylog::ReadAheadFromChannel(&string[length], 1, JOYLOG_CHANNEL_PRINTF))
    {
        if (length == 510)
        {
            length = 511;
            string[length] = 0;
        }
        if (string[length])
            ++length;
        else
            length = 0;
    }
    Joylog::FreeReadAheadBuffer();
}

void WriteJoylogFileHeader()
{
    char changelist_name[512];
    bStrCpy(changelist_name, BuildVersionChangelistName);
    Joylog::AddOrGetData(changelist_name, JOYLOG_CHANNEL_CONFIG);
    if (Joylog::IsReplaying())
        bReleasePrintf("Joylog Changelist: %s\n", changelist_name);
    bReleasePrintf("Changelist: %s\n", BuildVersionChangelistName);
    char build_version_name[64];
    bStrCpy(build_version_name, "PC");
    bStrCat(build_version_name, build_version_name, " Release");
    bStrCat(build_version_name, build_version_name, "Opt");
    if (Joylog::IsCapturing())
        Joylog::AddOrGetData(build_version_name, JOYLOG_CHANNEL_CONFIG);
    else if (Joylog::IsReplaying())
    {
        char joylog_build_version_name[64];
        Joylog::AddOrGetData(joylog_build_version_name, JOYLOG_CHANNEL_CONFIG);
        bReleasePrintf("Joylog Build Version: %s\n", joylog_build_version_name);
        if (bStrICmp(joylog_build_version_name, build_version_name))
        {
            bReleasePrintf("ERROR:  Joylog captured with %s, you're running %s\n",
                joylog_build_version_name, build_version_name);
            bBreak();
        }
    }
    bReleasePrintf("Build Type: %s\n", build_version_name);
    if (Joylog::IsReplaying())
        LoadConfigItems();
    if (Joylog::IsCapturing())
        SaveConfigItems();
}

void InitJoylog()
{
    Joylog::Init();
    if (Joylog::IsCapturing())
        bSetUserPutStringFunction(JoylogPutStringFunction);
    else if (Joylog::IsReplaying())
        DumpJoylogPrint();
    WriteJoylogFileHeader();
}

void ServiceJoylog()
{
    if (SaveJoylog)
    {
        Joylog::Save();
        SaveJoylog = 0;
        bRefreshTweaker();
    }
}

void EmergencySaveJoylog()
{
    Joylog::Save();
}
