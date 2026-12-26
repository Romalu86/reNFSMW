#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/TextEncoding.hpp"
#include "../../Identifiers/MemoryFlags.hpp"
#include "../../Identifiers/MenuFlags.hpp"
#include "../../Identifiers/Menus.hpp"
#include <cstdint>
#include "../../../bware/inc/bChunk.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../feng/FEWideString.h"
#include "../../misc/BuildRegion.hpp"
#include "../../misc/ResourceLoader.hpp"
#include "../../misc/bFile.hpp"
#include "../../misc/GameFlow.hpp"
#include "../../ecstasy/Texture.hpp"
#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../MemoryCard/MemoryCard.hpp"
#include <cstring>

int DisableWideStringHistogram=0;

bool ConvertUTF8ToUCS2(unsigned short* ucs2_data,int ucs2_data_len,const unsigned char* utf8_data)
{
    const int utf8_data_len=static_cast<int>(std::strlen(reinterpret_cast<const char*>(utf8_data)));
    int utf8_data_pos=0,ucs2_data_pos=0;
    bool invalid=false;
    while(utf8_data_pos<utf8_data_len && ucs2_data_pos<ucs2_data_len)
    {
        const unsigned int first=utf8_data[utf8_data_pos++];
        unsigned int wdata=first;
        if(first>=UTF8_SINGLE_BYTE_LIMIT)
        {
            if((first&UTF8_TWO_BYTE_PREFIX_MASK)==UTF8_TWO_BYTE_PREFIX && utf8_data_pos<utf8_data_len && (utf8_data[utf8_data_pos]&UTF8_CONTINUATION_PREFIX_MASK)==UTF8_CONTINUATION_PREFIX)
                wdata=((first&UTF8_TWO_BYTE_PAYLOAD_MASK)<<6)+(utf8_data[utf8_data_pos++]&UTF8_CONTINUATION_PAYLOAD_MASK);
            else if((first&UTF8_THREE_BYTE_PREFIX_MASK)==UTF8_THREE_BYTE_PREFIX && utf8_data_pos+1<utf8_data_len &&
                (utf8_data[utf8_data_pos]&UTF8_CONTINUATION_PREFIX_MASK)==UTF8_CONTINUATION_PREFIX && (utf8_data[utf8_data_pos+1]&UTF8_CONTINUATION_PREFIX_MASK)==UTF8_CONTINUATION_PREFIX)
            {
                wdata=(((first<<6)+(utf8_data[utf8_data_pos]&UTF8_CONTINUATION_PAYLOAD_MASK))<<6)+(utf8_data[utf8_data_pos+1]&UTF8_CONTINUATION_PAYLOAD_MASK);
                utf8_data_pos+=2;
                wdata&=0xFFFF;
                if(wdata>=FE_SIGN_EXTENDED_BYTE_MIN) wdata&=0xFF;
            }
            else invalid=true;
        }
        ucs2_data[ucs2_data_pos++]=static_cast<unsigned short>(wdata);
    }
    ucs2_data[ucs2_data_pos]=0;
    if (!(!invalid)) return false;
    return true;
}

enum eLanguages
{
    eLANGUAGE_NONE = -1, eLANGUAGE_FIRST = 0, eLANGUAGE_ENGLISH = 0,
    eLANGUAGE_FRENCH, eLANGUAGE_GERMAN, eLANGUAGE_ITALIAN, eLANGUAGE_SPANISH,
    eLANGUAGE_DUTCH, eLANGUAGE_SWEDISH, eLANGUAGE_DANISH, eLANGUAGE_KOREAN,
    eLANGUAGE_CHINESE, eLANGUAGE_JAPANESE, eLANGUAGE_THAI, eLANGUAGE_POLISH,
    eLANGUAGE_FINNISH, eLANGUAGE_LARGEST, eLANGUAGE_LABELS, eLANGUAGE_MAX
};

