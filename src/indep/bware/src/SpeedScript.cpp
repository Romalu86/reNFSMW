// PC-derived bodies. PS2 supplies procedure names and exact original owner only.
#include "SpeedScript.hpp"
#include "bware.hpp"
#include <cstdarg>
#include <cstddef>
#include <cstring>
#include <new>

static_assert(sizeof(SpeedScriptFile) == 0x54, "PC file-table stride");
static_assert(sizeof(SpeedScriptEntry) == 12, "PC entry-table stride");
static_assert(sizeof(SpeedScript) == 0x268, "PC script object size");
static_assert(offsetof(SpeedScript, EntryTable) == 0x15C, "PC entry-table pointer");
static_assert(offsetof(SpeedScript, ErrorFunction) == 0x264, "PC error callback");

// Genuine original dependencies outside this translation unit, no replacement.
// bFile.cpp PS2 procedure records: 0131ACEC and 01315F4C respectively.
void* bGetFile(const char* filename, int* size, int allocationParams); // PC 0065F860
void bFileFlushCachedFiles(); // PC 0065D8B0

// PC 00461AC0..00461AE0. PS2 IsWhiteSpace__Fc.
bool IsWhiteSpace(char c)
{
    if (c == ' ') return true;
    if (c == '\n') return true;
    if (c == '\t') return true;
    if (c == '=') return true;
    if (c == ',') return true;
    if (c == '\r') return true;
    return false;
}

// PC 00465AF0..00465B4B. PS2 __11SpeedScriptPCci.
SpeedScript::SpeedScript(const char* filename, int enable_fatal_error)
{
    ErrorFunction = 0;
    if (enable_fatal_error)
        ErrorFunction = DefaultErrorFunction;
    InitFromFile(filename);
}

// PC 004641B0..004641FD. PS2 __11SpeedScriptPCcT1i.
SpeedScript::SpeedScript(const char* script_name, const char* text_buffer, int enable_fatal_error)
{
    ErrorFunction = 0;
    if (enable_fatal_error)
        ErrorFunction = DefaultErrorFunction;
    int length = 0;
    if (text_buffer && *text_buffer)
        do { ++length; } while (text_buffer[length]);
    Init(script_name, text_buffer, length + 1);
}

// PC 00465B50..00465BA0. PS2 __11SpeedScriptPCcPFPCc_v.
SpeedScript::SpeedScript(const char* filename, void (*errorFunction)(const char*))
{
    ErrorFunction = errorFunction;
    InitFromFile(filename);
}

// PC 00464200..0046423D. PS2 __11SpeedScriptPCcT1PFPCc_v.
SpeedScript::SpeedScript(const char* name, const char* text, void (*errorFunction)(const char*))
{
    ErrorFunction = errorFunction;
    int length = 0;
    if (text && *text)
        do { ++length; } while (text[length]);
    Init(name, text, length + 1);
}

// PC 00465890..004658D6. PS2 InitFromFile__11SpeedScriptPCc.
void SpeedScript::InitFromFile(const char* filename)
{
    int size = 0;
    void* data = bGetFile(filename, &size, 0);
    bFileFlushCachedFiles();
    Init(filename, static_cast<const char*>(data), size);
    bFree(data);
}

// PC 00461AF0..00461B2B. PS2 _$_11SpeedScript.
SpeedScript::~SpeedScript()
{
    for (int i = 0; i < NumFiles; ++i)
        ::operator delete[](FileTable[i].ArgBuf);
    if (EntryTable)
        ::operator delete[](EntryTable);
}

// PC 00464720..00464751. PS2 Error__11SpeedScriptPCce.
void SpeedScript::Error(const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    bVSPrintf(ErrorText, format, arguments);
    va_end(arguments);
    if (ErrorFunction)
        ErrorFunction(ErrorText);
}

// PC 00461B30..00461B31. PS2 DefaultErrorFunction__11SpeedScriptPCc.
void SpeedScript::DefaultErrorFunction(const char* text)
{
    (void)text;
    __debugbreak();
}

// PC 00464A70..00464AD6. PS2 GetPositionName__11SpeedScript.
char* SpeedScript::GetPositionName()
{
    static char positionName[256]; // PC 00910F08, local name/extent inferred.
    SpeedScriptEntry* entry = 0;
    if (NextEntryNum > 0 && NextEntryNum <= NumEntries)
        entry = EntryTable + NextEntryNum - 1;
    if (entry)
        bSPrintf(positionName, "line %d in %s", entry->LineNumber, FileTable[entry->FileNumber].Filename);
    else
        bSPrintf(positionName, "%s", FileTable[0].Filename);
    return positionName;
}

