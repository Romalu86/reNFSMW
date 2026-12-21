#pragma once
#include "bMath.hpp"

// Original type/member names. Sizes and offsets independently established by PC.
struct SpeedScriptFile
{
    char Filename[80];
    char* ArgBuf;
};

struct SpeedScriptEntry
{
    unsigned char FileNumber;
    unsigned char IsCommand;
    unsigned short NextCommandOffset;
    int ArgBufPos;
    unsigned short LineNumber;
    unsigned short Pad;
};

class SpeedScript
{
public:
    int NumFiles;                    // PC +000
    SpeedScriptFile FileTable[4];     // +004, stride 0x54
    int NumEntries;                  // +154
    int MaxEntries;                  // +158
    SpeedScriptEntry* EntryTable;     // +15C, stride 12
    int NextEntryNum;                // +160
    char ErrorText[256];             // +164
    void (*ErrorFunction)(const char*); // +264

    SpeedScript(const char* filename, int reportErrors);
    SpeedScript(const char* name, const char* text, int reportErrors);
    SpeedScript(const char* filename, void (*errorFunction)(const char*));
    SpeedScript(const char* name, const char* text, void (*errorFunction)(const char*));
    ~SpeedScript();
    void InitFromFile(const char* filename);
    void Error(const char* format, ...);
    static void DefaultErrorFunction(const char* text);
    char* GetName();
    char* GetName(SpeedScriptEntry* entry);
    void Rewind();
    int GetPosition();
    void SetPosition(int position);
    SpeedScriptEntry* GetCurrentEntry();
    SpeedScriptEntry* GetNextEntry();
    char* GetPositionName();
    void ResizeEntryTable(int maxEntries);
    SpeedScriptEntry* AddEntry();
    bool ParseNextWord(char* output, const char* text, int size, int* position, int* line);
    void Init(const char* name, const char* text, int size);
    void HandleIncludeScript(const char* filename);
    char* GetNextCommand();
    char* GetNextCommand(const char* name);
    char* PeekNextCommand();
    char* GetCommandArgument(const char* name);
    bool IsAnotherArgument();
    char* GetNextArgument();
    char* PeekNextArgument();
    char* GetNextArgumentString();
    int GetNextArgumentInt();
    short GetNextArgumentShort();
    char GetNextArgumentChar();
    float GetNextArgumentFloat();
    bVector2 GetNextArgumentVector2();
    bVector3 GetNextArgumentVector3();
    bVector4 GetNextArgumentVector4();
};

bool IsWhiteSpace(char character);