struct FontNameInfo
{
    unsigned int GlobalFonts[8], InGameFonts[8], FrontendFonts[8];
    int GlobalFontsLoaded, InGameFontsLoaded, FrontendFontsLoaded;
};
struct bPrintfLocaleInfo { char decimal_char, group_char, group_len; };
struct LanguageInfo
{
    eLanguages Language;
    char* Name;
    char* Filename;
    FontNameInfo* pFontNameInfo;
    bPrintfLocaleInfo* pbPrintfLocaleInfo;
};
struct StringRecord { unsigned int Hash; unsigned char* PackedString; };
struct LanguageChunkHeader
{
    int HistogramTablePos, NumStringRecords, StringRecordTablePos, StringTablePos;
    void PlatEndianSwap();
};
class WideCharHistogram
{
public:
    WideCharHistogram();void PlatEndianSwap();
    bool PackString(char* text,int string_size,const unsigned short* wide_string);bool UnpackString(unsigned short* wide_string,int wide_string_size,const char* text);
    void AddEntry(unsigned short wide_char);
protected: int NumEntries;unsigned short EntryTable[3072];
};
FontNameInfo EuropeanFontNameInfo = {
    { FE_KEY_EUROPEAN_BODY_FONT, FE_KEY_EUROPEAN_CAPTION_FONT, FE_KEY_EUROPEAN_TITLE_FONT, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE },
    { FE_KEY_EUROPEAN_ALTERNATE_FONT, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE },
    { FE_KEY_EUROPEAN_PRIMARY_FONT, FE_KEY_EUROPEAN_SECONDARY_FONT, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE, FE_NO_FONT_RESOURCE },
    0, 0, 0
};
bPrintfLocaleInfo EnglishLocaleInfo = { 46, 44, 3 };
bPrintfLocaleInfo FrenchLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo GermanLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo ItalianLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo SpanishLocaleInfo = { 44, 32, 0 };
bPrintfLocaleInfo DutchLocaleInfo = { 44, 46, 3 };
bPrintfLocaleInfo SwedishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo PolishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo FinnishLocaleInfo = { 44, 32, 3 };
bPrintfLocaleInfo DanishLocaleInfo = { 44, 46, 3 };
LanguageInfo LanguageInfoTable[10] =
{
    { eLANGUAGE_ENGLISH, const_cast<char*>("ENGLISH"), const_cast<char*>("LANGUAGES\\ENGLISH.BIN"), &EuropeanFontNameInfo, &EnglishLocaleInfo },
    { eLANGUAGE_FRENCH, const_cast<char*>("FRENCH"), const_cast<char*>("LANGUAGES\\FRENCH.BIN"), &EuropeanFontNameInfo, &FrenchLocaleInfo },
    { eLANGUAGE_GERMAN, const_cast<char*>("GERMAN"), const_cast<char*>("LANGUAGES\\GERMAN.BIN"), &EuropeanFontNameInfo, &GermanLocaleInfo },
    { eLANGUAGE_ITALIAN, const_cast<char*>("ITALIAN"), const_cast<char*>("LANGUAGES\\ITALIAN.BIN"), &EuropeanFontNameInfo, &ItalianLocaleInfo },
    { eLANGUAGE_SPANISH, const_cast<char*>("SPANISH"), const_cast<char*>("LANGUAGES\\SPANISH.BIN"), &EuropeanFontNameInfo, &SpanishLocaleInfo },
    { eLANGUAGE_DUTCH, const_cast<char*>("DUTCH"), const_cast<char*>("LANGUAGES\\DUTCH.BIN"), &EuropeanFontNameInfo, &DutchLocaleInfo },
    { eLANGUAGE_SWEDISH, const_cast<char*>("SWEDISH"), const_cast<char*>("LANGUAGES\\SWEDISH.BIN"), &EuropeanFontNameInfo, &SwedishLocaleInfo },
    { eLANGUAGE_POLISH, const_cast<char*>("POLISH"), const_cast<char*>("LANGUAGES\\POLISH.BIN"), &EuropeanFontNameInfo, &PolishLocaleInfo },
    { eLANGUAGE_FINNISH, const_cast<char*>("FINNISH"), const_cast<char*>("LANGUAGES\\FINNISH.BIN"), &EuropeanFontNameInfo, &FinnishLocaleInfo },
    { eLANGUAGE_DANISH, const_cast<char*>("DANISH"), const_cast<char*>("LANGUAGES\\DANISH.BIN"), &EuropeanFontNameInfo, &DanishLocaleInfo },
};
eLanguages CurrentLanguage = eLANGUAGE_NONE;
#pragma bss_seg(".bss$232")
unsigned int NumStringRecords;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$233")
unsigned char* PackedStringTable;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$234")
StringRecord* RecordTable;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$235")
WideCharHistogram* pWideCharHistogram;
#pragma bss_seg(MW_ZERO_SECTION)
struct FontSizeInfo { unsigned int Hash; int Size; };
FontSizeInfo FontSizeInfoTable[11] = {
    {FE_KEY_EUROPEAN_BODY_FONT,0}, {FE_KEY_EUROPEAN_SECONDARY_FONT,FE_SMALL_FONT_BYTES}, {FE_KEY_EUROPEAN_TITLE_FONT,FE_EUROPEAN_TEXT_FONT_BYTES},
    {FE_KEY_PRIMARY_REPLACEMENT_FONT,FE_PRIMARY_REPLACEMENT_FONT_BYTES}, {FE_KEY_EUROPEAN_CAPTION_FONT,FE_EUROPEAN_TEXT_FONT_BYTES}, {FE_KEY_EUROPEAN_PRIMARY_FONT,FE_EUROPEAN_TEXT_FONT_BYTES},
    {FE_KEY_EUROPEAN_FONT_RESOURCE,FE_EUROPEAN_FONT_RESOURCE_BYTES}, {FE_KEY_PRIMARY_SMALL_FONT,FE_SMALL_FONT_BYTES}, {FE_KEY_PRIMARY_LARGE_FONT,FE_LARGE_FONT_BYTES},
    {FE_KEY_ALTERNATE_SMALL_FONT,FE_SMALL_FONT_BYTES}, {FE_KEY_ALTERNATE_LARGE_FONT,FE_LARGE_FONT_BYTES}
};
int LanguageMemoryPoolNumber = -1;
void* pLanguageMemoryPoolMemory = 0;
int LanguageMemoryPoolSize = 0;
ResourceFile* pLanguageResourceFile = 0;
#pragma data_seg(push, ".data$525")
eLanguages ExcludeCycleLanguages[1] = {eLANGUAGE_JAPANESE};
#pragma data_seg(pop)