// PC 00461B40..00461BB9. PS2 ResizeEntryTable__11SpeedScripti.
void SpeedScript::ResizeEntryTable(int new_size)
{
    SpeedScriptEntry* entries = static_cast<SpeedScriptEntry*>(::operator new[](static_cast<unsigned int>(new_size) * 12u));
    if (EntryTable)
    {
        std::memcpy(entries, EntryTable, static_cast<unsigned int>(NumEntries) * 12u);
        ::operator delete[](EntryTable);
    }
    EntryTable = entries;
    MaxEntries = new_size;
}

// PC 00461BC0..00461C16. PS2 AddEntry__11SpeedScript.
SpeedScriptEntry* SpeedScript::AddEntry()
{
    if (NumEntries == MaxEntries)
        ResizeEntryTable(static_cast<int>(static_cast<unsigned int>(MaxEntries) * 4u) / 3 + 1);
    SpeedScriptEntry* entry = EntryTable + NumEntries++;
    std::memset(entry, 0, 12);
    return entry;
}

// PC 00461C20..00461CFE. PS2 ParseNextWord__11SpeedScriptPcPCciPiT4.
bool SpeedScript::ParseNextWord(char* word, const char* buffer, int buffer_size, int* pbuffer_pos, int* pline_number)
{
    int cursor = *pbuffer_pos;
    bool comment = false;
    for (;;)
    {
        if (cursor >= buffer_size)
        {
            *pbuffer_pos = cursor;
            return false;
        }
        char character = buffer[cursor];
        if (character == '\r')
        {
            if (++cursor >= buffer_size)
            {
                *pbuffer_pos = cursor;
                return false;
            }
            character = buffer[cursor];
        }
        if (!character)
        {
            *pbuffer_pos = cursor;
            return false;
        }
        if (character == '\n')
        {
            ++*pline_number;
            comment = false;
            ++cursor;
            continue;
        }
        if (!comment)
        {
            if (character == '/')
            {
                if (buffer[cursor + 1] != '/')
                    break;
                comment = true;
            }
            else if (!IsWhiteSpace(character))
                break;
        }
        ++cursor;
    }
    bool quoted = false;
    int length = 0;
    do
    {
        char character = buffer[cursor];
        if (!character || (!quoted && IsWhiteSpace(character)))
            break;
        if (character == '"')
        {
            if (quoted && buffer[cursor + 1] == '"')
            {
                word[length++] = '"';
                ++cursor;
            }
            else
                quoted = !quoted;
        }
        else
            word[length++] = character;
        ++cursor;
    } while (cursor < buffer_size);
    word[length] = 0;
    *pbuffer_pos = cursor;
    return true;
}

// PC 00461D00..00461F3B. PS2 Init__11SpeedScriptPCcT1i.
void SpeedScript::Init(const char* name, const char* buffer, int buffer_size)
{
    ErrorText[0] = 0;
    NumFiles = 1;
    bStrCpy(FileTable[0].Filename, name);
    FileTable[0].ArgBuf = static_cast<char*>(::operator new[](static_cast<unsigned int>(buffer_size) + 1u));
    NumEntries = 0;
    MaxEntries = 0;
    EntryTable = 0;
    ResizeEntryTable(buffer_size / 16 + 32);
    NextEntryNum = 0;
    int position = 0;
    int line = 1;
    int outputPosition = 0;
    while (ParseNextWord(FileTable[0].ArgBuf + outputPosition, buffer, buffer_size, &position, &line))
    {
        char* word = FileTable[0].ArgBuf + outputPosition;
        int length = bStrLen(word);
        SpeedScriptEntry* entry = AddEntry();
        entry->LineNumber = static_cast<unsigned short>(line);
        entry->ArgBufPos = outputPosition;
        if (word[length - 1] == ':')
        {
            entry->IsCommand = 1;
            for (int i = 0; i < length; ++i)
            {
                word[i] = bUpperAsciiByte(word[i]);
            }
        }
        outputPosition += length + 1;
        if (NumEntries >= 2 && !entry->IsCommand && (entry - 1)->IsCommand)
        {
            SpeedScriptEntry* previous = entry - 1;
            char* previousWord = FileTable[previous->FileNumber].ArgBuf + previous->ArgBufPos;
            if (previousWord && !bStrCmp(previousWord, "INCLUDESCRIPT:"))
                HandleIncludeScript(FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos);
        }
    }
    int nextCommand = NumEntries;
    for (int i = NumEntries - 1; i >= 0; --i)
    {
        EntryTable[i].NextCommandOffset = static_cast<unsigned short>(nextCommand - i);
        if (EntryTable[i].IsCommand)
            nextCommand = i;
    }
}