LanguageInfo* GetLanguageInfo(eLanguages language)
{
    for (int i = 0; i < 10; ++i)
        if (LanguageInfoTable[i].Language == language) return &LanguageInfoTable[i];
    return 0;
}

void InitLocalization()
{
    LanguageInfo* info = GetLanguageInfo(BuildRegion::IsKorea() ? eLANGUAGE_KOREAN : eLANGUAGE_ENGLISH);
    int total_font_size = 0;
    int n = 0;
    while (info->pFontNameInfo->GlobalFonts[n] != 0)
    {
        int font_size = -1;
        for (int i = 0; i < 11; ++i)
        {
            if (FontSizeInfoTable[i].Hash == info->pFontNameInfo->GlobalFonts[n])
            {
                font_size = FontSizeInfoTable[i].Size;
                break;
            }
        }
        if (font_size >= 0) total_font_size += font_size;
        ++n;
    }
    LanguageMemoryPoolSize = (total_font_size + LANGUAGE_POOL_BASE_BYTES) & ~63;
    if (LanguageMemoryPoolNumber != 0)
    {
        LanguageMemoryPoolNumber = bGetFreeMemoryPoolNum();
        pLanguageMemoryPoolMemory = bMalloc(LanguageMemoryPoolSize,0);
        bInitMemoryPool(LanguageMemoryPoolNumber,pLanguageMemoryPoolMemory,LanguageMemoryPoolSize,"LanguageMemoryPool");
    }
    eLoadStreamingTexturePack("LANGUAGES\\LANGUAGETEXTURES.BIN",0,0,0);
    eWaitForStreamingTexturePackLoading("LANGUAGES\\LANGUAGETEXTURES.BIN");
}

void LanguageHasChanged(eLanguages new_language )
{
    if (FEDatabase) {
        if (CurrentLanguage != eLANGUAGE_ENGLISH)
            FEDatabase->GetGameplaySettings()->SpeedoUnits = 1;
        else
            FEDatabase->GetGameplaySettings()->SpeedoUnits = 0;
    }
    cFEng::Get()->MakeLoadedPackagesDirty();
}