// PC 00465BB0..00465D79. PS2 HandleIncludeScript__11SpeedScriptPCc.
void SpeedScript::HandleIncludeScript(const char* filename)
{
    SpeedScript included(filename, 1);
    if (NumFiles + included.NumFiles > 4)
        Error("Too many nested INCLUDESCRIPT commands at %s\n", GetPositionName());
    else
    {
        for (int i = 0; i < included.NumEntries; ++i)
        {
            SpeedScriptEntry* entry = AddEntry();
            *entry = included.EntryTable[i];
            entry->FileNumber = static_cast<unsigned char>(entry->FileNumber + NumFiles);
        }
        for (int i = 0; i < included.NumFiles; ++i)
            FileTable[NumFiles + i] = included.FileTable[i];
        NumFiles += included.NumFiles;
        included.NumFiles = 0;
    }
}

// PC 00461F40..00461FA5. PS2 GetNextCommand__11SpeedScript.
char* SpeedScript::GetNextCommand()
{
    SpeedScriptEntry* entry = NextEntryNum < NumEntries ? EntryTable + NextEntryNum : 0;
    if (!entry)
        return 0;
    if (!entry->IsCommand)
    {
        NextEntryNum += entry->NextCommandOffset;
        entry = NextEntryNum < NumEntries ? EntryTable + NextEntryNum : 0;
        if (!entry)
            return 0;
    }
    ++NextEntryNum;
    return FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
}

// PC 00461FB0..00462037. PS2 GetNextCommand__11SpeedScriptPCc.
char* SpeedScript::GetNextCommand(const char* command)
{
    const int count = NumEntries;
    for (;;)
    {
        SpeedScriptEntry* entry = NextEntryNum < count ? EntryTable + NextEntryNum : 0;
        if (!entry)
            return 0;
        if (!entry->IsCommand)
        {
            NextEntryNum += entry->NextCommandOffset;
            entry = NextEntryNum < count ? EntryTable + NextEntryNum : 0;
            if (!entry)
                return 0;
        }
        ++NextEntryNum;
        char* s = FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
        if (!s) break;
        if (!bStrICmp(s, command))
            return s;
    }
    return 0;
}

// PC 00462040..00462057. PS2 PeekNextCommand__11SpeedScript.
char* SpeedScript::PeekNextCommand()
{
    int position = NextEntryNum;
    char* command = GetNextCommand();
    NextEntryNum = position;
    return command;
}

// PC 00465340..00465381. PS2 GetCommandArgument__11SpeedScriptPCc.
char* SpeedScript::GetCommandArgument(const char* command)
{
    NextEntryNum = 0;
    if (GetNextCommand(command))
        return GetNextArgumentString();
    Error("Could not find command %s in %s\n", command, FileTable[0].Filename);
    return 0;
}

// PC 00462060..0046208D. PS2 IsAnotherArgument__11SpeedScript.
bool SpeedScript::IsAnotherArgument()
{
    return NextEntryNum < NumEntries && EntryTable + NextEntryNum && !EntryTable[NextEntryNum].IsCommand;
}

// PC 00462090..004620D0. PS2 GetNextArgument__11SpeedScript.
char* SpeedScript::GetNextArgument()
{
    if (NextEntryNum >= NumEntries)
        return 0;
    SpeedScriptEntry* entry = EntryTable + NextEntryNum;
    if (!entry || entry->IsCommand)
        return 0;
    ++NextEntryNum;
    return FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
}

// PC 004620E0..0046212D. PS2 PeekNextArgument__11SpeedScript.
char* SpeedScript::PeekNextArgument()
{
    const int position = NextEntryNum;
    if (position < NumEntries)
    {
        SpeedScriptEntry* entry = EntryTable + position;
        if (entry && !entry->IsCommand)
        {
            NextEntryNum = position + 1;
            char* argument = FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
            NextEntryNum = position;
            return argument;
        }
    }
    static_cast<volatile int&>(NextEntryNum) = position;
    return 0;
}