void LoadLanguageResources(bool load_global, bool load_frontend, bool load_ingame, bool blocking)
{
    LanguageInfo* info = GetLanguageInfo(CurrentLanguage);
    if (!load_global)
    {
        UnloadResourceFile(pLanguageResourceFile);
        pLanguageResourceFile = 0;
        if (info->pFontNameInfo->GlobalFontsLoaded)
        {
            eUnloadStreamingTexture(info->pFontNameInfo->GlobalFonts,8);
            info->pFontNameInfo->GlobalFontsLoaded = 0;
        }
    }
    if (!load_frontend && info->pFontNameInfo->FrontendFontsLoaded)
    {
        eUnloadStreamingTexture(info->pFontNameInfo->FrontendFonts,8);
        info->pFontNameInfo->FrontendFontsLoaded = 0;
    }
    if (!load_ingame && info->pFontNameInfo->InGameFontsLoaded)
    {
        eUnloadStreamingTexture(info->pFontNameInfo->InGameFonts,8);
        info->pFontNameInfo->InGameFontsLoaded = 0;
    }
    if (load_global)
    {
        if (!pLanguageResourceFile)
        {
            pLanguageResourceFile = CreateResourceFile(info->Filename,RESOURCE_FILE_LANGUAGE,0,0,0);
            int pool = 0;
            int file_size = bFileSize(info->Filename);
            if (bLargestMalloc(LanguageMemoryPoolNumber) >= file_size + LANGUAGE_POOL_FILE_RESERVE_BYTES) pool = LanguageMemoryPoolNumber;
            pLanguageResourceFile->SetAllocationParams((pool & 15) | B_MEMORY_ALIGN_128,info->Filename);
            pLanguageResourceFile->BeginLoading(0,0);
            if (blocking) WaitForResourceLoadingComplete();
        }
        if (!info->pFontNameInfo->GlobalFontsLoaded)
        {
            eLoadStreamingTexture(info->pFontNameInfo->GlobalFonts,8,0,0,LanguageMemoryPoolNumber);
            info->pFontNameInfo->GlobalFontsLoaded = 1;
        }
    }
    if (load_frontend && !info->pFontNameInfo->FrontendFontsLoaded)
    {
        eLoadStreamingTexture(info->pFontNameInfo->FrontendFonts,8,0,0,LanguageMemoryPoolNumber);
        info->pFontNameInfo->FrontendFontsLoaded = 1;
    }
    if (load_ingame && !info->pFontNameInfo->InGameFontsLoaded)
    {
        eLoadStreamingTexture(info->pFontNameInfo->InGameFonts,8,0,0,LanguageMemoryPoolNumber);
        info->pFontNameInfo->InGameFontsLoaded = 1;
    }
    if (blocking) eWaitForStreamingTexturePackLoading("LANGUAGES\\LANGUAGETEXTURES.BIN");
}

#pragma auto_inline(off)
void SetCurrentLanguage(eLanguages new_language)
{
    if (new_language == CurrentLanguage) return;
    if (CurrentLanguage != eLANGUAGE_NONE) LoadLanguageResources(false,false,false,false);
    CurrentLanguage = new_language;
    if (new_language != eLANGUAGE_NONE)
    {
        LoadLanguageResources(true,TheGameFlowManager.IsInFrontend(),TheGameFlowManager.IsInGame(),true);
        LanguageInfo* langInfo = GetLanguageInfo(CurrentLanguage);
        if (langInfo)
        {
            bPrintfLocaleInfo locInfo = *langInfo->pbPrintfLocaleInfo;
            bPrintfSetLocaleInfo(locInfo.decimal_char,locInfo.group_char,locInfo.group_len);
        }
        LanguageHasChanged(CurrentLanguage);
    }
    if (FEDatabase && !FEDatabase->GetUserProfile(0)->IsProfileNamed())
        FEDatabase->GetUserProfile(0)->SetProfileName(0,true);
    MemoryCard::LoadLocale(CurrentLanguage);
}
#pragma auto_inline(on)