// PC 00464AE0..00464B3F. PS2 GetNextArgumentString__11SpeedScript.
char* SpeedScript::GetNextArgumentString()
{
    SpeedScriptEntry* entry = NextEntryNum < NumEntries ? EntryTable + NextEntryNum : 0;
    char* argument;
    if (entry && !entry->IsCommand)
    {
        ++NextEntryNum;
        argument = FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
    }
    else
        argument = 0;
    if (!argument)
        Error("Not enough arguments in %s\n", GetPositionName());
    return argument;
}

// PC 00464B40..00464B8E. PS2 GetNextArgumentInt__11SpeedScript.
int SpeedScript::GetNextArgumentInt()
{
    char* argument = GetNextArgumentString();
    if (argument)
    {
        const signed char first = static_cast<signed char>(*argument);
        if ((first == '0' && argument[1] == 'x') || bIsAsciiDigit(*argument) || first == '-')
            return static_cast<int>(bStrToLong(argument));
        Error("Expected a number but found %s in %s\n", argument, GetPositionName());
    }
    return 0;
}

// PC 00464B90..00464BC7. PS2 GetNextArgumentShort__11SpeedScript.
#pragma optimize("s", on)
short SpeedScript::GetNextArgumentShort()
{
    int value = GetNextArgumentInt();
    if (value < -32768 || value > 65535)
        Error("Parameter %d wouldn't fit into short in %s\n", value, GetPositionName());
    return static_cast<short>(value);
}
#pragma optimize("", on)

// PC 00465390..004653C3. PS2 GetNextArgumentChar__11SpeedScript.
#pragma optimize("s", on)
char SpeedScript::GetNextArgumentChar()
{
    int value = GetNextArgumentInt();
    if (value < -128 || value > 255)
        Error("Parameter %d wouldn't fit into char in %s\n", value, GetPositionName());
    return static_cast<char>(value);
}
#pragma optimize("", on)

// PC 00464BD0..00464BDE. PS2 GetNextArgumentFloat__11SpeedScript.
float SpeedScript::GetNextArgumentFloat()
{
    const float result = bStrToFloat(GetNextArgumentString());
    return result;
}

// PC 00464BE0..00464C17. PS2 GetNextArgumentVector2__11SpeedScript.
#pragma optimize("t", on)
bVector2 SpeedScript::GetNextArgumentVector2()
{
    const float x = bStrToFloat(GetNextArgumentString());
    return bVector2(x, bStrToFloat(GetNextArgumentString()));
}
#pragma optimize("", on)

// PC 00464C20..00464C76. PS2 GetNextArgumentVector3__11SpeedScript.
bVector3 SpeedScript::GetNextArgumentVector3()
{
    const float x = bStrToFloat(GetNextArgumentString());
    const float y = bStrToFloat(GetNextArgumentString());
    return bVector3(x, y, bStrToFloat(GetNextArgumentString()));
}

// PC 00464C80..00464CF1. PS2 GetNextArgumentVector4__11SpeedScript.
bVector4 SpeedScript::GetNextArgumentVector4()
{
    bVector4 vector;
    vector.x = bStrToFloat(GetNextArgumentString());
    vector.y = bStrToFloat(GetNextArgumentString());
    vector.z = bStrToFloat(GetNextArgumentString());
    vector.w = bStrToFloat(GetNextArgumentString());
    return vector;
}

// PC 00461A10..00461A14. Original SpeedScript declaration in PS2 Debug.
char* SpeedScript::GetName()
{
    return FileTable[0].Filename;
}

// PC 00461A20..00461A2B.
void SpeedScript::Rewind()
{
    NextEntryNum = 0;
}

// PC 00461A30..00461A37.
int SpeedScript::GetPosition()
{
    return NextEntryNum;
}

// PC 00461A40..00461A4D. The native body accepts the position without a bound check.
void SpeedScript::SetPosition(int position)
{
    NextEntryNum = position;
}

// PC 00461A50..00461A64. Original overload GetName(SpeedScriptEntry*).
char* SpeedScript::GetName(SpeedScriptEntry* entry)
{
    return FileTable[entry->FileNumber].ArgBuf + entry->ArgBufPos;
}

// PC 00461A70..00461A93. Current means the entry preceding NextEntryNum.
SpeedScriptEntry* SpeedScript::GetCurrentEntry()
{
    if (NextEntryNum <= 0 || NextEntryNum > NumEntries)
        return 0;
    return EntryTable + NextEntryNum - 1;
}

// PC 00461AA0..00461ABE. There is no lower-bound check in the native body.
SpeedScriptEntry* SpeedScript::GetNextEntry()
{
    if (NextEntryNum < NumEntries)
        return EntryTable + NextEntryNum;
    return 0;
}