void LanguageChangerCallback(int dir)
{
    dir = dir > 0 ? 1 : -1;
    eLanguages new_language = CurrentLanguage;
    for (;;)
    {
        new_language = static_cast<eLanguages>(new_language + dir);
        if (new_language >= eLANGUAGE_MAX) new_language = eLANGUAGE_FIRST;
        else if (new_language <= eLANGUAGE_FIRST) new_language = eLANGUAGE_MAX;
        if (new_language == CurrentLanguage) return;
        bool exclude_this_language = false;
        LanguageInfo* info = GetLanguageInfo(new_language);
        if (!info || !bFileExists(info->Filename)) exclude_this_language = true;
        for (int i = 0; i < 1; ++i)
            if (new_language == ExcludeCycleLanguages[i]) exclude_this_language = true;
        if (!exclude_this_language)
        {
            SetCurrentLanguage(new_language);
            return;
        }
    }
}

char* GetLanguageName(eLanguages language)
{
    LanguageInfo* info = GetLanguageInfo(language);
    return info ? info->Name : const_cast<char*>("UNKNOWN");
}

eLanguages GetCurrentLanguage()
{ return CurrentLanguage; }

void WideToCharString(char* destination, unsigned int destlen, const short* source)
{
    if (!destination || !source) return;
    unsigned int count = 0;
    while (*source && count < destlen - 1)
    {
        if (*source >= 0 && *source <= 0xFF)
        {
            *destination++ = static_cast<char>(*source++);
            ++count;
        }
        else ++source;
    }
    *destination = 0;
}

void PackedStringToWideString(unsigned short* wide_string, int wide_string_buffer_size, const char* packed_string)
{
    if (!pWideCharHistogram) bStrCpy(wide_string, packed_string);
    else pWideCharHistogram->UnpackString(wide_string, wide_string_buffer_size, packed_string);
}

void WideStringToPackedString(char* packed_string, int packed_string_buffer_size, const unsigned short* wide_string)
{
    pWideCharHistogram->PackString(packed_string, packed_string_buffer_size, wide_string);
}

FEWideString& FEWideString::operator=(const char* source)
{
    short wide[1024];
    PackedStringToWideString(reinterpret_cast<unsigned short*>(wide), sizeof(wide), source);
    *this = wide;
    return *this;
}

static const unsigned char* SearchForString(unsigned int string_label)
{
    if (!RecordTable) return 0;
    unsigned int top = 0;
    unsigned int bottom = NumStringRecords - 1;
    unsigned int middle = bottom >> 1;
    for (;;)
    {
        unsigned int value = RecordTable[middle].Hash;
        if (value == string_label) return RecordTable[middle].PackedString;
        if (bottom - top <= 2)
        {
            if (RecordTable[top].Hash == string_label) return RecordTable[top].PackedString;
            if (value == string_label) return RecordTable[middle].PackedString;
            if (RecordTable[bottom].Hash == string_label) return RecordTable[bottom].PackedString;
        }
        if (middle == top) return 0;
        if (value > string_label) bottom = middle;
        if (value < string_label) top = middle;
        middle = (bottom + top) >> 1;
    }
}

bool DoesStringExist(unsigned int label)
{ if (SearchForString(label)) return true; return false; }

char* GetLocalizedString(unsigned int string_label)
{
    const unsigned char* result = SearchForString(string_label);
    if (!result) result = SearchForString(FE_TEXT_FENG_DEFAULT_STRING_ERROR);
    return reinterpret_cast<char*>(const_cast<unsigned char*>(result));
}

void GetLocalizedString(char* buffer, unsigned int bufsize, unsigned int string_label)
{
    bStrNCpy(buffer, GetLocalizedString(string_label), static_cast<int>(bufsize));
}

char* GetTranslatedString(int label_hash)
{ return GetLocalizedString(static_cast<unsigned int>(label_hash)); }

bool GetLocalizedWideString(short* wide_string, int wide_string_buffer_size, unsigned int string_label)
{
    const unsigned char* result = SearchForString(string_label);
    if (!result) return false;
    PackedStringToWideString(reinterpret_cast<unsigned short*>(wide_string), wide_string_buffer_size, reinterpret_cast<const char*>(result));
    return true;
}

int LoaderLanguage(bChunk* chunk)
{
    if (chunk->GetID() == FE_KEY_LANGUAGE_CHUNK) {
        LanguageChunkHeader* header = reinterpret_cast<LanguageChunkHeader*>(chunk->GetData());
        NumStringRecords = static_cast<unsigned int>(header->NumStringRecords);
        pWideCharHistogram = reinterpret_cast<WideCharHistogram*>(reinterpret_cast<char*>(header) + header->HistogramTablePos);
        RecordTable = reinterpret_cast<StringRecord*>(reinterpret_cast<char*>(header) + header->StringRecordTablePos);
        PackedStringTable = reinterpret_cast<unsigned char*>(header) + header->StringTablePos;
        for (unsigned int i = 0; i < NumStringRecords; ++i)
            RecordTable[i].PackedString = PackedStringTable + reinterpret_cast<std::uintptr_t>(RecordTable[i].PackedString);
        return 1;
    }
    return 0;
}

int UnloaderLanguage(bChunk* chunk)
{
    if (chunk->GetID() != FE_KEY_LANGUAGE_CHUNK) return 0;
    NumStringRecords = 0;
    PackedStringTable = 0;
    RecordTable = 0;
    pWideCharHistogram = 0;
    return 1;
}

int PcGetConfiguredLanguage();
void LoadCurrentLanguage()
{ SetCurrentLanguage(static_cast<eLanguages>(PcGetConfiguredLanguage())); }

#include "../MenuScreens/Common/feDialogBox.hpp"

int DialogInterface::ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowMessage(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowOk(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,message_hash);
    va_list arg_list; va_start(arg_list,message_hash);
    int handle=ShowOkCancel(from_pkg,dlg_pkg,title,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,cancel_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowOneButton(from_pkg,dlg_pkg,title,button_text_hash,button_pressed_message,button_pressed_message,true,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,cancel_message,true,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowTwoButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button1_pressed_message,button2_pressed_message,0,false,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

int DialogInterface::ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...)
{
    char fmt[512]; GetLocalizedString(fmt,512,blurb_fmt);
    va_list arg_list; va_start(arg_list,blurb_fmt);
    int handle=ShowThreeButtons(from_pkg,dlg_pkg,title,button1_text_hash,button2_text_hash,button3_text_hash,button1_pressed_message,button2_pressed_message,button3_pressed_message,cancel_message,first_button,fmt,arg_list);
    va_end(arg_list); return handle;
}

void CareerSettings::Default()
{
    CurrentCar=0;SpecialFlags=0;CurrentBin=16;AdaptiveDifficulty=0;CurrentCash=0;
    for(int i=0;i<150;++i)
    {
        SMSMessages[i].SetHandle(static_cast<unsigned short>(i));
        if(!DoesStringExist(SMSMessages[i].GetMsgHash())) SMSMessages[i].SetHandle(FE_RECORD_INVALID_HANDLE);
        SMSMessages[i].Flags=0;
    }
    smsSortOrder_=0;
}

#include "../hud/FEPkg_Hud.hpp"
#include "../../world/OnlineManager.hpp"

void OnlineHUDSupport::Update(IPlayer* player)
{
    (void)player;
    if(!mIGenericMessage)
        IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface(&mIGenericMessage);
    OnlineRacer* racer=TheOnlineManager.GetLocalRacer();
    if(!(racer->GetEndRaceCountdown()>=0.0f)) return;
    const float seconds=racer->GetEndRaceCountdown();
    char message[128]={0};
    if(racer->IsFinishedRacing()) return;
    Timer countdown(static_cast<int>(static_cast<long long>(
        static_cast<float>(seconds)*4000.0f+0.5f)));
    char timeText[32];
    countdown.PrintToString(timeText,0);
    bSPrintf(message,"%s!\n%s",GetLocalizedString(FE_KEY_HUD_HURRY),timeText);
    if (seconds>10.0f)
        mIGenericMessage->RequestGenericMessage(message,true,FE_KEY_TIME_EXTENSION_START,0,0,GenericMessage_Priority_3);
    else
        mIGenericMessage->RequestGenericMessage(message,true,FE_KEY_TIME_EXTENSION_END,0,0,GenericMessage_Priority_3);
}
